/*
 * game.c - from the sections of a game file to the items of game.h.
 */
#include <stdlib.h>
#include <string.h>

#include "game.h"

#define FORMATS 0x200u /* more than the highest number of a format */
#define COUNT_MAX 0x10000u
#define PALETTE_MAX 256u
#define COLUMNS_MAX 256u

/* ------------------------------- addresses ---------------------------- */

/* A position in the ROM, or a SNES address in a text such as "$C0:1234". */
static u32 read_address(struct game *g, const struct toml_value *v, u32 line)
{
	u32 address = v->number;
	char *end;

	if (v->kind == TOML_STRING) {
		const char *t = v->text;

		if (strlen(t) != 8 || t[0] != '$' || t[3] != ':' ||
		    strspn(t + 1, "0123456789abcdefABCDEF") != 2 ||
		    strspn(t + 4, "0123456789abcdefABCDEF") != 4)
			toml_fail(&g->toml, line,
				  "\"%s\" is not an address like \"$C0:1234\"",
				  t);
		address = (u32)strtoul(t + 1, &end, 16) << 16 |
			  (u32)strtoul(t + 4, &end, 16);
		address = SolarSNEStoPC(address, g->rom.type, SC_NOHEADER);
	} else if (v->kind != TOML_INTEGER) {
		toml_fail(&g->toml, line, "an address is expected");
	}
	if (address >= g->rom.size)
		toml_fail(&g->toml, line, "this address is outside the ROM");
	return address;
}

static u32 find_address(struct game *g, struct toml_section *s,
			const char *name, u32 otherwise)
{
	const struct toml_key *k = toml_find(s, name);

	return k ? read_address(g, &k->value, k->line) : otherwise;
}

static u32 need_address(struct game *g, struct toml_section *s,
			const char *name)
{
	u32 address = find_address(g, s, name, NONE);

	if (address == NONE)
		toml_fail(&g->toml, s->line, "[%s] needs \"%s\"", s->name,
			  name);
	return address;
}

static const struct toml_key *find_array(struct game *g, struct toml_section *s,
					 const char *name)
{
	const struct toml_key *k = toml_find(s, name);

	if (k && k->value.kind != TOML_ARRAY)
		toml_fail(&g->toml, k->line, "\"%s\" must be an [array]", name);
	return k;
}

/* ---------------------------------- names ----------------------------- */

/* These names become names of files. */
static const char *check_name(struct game *g, struct toml_section *s,
			      const char *name)
{
	if (!name)
		toml_fail(&g->toml, s->line, "[%s] needs a \"name\"", s->name);
	if (*name == '\0' || strlen(name) > 64 ||
	    name[strspn(name, "abcdefghijklmnopqrstuvwxyz"
			      "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")] !=
		    '\0')
		toml_fail(
			&g->toml, s->line,
			"the name \"%s\" can only have letters, digits, _ and -",
			name);
	return name;
}

static const char *read_name(struct game *g, struct toml_section *s)
{
	return check_name(g, s, toml_string(&g->toml, s, "name", NULL));
}

static u32 read_format(struct game *g, struct toml_section *s, u32 otherwise)
{
	const struct toml_key *k = toml_find(s, "format");

	if (!k)
		return otherwise;
	if (k->value.kind == TOML_STRING && strcmp(k->value.text, "raw") == 0)
		return FORMAT_RAW;
	for (u32 i = 0; i < FORMATS; i++) {
		const char *name = SolarGetFormatName(i);

		if (!name || (k->value.kind == TOML_STRING ?
				      strcmp(name, k->value.text) != 0 :
				      i != k->value.number))
			continue;
		if (i == SC_LZ15)
			toml_fail(&g->toml, k->line,
				  "SC_LZ15, read backwards, is not supported");
		return i;
	}
	toml_fail(
		&g->toml, k->line,
		"unknown format: \"raw\", or a name of FORMATS.md like \"SC_LZ2\"");
	return otherwise;
}

/* ------------------------------ how to read --------------------------- */

static int read_flag(struct game *g, struct toml_section *s, const char *key,
		     int missing)
{
	const struct toml_key *k = toml_find(s, key);

	if (!k)
		return missing;
	if (k->value.kind != TOML_BOOLEAN)
		toml_fail(&g->toml, k->line, "\"%s\" is true or false", key);
	return k->value.number != 0;
}

