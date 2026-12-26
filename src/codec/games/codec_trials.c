/*
 * codec_trials.c - texts and scripts of Trials of Mana (Collection of Mana).
 *
 * Everything goes through Huffman codes, and through words stored in a
 * dictionary. Trees and dictionaries are in a bank of the ROM, which must
 * therefore be open, even to compress. Format2 gives the position of this bank
 * (0: usual place, $F8:0000):
 *   +$0000  addresses of the 4096 scripts, on 16 bits (their bank depends on
 *           their number);
 *   +$2000  scripts: addresses of the main tree, of the tree of the words, then
 *           of the words;
 *   +$9800  texts: likewise, but each tree is in two parts (two addresses).
 *
 *   SC_TRIALS_OF_MANA_TEXT    a text <-> its characters, on 16 bits
 *                             little-endian;
 *   SC_TRIALS_OF_MANA_SCRIPT  a script <-> its commands. The dialogues in it
 *                             are compressed a first time like the texts; they
 *                             are given here in clear, as 16-bit characters
 *                             terminated by $FFFF, behind their command ($58,
 *                             $5D, $5E, $7A or $7B).
 *
 * A text ends with a mark. The script tree of the game has none: a script ends
 * with a return or a jump, and extends at most to the next script, according to
 * the address table.
 *
 * Format established from the routines of the game ($C0:0884 to $C0:2D49,
 * $C4:3105 to $C4:4270).
 */
#include <string.h>

#include "codec/sfc_formats.h"

#define BANK_AT 0x380000u
#define BANK_SIZE 0x10000u
#define SCRIPTS 0x2000u
#define TEXTS 0x9800u
#define TEXT_END 0xffffu

/* Symbols: character or byte, end, or WORD + number of a word. */
#define CHARS 0x400u
#define END CHARS
#define WORD 0x1000u
#define SYMBOLS 0x2000u
#define BAD SYMBOLS

#define LEAF 0x80000000u
#define MAX_NODES 0x4000u
#define LONGEST 64u /* longest code used by the encoder, in bits */

struct tree {
	u32 (*child)[2]; /* number of a node, or LEAF + symbol */
	u32 used;
};

struct word {
	u16 *text;
	u32 size;
	enum { UNKNOWN, BUSY, READY, BROKEN } state;
};

struct dict {
	struct sc_job *j;
	const u8 *bank;
	u32 at; /* position of this bank in the file */
	u32 table; /* addresses of the words, trees included */
	u32 count;
	struct tree main, inner; /* text itself; inside of the words */
	struct word *words;
};

/* ------------------------------- trees ------------------------------- */

static u32 new_node(struct sc_job *j, struct tree *t)
{
	if (t->used == MAX_NODES)
		sc_fail(j);
	return t->used++;
}

static u32 text_symbol(u32 v)
{
	return v < 0x400 ? v : v < 0x410 ? v & 0xf : WORD + v - 0x40c;
}

/*
 * Tree of the texts. At `at`: an ignored byte, the number of nodes - 1, two
 * bytes per node (nodes to skip), then one byte per leaf. A leaf from 1 to 15
 * of the first tree gives the high byte of the symbol; the second tree, grafted
 * in its place, gives the low byte.
 */
static u32 text_tree(struct dict *d, struct tree *t, const u32 at[2], u32 node,
		     u32 high)
{
	u32 base = at[high != 0], n, self;

	if (base + 2 > BANK_SIZE)
		sc_fail(d->j);
	n = d->bank[base + 1] + 1u;
	if (base + 2 * n + 2 > BANK_SIZE || node + n + base >= BANK_SIZE)
		sc_fail(d->j);
	if (node >= n) {
		u32 v = d->bank[base + node + n];

		if (high)
			return LEAF | text_symbol(high << 8 | v);
		if (v == 0)
			return LEAF | END;
		return v < 0x10 ? text_tree(d, t, at, 1, v) : LEAF | v;
	}
	self = new_node(d->j, t);
	for (u32 bit = 0; bit < 2; bit++) {
		u32 next = node + 1 + d->bank[base + 2 * node + bit];
		u32 child = text_tree(d, t, at, next, high);

		t->child[self][bit] = child;
	}
	return self;
}

