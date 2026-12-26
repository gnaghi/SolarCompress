/*
 * sc_screen.c - whole screens: drawing of a tile map, and the way back, from a
 * modified image to the tiles and the tile map. These functions do not exist in
 * the DLL.
 */
#include <stdlib.h>
#include <string.h>

#include "sc_internal.h"

#define PIXELS 64u /* per tile */
#define FLIP_X 0x4000u
#define FLIP_Y 0x8000u
#define PALETTE 0x1c00u
#define PALETTE_SHIFT 10

/* What depends on the number of colors. */
struct kind {
	u32 cell; /* bytes per tile map cell */
	u32 tiles; /* addressable tiles */
	u32 colors; /* colors per palette */
	u32 palettes;
};

static int kind_of(u32 type, struct kind *k)
{
	static const struct kind planar2 = { 2, 0x400, 4, 8 },
				 planar3 = { 2, 0x400, 8, 8 },
				 planar4 = { 2, 0x400, 16, 8 },
				 planar8 = { 2, 0x400, 256, 1 },
				 mode7 = { 1, 0x100, 256, 1 };

	switch (type) {
	case SC_2BPP:
		*k = planar2;
		return 1;
	case SC_3BPP:
		*k = planar3;
		return 1;
	case SC_4BPP:
		*k = planar4;
		return 1;
	case SC_8BPP:
		*k = planar8;
		return 1;
	case SC_MODE7_8BPP:
		*k = mode7;
		return 1;
	default:
		return 0;
	}
}

static u32 cell_get(const struct kind *k, const u8 *map, u32 i)
{
	return k->cell == 1 ? map[i] : map[i * 2] | (u32)map[i * 2 + 1] << 8;
}

static void cell_set(const struct kind *k, u8 *map, u32 i, u32 v)
{
	if (k->cell == 1) {
		map[i] = (u8)v;
	} else {
		map[i * 2] = (u8)v;
		map[i * 2 + 1] = (u8)(v >> 8);
	}
}

/* First color of the palette of a cell. */
static const unsigned int *cell_palette(const struct kind *k,
					const unsigned int *colors, u32 cell)
{
	if (k->palettes == 1)
		return colors;
	return colors +
	       ((cell & PALETTE) >> PALETTE_SHIFT) * (k->colors == 4 ? 4 : 16);
}

int SolarRenderTileMap(unsigned int *TheMapBits, int TheWidth, int TheHeight,
		       int DisplayAtX, int DisplayAtY, const void *TileMap,
		       unsigned int Columns, unsigned int Rows,
		       const unsigned char *PixelMap,
		       const unsigned int *PCPalette, unsigned int GFXType,
		       unsigned int Extra)
{
	struct kind k;

	if (!TileMap || !kind_of(GFXType, &k))
		return 0;
	Extra &= ~(u32)(SC_SPRITE | SC_2BPP_GFX | SC_TILE_16 | SC_TILE_32 |
			SC_TILE_64);
	if (GFXType == SC_2BPP)
		Extra |= SC_2BPP_GFX;
	for (u32 i = 0; i < Columns * Rows; i++) {
		u32 cell = cell_get(&k, TileMap, i);

		if (k.palettes == 1)
			cell &= ~PALETTE; /* 256 colors: a single palette */
		SolarRender8x8(TheMapBits, TheWidth, TheHeight,
			       DisplayAtX + (int)(i % Columns) * 8,
			       DisplayAtY + (int)(i / Columns) * 8, PixelMap,
			       PCPalette, cell, Extra);
	}
	return 1;
}

/* -------------------------------- mode 7 ------------------------------- */

#define PLANE 1024 /* side of the plane, in pixels */

/* The position registers have 13 bits, including the sign. */
static int signed13(int v)
{
	return (v & 0x1fff) - ((v & 0x1000) ? 0x2000 : 0);
}

/* The console keeps only 10 bits and the sign of scroll - center. */
static int clip10(int v)
{
	return (v & 0x3ff) - ((v & 0x2000) ? 0x400 : 0);
}

/*
 * Product with an element of the matrix, of which the console loses the 6 low
 * bits.
 */
static int product(int factor, int v)
{
	return (int)((u32)(factor * v) & ~63u);
}

/* Integer part of a position in 1/256 of a pixel, rounded down. */
static int whole(int v)
{
	return v >= 0 ? v / 256 : -((255 - v) / 256);
}

