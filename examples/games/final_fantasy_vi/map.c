/*
 * map.c - draws a map of Final Fantasy VI.
 *
 *   map rom.sfc                    lists the maps that have a name
 *   map rom.sfc number map.bmp     for example: map rom.sfc 55 map.bmp
 *
 * ROM: Final Fantasy III (USA). The record of a map gives, in fields of a few
 * bits, the numbers of its tiles, of its tables of 16x16 blocks and of its
 * layers. The tables and the layers are compressed with SC_FF6, the tiles are
 * not compressed. The third layer, used for some effects, is not drawn.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "example.h"

#define COUNTRY 0xffd9u /* byte of the internal header: 1 = USA */
#define MAPS 415u
#define RECORDS 0x2d8f00u
#define RECORD_SIZE 33u
#define NAME_POINTERS 0x268400u
#define NAMES 0xef100u
#define PALETTES 0x2dc480u
#define TILE_POINTERS 0x1fda00u
#define TILES 0x1fdb00u
#define TABLE_POINTERS 0x1fba00u /* tables of blocks */
#define TABLES 0x1e0000u
#define LAYER_POINTERS 0x19cd90u
#define LAYERS 0x19d1b0u
#define MOVING_POINTERS 0x91d5u /* tiles that move */
#define MOVING 0x91ffu
#define MOVING_TILES 0x260000u

#define TILE_COUNT 1024u
#define TILE_SETS 4u
#define PAGE 0x1000u /* 128 tiles */
#define BLOCKS 256u

/* Position of the bytes of a record. */
enum { NAME = 0, FIELDS = 7, SIZES = 23, PALETTE = 25, MOVES = 27 };

/* Position of the numbers, in bits, from FIELDS. */
enum { TILES_BIT = 0, TABLES_BIT = 34, LAYERS_BIT = 48 };

static const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
			      "abcdefghijklmnopqrstuvwxyz0123456789!?";

struct plane {
	unsigned int width, height; /* in blocks */
	u8 cells[BLOCK_MAX], blocks[BLOCK_MAX];
};

static struct plane planes[2];
static u8 pixel_map[TILE_COUNT * TILE_PIXELS];
static unsigned int palette[256];

/* Number of `count` bits, at most 10, from bit `at` of the fields. */
static unsigned int field(const u8 *record, unsigned int at, unsigned int count)
{
	const u8 *p = record + FIELDS + at / 8;

	return get24(p) >> at % 8 & ((1u << count) - 1);
}

static void list_names(const u8 *rom)
{
	for (unsigned int i = 0; i < MAPS; i++) {
		unsigned int name = rom[RECORDS + RECORD_SIZE * i + NAME];
		const u8 *text =
			rom + NAMES + get16(rom + NAME_POINTERS + 2 * name);

		if (*text == 0)
			continue;
		printf("%3u ", i);
		for (; *text != 0; text++) {
			unsigned int c = *text - 0x20u;

			if (c < strlen(letters))
				putchar(letters[c]);
			else
				putchar(*text == 0x63 ? '\'' :
					*text == 0x65 ? '.' :
							' ');
		}
		putchar('\n');
	}
}

/*
 * The first set fills two pages, the others one each. When the last two are the
 * same, that set fills the last two pages.
 */
static void load_tiles(const u8 *rom, const u8 *record)
{
	static u8 tiles[TILE_COUNT * 32];
	const u8 *moving =
		rom + MOVING +
		get16(rom + MOVING_POINTERS + 2 * (record[MOVES] & 0x1fu));
	unsigned int previous = MAPS;

	for (unsigned int i = 0; i < TILE_SETS; i++) {
		unsigned int set = field(record, TILES_BIT + 7 * i, 7);
		const u8 *source =
			rom + TILES + get24(rom + TILE_POINTERS + 3 * set);

		if (i == TILE_SETS - 1 && set == previous)
			source += PAGE;
		memcpy(tiles + (i ? (i + 1) * PAGE : 0), source,
		       i ? PAGE : 2 * PAGE);
		previous = set;
	}
	/* First picture of the moving tiles, four at a time. */
	for (unsigned int i = 0; i < 8; i++)
		memcpy(tiles + 5 * PAGE + 128 * i,
		       rom + MOVING_TILES + get16(moving + 10 * i + 2), 128);
	SolarCreatePixelMap(tiles, pixel_map, TILE_COUNT, SC_4BPP);
}