/*
 * Tree of the scripts, written in bits from left to right: depth and symbol of
 * each leaf.
 */
struct leaves {
	const u8 *p;
	u32 at, end; /* in bits */
	/* size of a depth, minimum, size of a symbol */
	u32 width, least, symbol;
	u32 depth; /* of the next leaf */
};

static u32 get_bits(struct sc_job *j, struct leaves *l, u32 n)
{
	u32 v = 0;

	for (; n != 0; n--, l->at++) {
		if (l->at >= l->end)
			sc_fail(j);
		v = v << 1 | (l->p[l->at >> 3] >> (7 - (l->at & 7)) & 1);
	}
	return v;
}

static u32 script_tree(struct dict *d, struct tree *t, struct leaves *l,
		       u32 depth)
{
	u32 self;

	if (depth == l->depth) {
		u32 v = get_bits(d->j, l, l->symbol);

		/*
		 * A depth always follows, even after the last leaf.
		 */
		l->depth = get_bits(d->j, l, l->width) + l->least;
		if (v == 0)
			return LEAF | END;
		if (v == 0x100)
			return LEAF | 0;
		return LEAF |
		       (v < 0x100 ? v : WORD + (v - 0xff) % (SYMBOLS - WORD));
	}
	if (depth > l->depth)
		sc_fail(d->j);
	self = new_node(d->j, t);
	for (u32 bit = 0; bit < 2; bit++) {
		u32 child = script_tree(d, t, l, depth + 1);

		t->child[self][bit] = child;
	}
	return self;
}

/* Next symbol; BAD if the data is inconsistent. */
static u32 next_symbol(const struct tree *t, const u8 *p, u32 end, u32 *at)
{
	u32 node = 0;

	while (!(node & LEAF)) {
		if (*at >> 3 >= end)
			return BAD;
		node = t->child[node][p[*at >> 3] >> (7 - (*at & 7)) & 1];
		++*at;
	}
	return node & ~LEAF;
}

/* ----------------------------- dictionary ---------------------------- */

static u32 table_entry(const struct dict *d, u32 i)
{
	return sc_pair(d->bank + d->table + 2 * i);
}

/* Reads tree number i: 0 for the text, 1 for the words. */
static void load_tree(struct dict *d, struct tree *t, u32 i)
{
	struct sc_job *j = d->j;
	u32 root;

	t->child = sc_alloc(j, MAX_NODES * sizeof(*t->child));
	if (d->table == TEXTS) {
		const u32 parts[2] = { table_entry(d, 2 * i),
				       table_entry(d, 2 * i + 1) };

		root = text_tree(d, t, parts, 1, 0);
	} else {
		struct leaves l = {
			d->bank, 8 * table_entry(d, i), 8 * BANK_SIZE, 0, 0, 0,
			0
		};

		get_bits(j, &l, 4);
		l.width = get_bits(j, &l, 4);
		l.least = get_bits(j, &l, 4);
		l.symbol = get_bits(j, &l, 4);
		get_bits(j, &l, 16); /* number of leaves */
		l.depth = get_bits(j, &l, l.width) + l.least;
		root = script_tree(d, t, &l, 0);
	}
	if (root != 0) /* a leaf alone encodes nothing */
		sc_fail(j);
}

static struct dict load(struct sc_job *j, u32 table)
{
	struct dict d = { j, NULL, 0, table, 0, { NULL, 0 }, { NULL, 0 }, NULL };
	u32 at = j->fmt2 ? j->fmt2 :
			   BANK_AT + (sc_file_size() % SC_LOROM_BANK == 0x200 ?
					      0x200 :
					      0);
	u32 here = sc_tell();
	u8 *bank = sc_alloc(j, BANK_SIZE);
	u32 got;

