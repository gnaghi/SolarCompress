/*
 * map.c - draws a map of Tales of Phantasia (Japan).
 *
 *   map rom.sfc number map.bmp           for example: map rom.sfc 1 map.bmp
 *
 * Shows a block inside a block: the tables of 16x16 blocks are compressed with
 * SC_TALES_TILEMAP, then with SC_TALES_OF_PHANTASIA. The library reads from one
 * open file at a time, so the result of the first step is opened in place of
 * the ROM for the second one.
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define ROM_SIZE 0x600000u
#define HEADERS 0x2f3800u /* compressed; 16-bit offsets, then the headers */
#define HEADER_SIZE 256u
#define TILE_COUNT 1536u
#define FIRST_SET 512u /* tiles; the second set follows */
#define TABLE_SIZE 2048u /* 256 blocks of four cells */
#define LAYERS 2u
#define LAYER_HEAD 8u
#define END_OF_MAP 0xffu

/* Position in a header of the pointers. */
enum { TILES_1 = 26, TILES_2 = 29, MAP = 32, TABLES = 35, COLORS = 41 };

struct plane {
	unsigned int width, height; /* in blocks */
	const u8 *blocks;
};

static const u8 *rom;
static u8 tables[LAYERS][BLOCK_MAX], map[BLOCK_MAX],
	pixel_map[TILE_COUNT * TILE_PIXELS];
static unsigned int palette[256];

static unsigned int address(const u8 *pointer)
{
	return SolarSNEStoPC(get24(pointer), SC_EXHIROM, SC_NOHEADER);
}

static unsigned int unpack_lz(u8 *out, const u8 *pointer)
{
	return unpack(out, address(pointer), SC_TALES_OF_PHANTASIA, 0);
}

static void open_bytes(const u8 *data, unsigned int size)
{
	/* SC_READONLY: the library will not write in the array */
	if (!SolarOpenRAMFile((void *)data, SC_READONLY, size))
		fail("cannot open an array");
}

static void unpack_table(u8 *out, const u8 *pointer)
{
	static u8 inside[BLOCK_MAX];
	unsigned int size = unpack_lz(inside, pointer);

	open_bytes(inside, size);
	SolarDecompress(out, 0, BLOCK_MAX, SC_TALES_TILEMAP, 0, NULL);
	open_bytes(rom, ROM_SIZE);
}

static void load_tiles(const u8 *head)
{
	static u8 tiles[TILE_COUNT * 32 + BLOCK_MAX], set[BLOCK_MAX];
	unsigned int size = unpack_lz(set, head + TILES_1);

	for (unsigned int i = 0; i < size && i < FIRST_SET * 32; i++)
		tiles[i] = set[i];
	unpack_lz(tiles + FIRST_SET * 32, head + TILES_2);
	SolarCreatePixelMap(tiles, pixel_map, TILE_COUNT, SC_4BPP);
}

/*
 * Some maps are cut in rectangles, stored one after the other: a byte for the
 * size of a rectangle, the size of the layer, then the cells. Puts them back in
 * lines, with the head that the other maps have.
 */
static unsigned int join_rectangles(u8 *cells, unsigned int size)
{
	static u8 out[BLOCK_MAX];
	unsigned int in = 0, n = 0;

	while (in + 3 < size && cells[in] != END_OF_MAP) {
		unsigned int w = cells[in] & 15u, h = cells[in] >> 4u;
		unsigned int width = cells[in + 1], height = cells[in + 2];
		unsigned int start = n + LAYER_HEAD, area = width * height;

		in += 3;
		if (!w || !h || start + area > sizeof(out) || in + area > size)
			break;
		out[n + 1] = (u8)width;
		out[n + 3] = (u8)height;
		for (unsigned int i = 0; i < area; i++) {
			unsigned int rectangle = i / (w * h),
				     inside = i % (w * h);
			unsigned int across = width / w;
			unsigned int x = rectangle % across * w + inside % w;
			unsigned int y = rectangle / across * h + inside / w;

			if (x < width && y < height)
				out[start + y * width + x] = cells[in + i];
		}
		in += area;
		n = start + area;
	}
	for (unsigned int i = 0; i < n; i++)
		cells[i] = out[i];
	return n;
}

static struct layer place_blocks(const struct plane *plane, const u8 *table)
{
	struct layer l = new_layer(2 * plane->width, 2 * plane->height);

	for (unsigned int y = 0; y < l.rows; y++)
		for (unsigned int x = 0; x < l.columns; x++) {
			unsigned int block =
				plane->blocks[y / 2 * plane->width + x / 2];

			set_cell(&l, x, y,
				 get16(table + 8 * block +
				       2 * (y % 2 * 2 + x % 2)));
		}
	return l;
}

int main(int argc, char **argv)
{
	static u8 headers[BLOCK_MAX];
	struct layer layers[LAYERS];
	struct picture picture;
	unsigned int number, size, count = 0, at = 0;
	const u8 *head;

	if (argc != 4)
		fail("usage: %s rom.sfc number map.bmp", argv[0]);
	number = (unsigned int)strtoul(argv[2], NULL, 0);
	rom = open_rom(argv[1], "Tales of Phantasia (Japan)", ROM_SIZE);
	size = unpack(headers, HEADERS, SC_TALES_OF_PHANTASIA, 0);
	if (2 * number + 3 >= size)
		fail("no map %u", number);
	head = headers + get16(headers) + get16(headers + 2 + 2 * number);
	if (head + HEADER_SIZE > headers + size)
		fail("no map %u", number);

	load_tiles(head);
	for (unsigned int i = 0; i < LAYERS; i++)
		unpack_table(tables[i], head + TABLES + 3 * i);
	size = unpack_lz(map, head + MAP);
	if (map[0] != 0)
		size = join_rectangles(map, size);
	read_colors(palette + 16, rom + address(head + COLORS), 112);

	for (; count < LAYERS && at + LAYER_HEAD < size; count++) {
		struct plane plane = { get16(map + at + 1), get16(map + at + 3),
				       map + at + LAYER_HEAD };

		at += LAYER_HEAD + plane.width * plane.height;
		if (plane.width == 0 || plane.height == 0 || at > size)
			break;
		layers[count] = place_blocks(&plane, tables[count]);
	}
	if (count == 0)
		fail("map %u has no layer", number);

	picture = new_picture(8 * layers[0].columns, 8 * layers[0].rows, 0);
	for (unsigned int priority = SC_PRIORITY_0; priority <= SC_PRIORITY_1;
	     priority *= 2)
		for (unsigned int i = count; i-- > 0;)
			/* the second layer counts its tiles from the 256th */
			if (layers[i].columns == layers[0].columns &&
			    layers[i].rows == layers[0].rows)
				draw_layer(&picture, &layers[i],
					   pixel_map + i * 256 * TILE_PIXELS,
					   palette, priority);
	save_picture(&picture, argv[3]);
	SolarCloseFile();
	return 0;
}
