/*
 * map.c - draws a map of Secret of Mana.
 *
 *   map rom.sfc number map.bmp           for example: map rom.sfc 150 map.bmp
 *
 * ROM: Secret of Mana (France). A map is a list of pieces to lay in one of two
 * layers. The pieces are in SC_SECRET_OF_MANA_PIECE, the tables of 16x16 blocks
 * in SC_SECRET_OF_MANA_MAP. The tiles are not compressed, but the planes of
 * bits that they do not need are left out.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "example.h"

#define ROM_SIZE 0x200000u
#define MAP_BANK 0x80000u
#define LISTS 0x85000u /* lists of pieces, by map */
#define HEADERS 0x87000u
#define MAPS 511u
#define PALETTES 0xc8000u
#define PALETTE_SIZE 0xd2u /* 7 times 15 colors */
#define TABLE_POINTERS 0xb4000u
#define TABLE_BLOCKS 192u
#define PIECE_BANKS 0xd0000u /* first piece of the three next banks */
#define PIECE_POINTERS 0xd0004u

#define TILE_BANK 0xc0000u
#define TILE_SETS 0xce27eu
#define TILE_SOURCES 0xce270u /* 2, 3, 4 planes, and 4 planes again */
#define MOVING_LISTS 0x80400u /* tiles that move */
#define MOVING_TILES 0x1c0000u
#define MOVING_START 0x6c00u
#define TILE_COUNT 1024u
#define EMPTY_TILE 0x3ffu
#define SIDE 256u /* of the area where the pieces are laid, in blocks */

struct plane {
	unsigned int width, height, left, top; /* in blocks */
	const u8 *blocks;
	u8 cells[SIDE * SIDE];
};

static struct plane planes[2];
static u8 pixel_map[TILE_COUNT * TILE_PIXELS];
static unsigned int palette[256];

/* Copies the 16 bytes of planes 0 and 1, and completes the other two. */
static void expand_tile(u8 *out, const u8 *in, unsigned int kind)
{
	memcpy(out, in, 16);
	for (unsigned int i = 0; i < 8; i++) {
		if (kind >= 6) { /* 4 planes */
			out[16 + 2 * i] = in[16 + 2 * i];
			out[17 + 2 * i] = in[17 + 2 * i];
		} else if (kind >= 4) { /* 3 planes */
			out[16 + 2 * i] = in[16 + i];
			out[17 + 2 * i] = kind & 1 ? 0xff : 0;
		} else {
			out[16 + 2 * i] = kind & 2 ? 0xff : 0;
			out[17 + 2 * i] = kind & 1 ? 0xff : 0;
		}
	}
}

/* A set is a list of 3 bytes: kind and first tile, then number of tiles. */
static void load_tiles(const u8 *rom, unsigned int set)
{
	static u8 tiles[TILE_COUNT * 32];
	const u8 *entry = rom + TILE_BANK + get16(rom + TILE_SETS + 2 * set);
	const u8 *end = rom + TILE_BANK + get16(rom + TILE_SETS + 2 * set + 2);
	const u8 *moving =
		rom + MOVING_LISTS + 0x41 + 2 * rom[MOVING_LISTS + set];
	const u8 *end_of_rom = rom + ROM_SIZE;
	unsigned int at = 0;

	for (; entry < end; entry += 3) {
		unsigned int v = get16(entry), kind = v >> 13;
		unsigned int source = kind < 4 ? 0 : kind < 6 ? 1 : kind - 4;
		unsigned int size = kind < 4 ? 16 : kind < 6 ? 24 : 32;
		const u8 *in =
			rom +
			(get24(rom + TILE_SOURCES + 3 * source) & 0x3fffff) +
			size * (v & 0x1fff);

		/* Some sets ask for more tiles than the ROM holds. */
		for (unsigned int i = 0; i <= entry[2]; i++, at += 32)
			if (at < MOVING_START &&
			    in + size * (i + 1) <= end_of_rom)
				expand_tile(tiles + at, in + size * i, kind);
	}
	/* First picture of the moving tiles, four at a time. */
	for (unsigned int i = 0; i < 8; i++)
		memcpy(tiles + MOVING_START + 128 * i,
		       rom + MOVING_TILES +
			       (((moving[i] & 0x3fu) * 2 | 0x80) << 8),
		       128);
	memset(tiles + EMPTY_TILE * 32, 0, 32);
	SolarCreatePixelMap(tiles, pixel_map, TILE_COUNT, SC_4BPP);
}

