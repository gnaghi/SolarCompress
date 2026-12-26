/*
 * sc_layer.c - drawing of a background from an emulator save state.
 */
#include <stdlib.h>
#include <string.h>

#include "sc_internal.h"

#define VRAM_MASK 0xffffu
#define NUM_TILES 0x400u
#define TILE_MASK 0x3ffu
#define PALETTE 0x1c00u
#define FLIP_X 0x4000u
#define FLIP_Y 0x8000u
#define SCREEN 32u /* cells per side of a video memory screen */

/* The tiles that the background can use. Release with free; NULL on failure. */
static u8 *layer_pixels(const SolarState *state, const SolarLayer *l)
{
	u32 size = NUM_TILES * l->GFXType * 8;
	u8 *raw = malloc(size), *pixels = malloc(NUM_TILES * 64);

	if (raw && pixels) {
		/* video memory repeats beyond 64 KB */
		for (u32 i = 0; i < size; i++)
			raw[i] = state->Vram[(l->Tiles + i) & VRAM_MASK];
		SolarCreatePixelMap(raw, pixels, NUM_TILES, l->GFXType);
	} else {
		free(pixels);
		pixels = NULL;
	}
	free(raw);
	return pixels;
}

/* Cell (x, y) of a map made of one to four screens of 32 x 32. */
static u32 cell_at(const SolarState *state, const SolarLayer *l, u32 x, u32 y)
{
	u32 screen, at;

	x %= l->Columns;
	y %= l->Rows;
	screen = x / SCREEN + y / SCREEN * (l->Columns / SCREEN);
	at = l->TileMap +
	     2 * (screen * SCREEN * SCREEN + y % SCREEN * SCREEN + x % SCREEN);
	return state->Vram[at & VRAM_MASK] |
	       (u32)state->Vram[(at + 1) & VRAM_MASK] << 8;
}

/* An image, a background and the size of its cells, in tiles. */
struct drawing {
	unsigned int *bits;
	int width, height;
	const u8 *pixels;
	const u32 *colors;
	u32 extra, across, down;
};

static void draw_cell(const struct drawing *d, int x, int y, u32 cell)
{
	for (u32 v = 0; v < d->down; v++) {
		for (u32 h = 0; h < d->across; h++) {
			u32 right = cell & FLIP_X ? d->across - 1 - h : h,
			    low = cell & FLIP_Y ? d->down - 1 - v : v,
			    tile = (cell + right + 16 * low) & TILE_MASK;

			SolarRender8x8(d->bits, d->width, d->height,
				       x + (int)h * 8, y + (int)v * 8,
				       d->pixels, d->colors,
				       (cell & ~TILE_MASK) | tile, d->extra);
		}
	}
}

static int render_mode7(unsigned int *bits, int width, int height,
			const SolarState *state, const u32 *colors, u32 extra)
{
	u8 *map = malloc(0x4000), *tiles = malloc(0x4000),
	   *pixels = malloc(0x4000);
	int ok = 0;

	if (map && tiles && pixels) {
		for (u32 i = 0; i < 0x4000; i++) {
			map[i] = state->Vram[2 * i];
			tiles[i] = state->Vram[2 * i + 1];
		}
		SolarCreatePixelMap(tiles, pixels, 256, SC_MODE7_8BPP);
		ok = SolarRenderMode7(bits, width, height, 0, height,
				      &state->Mode7, map, pixels, colors,
				      extra & SC_OPAQUE);
	}
	free(map);
	free(tiles);
	free(pixels);
	return ok;
}

static int valid_layer(const SolarLayer *l)
{
	return (l->GFXType == SC_2BPP || l->GFXType == SC_4BPP ||
		l->GFXType == SC_8BPP) &&
	       (l->Columns == 32 || l->Columns == 64) &&
	       (l->Rows == 32 || l->Rows == 64) && l->FirstColor <= 96;
}

int SolarRenderLayer(unsigned int *TheMapBits, int TheWidth, int TheHeight,
		     const SolarState *State, unsigned int Layer, int X, int Y,
		     unsigned int Extra)
{
	struct drawing d = { TheMapBits, TheWidth, TheHeight, NULL,
			     NULL,	 Extra,	   1,	      1 };
	const SolarLayer *l;
	u32 colors[256], left, top;
	u8 *pixels;

	if (!TheMapBits || !State || Layer > 3 || TheWidth <= 0 ||
	    TheHeight <= 0)
		return 0;
	l = &State->Layers[Layer];
	SolarGetStatePalette(State, colors);
	if (l->GFXType == SC_MODE7_8BPP)
		return render_mode7(TheMapBits, TheWidth, TheHeight, State,
				    colors, Extra);
	if (!valid_layer(l))
		return 0;
	pixels = layer_pixels(State, l);
	if (!pixels)
		return 0;

	d.pixels = pixels;
	d.colors = colors + l->FirstColor;
	d.extra &= ~(u32)(SC_SPRITE | SC_2BPP_GFX | SC_TILE_16 | SC_TILE_32 |
			  SC_TILE_64);
	if (l->GFXType == SC_2BPP)
		d.extra |= SC_2BPP_GFX;
	if (l->LargeTiles)
		d.across = d.down = 2;
	if (State->Mode == 5 || State->Mode == 6)
		d.across = 2;
	/* The plane side is at most 1024 pixels, or a division of it. */
	left = (u32)X % (l->Columns * d.across * 8);
	top = (u32)Y % (l->Rows * d.down * 8);
	for (u32 v = top / (8 * d.down);
	     (int)(v * 8 * d.down) - (int)top < TheHeight; v++) {
		for (u32 h = left / (8 * d.across);
		     (int)(h * 8 * d.across) - (int)left < TheWidth; h++) {
			u32 cell = cell_at(State, l, h, v);

			if (l->GFXType == SC_8BPP)
				cell &= ~PALETTE; /* a single palette */
			draw_cell(&d, (int)(h * 8 * d.across) - (int)left,
				  (int)(v * 8 * d.down) - (int)top, cell);
		}
	}
	free(pixels);
	return 1;
}