int SolarRenderMode7(unsigned int *TheMapBits, int TheWidth, int TheHeight,
		     int FirstLine, int NumLines, const SolarMode7 *Registers,
		     const void *TileMap, const unsigned char *PixelMap,
		     const unsigned int *PCPalette, unsigned int Extra)
{
	const SolarMode7 *r = Registers;
	const u8 *map = TileMap;
	int cx, cy, dx, dy;

	if (!TheMapBits || !r || !map || !PixelMap || !PCPalette ||
	    FirstLine < 0 || NumLines < 0)
		return 0;
	cx = signed13(r->CenterX);
	cy = signed13(r->CenterY);
	dx = clip10(signed13(r->ScrollX) - cx);
	dy = clip10(signed13(r->ScrollY) - cy);

	for (int y = FirstLine; y < TheHeight && y - FirstLine < NumLines;
	     y++) {
		/* line 0 is not displayed */
		int line = (r->Select & 2) ? 254 - y : y + 1;
		int px = product(r->A, dx) + product(r->B, dy) +
			 product(r->B, line) + cx * 256;
		int py = product(r->C, dx) + product(r->D, dy) +
			 product(r->D, line) + cy * 256;

		for (int x = 0; x < TheWidth && x < 256; x++) {
			int column = (r->Select & 1) ? 255 - x : x;
			int sx = whole(px + r->A * column),
			    sy = whole(py + r->C * column);
			int outside = sx < 0 || sx >= PLANE || sy < 0 ||
				      sy >= PLANE;
			u32 tile, color;

			if (outside && (r->Select & 0xc0) == 0x80)
				continue; /* nothing around the plane */
			sx &= PLANE - 1;
			sy &= PLANE - 1;
			tile = outside && (r->Select & 0xc0) == 0xc0 ?
				       0 :
				       map[sy / 8 * 128 + sx / 8];
			color = PixelMap[tile * PIXELS +
					 (u32)(sy % 8 * 8 + sx % 8)];
			if (color != 0 || (Extra & SC_OPAQUE))
				TheMapBits[(size_t)y * (size_t)TheWidth +
					   (size_t)x] = PCPalette[color];
		}
	}
	return 1;
}

/* ------------------------ from an image to the tiles ------------------- */

struct update {
	struct kind k;
	const unsigned int *bits; /* image, whose cell (0, 0) is at `bits` */
	size_t width;
	u32 columns, cells;
	u8 *map, *pixels;
	const unsigned int *colors;
	u32 count; /* existing tiles */
	const u8 *reserved; /* tiles not to be touched, or NULL */
	u32 *users; /* number of final cells per tile */
};

static u32 flipped(u32 i, u32 flips)
{
	return i ^ (flips & FLIP_X ? 7 : 0) ^ (flips & FLIP_Y ? 0x38 : 0);
}

/*
 * Translate cell i of the image with the palette of `cell`, in screen
 * orientation. Index 0 is transparent: it stands for the background color,
 * colors[0]. The pixel of `old`, if it has the right color, is kept as is: two
 * indices may have the same color. Return 0 if a color is missing from the
 * palette.
 */
static int read_cell(const struct update *s, u32 i, u32 cell, const u8 *old,
		     u8 *out)
{
	const unsigned int *pal = cell_palette(&s->k, s->colors, cell);
	const unsigned int *at =
		s->bits + i / s->columns * 8 * s->width + i % s->columns * 8;

	for (u32 p = 0; p < PIXELS; p++) {
		u32 want = at[p / 8 * s->width + p % 8] & 0xffffff, c = 0;

		if (old) {
			c = old[flipped(p, cell)];
			if (((c ? pal[c] : s->colors[0]) & 0xffffff) == want) {
				out[p] = (u8)c;
				continue;
			}
		}
		for (c = 0; c < s->k.colors; c++)
			if (((c ? pal[c] : s->colors[0]) & 0xffffff) == want)
				break;
		if (c == s->k.colors)
			return 0;
		out[p] = (u8)c;
	}
	return 1;
}

/* Is tile t, flipped according to flips, equal to want? */
static int same_tile(const struct update *s, u32 t, u32 flips, const u8 *want)
{
	const u8 *tile = s->pixels + t * PIXELS;

	for (u32 p = 0; p < PIXELS; p++)
		if (tile[flipped(p, flips)] != want[p])
			return 0;
	return 1;
}

static int is_free(const struct update *s, u32 t)
{
	return t < s->count && !s->users[t] && !(s->reserved && s->reserved[t]);
}

/*
 * Look for `want` among the final tiles; add its flips to *cell.
 */