static unsigned int piece_address(const u8 *rom, unsigned int number)
{
	static const unsigned int banks[] = { 0xd0000, 0xe0000, 0xf0000,
					      0xc0000 };
	unsigned int i = 0;

	while (i < 3 && number >= get16(rom + PIECE_BANKS + 2 * i))
		i++;
	return banks[i] | get16(rom + PIECE_POINTERS + 2 * number);
}

static void lay_piece(struct plane *p, const u8 *piece, unsigned int left,
		      unsigned int top)
{
	for (unsigned int y = 0; y < piece[1]; y++)
		for (unsigned int x = 0; x < piece[0]; x++)
			if (left + x < SIDE && top + y < SIDE)
				p->cells[(top + y) * SIDE + left + x] =
					piece[2 + y * piece[0] + x];
	if (p->width == 0) { /* the first piece gives the size of the layer */
		p->width = piece[0];
		p->height = piece[1];
	}
}

/*
 * Five bytes for a piece: an event of the game, the moments when the piece is
 * there, its number and its place. FE or FF before them starts a layer.
 */
static void load_planes(const u8 *rom, unsigned int number)
{
	static u8 piece[BLOCK_MAX];
	const u8 *list = rom + MAP_BANK + get16(rom + LISTS + 2 * number);
	const u8 *end = rom + MAP_BANK + get16(rom + LISTS + 2 * number + 2);
	struct plane *p = &planes[0];

	while (list + 5 <= end) {
		int first = list[0] >= 0xfe;
		unsigned int index, left, top;

		if (first)
			p = &planes[*list++ & 1];
		index = list[2] | (list[3] & 1u) << 8 | (list[4] & 1u) << 9;
		left = list[3] >> 1;
		top = list[4] >> 1;
		if (first) {
			p->left = left;
			p->top = top;
		}
		/* the others are not there when the game starts */
		if (index != 0 && (first || list[1] >> 4 == 0)) {
			unpack(piece, piece_address(rom, index),
			       SC_SECRET_OF_MANA_PIECE, 0);
			lay_piece(p, piece, left, top);
		}
		list += 5;
	}
}

static struct layer place_blocks(const struct plane *p, unsigned int columns,
				 unsigned int rows)
{
	struct layer l = new_layer(columns, rows);

	for (unsigned int y = 0; y < rows; y++)
		for (unsigned int x = 0; x < columns; x++) {
			unsigned int cell = EMPTY_TILE;

			if (p->width != 0) {
				unsigned int bx = p->left + x / 2 % p->width;
				unsigned int by = p->top + y / 2 % p->height;
				unsigned int block =
					p->cells[by % SIDE * SIDE + bx % SIDE];

				if (block < TABLE_BLOCKS)
					cell = get16(p->blocks + 8 * block +
						     2 * (y % 2 * 2 + x % 2));
			}
			set_cell(&l, x, y, cell);
		}
	return l;
}

/* Two tables in a row; two bits of the header choose for the layers. */
static void load_blocks(const u8 *rom, unsigned int choice)
{
	static u8 tables[BLOCK_MAX];
	const u8 *pointer = rom + TABLE_POINTERS + 3 * (choice & 0x3f);

	unpack(tables, get24(pointer) & 0x3fffff, SC_SECRET_OF_MANA_MAP, 0);
	for (unsigned int i = 0; i < 2; i++)
		planes[i].blocks =
			tables + (choice >> (6 + i) & 1) * 8 * TABLE_BLOCKS;
}

int main(int argc, char **argv)
{
	unsigned int number, columns, rows;
	struct layer layers[2];
	struct picture picture;
	const u8 *rom, *header;

	if (argc != 4)
		fail("usage: %s rom.sfc number map.bmp", argv[0]);
	number = (unsigned int)strtoul(argv[2], NULL, 0);
	if (number >= MAPS)
		fail("maps go from 0 to %u", MAPS - 1);
	rom = open_rom(argv[1], "Secret of Mana (France)", ROM_SIZE);
	header = rom + MAP_BANK + get16(rom + HEADERS + 2 * number);
	load_planes(rom, number);
	if (planes[0].width == 0)
		fail("map %u is empty", number);
	load_tiles(rom, header[0] & 0x3f);
	load_blocks(rom, header[2]);
	for (unsigned int i = 0; i < 7; i++)
		read_colors(palette + 16 * (i + 1) + 1,
			    rom + PALETTES + PALETTE_SIZE * (header[1] & 0x7f) +
				    30 * i,
			    15);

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