	sc_seek(at);
	got = sc_read(bank, BANK_SIZE);
	sc_seek(here);
	if (got <= table + 2)
		sc_fail(j);
	d.bank = bank;
	d.at = at;
	/* The first tree follows the address table. */
	if (table_entry(&d, 0) < table + 8)
		sc_fail(j);
	d.count = sc_min((table_entry(&d, 0) - table) / 2, SYMBOLS - WORD);
	d.words = sc_alloc(j, d.count * sizeof(*d.words));

	load_tree(&d, &d.main, 0);
	load_tree(&d, &d.inner, 1);
	return d;
}

/*
 * Expands a word, which can contain others. Returns NULL if it is unusable.
 */
static const struct word *get_word(struct dict *d, u32 i)
{
	struct word *w;

	if (i >= d->count)
		return NULL;
	w = &d->words[i];
	if (w->state == UNKNOWN) {
		w->state = BUSY;
		/* First pass for the size, second one for the contents. */
		for (int fill = 0; fill < 2; fill++) {
			u32 at = 8 * table_entry(d, i), size = 0, s;

			while ((s = next_symbol(&d->inner, d->bank, BANK_SIZE,
						&at)) != END) {
				const struct word *part =
					s >= WORD && s != BAD ?
						get_word(d, s - WORD) :
						NULL;

				if ((s >= WORD && !part) ||
				    size + (part ? part->size : 1) >
					    SC_BLOCK_MAX) {
					w->state = BROKEN;
					return NULL;
				}
				if (fill && part && part->size)
					memcpy(w->text + size, part->text,
					       part->size * sizeof(*w->text));
				else if (fill && !part)
					w->text[size] = (u16)s;
				size += part ? part->size : 1;
			}
			if (!fill)
				w->text = sc_alloc(
					d->j, (size + 1) * sizeof(*w->text));
			w->size = size;
		}
		w->state = READY;
	}
	return w->state == READY ? w : NULL;
}

/* -------------------------- reading a text --------------------------- */

struct chars {
	u16 *p; /* SC_BLOCK_MAX items */
	u32 n;
};

static struct chars new_chars(struct sc_job *j)
{
	struct chars c = { NULL, 0 };

	c.p = sc_alloc(j, SC_BLOCK_MAX * sizeof(*c.p));
	return c;
}

static void add_char(struct sc_job *j, struct chars *c, u32 v)
{
	if (c->n == SC_BLOCK_MAX)
		sc_fail(j);
	c->p[c->n++] = (u16)v;
}

/*
 * Appends to `out` the text located at p[at]; returns the position of the first
 * byte not read.
 */
static u32 expand(struct dict *d, const u8 *p, u32 at, u32 end,
		  struct chars *out)
{
	u32 bit = 8 * at, s;

	while ((s = next_symbol(&d->main, p, end, &bit)) != END) {
		const struct word *w;

		if (s < CHARS) {
			add_char(d->j, out, s);
			continue;
		}
		w = s == BAD ? NULL : get_word(d, s - WORD);
		if (!w)
			sc_fail(d->j);
		for (u32 i = 0; i < w->size; i++)
			add_char(d->j, out, w->text[i]);
	}
	return (bit + 7) / 8;
}

/* -------------------------- writing a text --------------------------- */

struct code {
	u64 bits;
	u32 size; /* 0: symbol missing from the tree */
};

struct encoder {
	struct code code[SYMBOLS];
	u32 first[CHARS]; /* words by first character: number + 1 */
	u32 *next;
};

static void list_codes(const struct tree *t, struct encoder *e, u32 node,
		       u64 bits, u32 size)
{
	if (node & LEAF) {
		struct code *c = &e->code[node & ~LEAF];

		if (c->size == 0 || size < c->size) {
			c->bits = bits;
			c->size = size;
		}
	} else if (size < LONGEST) {
		list_codes(t, e, t->child[node][0], bits << 1, size + 1);
		list_codes(t, e, t->child[node][1], bits << 1 | 1, size + 1);
	}
}

static struct encoder *new_encoder(struct dict *d)
{
	struct encoder *e = sc_alloc(d->j, sizeof(*e));