/* Returns 0 if the map does not have this layer. */
static int load_plane(struct plane *p, const u8 *rom, const u8 *record,
		      unsigned int number)
{
	unsigned int layer = field(record, LAYERS_BIT + 10 * number, 10),
		     table = field(record, TABLES_BIT + 7 * number, 7),
		     size = record[SIZES] >> (number ? 0 : 4);

	if (layer == 0)
		return 0;
	p->width = 16u << (size >> 2 & 3);
	p->height = 16u << (size & 3);
	if (unpack(p->cells, LAYERS + get24(rom + LAYER_POINTERS + 3 * layer),
		   SC_FF6, 0) < p->width * p->height)
		return 0;
	unpack(p->blocks, TABLES + get24(rom + TABLE_POINTERS + 3 * table),
	       SC_FF6, 0);
	return 1;
}

/*
 * A table holds the low bytes of the four corners of every block, a corner
 * after the other, then the high bytes. The layer repeats if it is too small.
 */
static struct layer place_blocks(const struct plane *p, unsigned int columns,
				 unsigned int rows)
{
	struct layer l = new_layer(columns, rows);

	for (unsigned int y = 0; y < rows; y++)
		for (unsigned int x = 0; x < columns; x++) {
			unsigned int cell =
				y / 2 % p->height * p->width + x / 2 % p->width;
			unsigned int corner = 2 * (y & 1) + (x & 1);
			const u8 *b =
				p->blocks + corner * BLOCKS + p->cells[cell];

			set_cell(&l, x, y,
				 b[0] | (unsigned int)b[4 * BLOCKS] << 8);
		}
	return l;
}

static void draw_map(const u8 *rom, const u8 *record, const char *name)
{
	struct layer layers[2];
	struct picture picture;
	unsigned int count = 1, columns, rows;

	if (!load_plane(&planes[0], rom, record, 0))
		fail("this map has no first layer");
	count += (unsigned int)load_plane(&planes[1], rom, record, 1);
	load_tiles(rom, record);
	read_colors(palette, rom + PALETTES + 256 * record[PALETTE], 128);

	columns = 2 * planes[0].width;
	rows = 2 * planes[0].height;
	for (unsigned int i = 0; i < count; i++)
		layers[i] = place_blocks(&planes[i], columns, rows);
	picture = new_picture(8 * columns, 8 * rows, palette[0]);
	for (unsigned int i = count; i-- > 0;)
		draw_layer(&picture, &layers[i], pixel_map, palette,
			   SC_PRIORITY_0);
	for (unsigned int i = count; i-- > 0;)
		draw_layer(&picture, &layers[i], pixel_map, palette,
			   SC_PRIORITY_1);
	save_picture(&picture, name);
}

int main(int argc, char **argv)
{
	unsigned int number;
	const u8 *rom;

	if (argc != 2 && argc != 4)
		fail("usage: %s rom.sfc [number map.bmp]", argv[0]);
	rom = open_rom(argv[1], "Final Fantasy III (USA)", 0x300000);
	if (rom[COUNTRY] != 1)
		fail("the addresses are those of the American version");
	if (argc == 2) {
		list_names(rom);
	} else {
		number = (unsigned int)strtoul(argv[2], NULL, 0);
		if (number >= MAPS)
			fail("maps go from 0 to %u", MAPS - 1);
		draw_map(rom, rom + RECORDS + RECORD_SIZE * number, argv[3]);
	}
	SolarCloseFile();
	return 0;
}