void read_palette_name(struct game *g, const struct toml_key *k, struct look *l)
{
	const char *text = k->value.text, *colon = strchr(text, ':');
	size_t size = colon ? (size_t)(colon - text) : strlen(text);
	char *end = NULL;

	l->palette = NULL;
	for (u32 i = 0; i < g->num_palettes; i++)
		if (strlen(g->palettes[i].name) == size &&
		    memcmp(g->palettes[i].name, text, size) == 0)
			l->palette = &g->palettes[i];
	if (!l->palette)
		toml_fail(&g->toml, k->line, "no [[palette]] has the name %.*s",
			  (int)size, text);
	l->number = 0;
	if (!colon)
		return;
	if (strcmp(colon, ":*") == 0) {
		l->number = NONE;
		return;
	}
	l->number = (u32)strtoul(colon + 1, &end, 10);
	if (colon[1] < '0' || colon[1] > '9' || *end != '\0' ||
	    l->number >= l->palette->count)
		toml_fail(&g->toml, k->line, "no such palette: \"%s\"", text);
}

/* Every number from 0 to count - 1 must be there once. */
static void read_order(struct game *g, struct toml_section *s, struct look *l)
{
	const struct toml_key *k = find_array(g, s, "order");
	const struct toml_value *v;
	u8 *seen;

	if (!k)
		return;
	v = &k->value;
	seen = get_memory(v->count);
	for (u32 i = 0; i < v->count; i++) {
		if (v->items[i].kind != TOML_INTEGER ||
		    v->items[i].number >= v->count || seen[v->items[i].number])
			toml_fail(
				&g->toml, k->line,
				"\"order\" must hold each number from 0 to %u once",
				v->count - 1);
		seen[v->items[i].number] = 1;
	}
	free(seen);
	l->order = v->count ? v : NULL;
}

/* The keys that are present replace what `l` holds. */
static void read_look(struct game *g, struct toml_section *s, struct look *l)
{
	const struct toml *t = &g->toml;
	const char *type = toml_string(t, s, "type", NULL);
	const struct toml_key *k = toml_find(s, "palette");

	if (k && k->value.kind != TOML_STRING)
		toml_fail(t, k->line, "\"palette\" must be a text");
	if (k)
		read_palette_name(g, k, l);
	l->format = read_format(g, s, l->format);
	l->format2 = toml_integer(t, s, "format2", l->format2);
	l->bpp = toml_integer(t, s, "bpp", l->bpp);
	l->columns = toml_integer(t, s, "columns", l->columns);
	l->first_color = toml_integer(t, s, "first_color", l->first_color);
	l->size = toml_integer(t, s, "size", l->size);
	read_order(g, s, l);
	k = find_array(g, s, "spare");
	if (k)
		l->spare = &k->value;
	l->fixed = read_flag(g, s, "fixed", l->fixed);
	if (type && strcmp(type, "tiles") == 0)
		l->kind = KIND_TILES;
	else if (type && strcmp(type, "binary") == 0)
		l->kind = KIND_BINARY;
	else if (type)
		toml_fail(t, s->line, "the type is \"tiles\" or \"binary\"");
}

static void check_tiles(struct game *g, const struct look *l, u32 line)
{
	u32 b = l->bpp;

	if (b != 1 && b != 2 && b != 3 && b != 4 && b != 8)
		toml_fail(&g->toml, line,
			  "tiles need \"bpp\": 1, 2, 3, 4 or 8");
	if (l->columns == 0 || l->columns > COLUMNS_MAX)
		toml_fail(&g->toml, line, "\"columns\" goes from 1 to %u",
			  COLUMNS_MAX);
	if (!l->palette)
		return;
	if (l->first_color >= l->palette->colors ||
	    l->palette->colors - l->first_color < 1u << b)
		toml_fail(
			&g->toml, line,
			"the palette \"%s\" does not have %u colors from color %u",
			l->palette->name, 1u << b, l->first_color);
	if (l->number >= l->palette->count)
		toml_fail(&g->toml, line, "the palette \"%s\" has no number %u",
			  l->palette->name, l->number);
}

