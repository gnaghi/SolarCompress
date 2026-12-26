/*
 * maps.h - the layers of the maps, as pictures. One picture shows one layer:
 * where the layer below would be seen, it has a color of its own, the key.
 */
#ifndef SOLAR_MAPS_H
#define SOLAR_MAPS_H

#include "game.h"

#define TILES 1024u /* that a cell can name */
#define TILE_PIXELS 64u
#define BLOCKS 256u

/* Fields of a 16-bit cell. */
#define CELL_TILE 0x03ffu
#define CELL_ROW 10u /* 3 bits: row of the palette */
#define CELL_PRIORITY 0x2000u
#define CELL_FLIP_X 0x4000u
#define CELL_FLIP_Y 0x8000u

/*
 * The data of an item: as it is in the ROM, with the modifications of its own
 * file, or also with those of the maps.
 */
enum version { ORIGINAL, BASE, MODIFIED };

/* What is needed to draw the cells of a map. */
struct view {
	const struct map *map;
	enum version version;
	u32 row_bits; /* a row of the palette has 1 << row_bits colors */
	u32 tile_colors; /* that a tile can use, the largest number */
	u8 pixels[TILES * TILE_PIXELS];
	u8 known[TILES]; /* does an item hold this tile? */
	u32 colors[256]; /* 0x00RRGGBB; the first of each row is the key */
	u32 num_colors;
	u32 key;
};

/* Checks the sizes of the items that the maps use, once they are read. */
void maps_check(struct game *g);

void view_make(const struct game *g, const struct map *m, enum version version,
	       struct view *v);
/* Pixels of a 16-bit cell; those of an unknown tile have the color key. */
void view_draw(const struct view *v, u32 cell, u32 out[TILE_PIXELS]);

/* Is the tile of the cell held by an item, and its row in the palette? */
int view_knows(const struct view *v, u32 cell);
/* Same as view_draw for a single pixel. */
u32 view_pixel(const struct view *v, u32 cell, u32 pixel);

/* Size of the picture, in tiles. */
u32 map_columns(const struct map *m);
u32 map_rows(const struct map *m);
/* Number, among all those that are stored, of the cell (x, y) of the map. */
u32 map_index(const struct map *m, u32 x, u32 y);
/* Number of cells that the plane has. */
u32 map_plane(const struct map *m);
/* A stored cell: a 16-bit word, or the number of a block. */
u32 cell_get(const struct map *m, enum version version, u32 index);
void cell_set(const struct map *m, u32 index, u32 cell);
/* 16-bit cell of the tile (x, y) of the picture. */
u32 map_cell(const struct view *v, u32 x, u32 y);

/* A corner of a block, from 0 to 3: top left, top right, bottom ones. */
u32 block_get(const struct map *m, const u8 *blocks, u32 block, u32 corner);
void block_set(const struct map *m, u8 *blocks, u32 block, u32 corner,
	       u32 cell);

/* Item and position in it of a tile; returns 0 if no item holds it. */
int find_tile(const struct map *m, u32 tile, struct item **item, u32 *index);

/* "folder/name.png"; to be released with free. */
char *map_file_name(const struct map *m, const char *folder);
void map_save(const struct game *g, const struct map *m, const char *name);

#endif