	e->next = sc_alloc(d->j, d->count * sizeof(*e->next));
	list_codes(&d->main, e, 0, 0, 0);
	for (u32 i = 0; i < d->count; i++) {
		const struct word *w = e->code[WORD + i].size ? get_word(d, i) :
								NULL;

		if (w && w->size) {
			e->next[i] = e->first[w->text[0]];
			e->first[w->text[0]] = i + 1;
		}
	}
	return e;
}

static void put_code(struct sc_out *o, const struct code *c)
{
	for (u32 i = c->size; i-- != 0;)
		sc_wbit(o, (u32)(c->bits >> i) & 1);
}

/*
 * Shortest sequence of characters and words. Fails if a character has no code.
 */
static struct sc_out compress(struct dict *d, const struct encoder *e,
			      const u16 *src, u32 n)
{
	struct sc_out o = sc_new(d->j, 0, SC_MSB8);
	u32 *cost = sc_alloc(d->j, (n + 1) * sizeof(*cost));
	u32 *best = sc_alloc(d->j, (n + 1) * sizeof(*best));

	for (u32 i = n; i-- != 0;) {
		cost[i] = SC_NIL;
		if (src[i] >= CHARS)
			sc_fail(d->j);
		if (e->code[src[i]].size && cost[i + 1] != SC_NIL) {
			cost[i] = cost[i + 1] + e->code[src[i]].size;
			best[i] = src[i];
		}
		for (u32 k = e->first[src[i]]; k != 0; k = e->next[k - 1]) {
			const struct word *w = &d->words[k - 1];
			u32 size = e->code[WORD + k - 1].size;

			if (w->size <= n - i && cost[i + w->size] != SC_NIL &&
			    cost[i + w->size] + size < cost[i] &&
			    memcmp(src + i, w->text, w->size * sizeof(*src)) ==
				    0) {
				cost[i] = cost[i + w->size] + size;
				best[i] = WORD + k - 1;
			}
		}
	}
	if (cost[0] == SC_NIL)
		sc_fail(d->j);
	for (u32 i = 0; i < n;
	     i += best[i] < CHARS ? 1 : d->words[best[i] - WORD].size)
		put_code(&o, &e->code[best[i]]);
	/* writes nothing if the tree does not have this mark */
	put_code(&o, &e->code[END]);
	return o;
}

/* ------------------------------- texts ------------------------------- */

static void put_chars(struct sc_job *j, const struct chars *c)
{
	for (u32 i = 0; i < c->n; i++) {
		sc_put(j, c->p[i]);
		sc_put(j, c->p[i] >> 8);
	}
}

void sc_trials_text_decode(struct sc_job *j)
{
	struct dict d = load(j, TEXTS);
	struct chars text = new_chars(j);

	j->end = expand(&d, j->src, 0, j->n, &text);
	put_chars(j, &text);
}

void sc_trials_text_encode(struct sc_job *j)
{
	struct dict d = load(j, TEXTS);
	struct chars text = new_chars(j);
	struct sc_out o;

	for (u32 i = 0; i < j->n; i += 2)
		add_char(j, &text, sc_pair(j->src + i));
	o = compress(&d, new_encoder(&d), text.p, text.n);
	sc_offer(j, &o);
}

/* ------------------------------ scripts ------------------------------ */

enum {
	ACTIONS = 0x54,
	DIALOGUE = 0x58,
	CHOICE = 0x5d,
	WINDOW = 0x5e,
	LAST_OF = 0x7a,
	ONE_OF_6 = 0x7b
};

/*
 * Parameter bytes of commands $40 to $7F. The conditional commands come before
 * a two-byte command, which the game skips if the condition is false.
 */
static const u8 script_args[0x40] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
				      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 2,
				      2, 2, 0, 0, 0, 1, 3, 2, 3, 3, 1, 1, 1,
				      1, 2, 2, 2, 2, 4, 1, 1, 1, 3, 3, 3, 3,
				      2, 2, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0 };

static u32 args_of(u32 command)
{
	if (command < 0x10)
		return 0;
	if (command < 0x30)
		return 1;
	if (command < 0x40)
		return command == 0x30 || command == 0x31 ? 1 : 3;
	return command < 0x80 ? script_args[command - 0x40] : 1;
}

