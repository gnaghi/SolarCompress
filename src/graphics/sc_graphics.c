/*
 * sc_graphics.c - tile and color conversions, rendering.
 */
#include <string.h>

#include "sc_internal.h"

/* Position of the byte of bitplane `plane`, row y, in a planar tile. */
static u32 plane_offset(u32 bpp, u32 plane, u32 y)
{
	if (plane == bpp - 1 && (bpp & 1))
		return 8 * plane + y; /* last bitplane, on its own */
	return plane / 2 * 16 + y * 2 + (plane & 1);
}

/*
 * Position of the first cell of a tile row in the "pixel map", and shift of the
 * nibble used (SC_GFX_4BPP_PACKED).
 */
static size_t row_offset(u32 type, u32 tiles, u32 t, u32 y, u32 *shift)
{
	*shift = 0;
	if (type == SC_GFX_4BPP_SHEET)
		return (size_t)(y + (t >> 4) * 8) * 0x80 + (t & 0xf) * 8;
	if (type == SC_GFX_4BPP_PACKED) {
		u32 quarter = tiles / 4, part = quarter ? t / quarter : 0;

		t -= part * quarter;
		*shift = part >= 2 ? 4 : 0;
		return (size_t)(y + (t >> 4) * 8) * 0x100 + (t & 0xf) * 8 +
		       (part & 1) * 0x80;
	}
	return (size_t)t * 64 + y * 8;
}

/* 0 for an unknown type. */
static u32 planes_of(u32 type)
{
	if (type >= 1 && type <= 8)
		return type;
	return type == SC_GFX_4BPP_SHEET || type == SC_GFX_4BPP_PACKED ? 4 : 0;
}

int SolarCreatePixelMap(const void *Source, void *Destination,
			unsigned int NumTiles, unsigned int GFXType)
{
	const u8 *src = Source;
	u8 *dst = Destination;
	u32 bpp = planes_of(GFXType), tiles = NumTiles, shift;

	if (!src || !dst || src == dst)
		return 0;
	if (GFXType == SC_4BPP_GBA) {
		for (size_t i = 0; i < (size_t)tiles * 32; i++) {
			dst[i * 2] = src[i] & 0xf;
			dst[i * 2 + 1] = src[i] >> 4;
		}
		return 1;
	}
	if (GFXType == SC_MODE7_8BPP) {
		memcpy(dst, src, (size_t)tiles * 64);
		return 1;
	}
	if (bpp == 0)
		return 0;
	if (GFXType == SC_GFX_4BPP_PACKED)
		tiles &= ~3u;

	for (u32 t = 0; t < tiles; t++, src += bpp * 8) {
		for (u32 y = 0; y < 8; y++) {
			u8 *row =
				dst + row_offset(GFXType, tiles, t, y, &shift);
			for (u32 x = 0; x < 8; x++) {
				u32 v = 0;

				for (u32 p = 0; p < bpp; p++)
					v |= (u32)(src[plane_offset(bpp, p,
								    y)] >>
							   (7 - x) &
						   1)
					     << p;
				row[x] = (u8)(shift ? row[x] | v << shift : v);
			}
		}
	}
	return 1;
}

int SolarCreateBppMap(const void *Source, void *Destination,
		      unsigned int NumTiles, unsigned int GFXType)
{
	const u8 *src = Source;
	u8 *dst = Destination;
	u32 bpp = planes_of(GFXType), tiles = NumTiles, shift;

	if (!src || !dst || src == dst)
		return 0;
	if (GFXType == SC_4BPP_GBA) {
		for (size_t i = 0; i < (size_t)tiles * 32; i++)
			dst[i] = (u8)((src[i * 2] & 0xf) | src[i * 2 + 1] << 4);
		return 1;
	}
	if (GFXType == SC_MODE7_8BPP) {
		memcpy(dst, src, (size_t)tiles * 64);
		return 1;
	}
	if (bpp == 0)
		return 0;
	memset(dst, 0, (size_t)tiles * bpp * 8);
	if (GFXType == SC_GFX_4BPP_PACKED)
		tiles &= ~3u;

	for (u32 t = 0; t < tiles; t++, dst += bpp * 8) {
		for (u32 y = 0; y < 8; y++) {
			const u8 *row =
				src + row_offset(GFXType, tiles, t, y, &shift);
			for (u32 x = 0; x < 8; x++)
				for (u32 p = 0; p < bpp; p++)
					dst[plane_offset(bpp, p, y)] |=
						(u8)((row[x] >> (shift + p) & 1)
						     << (7 - x));
		}
	}
	return 1;
}

/* -------------------------------- colors ------------------------------- */

unsigned int SolarSNEStoPCRGB(unsigned int SNESColor)
{
	u32 c = SNESColor;
	u32 rgb = (c & 0x1f) << 19 | (c & 0x3e0) << 6 | (c >> 7 & 0xf8);

	if (!(c & SC_RGB_OLD)) /* the 3 high bits fill the low ones */
		rgb |= (c & 0x1c) << 14 | (c * 2 & 0x700) | (c >> 12 & 7);
	return rgb;
}

/* 5 bits -> 8 bits as above. */
static u32 expand5(u32 c)
{
	return (c & 0xf8) | c >> 5;
}

