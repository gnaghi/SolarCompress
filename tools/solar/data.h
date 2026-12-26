/*
 * data.h - the data of an item: in the ROM, and in its file.
 */
#ifndef SOLAR_DATA_H
#define SOLAR_DATA_H

#include "game.h"

/*
 * Reads the data of all the items. Prints a message for each one that cannot be
 * read, and returns their number.
 */
u32 data_read_all(struct game *g);
/* Reads n bytes at most from the ROM as it is now; returns the size. */
u32 data_unpack(const struct game *g, const struct item *i, u8 *out, u32 room,
		u32 *end);
/* Compressed form of `data`; returns its size, 0 on failure. */
u32 data_pack(const struct item *i, const u8 *data, u32 size, u8 *out,
	      u32 room);

/* Bytes of a tile. */
u32 data_tile_size(const struct item *i);

/* "folder/table/entry.png"; to be released with free. */
char *data_file_name(const struct item *i, const char *folder);
/* Writes the file of an item. */
void data_save(const struct game *g, const struct item *i, const char *name);
/*
 * Reads it back: the new data, to be released with free, or NULL, after a
 * message, if the file cannot replace the item.
 */
u8 *data_load(const struct game *g, const struct item *i, const char *name,
	      u32 *size);

#endif