static void check_look(struct game *g, const struct look *l, u32 line)
{
	if (l->format == NONE)
		toml_fail(&g->toml, line, "\"format\" is missing");
	if (l->kind == KIND_NONE)
		toml_fail(&g->toml, line,
			  "\"type\" is missing: \"tiles\" or \"binary\"");
	if (l->kind == KIND_TILES)
		check_tiles(g, l, line);
	if (l->size && l->format != FORMAT_RAW && l->format != SC_RLE2)
		toml_fail(
			&g->toml, line,
			"\"size\" is only for raw data: a compressed block has its own");
	if (l->format == SC_RLE2 && (l->size == 0 || l->size > BLOCK_MAX))
		toml_fail(
			&g->toml, line,
			"SC_RLE2 has no end mark: give the decompressed \"size\"");
}

/* --------------------------------- items ------------------------------ */

static const struct look no_look = { NONE, 0, KIND_NONE, 0, 16, NULL,
				     NULL, 0, 0,	 0, 0,	NULL };

static void add_pointer(struct item *i, const struct pointer *p)
{
	i->pointers =
		add_item(i->pointers, &i->num_pointers, sizeof(*i->pointers));
	i->pointers[i->num_pointers - 1] = *p;
}

/* Is the item read in the same way? What it looks like does not matter. */
static int same_reading(const struct look *a, const struct look *b)
{
	return a->format == b->format && a->format2 == b->format2 &&
	       a->kind == b->kind && a->bpp == b->bpp && a->size == b->size;
}

/* Adds an item; `name` then belongs to it. */
static struct item *new_item(struct game *g, char *name, u32 address,
			     const struct look *l, u32 line)
{
	struct item *i;

	for (u32 k = 0; k < g->num_items; k++)
		if (strcmp(g->items[k].name, name) == 0)
			toml_fail(
				&g->toml, line,
				"\"%s\" is already the name of the data of %s",
				name, toml_place(&g->toml, g->items[k].line));
	g->items = add_item(g->items, &g->num_items, sizeof(*g->items));
	i = &g->items[g->num_items - 1];
	i->name = name;
	i->address = address;
	i->end = NONE;
	i->look = *l;
	i->line = line;
	return i;
}

/* The item that is already at this address, or NULL. */
static struct item *find_item(struct game *g, u32 address, const struct look *l,
			      u32 line)
{
	for (u32 k = 0; k < g->num_items; k++) {
		struct item *i = &g->items[k];

		if (i->address != address)
			continue;
		if (!same_reading(&i->look, l))
			toml_fail(
				&g->toml, line,
				"the data at 0x%06X is already described in another way at %s (\"%s\")",
				address, toml_place(&g->toml, i->line),
				i->name);
		return i;
	}
	return NULL;
}

/* ------------------------------- [[block]] ---------------------------- */

static void check_place(struct game *g, const struct pointer *p, u32 line)
{
	u32 last = g->rom.size - 1;

	if (p->at.Low > last || p->at.High > last ||
	    (p->at.Bank != SC_NO_BANK_BYTE && p->at.Bank > last))
		toml_fail(&g->toml, line, "a pointer is outside the ROM");
}

static struct pointer place_pointer(u32 at, u32 bits)
{
	struct pointer p = { { at, at + 1, at + 2 }, NONE, 0 };

	if (bits == 16)
		p.at.Bank = SC_NO_BANK_BYTE;
	return p;
}

static u32 read_pointer_bits(struct game *g, struct toml_section *s)
{
	u32 bits = toml_integer(&g->toml, s, "pointer", 24);

	if (bits != 16 && bits != 24)
		toml_fail(&g->toml, s->line, "\"pointer\" is 16 or 24 bits");
	return bits;
}

static void read_pointers(struct game *g, struct toml_section *s,
			  struct item *i)
{
	const struct toml_key *k = find_array(g, s, "pointers");
	u32 bits = read_pointer_bits(g, s),
	    bank = SolarPCtoSNES(i->address, g->rom.type, SC_NOHEADER) >> 16;

	for (u32 n = 0; k && n < k->value.count; n++) {
		struct pointer p = place_pointer(
			read_address(g, &k->value.items[n], k->line), bits);

		p.bank = bank;
		check_place(g, &p, k->line);
		if (pointer_read(g, &p) != i->address)
			toml_fail(&g->toml, k->line,
				  "pointer number %u does not lead to \"%s\"",
				  n + 1, i->name);
		add_pointer(i, &p);
	}
}