static int reuse_tile(const struct update *s, const u8 *want, u32 *cell)
{
	u32 modes = s->k.cell == 1 ? 1 : 4;

	for (u32 t = 0; t < s->count; t++)
		for (u32 m = 0; !is_free(s, t) && m < modes; m++)
			if (same_tile(s, t, m * FLIP_X, want)) {
				*cell = (*cell & ~(FLIP_X | FLIP_Y |
						   (s->k.tiles - 1))) |
					m * FLIP_X | t;
				return 1;
			}
	return 0;
}

/* Write `want` to a free tile: preferably the one of the cell. */
static int store_tile(const struct update *s, const u8 *want, u32 *cell)
{
	u32 t = *cell & (s->k.tiles - 1);

	if (!is_free(s, t)) {
		for (t = 0; t < s->count && !is_free(s, t); t++)
			;
		if (t == s->count)
			return 0;
	}
	*cell = (*cell & ~(s->k.tiles - 1)) | t;
	for (u32 p = 0; p < PIXELS; p++)
		s->pixels[t * PIXELS + flipped(p, *cell)] = want[p];
	return 1;
}

/* Does cell i already look right? */
static int unchanged(const struct update *s, u32 i)
{
	u32 cell = cell_get(&s->k, s->map, i);
	const u8 *tile = s->pixels + (cell & (s->k.tiles - 1)) * PIXELS;
	u8 want[PIXELS];

	if ((cell & (s->k.tiles - 1)) >= s->count)
		return 1; /* tile unknown to the caller */
	if (s->k.cell == 1)
		cell = 0;
	if (!read_cell(s, i, cell, tile, want))
		return 0;
	for (u32 p = 0; p < PIXELS; p++)
		if (tile[flipped(p, cell)] != want[p])
			return 0;
	return 1;
}

static int update_cell(const struct update *s, u32 i)
{
	u32 cell = cell_get(&s->k, s->map, i),
	    own = (cell & PALETTE) >> PALETTE_SHIFT;
	u8 want[PIXELS];
	int found = 0;

	if (s->k.palettes == 1) {
		found = read_cell(s, i, 0, NULL, want);
	} else {
		/* its own palette first */
		for (u32 n = 0; n < s->k.palettes && !found; n++) {
			cell = (cell & ~PALETTE) | (own ^ n) << PALETTE_SHIFT;
			found = read_cell(s, i, cell, NULL, want);
		}
	}
	if (!found ||
	    !(reuse_tile(s, want, &cell) || store_tile(s, want, &cell)))
		return 0;
	s->users[cell & (s->k.tiles - 1)]++;
	cell_set(&s->k, s->map, i, cell);
	return 1;
}

unsigned int SolarUpdateTileMap(const unsigned int *TheMapBits, int TheWidth,
				int TheHeight, int DisplayAtX, int DisplayAtY,
				void *TileMap, unsigned int Columns,
				unsigned int Rows, unsigned char *PixelMap,
				const unsigned int *PCPalette,
				unsigned int GFXType, unsigned int NumTiles,
				const unsigned char *Reserved)
{
	struct update s;
	u8 *todo;
	u32 failed = 0;

	if (!TheMapBits || !TileMap || !PixelMap || !PCPalette ||
	    !kind_of(GFXType, &s.k) || DisplayAtX < 0 || DisplayAtY < 0 ||
	    TheWidth <= 0 || TheHeight <= 0 || Columns == 0 ||
	    Columns > ((u32)TheWidth - sc_min((u32)DisplayAtX, (u32)TheWidth)) /
			      8 ||
	    Rows > ((u32)TheHeight - sc_min((u32)DisplayAtY, (u32)TheHeight)) /
			    8 ||
	    NumTiles > s.k.tiles)
		return SC_NIL;

	s.width = (size_t)TheWidth;
	s.bits = TheMapBits + (size_t)DisplayAtY * s.width + (size_t)DisplayAtX;
	s.columns = Columns;
	s.cells = Columns * Rows;
	s.map = TileMap;
	s.pixels = PixelMap;
	s.colors = PCPalette;
	s.count = NumTiles;
	s.reserved = Reserved;
	s.users = calloc(s.k.tiles, sizeof(*s.users));
	todo = calloc((size_t)s.cells + 1, 1);
	if (!s.users || !todo) {
		free(s.users);
		free(todo);
		return SC_NIL;
	}
	/*
	 * Unchanged cells keep their tile; the others share what is left.
	 */
	for (u32 i = 0; i < s.cells; i++) {
		if (unchanged(&s, i))
			s.users[cell_get(&s.k, s.map, i) & (s.k.tiles - 1)]++;
		else
			todo[i] = 1;
	}
	for (u32 i = 0; i < s.cells; i++)
		if (todo[i] && !update_cell(&s, i))
			failed++;
	free(s.users);
	free(todo);
	return failed;
}
