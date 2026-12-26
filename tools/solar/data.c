/*
 * data.c - see data.h.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"

#define PIXELS 64u /* per tile */

/* ------------------------------- in the ROM --------------------------- */

u32 data_unpack(const struct game *g, const struct item *i, u8 *out, u32 room,
		u32 *end)
{
	const struct look *l = &i->look;
	u32 size;

	*end = i->address;
	if (l->format == FORMAT_RAW) {
		if (l->size > room || l->size > g->rom.size - i->address)
			return 0;
		memcpy(out, g->rom.data + i->address, l->size);
		*end = i->address + l->size;
		return l->size;
	}
	if (l->size && l->size < room)
		room = l->size; /* this format has no end mark */
	size = SolarDecompress(out, i->address, room, l->format, l->format2,
			       end);
	return size <= room && *end > i->address && *end <= g->rom.size ? size :
									  0;
}

u32 data_pack(const struct item *i, const u8 *data, u32 size, u8 *out, u32 room)
{
	u32 n = size;

	if (i->look.format == FORMAT_RAW) {
		if (size <= room)
			memcpy(out, data, size);
	} else {
		n = SolarRecompress(data, out, size, room, i->look.format,
				    i->look.format2 | SC_SMALLEST);
	}
	return n <= room ? n : 0;
}

u32 data_tile_size(const struct item *i)
{
	return 8 * i->look.bpp;
}

static const char *find_problem(const struct item *i)
{
	if (i->size == 0)
		return i->look.format == FORMAT_RAW ?
			       "goes past the end of the ROM" :
			       "cannot be decompressed in this format";
	if (i->look.kind == KIND_TILES && i->size < data_tile_size(i))
		return "is too small to hold a tile";
	return NULL;
}

u32 data_read_all(struct game *g)
{
	u32 errors = 0;

	for (u32 n = 0; n < g->num_items; n++) {
		struct item *i = &g->items[n];
		u32 room = i->look.size ? i->look.size : BLOCK_MAX;
		const char *problem;
		u8 *data;

		if (room > g->rom.size)
			room = g->rom.size;
		data = get_memory(room);
		i->size = data_unpack(g, i, data, room, &i->end);
		i->data = get_memory(i->size);
		memcpy(i->data, data, i->size);
		i->original = get_memory(i->size);
		memcpy(i->original, data, i->size);
		i->original_size = i->size;
		free(data);
		problem = find_problem(i);
		if (problem) {
			fprintf(stderr, "%s: \"%s\", at 0x%06X, %s\n",
				toml_place(&g->toml, i->line), i->name,
				i->address, problem);
			errors++;
		}
	}
	return errors;
}

/* ------------------------------- in a file ---------------------------- */

char *data_file_name(const struct item *i, const char *folder)
{
	return make_text("%s/%s.%s", folder, i->name,
			 i->look.kind == KIND_TILES ? "png" : "bin");
}

static u32 get_colors(const struct game *g, const struct item *i, u32 *colors)
{
	const struct look *l = &i->look;
	u32 count = 1u << l->bpp;

	for (u32 n = 0; n < count; n++) {
		const u8 *p;

		if (!l->palette) {
			colors[n] = 0x010101 * (n * 255 / (count - 1));
			continue;
		}
		p = palette_colors(g, l->palette, l->number) +
		    2 * (l->first_color + n);
		colors[n] = SolarSNEStoPCRGB(p[0] | (u32)p[1] << 8);
	}
	return count;
}

/*
 * Moves the tiles from the order of the data to that of the sheet, or back. A
 * last group that is not complete keeps its order.
 */
static void arrange(const struct look *l, u8 *pixels, u32 tiles, int to_sheet)
{
	u32 count = l->order ? l->order->count : 0;
	u8 *group = get_memory(count * (size_t)PIXELS);

	for (u32 first = 0; count && tiles - first >= count; first += count) {
		u8 *p = pixels + first * (size_t)PIXELS;

		memcpy(group, p, count * (size_t)PIXELS);
		for (u32 n = 0; n < count; n++) {
			u32 tile = l->order->items[n].number,
			    from = to_sheet ? tile : n,
			    to = to_sheet ? n : tile;

			memcpy(p + to * (size_t)PIXELS,
			       group + from * (size_t)PIXELS, PIXELS);
		}
	}
	free(group);
}