static void read_block(struct game *g, struct toml_section *s)
{
	const char *name = read_name(g, s);
	u32 address = need_address(g, s, "address");
	struct look l = no_look;

	read_look(g, s, &l);
	if (l.number == NONE)
		toml_fail(&g->toml, s->line,
			  "\":*\" is only for the palettes of a table");
	check_look(g, &l, s->line);
	if (l.format == FORMAT_RAW && l.size == 0)
		toml_fail(&g->toml, s->line, "raw data needs a \"size\"");
	if (find_item(g, address, &l, s->line))
		toml_fail(&g->toml, s->line,
			  "the data at 0x%06X is already described", address);
	read_pointers(g, s,
		      new_item(g, copy_text(name, strlen(name)), address, &l,
			       s->line));
}

/* ------------------------------- [[table]] ---------------------------- */

struct entry {
	int skip;
	const char *name; /* NULL: its number */
	struct pointer pointer;
	u32 address, line;
	struct look look;
};

struct table {
	const char *name;
	struct toml_section *section;
	struct entry *entries;
	u32 count;
	u32 end; /* of raw data without a size, or NONE */
};

/* The low, high and bank bytes are in separate tables. */
static struct pointer split_pointer(struct game *g,
				    const struct toml_key *split, u32 step,
				    u32 number)
{
	struct pointer p = { { 0, 0, SC_NO_BANK_BYTE }, NONE, 0 };
	u32 at[3] = { 0, 0, SC_NO_BANK_BYTE };

	if (split->value.count != 2 && split->value.count != 3)
		toml_fail(
			&g->toml, split->line,
			"\"split\" gives the tables of the low, high and bank bytes");
	for (u32 i = 0; i < split->value.count; i++)
		at[i] = read_address(g, &split->value.items[i], split->line) +
			number * step;
	p.at.Low = at[0];
	p.at.High = at[1];
	p.at.Bank = at[2];
	return p;
}

/* Finds where the pointers of the entries are, and what they give. */
static void read_table_pointers(struct game *g, struct table *t)
{
	struct toml_section *s = t->section;
	const struct toml_key *split = find_array(g, s, "split");
	u32 bits = split ? (split->value.count == 2 ? 16 : 24) :
			   read_pointer_bits(g, s),
	    at = split ? 0 : need_address(g, s, "address"),
	    step = toml_integer(&g->toml, s, "step", split ? 1 : bits / 8),
	    base = find_address(g, s, "base", NONE),
	    bank = toml_integer(&g->toml, s, "bank", NONE);

	if ((bits == 16 && base == NONE) != (bank != NONE) || step > COUNT_MAX)
		toml_fail(
			&g->toml, s->line,
			"16-bit pointers, and only them, need \"bank\" or \"base\"");
	for (u32 i = 0; i < t->count; i++) {
		struct entry *e = &t->entries[i];

		e->pointer = split ? split_pointer(g, split, step, i) :
				     place_pointer(at + i * step, bits);
		e->pointer.base = base;
		e->pointer.bank = bank & 0xff;
		check_place(g, &e->pointer, s->line);
		e->address = pointer_read(g, &e->pointer);
	}
}

/* Data of the same size, one after the other, without pointers. */
static void read_stride(struct game *g, struct table *t, u32 stride)
{
	u32 at = need_address(g, t->section, "address");

	for (u32 i = 0; i < t->count; i++) {
		t->entries[i].address = i <= (g->rom.size - 1 - at) / stride ?
						at + i * stride :
						NONE;
		if (t->entries[i].look.format == FORMAT_RAW &&
		    t->entries[i].look.size == 0)
			t->entries[i].look.size = stride;
	}
}

static void read_skipped(struct game *g, struct table *t)
{
	const struct toml_key *k = find_array(g, t->section, "skip");

	for (u32 i = 0; k && i < k->value.count; i++) {
		const struct toml_value *v = &k->value.items[i];

		if (v->kind != TOML_INTEGER || v->number >= t->count)
			toml_fail(
				&g->toml, k->line,
				"\"skip\" lists numbers of entries, from 0 to %u",
				t->count - 1);
		t->entries[v->number].skip = 1;
	}
}

/* [[table.entry]]: what differs for one entry. */
static void read_entry(struct game *g, struct table *t, struct toml_section *s)
{
	u32 number = toml_integer(&g->toml, s, "number", NONE);
	struct entry *e;

	if (number >= t->count)
		toml_fail(&g->toml, s->line,
			  "\"number\" goes from 0 to %u in the table \"%s\"",
			  t->count - 1, t->name);
	e = &t->entries[number];
	if (e->line != t->section->line)
		toml_fail(&g->toml, s->line, "entry %u was already given at %s",
			  number, toml_place(&g->toml, e->line));
	e->line = s->line;
	if (toml_find(s, "name"))
		e->name = read_name(g, s);
	read_look(g, s, &e->look);
}

