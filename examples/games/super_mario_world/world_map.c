/*
 * world_map.c - draws the world map of Super Mario World (Europe).
 *
 *   world_map rom.sfc map.bmp
 *
 * Shows two formats together: SC_LZ2 for the tiles, SC_RLE2 for the background.
 * SC_RLE2 has no end mark, so the size must be given to SolarDecompress. The
 * paths, in the foreground, are blocks of 16x16 pixels, not compressed.
 */
#include <stdio.h>

#include "example.h"

#define SIZE 64u /* tiles per side: 2 x 2 screens */
#define SCREEN 32u /* tiles per side of a screen */
#define TILES 128u /* per file of graphics */
#define TILE_SIZE 24u /* 3bpp */

/* Graphics files 1C, 1D, 08 and 1E. */
static const unsigned int graphics[4] = { 0x5547e, 0x55c88, 0x4a657, 0x5667f };

/* Background: low bytes of the cells, then high bytes. */
#define BACK_LOW 0x22533u
#define BACK_HIGH 0x2402bu
#define BACK_SIZE 0x2000u
/* Foreground: numbers of blocks, and the four cells of each block. */
#define FRONT 0x677dfu
#define BLOCKS 0x2d000u

static u8 pixel_map[4 * TILES * TILE_PIXELS];
static unsigned int palette[256];

static unsigned int rom_address(unsigned int snes)
{
	return SolarSNEStoPC(snes, SC_LOROM, SC_NOHEADER);
}

static void load_tiles(void)
{
	static u8 tiles[BLOCK_MAX];

	for (unsigned int i = 0; i < 4; i++) {
		if (unpack(tiles, graphics[i], SC_LZ2, 0) < TILES * TILE_SIZE)
			fail("graphics file too short");
		SolarCreatePixelMap(tiles, pixel_map + i * TILES * TILE_PIXELS,
				    TILES, SC_3BPP);
	}
}

/* Copies `rows` groups of `count` colors, one palette line apart. */
static void copy_colors(const u8 *rom, unsigned int snes, unsigned int first,
			unsigned int count, unsigned int rows)
{
	const u8 *source = rom + rom_address(snes);

	for (unsigned int y = 0; y < rows; y++)
		read_colors(palette + first + 16 * y, source + 2 * count * y,
			    count);
}

static void load_palette(const u8 *rom)
{
	/* The first byte of $00:AD23 is the palette of the main map. */
	unsigned int map = rom[rom_address(0xad23)];
	unsigned int offset = get16(rom + rom_address(0xabe4 + 2 * map));

	copy_colors(rom, 0xb3eb + offset, 0x41, 7, 4);
	copy_colors(rom, 0xb53b, 0x29, 7, 6);
	copy_colors(rom, 0xb58f, 0x81, 7, 8);
	copy_colors(rom, 0xb5ff, 0x08, 8, 2);
}

/* The console stores a large map as screens of 32 x 32 cells. */
static unsigned int screen_of(unsigned int x, unsigned int y)
{
	return y / SCREEN * 2 + x / SCREEN;
}

static struct layer load_back(void)
{
	static u8 low[BLOCK_MAX], high[BLOCK_MAX];
	struct layer l = new_layer(SIZE, SIZE);

	SolarDecompress(low, BACK_LOW, BACK_SIZE, SC_RLE2, 0, NULL);
	SolarDecompress(high, BACK_HIGH, BACK_SIZE, SC_RLE2, 0, NULL);
	for (unsigned int y = 0; y < SIZE; y++)
		for (unsigned int x = 0; x < SIZE; x++) {
			unsigned int i = screen_of(x, y) * SCREEN * SCREEN +
					 y % SCREEN * SCREEN + x % SCREEN;

			set_cell(&l, x, y, low[i] | (unsigned int)high[i] << 8);
		}
	return l;
}

static struct layer load_front(const u8 *rom)
{
	struct layer l = new_layer(SIZE, SIZE);

	for (unsigned int y = 0; y < SIZE; y++)
		for (unsigned int x = 0; x < SIZE; x++) {
			unsigned int i = screen_of(x, y) * 256 +
					 y % SCREEN / 2 * 16 + x % SCREEN / 2;
			unsigned int corner = x % 2 * 2 + y % 2;
			const u8 *block = rom + BLOCKS + 8 * rom[FRONT + i];

			set_cell(&l, x, y, get16(block + 2 * corner));
		}
	return l;
}

int main(int argc, char **argv)
{
	struct layer front, back;
	struct picture map;
	const u8 *rom;

	if (argc != 3)
		fail("usage: %s rom.sfc map.bmp", argv[0]);
	rom = open_rom(argv[1], "Super Mario World (Europe)", 0x80000);
	load_tiles();
	load_palette(rom);
	back = load_back();
	front = load_front(rom);
	map = new_picture(8 * SIZE, 8 * SIZE, palette[0]);
	draw_layer(&map, &back, pixel_map, palette, SC_PRIORITY_0);
	draw_layer(&map, &front, pixel_map, palette, SC_PRIORITY_0);
	draw_layer(&map, &back, pixel_map, palette, SC_PRIORITY_1);
	draw_layer(&map, &front, pixel_map, palette, SC_PRIORITY_1);
	save_picture(&map, argv[2]);
	SolarCloseFile();
	return 0;
}