/*
 * Parameters of a character action (list of the ACTIONS command, terminated by
 * 0).
 */
static u32 action_args(u32 action)
{
	if (action < 0x10 || action == 0x76)
		return 0;
	if (action >= 0x70 && action < 0x78)
		return action == 0x74 ? 4 : action == 0x75 ? 2 : 5;
	if (action == 0x7b)
		return 12;
	if (action >= 0x68 && action < 0x70)
		return action == 0x6d ? 1 : 4;
	if ((action >= 0x32 && action < 0x3c) ||
	    (action >= 0x58 && action < 0x5f) || action == 0x61)
		return 2;
	if (action == 0x60 || action == 0x62 || action == 0x63 ||
	    action == 0x65)
		return 3;
	return 1;
}

/*
 * Number of texts that follow the command. LAST_OF and ONE_OF_6 display only
 * one of them, chosen by a variable; LAST_OF ends the script, and its texts go
 * all the way to the end.
 */
static u32 texts_after(u32 command)
{
	switch (command) {
	case DIALOGUE:
	case CHOICE:
	case WINDOW:
		return 1;
	case ONE_OF_6:
		return 6;
	case LAST_OF:
		return SC_NIL;
	default:
		return 0;
	}
}

/*
 * Size of the command located at p[at], without the texts that may follow it.
 */
static u32 command_size(struct sc_job *j, const u8 *p, u32 at, u32 end)
{
	u32 size = 1 + args_of(p[at]);

	if (p[at] == ACTIONS) {
		for (size = 2; at + size < end && p[at + size] != 0;)
			size += 1 + action_args(p[at + size]);
		size++;
	}
	if (size > end - at)
		sc_fail(j);
	return size;
}

/*
 * Maximum size of the script to decompress: distance to the next one of the
 * same bank. Outside the banks of the scripts, the data goes up to the end of
 * the file.
 */
static u32 script_room(const struct dict *d)
{
	/* from $C4:3423 */
	static const struct {
		u32 bank, first;
	} banks[] = { { 0x10000, 0 },
		      { 0x20000, 0x518 },
		      { 0x30000, 0x856 },
		      { 0x90000, 0xa19 },
		      { 0, 0x1000 } };
	u32 from = d->j->at - d->at, room = SC_NIL;

	for (u32 k = 0; k + 1 < SC_COUNT(banks); k++) {
		if ((from & ~0xffffu) != banks[k].bank)
			continue;
		for (u32 i = banks[k].first; i < banks[k + 1].first; i++) {
			u32 at = sc_pair(d->bank + 2 * i);

			if (at > (from & 0xffff))
				room = sc_min(room, at - (from & 0xffff));
		}
		if (room == SC_NIL)
			room = 0x10000 - (from & 0xffff);
	}
	return sc_min(room, d->j->n);
}

/* Script stripped of its first layer. */
struct raw {
	u8 *p;
	u32 *end; /* bits read after each byte */
	u32 n;
	u32 mark; /* bits read after the end mark, 0 if there is none */
	/* from this byte on, there are only zero bits */
	u32 padding;
};

static struct raw read_script(struct dict *d)
{
	struct sc_job *j = d->j;
	struct raw r = { NULL, NULL, 0, 0, SC_NIL };
	u32 room = script_room(d), bit = 0, last = 8 * room;

	r.p = sc_alloc(j, SC_BLOCK_MAX);
	r.end = sc_alloc(j, SC_BLOCK_MAX * sizeof(*r.end));
	while (last != 0 &&
	       !(j->src[(last - 1) >> 3] >> (7 - ((last - 1) & 7)) & 1))
		last--;
	for (;;) {
		u32 start = bit, s = next_symbol(&d->main, j->src, room, &bit),
		    size = 1;
		const struct word *w = NULL;

		if (s == END)
			r.mark = bit;
		if (s == BAD ||
		    s == END) /* BAD: padding bits of the last byte */
			break;
		if (s >= WORD) {
			w = get_word(d, s - WORD);
			if (!w)
				sc_fail(j);
			size = w->size;
		}
		if (start >= last)
			r.padding = sc_min(r.padding, r.n);
		if (r.n + size > SC_BLOCK_MAX)
			sc_fail(j);
		for (u32 i = 0; i < size; i++, r.n++) {
			r.p[r.n] = (u8)(w ? w->text[i] : s);
			r.end[r.n] = bit;
		}
	}
	return r;
}

