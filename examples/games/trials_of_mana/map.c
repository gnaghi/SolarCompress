/*
 * map.c - draws a map of Trials of Mana (Collection of Mana, French version).
 *
 *   map rom.sfc number map.bmp            for example: map rom.sfc 54 map.bmp
 *
 * A map is made of rectangles (SC_TRIALS_OF_MANA_PIECE) laid on two layers. Its
 * cells are numbers of 16x16 blocks (SC_TRIALS_OF_MANA_BLOCKS), made of tiles
 * (SC_TRIALS_OF_MANA_SPRITES).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "example.h"

#define MAPS 1114u
#define MAP_TABLE 0xb73dcu /* 10 bytes per map */
#define MAP_BANK 0xb0000u
#define PIECES 0x200000u /* 4 banks */
#define TILESETS 0xd0750u /* 7 bytes each */
#define TILE_BANK 0xc0000u
#define TILE_POINTERS 0xd02d0u
#define BLOCK_POINTERS 0xd0000u /* 72 for layer 1, then 72 for layer 2 */
#define BLOCK_TABLES 72u
#define PALETTE_BANK 0xb0000u
#define COLOR_BANK 0xd0000u
#define ANIMATIONS 0xcfc00u
#define ANIMATED_TILES 0x370000u
#define TILE_COUNT 1024u
#define PRIORITY 0x2000u
#define FLIPS 0xc000u

struct plane {
	unsigned int width, height; /* in blocks */
	u8 cells[BLOCK_MAX]; /* 16 bits each: flips, block number */
	u8 blocks[BLOCK_MAX]; /* four cells of 16 bits per block */
	unsigned int extra; /* bits to invert in these cells */
};

static struct plane planes[2];
static u8 pixel_map[TILE_COUNT * TILE_PIXELS];
static unsigned int palette[256];

static unsigned int address(const u8 *pointer)
{
	return SolarSNEStoPC(get24(pointer), SC_EXHIROM, SC_NOHEADER);
}

/* List of 16-bit words: a set of tiles, or a number of empty tiles. */
static void load_tiles(const u8 *rom, const u8 *tileset)
{
	static u8 tiles[TILE_COUNT * 32], set[BLOCK_MAX];
	const u8 *list = rom + TILE_BANK + get16(tileset + 5);
	const u8 *moving =
		rom + TILE_BANK + get16(rom + ANIMATIONS + 2 * tileset[4]);
	unsigned int at = 0x80 * 32; /* the first 128 are for the menus */

	for (; get16(list) != 0xffff; list += 2) {
		unsigned int v = get16(list), size;

		if (v >> 12 == 15) {
			at += 32 * (~v & 0xfff);
			continue;
		}
		size = unpack(set,
			      address(rom + TILE_POINTERS + 3 * (v & 0x1fff)),
			      SC_TRIALS_OF_MANA_SPRITES,
			      (v >> 14 & 1) | v >> 15 << 1);
		if (at + size > sizeof(tiles))
			size = at < sizeof(tiles) ? sizeof(tiles) - at : 0;
		memcpy(tiles + at, set, size);
		at += size;
	}
	/* First picture of the moving tiles, four at a time. */
	while (moving[0] >> 6 < 2) {
		if (moving[0] >> 6) { /* moving colors */
			moving += 3;
			continue;
		}
		memcpy(tiles + 32 * (0x340 + 4 * (moving[0] & 15)),
		       rom + ANIMATED_TILES + get16(moving + 2), 4 * 32);
		moving += 4;
	}
	SolarCreatePixelMap(tiles, pixel_map, TILE_COUNT - 1, SC_4BPP);
}

static void load_palette(const u8 *rom, unsigned int number)
{
	const u8 *list = rom + PALETTE_BANK + get16(rom + PALETTE_BANK + 6) +
			 14 * number;

	read_colors(palette, list, 1);
	for (unsigned int i = 0; i < 6; i++) {
		unsigned int offset = get16(list + 2 + 2 * i);

		if (offset != 0xffff)
			read_colors(palette + 16 * (i + 2) + 1,
				    rom + COLOR_BANK + offset, 15);
	}
}

/* A piece starts with its width and height. */
static unsigned int piece_cell(const u8 *piece, unsigned int x, unsigned int y)
{
	return get16(piece + 2 + 2 * (y * piece[0] + x));
}

