/*
 * insert.c - see insert.h.
 *
 * A block that still fits stays where it is, and what remains of the old one is
 * left as it was: another block may start there. A larger one goes to the free
 * space of the game file, or to the end of the ROM if it may be expanded, and
 * its pointers follow. In the end, every item is read back.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "insert.h"
#include "maps.h"
#include "redraw.h"

#define BANK 0x8000u /* no block may cross a multiple of the bank size */
#define PACKED_MAX (2 * BLOCK_MAX)

/* ----------------------------- modified files ------------------------- */

/* Replaces i->data. Returns 0 if the file is wrong. */
static int read_change(const struct game *g, struct item *i, const char *name)
{
	u32 size = 0;
	u8 *data = data_load(g, i, name, &size);

	if (!data)
		return 0;
	free(i->data);
	i->data = data;
	i->size = size;
	return 1;
}

/* Reads all the files; the items that they modify get new data. */
static void read_changes(struct game *g, const char *folder, int shared)
{
	u32 missing = 0, errors = 0;

	for (u32 n = 0; n < g->num_items; n++) {
		char *name = data_file_name(&g->items[n], folder);

		if (file_exists(name))
			errors += !read_change(g, &g->items[n], name);
		else
			missing++;

		free(name);
	}
	if (errors)
		fail("%u file(s) cannot be used: nothing was written", errors);
	maps_check(g);
	missing += g->num_maps - redraw_maps(g, folder, shared);
	if (missing == g->num_items + g->num_maps)
		fail("%s holds none of the files that the game file describes",
		     folder);
	if (missing)
		printf("%u file(s) are not in %s: their data does not change\n",
		       missing, folder);
}

static int is_modified(const struct item *i)
{
	return i->size != i->original_size ||
	       memcmp(i->data, i->original, i->size) != 0;
}

/* -------------------------------- places ------------------------------ */

static u32 bank_size(const struct game *g)
{
	return g->rom.type == SC_HIROM || g->rom.type == SC_EXHIROM ? 2 * BANK :
								      BANK;
}

static int all_reach(const struct game *g, const struct item *i, u32 address)
{
	for (u32 n = 0; n < i->num_pointers; n++)
		if (!pointer_reaches(g, &i->pointers[n], address))
			return 0;
	return 1;
}

/* First place of the range that suits the item, or NONE. */
static u32 find_in_range(const struct game *g, const struct item *i,
			 const struct range *r, u32 size)
{
	u32 bank = bank_size(g), at = r->start;

	while (at < r->end && r->end - at >= size) {
		u32 next = at / bank * bank + bank;

		if ((size <= next - at || size > bank) && all_reach(g, i, at))
			return at;
		at = next;
	}
	return NONE;
}

/*
 * Takes `size` bytes out of the smallest free range where they fit. What is
 * before them, at most the end of a bank, is lost.
 */
static u32 take_place(struct game *g, const struct item *i, u32 size)
{
	struct range *best = NULL;
	u32 place = NONE;

	for (u32 n = 0; n < g->num_free; n++) {
		struct range *r = &g->free[n];
		u32 at = find_in_range(g, i, r, size);

		if (at != NONE &&
		    (!best || r->end - r->start < best->end - best->start)) {
			best = r;
			place = at;
		}
	}
	if (best)
		best->start = place + size;
	return place;
}

/* The end of the expanded ROM becomes a free range. */
static int expand(struct game *g)
{
	struct range r = { g->rom.size, g->expand, 0 };

	if (g->expand <= g->rom.size)
		return 0;
	rom_expand(&g->rom, g->expand);
	g->free = add_item(g->free, &g->num_free, sizeof(*g->free));
	g->free[g->num_free - 1] = r;
	printf("the ROM grows to %u bytes\n", g->expand);
	return 1;
}

static void move_item(struct game *g, struct item *i, u32 size)
{
	u32 place;

	if (i->num_pointers == 0)
		fail("\"%s\" now takes %u bytes instead of %u, and the game file gives no pointer to move it: nothing was written",
		     i->name, size, i->end - i->address);
	place = take_place(g, i, size);
	if (place == NONE && expand(g))
		place = take_place(g, i, size);
	if (place == NONE)
		fail("\"%s\" now takes %u bytes instead of %u, and no [[free]] space that its pointers can reach is large enough: nothing was written",
		     i->name, size, i->end - i->address);
	for (u32 n = 0; n < i->num_pointers; n++)
		pointer_write(g, &i->pointers[n], place);
	i->address = place;
}

/* -------------------------------- writing ----------------------------- */

static void insert_item(struct game *g, struct item *i)
{
	u8 *packed = get_memory(PACKED_MAX);
	u32 old = i->address, room = i->end - i->address,
	    size = i->size > PACKED_MAX ?
			   0 :
			   data_pack(i, i->data, i->size, packed, PACKED_MAX);

	if (i->look.format == FORMAT_RAW) {
		memcpy(g->rom.data + i->address, i->data, i->size);
		size = i->size;
	} else if (size == 0) {
		fail("\"%s\" cannot be compressed in %s: nothing was written",
		     i->name, SolarGetFormatName(i->look.format));
	} else {
		if (size > room)
			move_item(g, i, size);
		memcpy(g->rom.data + i->address, packed, size);
	}
	free(packed);
	printf("%-32s %6u bytes, %u before", i->name, size, room);
	if (i->address != old)
		printf(": moved from 0x%06X to 0x%06X", old, i->address);
	putchar('\n');
}

/* The ROM must now give all the data, modified or not. */
static void check_items(const struct game *g)
{
	for (u32 n = 0; n < g->num_items; n++) {
		const struct item *i = &g->items[n];
		u32 room = i->size > BLOCK_MAX ? i->size : BLOCK_MAX, end;
		u8 *data = get_memory(room);

		if (data_unpack(g, i, data, room, &end) != i->size ||
		    memcmp(data, i->data, i->size) != 0)
			fail("\"%s\" would not read back correctly, perhaps because it shares bytes with another block: nothing was written",
			     i->name);
		for (u32 k = 0; k < i->num_pointers; k++)
			if (pointer_read(g, &i->pointers[k]) != i->address)
				fail("a pointer of \"%s\" would lead elsewhere: nothing was written",
				     i->name);
		free(data);
	}
}

u32 insert_folder(struct game *g, const char *folder, int shared)
{
	u32 count = 0;

	read_changes(g, folder, shared);

	for (u32 n = 0; n < g->num_items; n++)
		if (is_modified(&g->items[n])) {
			insert_item(g, &g->items[n]);
			count++;
		}
	if (count) {
		check_items(g);
		if (SolarFixChecksum() == 0)
			printf("the checksum of the ROM could not be corrected\n");
	}
	return count;
}