void sc_trials_script_decode(struct sc_job *j)
{
	struct dict scripts = load(j, SCRIPTS), texts = load(j, TEXTS);
	struct raw raw = read_script(&scripts);
	struct chars text = new_chars(j);
	u32 at = 0;

	while (at < raw.n && at < raw.padding) {
		u32 size = command_size(j, raw.p, at, raw.n),
		    command = raw.p[at];

		while (size-- != 0)
			sc_put(j, raw.p[at++]);
		for (u32 k = texts_after(command);
		     k != 0 && at < raw.n && at < raw.padding; k--) {
			text.n = 0;
			at = expand(&texts, raw.p, at, raw.n, &text);
			add_char(j, &text, TEXT_END);
			put_chars(j, &text);
		}
	}
	if (at == raw.n && raw.mark)
		j->end = (raw.mark + 7) / 8;
	else
		j->end = at ? (raw.end[at - 1] + 7) / 8 : 0;
}

void sc_trials_script_encode(struct sc_job *j)
{
	struct dict scripts = load(j, SCRIPTS), texts = load(j, TEXTS);
	struct encoder *text_encoder = new_encoder(&texts);
	struct chars script = new_chars(j), text = new_chars(j);
	struct sc_out o;

	for (u32 at = 0; at < j->n;) {
		u32 size = command_size(j, j->src, at, j->n),
		    command = j->src[at];

		while (size-- != 0)
			add_char(j, &script, j->src[at++]);
		for (u32 k = texts_after(command); k != 0 && at < j->n; k--) {
			for (text.n = 0;; at += 2) {
				if (at + 2 > j->n)
					sc_fail(j);
				if (sc_pair(j->src + at) == TEXT_END)
					break;
				add_char(j, &text, sc_pair(j->src + at));
			}
			at += 2;
			o = compress(&texts, text_encoder, text.p, text.n);
			for (u32 i = 0; i < o.n; i++)
				add_char(j, &script, o.p[i]);
		}
	}
	o = compress(&scripts, new_encoder(&scripts), script.p, script.n);
	sc_offer(j, &o);
}

/* ---------------------- differential tiles (XOR) ---------------------- */

/*
 * 4bpp tiles. Each 16-bit word (a row of two planes) is replaced by its XOR
 * with the row above, inside the tile then from one tile to the next. The
 * result is written by groups of 8 bytes: a mask, high bit first, then the
 * nonzero bytes. The game knows the number of tiles in advance.
 */
#define XOR_TILE 32u

/* Byte of the row above in the same planes; NULL for the first one. */
static const u8 *above(const u8 *tiles, u32 i)
{
	if (i % (XOR_TILE / 2) >= 2)
		return tiles + i - 2;
	return i >= XOR_TILE ? tiles + i - XOR_TILE / 2 - 2 : NULL;
}

void sc_trials_xor_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 mask = 0;

	sc_expect_format2(j);
	while (sc_more(j)) {
		const u8 *p = above(j->out, j->size);

		if (j->size % 8 == 0)
			mask = sc_u8(&in);
		sc_put(j, (mask & 0x80 ? sc_u8(&in) : 0) ^ (p ? *p : 0));
		mask <<= 1;
	}
	sc_done(&in);
}

void sc_trials_xor_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);

	for (u32 i = 0; i < j->n; i += 8) {
		u8 kept[8];
		u32 mask = 0, n = 0;

		for (u32 k = 0; k < 8; k++) {
			const u8 *p = above(j->src, i + k);
			u8 b = j->src[i + k] ^ (p ? *p : 0);

			mask = mask << 1 | (b != 0);
			if (b)
				kept[n++] = b;
		}
		sc_w8(&o, mask);
		sc_wn(&o, kept, n);
	}
	sc_offer(j, &o);
}