/* Raw data without a size goes up to the next address of the table. */
static u32 size_to_next(const struct table *t, u32 address)
{
	u32 next = t->end;

	for (u32 i = 0; i < t->count; i++)
		if (!t->entries[i].skip && t->entries[i].address > address &&
		    t->entries[i].address < next)
			next = t->entries[i].address;
	return next == NONE || next <= address ? 0 : next - address;
}

static void add_entry(struct game *g, struct table *t, u32 number)
{
	struct entry *e = &t->entries[number];
	struct look l = e->look;
	struct item *i;

	if (l.number == NONE)
		l.number = number;
	if (e->address == NONE)
		toml_fail(
			&g->toml, e->line,
			"entry %u of \"%s\" leads outside the ROM: list it in \"skip\"?",
			number, t->name);
	if (l.format == FORMAT_RAW && l.size == 0)
		l.size = size_to_next(t, e->address);
	if (l.format == FORMAT_RAW && l.size == 0)
		toml_fail(
			&g->toml, e->line,
			"the size of raw entry %u is unknown: give \"size\", or the \"end\" of the table",
			number);
	check_look(g, &l, e->line);
	i = find_item(g, e->address, &l, e->line);
	if (i) {
		if (e->line != t->section->line)
			toml_fail(
				&g->toml, e->line,
				"entry %u has the same data as \"%s\": describe that one",
				number, i->name);
		g->num_shared++;
	} else {
		i = new_item(g,
			     e->name ? make_text("%s/%s", t->name, e->name) :
				       make_text("%s/%03u", t->name, number),
			     e->address, &l, e->line);
	}
	if (e->pointer.at.Low != e->pointer.at.High)
		add_pointer(i, &e->pointer);
}

/* Returns the number of sections used: the table and its entries. */
static u32 read_table(struct game *g, u32 index)
{
	struct toml *toml = &g->toml;
	struct toml_section *s = &toml->sections[index];
	struct table t = { read_name(g, s), s, NULL, 0, NONE };
	struct look l = no_look;
	u32 stride = toml_integer(toml, s, "stride", 0), used = 1;

	t.count = toml_integer(toml, s, "count", 0);
	t.end = find_address(g, s, "end", NONE);
	if (t.count == 0 || t.count > COUNT_MAX)
		toml_fail(toml, s->line, "\"count\" goes from 1 to %u",
			  COUNT_MAX);
	read_look(g, s, &l);
	t.entries = get_memory(t.count * sizeof(*t.entries));
	for (u32 i = 0; i < t.count; i++) {
		t.entries[i].look = l;
		t.entries[i].line = s->line;
	}
	read_skipped(g, &t);
	for (; index + used < toml->count &&
	       strcmp(toml->sections[index + used].name, "table.entry") == 0;
	     used++)
		read_entry(g, &t, &toml->sections[index + used]);
	if (stride)
		read_stride(g, &t, stride);
	else
		read_table_pointers(g, &t);
	for (u32 i = 0; i < t.count; i++)
		if (!t.entries[i].skip)
			add_entry(g, &t, i);
	free(t.entries);
	return used;
}

/* -------------------------- the other sections ------------------------ */

/* Notes the other files, found from the folder of the first one. */
static void find_included(struct game *g, struct toml_section *s)
{
	const struct toml_key *k = find_array(g, s, "include");
	const char *first = g->toml.files[0].name, *slash = strrchr(first, '/');
	u32 folder = slash ? (u32)(slash - first) + 1 : 0;

	for (u32 i = 0; k && i < k->value.count; i++) {
		if (k->value.items[i].kind != TOML_STRING)
			toml_fail(&g->toml, k->line,
				  "\"include\" lists names of files");
		g->includes = add_item(g->includes, &g->num_includes,
				       sizeof(*g->includes));
		g->includes[g->num_includes - 1] = make_text(
			"%.*s%s", (int)folder, first, k->value.items[i].text);
	}
}

