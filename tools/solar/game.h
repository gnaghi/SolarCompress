/*
 * game.h - what a game file describes, once read: palettes, free space, and one
 * item per piece of data. The addresses of the items of a table come from the
 * pointers of the ROM.
 */
#ifndef SOLAR_GAME_H
#define SOLAR_GAME_H

#include <solar_compress.h>

#include "rom.h"
#include "toml.h"

#define FORMAT_RAW 0xfffeu /* data that is not compressed */

struct palette {
	const char *name;
	u32 address, step, count;
	u32 colors;
	u8 *made; /* from its parts, or NULL: it is in the ROM */
};

/* The place of a pointer, and how it gives an address. */
struct pointer {
	SolarPointer at; /* Bank = SC_NO_BANK_BYTE: 16 bits */
	u32 base; /* added to the pointer; NONE: it is a SNES address */
	u32 bank; /* of a 16-bit SNES address */
};

enum kind { KIND_NONE, KIND_TILES, KIND_BINARY };

/* How to read a piece of data and what to make of it. */
struct look {
	u32 format, format2;
	enum kind kind;
	u32 bpp, columns; /* tiles */
	/*
	 * Tile to put at each place of the sheet, for every group of
	 * order->count tiles; NULL: as they come.
	 */
	const struct toml_value *order;
	const struct palette *palette; /* NULL: grays */
	u32 number; /* of the palette in its set; NONE: that of the entry */
	u32 first_color;
	u32 size; /* raw data; 0: unknown */
	/* what the maps can do with it */
	int fixed; /* they never change it */
	const struct toml_value *spare; /* tiles or blocks that nothing uses */
};

struct item {
	char *name; /* "table/entry", also the name of its file */
	u32 line; /* in the game file */
	u32 address, end; /* end: NONE until the item is read */
	struct look look;
	struct pointer *pointers;
	u32 num_pointers;
	u8 *data; /* decompressed, with the modifications */
	u32 size;
	u8 *original; /* the same, as it is in the ROM */
	u32 original_size;
	u8 *base; /* with the modifications of its own file only, or NULL */
};

/* Tiles first to first + count - 1 of an item, seen as at, at + 1... */
struct tile_part {
	struct item *item;
	u32 at, count, first;
};

/* What the video memory holds while a map is on the screen. */
struct tileset {
	const char *name;
	struct tile_part *parts;
	u32 num_parts;
	u32 line;
};

/* The four corners of a block, of two bytes each. */
enum layout {
	WORDS, /* one row after the other */
	COLUMNS, /* one column after the other */
	PLANES /* a table for each corner and byte */
};

/*
 * One layer of a map. The cells are 16-bit words in the format of the console;
 * or, with `blocks`, the numbers of blocks of 2 x 2 such words, on one byte.
 * They are a part of a plane, which can be stored screen after screen.
 */
struct map {
	const char *name;
	u32 line;
	struct tileset *set;
	struct item *cells, *blocks;
	struct item *high; /* high bytes of the cells, or NULL */
	struct item *attributes; /* two tables of a byte per block, or NULL */
	enum layout layout; /* of the blocks */
	u32 width, height; /* in cells, as all that follows */
	u32 x, y; /* place in the plane */
	u32 plane_width, plane_height;
	u32 screen_width, screen_height;
	const struct palette *palette;
	u32 number, first_row; /* row of the console where the palette starts */
};

struct range {
	u32 start, end;
	u32 line;
};

struct game {
	struct toml toml;
	struct rom rom;
	u32 expand; /* size that the ROM may reach, or 0 */
	int all_maps; /* does the file describe all those of the game? */
	struct palette *palettes;
	u32 num_palettes;
	struct range *free;
	u32 num_free;
	struct item *items;
	u32 num_items;
	struct tileset *tilesets;
	u32 num_tilesets;
	struct map *maps;
	u32 num_maps;
	char **includes;
	u32 num_includes;
	u32 num_shared; /* table entries that lead to an item already known */
};

/* Loads both files; leaves the program at the first mistake of the first. */
void game_load(struct game *g, const char *file, const char *rom);
void game_free(struct game *g);

/* "name", "name:12", or "name:*" for the number of the entry. */
void read_palette_name(struct game *g, const struct toml_key *k,
		       struct look *l);
/* The colors of a palette, two bytes each. */
const u8 *palette_colors(const struct game *g, const struct palette *p,
			 u32 number);
/* maps.c: the [[tileset]] and [[map]] sections, once the items are known. */
void maps_read(struct game *g);

/* Address that the pointer gives, or NONE if it is outside the ROM. */
u32 pointer_read(const struct game *g, const struct pointer *p);
/* Makes it give `address`; returns 0, without writing, if it cannot. */
int pointer_write(const struct game *g, const struct pointer *p, u32 address);
/* Same, only to know if it can. */
int pointer_reaches(const struct game *g, const struct pointer *p, u32 address);

#endif
