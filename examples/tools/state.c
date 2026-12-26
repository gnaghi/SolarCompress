/*
 * state.c - what a save state of Mesen or Snes9x shows.
 *
 *   state file.mss prefix
 *
 * Writes, as PNG pictures whose names start with the prefix:
 *   palette.png    the 256 colors, 16 per line: one line is one palette
 *   layer1.png...  each background, as the screen shows it
 *   tiles1.png...  its 1024 tiles, 32 per line, with the palette it uses most
 *
 * The save state must have been made while the graphics were on the screen.
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define HEIGHT 224u
#define TILES 1024u

static SolarState state;
static unsigned int colors[256];

static void save_palette(const char *prefix)
{
	static u8 pixels[128 * 128];
	char path[1024];

	for (unsigned int i = 0; i < sizeof(pixels); i++)
		pixels[i] = (u8)(i / 128 / 8 * 16 + i % 128 / 8);
	snprintf(path, sizeof(path), "%spalette.png", prefix);
	if (!SolarSavePNG(path, pixels, 128, 128, colors, 256, 0))
		fail("cannot write %s", path);
	printf("%s\n", path);
}

static void save_layer(const char *prefix, unsigned int n)
{
	const SolarLayer *l = &state.Layers[n];
	unsigned int wide = state.Mode == 5 || state.Mode == 6 ? 2 : 1;
	struct picture p = new_picture(256 * wide, HEIGHT, colors[0]);
	char path[1024];

	/* the console does not show the first line */
	SolarRenderLayer(p.pixels, (int)p.width, (int)p.height, &state, n,
			 (int)(l->ScrollX * wide), (int)l->ScrollY + 1,
			 SC_DRAW);
	snprintf(path, sizeof(path), "%slayer%u.png", prefix, n + 1);
	if (!SolarSavePNG24(path, p.pixels, p.width, p.height))
		fail("cannot write %s", path);
	printf("%s: %s, tiles at 0x%04X, map at 0x%04X, %u x %u cells\n", path,
	       l->GFXType == SC_2BPP ? "2bpp" :
	       l->GFXType == SC_4BPP ? "4bpp" :
				       "8bpp",
	       l->Tiles, l->TileMap, l->Columns, l->Rows);
	free(p.pixels);
}

/* The palette that most cells of the map ask for. */
static unsigned int main_palette(const SolarLayer *l)
{
	unsigned int uses[8] = { 0 }, best = 0;

	for (unsigned int i = 0; i < l->Columns * l->Rows; i++) {
		unsigned int at = (l->TileMap + 2 * i + 1) & 0xffff;

		uses[state.Vram[at] >> 2 & 7]++;
	}
	for (unsigned int i = 1; i < 8; i++)
		if (uses[i] > uses[best])
			best = i;
	return best;
}

static void save_tiles(const char *prefix, unsigned int n)
{
	static u8 pixels[TILES * TILE_PIXELS];
	const SolarLayer *l = &state.Layers[n];
	unsigned int count = 1u << l->GFXType, size = l->GFXType * 8,
		     tiles = (sizeof(state.Vram) - l->Tiles) / size,
		     first = l->FirstColor;
	char path[1024];

	if (tiles > TILES)
		tiles = TILES;
	if (count < 256)
		first += main_palette(l) * count;
	SolarCreatePixelMap(state.Vram + l->Tiles, pixels, tiles, l->GFXType);
	snprintf(path, sizeof(path), "%stiles%u.png", prefix, n + 1);
	if (!SolarSaveTiles(path, pixels, tiles, 32, colors + first, count, 0))
		fail("cannot write %s", path);
	printf("%s: colors %u to %u\n", path, first, first + count - 1);
}

int main(int argc, char **argv)
{
	if (argc != 3) {
		fprintf(stderr, "usage: state file prefix\n");
		return 2;
	}
	if (!SolarLoadState(argv[1], &state))
		fail("%s: not a save state of Mesen 2 or Snes9x, or damaged",
		     argv[1]);
	printf("mode %u, brightness %u\n", state.Mode, state.Brightness);
	SolarGetStatePalette(&state, colors);
	save_palette(argv[2]);
	for (unsigned int n = 0; n < 4; n++) {
		if (state.Layers[n].GFXType == 0)
			continue;
		save_layer(argv[2], n);
		if (state.Layers[n].GFXType != SC_MODE7_8BPP)
			save_tiles(argv[2], n);
	}
	return 0;
}