/* Representable value nearest to c. */
static u32 nearest5(u32 c)
{
	u32 low = expand5(c), high = low;

	if (low == c)
		return c;
	if (low < c)
		high = expand5(c + 8);
	else
		low = expand5(c - 8);
	return high - c <= c - low ? high : low;
}

unsigned int SolarPCtoSNESRGB(unsigned int PCColor)
{
	u32 r = PCColor >> 16 & 0xff, g = PCColor >> 8 & 0xff,
	    b = PCColor & 0xff;

	if (PCColor & SC_RGB_OLD) { /* plain rounding to a multiple of 8 */
		r = sc_min(r + 4, 0xff);
		g = sc_min(g + 4, 0xff);
		b = sc_min(b + 4, 0xff);
	} else {
		r = nearest5(r);
		g = nearest5(g);
		b = nearest5(b);
	}
	return r >> 3 | (g & 0xf8) << 2 | (b & 0xf8) << 7;
}

/* ------------------------------ rendering ----------------------------- */

static u32 half(u32 c)
{
	return c >> 1 & 0x7f7f7f;
}

static u32 blend(u32 back, u32 color, u32 flags, int translucent)
{
	u32 out = 0;

	if (!(flags & (SC_SCREEN_ADD | SC_SCREEN_SUB)) && !translucent)
		return color;
	if ((flags & (SC_SCREEN_ADD | SC_SCREEN_SUB)) && translucent)
		color = half(color);
	for (u32 s = 0; s < 24; s += 8) {
		u32 a = back >> s & 0xff, b = color >> s & 0xff, v;

		if (flags & SC_SCREEN_ADD)
			v = sc_min(a + b, 0xff);
		else if (flags & SC_SCREEN_SUB)
			v = a > b ? a - b : 0;
		else
			v = (a + b) >> 1;
		out |= v << s;
	}
	return out;
}

/* Effects applied afterwards; `opaque` selects the bit of each pair. */
static u32 tint(u32 c, u32 flags, int opaque)
{
	flags >>= opaque ? 1 : 0;
	if (flags & SC_INVERT_TRANSPARENT)
		c ^= 0xffffff;
	if (flags & SC_RED_TRANSPARENT)
		c |= 0xff0000;
	if (flags & SC_GREEN_TRANSPARENT)
		c |= 0x00ff00;
	if (flags & SC_BLUE_TRANSPARENT)
		c |= 0x0000ff;
	return c;
}

static int tile_size(u32 extra)
{
	if (extra & SC_TILE_16)
		return 16;
	if (extra & SC_TILE_32)
		return 32;
	return extra & SC_TILE_64 ? 64 : 8;
}

struct tile {
	u32 number, palette, priority;
	int translucent;
};

static struct tile read_tile(u32 map8, u32 extra)
{
	struct tile t = { map8 & 0x3ff, map8 >> 10 & 7, map8 >> 13 & 1,
			  (extra & SC_TRANSLUCENT) != 0 };

	if (extra & SC_SPRITE) {
		t.number = map8 & 0x1ff;
		t.palette = (map8 >> 9 & 7) + 8;
		t.priority = map8 >> 12 & 3;
		if (t.palette >= 12 && (extra & SC_SPRITE_TRANSLUCENT))
			t.translucent = 1;
	}
	return t;
}

/* Color displayed on top of `back`. */
static u32 render_pixel(u32 back, u32 index, const unsigned int *palette,
			u32 extra, int translucent)
{
	u32 color = palette[index];

	if (index == 0 && !(extra & SC_OPAQUE))
		return tint(back, extra, 0);
	if (extra & SC_HALF_COLOR)
		color = half(color);
	return tint(blend(back, color, extra, translucent), extra, 1);
}

int SolarRender8x8(unsigned int *TheMapBits, int TheWidth, int TheHeight,
		   int DisplayAtX, int DisplayAtY,
		   const unsigned char *PixelMap, const unsigned int *PCPalette,
		   unsigned int Map8Tile, unsigned int Extra)
{
	const int size = tile_size(Extra);
	const struct tile t = read_tile(Map8Tile, Extra);

	if (!TheMapBits || !PixelMap || !PCPalette)
		return 0;
	if (DisplayAtX <= -size || DisplayAtY <= -size ||
	    DisplayAtX >= TheWidth || DisplayAtY >= TheHeight)
		return 0;
	if (!(Extra & ((u32)SC_PRIORITY_0 << t.priority)))
		return 0;

	PixelMap += (size_t)t.number * 64;
	PCPalette += t.palette * ((Extra & SC_2BPP_GFX) ? 4 : 16);
	for (int i = 0; i < size * size; i++) {
		int x = i % size, y = i / size;
		int sx = (Map8Tile & 0x4000) ? size - 1 - x : x;
		int sy = (Map8Tile & 0x8000) ? size - 1 - y : y;
		unsigned int *out;

		x += DisplayAtX;
		y += DisplayAtY;
		if (x < 0 || x >= TheWidth || y < 0 || y >= TheHeight)
			continue;
		out = TheMapBits + (size_t)y * (size_t)TheWidth + x;
		/* Tiles are stored in rows of 16. */
		*out = render_pixel(*out,
				    PixelMap[(sy >> 3) * 0x400 + (sy & 7) * 8 +
					     (sx >> 3) * 0x40 + (sx & 7)],
				    PCPalette, Extra, t.translucent);
	}
	return 1;
}