static void save_tiles(const struct game *g, const struct item *i,
		       const char *name)
{
	u32 colors[256], count = get_colors(g, i, colors),
			 tiles = i->size / data_tile_size(i);
	u8 *pixels = get_memory(tiles * (size_t)PIXELS);

	SolarCreatePixelMap(i->data, pixels, tiles, i->look.bpp);
	arrange(&i->look, pixels, tiles, 1);
	if (!SolarSaveTiles(name, pixels, tiles, i->look.columns, colors, count,
			    0))
		fail("cannot write %s", name);
	free(pixels);
}

void data_save(const struct game *g, const struct item *i, const char *name)
{
	if (i->look.kind == KIND_TILES)
		save_tiles(g, i, name);
	else if (!save_file(name, i->data, i->size))
		fail("cannot write %s", name);
}

/* Does the picture still have the palette it was written with? */
static int same_palette(const char *name, const u32 *colors, u32 count)
{
	u32 width, height, found[256], n = 0;
	u8 *image = SolarLoadPNG(name, &width, &height, found, &n);

	SolarFreeImage(image);
	return image && n >= count &&
	       memcmp(found, colors, count * sizeof(*colors)) == 0;
}

/*
 * When the editor changed the palette, a pixel whose color appears twice in it
 * has lost its number: it keeps the former one if the color is the same.
 */
static void keep_numbers(const u8 *old, u8 *pixels, size_t n, const u32 *colors)
{
	for (size_t i = 0; i < n; i++)
		if (colors[old[i]] == colors[pixels[i]])
			pixels[i] = old[i];
}

static const char *check_width(const struct item *i, const char *name,
			       u32 tiles)
{
	u32 width = 0, height = 0;
	u32 *image = SolarLoadPNG24(name, &width, &height);

	SolarFreeImage(image);
	if (!image)
		return "is not a PNG picture that can be read";
	if (width != 8 * i->look.columns ||
	    height != ((tiles - 1) / i->look.columns + 1) * 8)
		return "does not have its original size any more";
	return NULL;
}

static u8 *load_tiles(const struct game *g, const struct item *i,
		      const char *name)
{
	u32 colors[256], count = get_colors(g, i, colors),
			 tiles = i->size / data_tile_size(i);
	size_t n = tiles * (size_t)PIXELS;
	u8 *old, *pixels, *data;
	const char *problem = check_width(i, name, tiles);

	if (problem) {
		fprintf(stderr, "%s %s\n", name, problem);
		return NULL;
	}
	pixels = get_memory(n);
	if (SolarLoadTiles(name, pixels, tiles, colors, count) != tiles) {
		fprintf(stderr, "%s has colors that are not in its palette\n",
			name);
		free(pixels);
		return NULL;
	}
	arrange(&i->look, pixels, tiles, 0);
	old = get_memory(n);
	SolarCreatePixelMap(i->data, old, tiles, i->look.bpp);
	if (!same_palette(name, colors, count))
		keep_numbers(old, pixels, n, colors);
	/* what follows the last whole tile is kept */
	data = get_memory(i->size);
	memcpy(data, i->data, i->size);
	SolarCreateBppMap(pixels, data, tiles, i->look.bpp);
	free(old);
	free(pixels);
	return data;
}

u8 *data_load(const struct game *g, const struct item *i, const char *name,
	      u32 *size)
{
	u8 *data;

	if (i->look.kind == KIND_TILES) {
		*size = i->size;
		return load_tiles(g, i, name);
	}
	data = load_file(name, size);
	if (!data) {
		fprintf(stderr, "cannot read %s\n", name);
	} else if (*size == 0 || *size > BLOCK_MAX ||
		   (i->look.size && *size != i->size)) {
		fprintf(stderr,
			"%s: the size is wrong; it was %u bytes, and %s\n",
			name, i->size,
			i->look.size ? "this data keeps its size" :
				       "a block holds 65536 at most");
		free(data);
		data = NULL;
	}
	return data;
}