static void read_game(struct game *g, struct toml_section *s)
{
	const struct toml *t = &g->toml;
	u32 size = toml_integer(t, s, "size", NONE),
	    crc = toml_integer(t, s, "crc32", 0);

	toml_string(t, s, "title", NULL);
	if (!toml_find(s, "size") || !toml_find(s, "crc32"))
		toml_fail(
			t, s->line,
			"[game] needs \"size\" and \"crc32\": 0x%X and 0x%08X for %s",
			g->rom.size, g->rom.crc, g->rom.name);
	if (g->rom.size != size || g->rom.crc != crc)
		fail("%s is not the ROM that %s describes: size 0x%X and CRC-32 0x%08X, instead of 0x%X and 0x%08X",
		     g->rom.name, t->files[0].name, g->rom.size, g->rom.crc,
		     size, crc);
	if (!rom_set_type(&g->rom, toml_string(t, s, "mapping", NULL)))
		toml_fail(
			t, s->line,
			"\"mapping\" is needed: \"lorom\", \"hirom\", \"exlorom\", \"exhirom\" or \"superfx\"");
	g->all_maps = read_flag(g, s, "all_maps", 0);
	find_included(g, s);
	g->expand = toml_integer(t, s, "expand", 0);
	if (g->expand && (g->expand <= size || g->expand > g->rom.room ||
			  g->expand % MEGABYTE != 0))
		toml_fail(
			t, s->line,
			"\"expand\" is a size in whole megabytes, larger than the ROM, 0x%X at most",
			g->rom.room);
}

static void read_free(struct game *g, struct toml_section *s)
{
	struct range *r;

	g->free = add_item(g->free, &g->num_free, sizeof(*g->free));
	r = &g->free[g->num_free - 1];
	r->start = need_address(g, s, "start");
	r->end = toml_integer(&g->toml, s, "end", 0);
	r->line = s->line;
	if (r->end <= r->start || r->end > g->rom.size)
		toml_fail(&g->toml, s->line,
			  "\"end\" is the position after the last free byte");
	for (u32 i = r->start; i < r->end; i++)
		if (g->rom.data[i] != g->rom.data[r->start])
			toml_fail(
				&g->toml, s->line,
				"this space is not free: the bytes are not all the same (see 0x%06X)",
				i);
}

const u8 *palette_colors(const struct game *g, const struct palette *p,
			 u32 number)
{
	return p->made ? p->made : g->rom.data + p->address + number * p->step;
}

/* Colors of the ROM that go to a part of the palette, 16 per row. */
static void read_palette_part(struct game *g, struct toml_section *s,
			      struct palette *p)
{
	const struct toml *t = &g->toml;
	u32 from = need_address(g, s, "address"),
	    to = toml_integer(t, s, "to", 0),
	    colors = toml_integer(t, s, "colors", 16),
	    rows = toml_integer(t, s, "rows", 1),
	    step = toml_integer(t, s, "step", 2 * colors);

	if (colors == 0 || colors > PALETTE_MAX || rows == 0 || rows > 16 ||
	    to >= p->colors || to + 16 * (rows - 1) + colors > p->colors)
		toml_fail(t, s->line, "this part does not fit in the palette");
	if (step > COUNT_MAX ||
	    (rows - 1) * step + 2 * colors > g->rom.size - from)
		toml_fail(t, s->line, "this part goes past the end of the ROM");
	for (u32 row = 0; row < rows; row++)
		memcpy(p->made + 2 * (to + 16 * row),
		       g->rom.data + from + row * step, 2 * (size_t)colors);
}

/* The [[palette.part]] sections that follow a palette without an address. */
static void read_palette_parts(struct game *g, u32 index, struct palette *p)
{
	const struct toml *t = &g->toml;
	u32 first = ++index;

	p->made = get_memory(2 * (size_t)p->colors);
	for (; index < t->count &&
	       strcmp(t->sections[index].name, "palette.part") == 0;
	     index++)
		read_palette_part(g, &t->sections[index], p);
	if (index == first)
		toml_fail(
			t, t->sections[first - 1].line,
			"[[palette]] needs an \"address\", or [[palette.part]] after it");
	if (p->count != 1)
		toml_fail(t, t->sections[first - 1].line,
			  "a palette made of parts has no \"count\"");
}

