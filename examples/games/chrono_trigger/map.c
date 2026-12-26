/*
 * map.c - draws a place of Chrono Trigger (USA).
 *
 *   map rom.sfc place(hex) map.bmp          for example: map rom.sfc 1 map.bmp
 *
 * Everything is compressed with SC_LZ13: the tiles, the table of 16x16 blocks
 * and the map. The place number selects them through several pointer tables.
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define PLACES 0x1f0u
#define PLACE_TABLE 0x360000u /* 14 bytes per place */
#define TILESETS 0x361c00u /* 8 graphics files per tileset */
#define MAP_POINTERS 0x361e00u
#define BLOCK_POINTERS 0x362100u
#define GRAPHICS_POINTERS 0x362220u
#define PALETTES 0x3624c0u /* 7 lines of 15 colors each */
#define NO_FILE 0xffu
#define FILE_SIZE 0x1000u /* 128 tiles */
#define TILE_COUNT 1024u
#define MAX_SIDE 64u

struct plane {
	unsigned int width, height; /* in blocks */
	const u8 *blocks;
};

static u8 blocks[2 * BLOCK_MAX], map[BLOCK_MAX],
	pixel_map[TILE_COUNT * TILE_PIXELS];
static unsigned int palette[256];

static unsigned int unpack_from(u8 *out, const u8 *pointer)
{
	return unpack(out, SolarSNEStoPC(get24(pointer), SC_HIROM, SC_NOHEADER),
		      SC_LZ13, 0);
}

/* The last file goes first in video memory, on two places. */
static void load_tiles(const u8 *rom, unsigned int tileset)
{
	static u8 file[BLOCK_MAX], tiles[TILE_COUNT * 32];
	const u8 *files = rom + TILESETS + 8 * tileset;

	for (unsigned int i = 0; i < 7; i++) {
		unsigned int size, room = i < 6 ? FILE_SIZE : 2 * FILE_SIZE;
		unsigned int at = i < 6 ? (i + 2) * FILE_SIZE : 0;

		if (files[i] == NO_FILE)
			continue;
		size = unpack_from(file,
				   rom + GRAPHICS_POINTERS + 3 * files[i]);
		for (unsigned int k = 0; k < size && k < room; k++)
			tiles[at + k] = file[k];
	}
	/* the last four tiles stay empty */
	SolarCreatePixelMap(tiles, pixel_map, TILE_COUNT - 4, SC_4BPP);
}

/* Two bits give the side of a plane: 16, 32, 48 or 64 blocks. */
static unsigned int side(unsigned int bits)
{
	return 16 * ((bits & 3) + 1);
}

/*
 * After the planes come the attributes: a byte, whose bit 7 announces a repeat
 * count three bytes later. Bit n selects the half of the table of blocks for
 * plane n.
 */
static void read_attributes(u8 *out, unsigned int count, const u8 *in,
			    const u8 *end)
{
	unsigned int n = 0;

	while (n < count && end - in > 3) {
		unsigned int repeat = 1, value = in[0] & 0x7f;

		if (in[0] & 0x80) {
			repeat = in[3] ? in[3] : 256;
			in++;
		}
		in += 3;
		for (; repeat > 0 && n < count; repeat--)
			out[n++] = (u8)value;
	}
}

static struct layer place_blocks(const struct plane *plane, unsigned int number,
				 const struct plane *first,
				 const u8 *attributes)
{
	struct layer l = new_layer(2 * first->width, 2 * first->height);

	for (unsigned int y = 0; y < l.rows; y++)
		for (unsigned int x = 0; x < l.columns; x++) {
			unsigned int here = y / 2 * first->width + x / 2;
			unsigned int block =
				plane->blocks[y / 2 % plane->height *
						      plane->width +
					      x / 2 % plane->width];
			unsigned int corner = y % 2 * 2 + x % 2;

			block |= (attributes[here] >> number & 1u) << 8;
			set_cell(&l, x, y,
				 get16(blocks + 8 * block + 2 * corner));
		}
	return l;
}

int main(int argc, char **argv)
{
	static u8 attributes[MAX_SIDE * MAX_SIDE];
	struct plane planes[3] = { { 0 } };
	struct layer layers[2];
	struct picture picture;
	unsigned int place, size, at = 6;
	const u8 *rom, *head;

	if (argc != 4)
		fail("usage: %s rom.sfc place map.bmp", argv[0]);
	place = (unsigned int)strtoul(argv[2], NULL, 16);
	if (place >= PLACES)
		fail("places go from 0 to %X", PLACES - 1);
	rom = open_rom(argv[1], "Chrono Trigger (USA)", 0x400000);
	head = rom + PLACE_TABLE + 14 * place;
	load_tiles(rom, head[1]);
	unpack_from(blocks, rom + BLOCK_POINTERS + 3 * head[1]);
	size = unpack_from(map, rom + MAP_POINTERS + 3 * get16(head + 4));
	for (unsigned int line = 1; line < 8; line++)
		read_colors(palette + 16 * line + 1,
			    rom + PALETTES + 210 * head[3] + 30 * (line - 1),
			    15);

	for (unsigned int i = 0; i < 3; i++) {
		/* the third plane is optional */
		unsigned int bits = i == 1 ? map[0] >> 4u : map[i / 2];

		if (i == 2 && !(bits & 0x80))
			continue;
		planes[i].width = side(bits);
		planes[i].height = side(bits >> 2);
		planes[i].blocks = map + at;
		at += planes[i].width * planes[i].height;
	}
	if (at > size)
		fail("place %X has no map", place);
	read_attributes(attributes, planes[0].width * planes[0].height,
			map + at, map + size);
	for (unsigned int i = 0; i < 2; i++)
		layers[i] = place_blocks(&planes[i], i, &planes[0], attributes);

	picture = new_picture(16 * planes[0].width, 16 * planes[0].height, 0);
	draw_layer(&picture, &layers[1], pixel_map, palette, SC_PRIORITY_0);
	draw_layer(&picture, &layers[0], pixel_map, palette, SC_PRIORITY_0);
	draw_layer(&picture, &layers[1], pixel_map, palette, SC_PRIORITY_1);
	draw_layer(&picture, &layers[0], pixel_map, palette, SC_PRIORITY_1);
	save_picture(&picture, argv[3]);
	SolarCloseFile();
	return 0;
}