static void lay_piece(struct plane *p, const u8 *piece, unsigned int left,
		      unsigned int top)
{
	for (unsigned int y = 0; y < piece[1]; y++)
		for (unsigned int x = 0; x < piece[0]; x++) {
			u8 *cell = p->cells +
				   2 * ((top + y) * p->width + left + x);
			unsigned int v = piece_cell(piece, x, y);

			if (left + x >= p->width || top + y >= p->height)
				continue;
			cell[0] = (u8)v;
			cell[1] = (u8)(v >> 8);
		}
}

/*
 * Reads a layer: a pointer to its first piece, then pieces of 6 bytes, each one
 * for a range of moments of the game. Returns the start of the next layer.
 */
static const u8 *load_plane(struct plane *p, const u8 *list)
{
	static u8 piece[BLOCK_MAX];

	unpack(piece, address(list), SC_TRIALS_OF_MANA_PIECE, 0);
	p->width = piece[0];
	p->height = piece[1];
	lay_piece(p, piece, 0, 0);
	for (list += 3; list[0] != 0xff; list += 6) {
		unsigned int bank = (list[2] & 0xc0u) | (list[3] & 0xc0u) >> 2;

		if (list[1] >> 4 != 0) /* not there when the game starts */
			continue;
		unpack(piece, PIECES + (bank >> 4 << 16) + get16(list + 4),
		       SC_TRIALS_OF_MANA_PIECE, 0);
		lay_piece(p, piece, list[2] & 63u, list[3] & 63u);
	}
	return list + 1;
}

static void load_blocks(const u8 *rom, struct plane *p, unsigned int number,
			unsigned int first)
{
	unpack(p->blocks,
	       address(rom + BLOCK_POINTERS + 3 * (first + (number & 0x7f))),
	       SC_TRIALS_OF_MANA_BLOCKS, 0);
	p->extra = number & 0x80 ? PRIORITY : 0;
}

/* The flips of a block apply to its tiles, and to their places. */
static struct layer place_blocks(const struct plane *p, unsigned int columns,
				 unsigned int rows)
{
	struct layer l = new_layer(columns, rows);

	for (unsigned int y = 0; y < rows; y++)
		for (unsigned int x = 0; x < columns; x++) {
			unsigned int bx = x / 2 % p->width,
				     by = y / 2 % p->height;
			unsigned int v =
				get16(p->cells + 2 * (by * p->width + bx));
			unsigned int corner = ((x & 1) ^ (v >> 14 & 1)) +
					      2 * ((y & 1) ^ v >> 15);

			set_cell(
				&l, x, y,
				get16(p->blocks + 8 * (v & 0xff) + 2 * corner) ^
					p->extra ^ (v & FLIPS));
		}
	return l;
}

int main(int argc, char **argv)
{
	unsigned int number, columns, rows;
	struct layer layers[2];
	struct picture picture;
	const u8 *rom, *map, *tileset, *list;

	if (argc != 4)
		fail("usage: %s rom.sfc number map.bmp", argv[0]);
	number = (unsigned int)strtoul(argv[2], NULL, 0);
	if (number >= MAPS)
		fail("maps go from 0 to %u", MAPS - 1);
	rom = open_rom(argv[1], "Trials of Mana (Collection of Mana, French)",
		       0x600000);
	map = rom + MAP_TABLE + 10 * number;
	tileset = rom + TILESETS + 7 * map[2];
	load_tiles(rom, tileset);
	load_palette(rom, map[3]);
	load_blocks(rom, &planes[0], tileset[0], 0);
	load_blocks(rom, &planes[1], tileset[1], BLOCK_TABLES);
	list = rom + MAP_BANK + get16(map);
	list = load_plane(&planes[0], list);
	load_plane(&planes[1], list);

	columns = 2 * planes[0].width;
	rows = 2 * planes[0].height;
	for (unsigned int i = 0; i < 2; i++)
		layers[i] = place_blocks(&planes[i], columns, rows);
	picture = new_picture(8 * columns, 8 * rows, palette[0]);
	draw_layer(&picture, &layers[1], pixel_map, palette, SC_PRIORITY_0);
	draw_layer(&picture, &layers[0], pixel_map, palette, SC_PRIORITY_0);
	draw_layer(&picture, &layers[1], pixel_map, palette, SC_PRIORITY_1);
	draw_layer(&picture, &layers[0], pixel_map, palette, SC_PRIORITY_1);
	save_picture(&picture, argv[3]);
	SolarCloseFile();
	return 0;
}