static void read_palette(struct game *g, u32 index)
{
	struct toml_section *s = &g->toml.sections[index];
	struct palette p = { 0 };
	int single = toml_find(s, "address") != NULL;

	p.name = read_name(g, s);
	p.address = find_address(g, s, "address", 0);
	p.colors = toml_integer(&g->toml, s, "colors", 16);
	p.count = toml_integer(&g->toml, s, "count", 1);
	p.step = toml_integer(&g->toml, s, "step", 2 * p.colors);
	if (p.colors == 0 || p.colors > PALETTE_MAX)
		toml_fail(&g->toml, s->line, "\"colors\" goes from 1 to %u",
			  PALETTE_MAX);
	if (p.count == 0 || p.count > COUNT_MAX || p.step > COUNT_MAX ||
	    2 * p.colors > g->rom.size - p.address ||
	    (p.step &&
	     p.count - 1 > (g->rom.size - p.address - 2 * p.colors) / p.step))
		toml_fail(&g->toml, s->line,
			  "the palettes go past the end of the ROM");
	if (!single)
		read_palette_parts(g, index, &p);
	for (u32 i = 0; i < g->num_palettes; i++)
		if (strcmp(g->palettes[i].name, p.name) == 0)
			toml_fail(&g->toml, s->line,
				  "two palettes have the name \"%s\"", p.name);
	g->palettes =
		add_item(g->palettes, &g->num_palettes, sizeof(*g->palettes));
	g->palettes[g->num_palettes - 1] = p;
}

/* [game], then what the blocks refer to, wherever it is in the file. */
static void read_first_sections(struct game *g)
{
	struct toml *t = &g->toml;
	u32 found = 0;

	for (u32 i = 0; i < t->count && !found; i++) {
		if (strcmp(t->sections[i].name, "game") == 0) {
			read_game(g, &t->sections[i]);
			found = 1;
		}
	}
	if (!found)
		fail("%s has no [game] section", t->files[0].name);
	for (u32 i = 0; i < g->num_includes; i++)
		toml_load(t, g->includes[i]);
	for (u32 i = 0; i < t->count; i++) {
		const struct toml_section *s = &t->sections[i];
		int single = strcmp(s->name, "game") == 0;

		if (single == s->repeated)
			toml_fail(
				t, s->line,
				"write [game] and [[%s]]: only the first is unique",
				single ? "block" : s->name);
	}
	for (u32 i = 0; i < t->count; i++) {
		if (strcmp(t->sections[i].name, "palette") == 0)
			read_palette(g, i);
		else if (strcmp(t->sections[i].name, "free") == 0)
			read_free(g, &t->sections[i]);
	}
}

static void read_items(struct game *g)
{
	struct toml *t = &g->toml;
	u32 used;

	for (u32 i = 0; i < t->count; i += used) {
		struct toml_section *s = &t->sections[i];

		used = 1;
		if (strcmp(s->name, "block") == 0)
			read_block(g, s);
		else if (strcmp(s->name, "table") == 0)
			used = read_table(g, i);
		else if (strcmp(s->name, "game") != 0 &&
			 strcmp(s->name, "palette") != 0 &&
			 (strcmp(s->name, "palette.part") != 0 || i == 0 ||
			  strncmp(s[-1].name, "palette", 7) != 0) &&
			 strcmp(s->name, "free") != 0 &&
			 strcmp(s->name, "tileset") != 0 &&
			 strcmp(s->name, "map") != 0)
			toml_fail(
				t, s->line,
				strchr(s->name, '.') ?
					"[[%s]] must follow the section it completes" :
					"unknown section \"%s\"",
				s->name);
	}
}

void game_load(struct game *g, const char *file, const char *rom)
{
	memset(g, 0, sizeof(*g));
	toml_load(&g->toml, file);
	rom_load(&g->rom, rom);
	read_first_sections(g);
	read_items(g);
	maps_read(g);
	toml_check_used(&g->toml);
}

void game_free(struct game *g)
{
	for (u32 i = 0; i < g->num_items; i++) {
		free(g->items[i].name);
		free(g->items[i].pointers);
		free(g->items[i].data);
		free(g->items[i].original);
		free(g->items[i].base);
	}
	free(g->items);
	free(g->free);
	for (u32 i = 0; i < g->num_palettes; i++)
		free(g->palettes[i].made);
	free(g->palettes);
	for (u32 i = 0; i < g->num_tilesets; i++)
		free(g->tilesets[i].parts);
	free(g->tilesets);
	free(g->maps);
	for (u32 i = 0; i < g->num_includes; i++)
		free(g->includes[i]);
	free(g->includes);
	toml_free(&g->toml);
	rom_free(&g->rom);
}
