/*
 * title.c - draws the title screen of The Lost Vikings (Europe) or of The Lost
 * Vikings 2 (USA).
 *
 *   title rom.sfc title.bmp
 *
 * The simplest case: a whole screen in three blocks, all in SC_PITFALL. The
 * tiles have 256 colors, the tilemap is in the format of the console.
 */
#include <stdio.h>
#include <string.h>

#include "example.h"

#define TITLE 0x7fc0u /* name of the game in the internal header */
#define WIDTH 256u
#define HEIGHT 224u
#define COLUMNS 32u
#define TILE_COUNT 1024u /* a cell can use as many */
#define TILE_SIZE 64u

struct screen {
	const char *name;
	unsigned int tiles, map, colors;
	unsigned int first_color; /* color that starts the block */
};

static const struct screen screens[] = {
	{ "THE LOST VIKINGS", 0x0e676a, 0x0e61df, 0x0e614f, 0 },
	{ "The Lost Vikings II", 0x0e2ac4, 0x0e252f, 0x0e2479, 16 },
};

static const struct screen *find_screen(const u8 *rom)
{
	for (unsigned int i = 0; i < sizeof(screens) / sizeof(screens[0]); i++)
		if (memcmp(rom + TITLE, screens[i].name,
			   strlen(screens[i].name)) == 0)
			return &screens[i];
	fail("this is neither The Lost Vikings nor The Lost Vikings 2");
	return NULL;
}

int main(int argc, char **argv)
{
	static u8 tiles[TILE_COUNT * TILE_SIZE], map[BLOCK_MAX],
		colors[BLOCK_MAX], pixel_map[TILE_COUNT * TILE_PIXELS];
	static unsigned int palette[256];
	const struct screen *s;
	struct picture picture;
	unsigned int count;
	const u8 *rom;

	if (argc != 3)
		fail("usage: %s rom.sfc title.bmp", argv[0]);
	rom = open_rom(argv[1], "The Lost Vikings (Europe) or 2 (USA)",
		       0x100000);
	s = find_screen(rom);

	unpack(tiles, s->tiles, SC_PITFALL, 0);
	unpack(map, s->map, SC_PITFALL, 0);
	count = unpack(colors, s->colors, SC_PITFALL, 0) / 2;
	if (count > 256 - s->first_color)
		count = 256 - s->first_color;
	read_colors(palette + s->first_color, colors, count);

	SolarCreatePixelMap(tiles, pixel_map, TILE_COUNT, SC_8BPP);
	picture = new_picture(WIDTH, HEIGHT, palette[0]);
	SolarRenderTileMap(picture.pixels, WIDTH, HEIGHT, 0, 0, map, COLUMNS,
			   HEIGHT / 8, pixel_map, palette, SC_8BPP, SC_DRAW);
	save_picture(&picture, argv[2]);
	SolarCloseFile();
	return 0;
}
