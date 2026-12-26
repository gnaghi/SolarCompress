/*
 * sc_png.c - PNG images. The stb functions do not keep the color numbers:
 * indexed files are therefore read and written here, stb doing only the
 * compression.
 */
#include <stdlib.h>
#include <string.h>

#include "graphics/sc_stb.h"
#include "rom/sc_buffer.h"

#define PIXELS 64u /* per tile */
#define COLORS 256u
#define SIDE_MAX 0x8000u
#define AREA_MAX 0x10000000u
#define HEADER 13u /* bytes of IHDR */
#define INDEXED 3u /* color type */

static const u8 signature[] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n' };

static int valid_size(u32 width, u32 height)
{
	return width != 0 && height != 0 && width <= SIDE_MAX &&
	       height <= SIDE_MAX && width <= AREA_MAX / height;
}

/* ------------------------------- writing ------------------------------- */

static void put32(u8 *p, u32 v)
{
	p[0] = (u8)(v >> 24);
	p[1] = (u8)(v >> 16);
	p[2] = (u8)(v >> 8);
	p[3] = (u8)v;
}

static void add_chunk(struct sc_buffer *b, const char *name, const u8 *data,
		      u32 size)
{
	u8 word[4];
	u32 start;

	put32(word, size);
	sc_buf_append(b, word, 4);
	start = b->size;
	sc_buf_append(b, (const u8 *)name, 4);
	sc_buf_append(b, data, size);
	if (!b->ok)
		return;
	put32(word, sc_crc32(b->data + start, size + 4));
	sc_buf_append(b, word, 4);
}

static int save_and_free(struct sc_buffer *b, const char *name)
{
	int ok = b->ok && sc_buf_save(b, name);

	free(b->data);
	return ok;
}

int SolarSavePNG(const char *FileName, const unsigned char *Pixels,
		 unsigned int Width, unsigned int Height,
		 const unsigned int *Palette, unsigned int NumColors,
		 unsigned int Flags)
{
	static const u8 transparent[] = { 0 };
	struct sc_buffer b = { NULL, 0, 0, 1 };
	u8 header[HEADER] = { 0 }, colors[COLORS * 3], *lines, *packed;
	u32 size = 0;

	if (!FileName || !Pixels || !Palette || !valid_size(Width, Height) ||
	    NumColors == 0 || NumColors > COLORS)
		return 0;
	/* Each row starts with the number of its filter: 0, none. */
	lines = calloc(Height, (size_t)Width + 1);
	if (!lines)
		return 0;
	for (u32 y = 0; y < Height; y++)
		memcpy(lines + (size_t)y * (Width + 1) + 1,
		       Pixels + (size_t)y * Width, Width);
	for (size_t i = 0; i < (size_t)Width * Height; i++) {
		if (Pixels[i] >= NumColors) {
			free(lines);
			return 0;
		}
	}
	packed = sc_deflate(lines, (Width + 1) * Height, &size);
	free(lines);
	if (!packed)
		return 0;

	put32(header, Width);
	put32(header + 4, Height);
	header[8] = 8; /* bits per pixel */
	header[9] = INDEXED;
	for (u32 i = 0; i < NumColors; i++) {
		colors[3 * i] = (u8)(Palette[i] >> 16);
		colors[3 * i + 1] = (u8)(Palette[i] >> 8);
		colors[3 * i + 2] = (u8)Palette[i];
	}
	sc_buf_append(&b, signature, sizeof(signature));
	add_chunk(&b, "IHDR", header, HEADER);
	add_chunk(&b, "PLTE", colors, NumColors * 3);
	if (Flags & SC_PNG_TRANSPARENT)
		add_chunk(&b, "tRNS", transparent, 1);
	add_chunk(&b, "IDAT", packed, size);
	add_chunk(&b, "IEND", NULL, 0);
	free(packed);
	return save_and_free(&b, FileName);
}

int SolarSavePNG24(const char *FileName, const unsigned int *TheMapBits,
		   unsigned int Width, unsigned int Height)
{
	struct sc_buffer b = { NULL, 0, 0, 1 };
	u8 *rgb;

	if (!FileName || !TheMapBits || !valid_size(Width, Height))
		return 0;
	rgb = malloc((size_t)Width * Height * 3);
	if (!rgb)
		return 0;
	for (size_t i = 0; i < (size_t)Width * Height; i++) {
		rgb[3 * i] = (u8)(TheMapBits[i] >> 16);
		rgb[3 * i + 1] = (u8)(TheMapBits[i] >> 8);
		rgb[3 * i + 2] = (u8)TheMapBits[i];
	}
	b.data = sc_png_from_rgb(rgb, Width, Height, &b.size);
	free(rgb);
	b.ok = b.data != NULL;
	return save_and_free(&b, FileName);
}

/* -------------------------------- reading ------------------------------ */

struct image {
	u32 width, height, depth;
	u32 colors[COLORS], num_colors;
	u8 opacity[COLORS];
	u8 *pixels;
};

static u32 get32(const u8 *p)
{
	return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}

static int read_header(struct image *m, const u8 *p, u32 size)
{
	if (size != HEADER)
		return 0;
	m->width = get32(p);
	m->height = get32(p + 4);
	m->depth = p[8];
	return valid_size(m->width, m->height) && p[9] == INDEXED &&
	       (m->depth == 1 || m->depth == 2 || m->depth == 4 ||
		m->depth == 8) &&
	       p[10] == 0 && p[11] == 0 && p[12] == 0;
}

/* Read the chunks of the file; compressed pixels are appended to `packed`. */
static int read_chunks(struct image *m, const struct sc_buffer *file,
		       struct sc_buffer *packed)
{
	u32 at = sizeof(signature);

	memset(m->opacity, 0xff, sizeof(m->opacity));
	if (file->size < at || memcmp(file->data, signature, at) != 0)
		return 0;
	while (file->size - at >= 12) {
		const u8 *p = file->data + at;
		u32 size = get32(p);

		if (size > file->size - at - 12 ||
		    sc_crc32(p + 4, size + 4) != get32(p + 8 + size))
			return 0;
		if (at == sizeof(signature)) {
			if (memcmp(p + 4, "IHDR", 4) != 0 ||
			    !read_header(m, p + 8, size))
				return 0;
		} else if (memcmp(p + 4, "PLTE", 4) == 0) {
			m->num_colors = sc_min(size / 3, COLORS);
			for (u32 i = 0; i < m->num_colors; i++)
				m->colors[i] = get32(p + 7 + 3 * i) & 0xffffff;
		} else if (memcmp(p + 4, "tRNS", 4) == 0) {
			memcpy(m->opacity, p + 8, sc_min(size, COLORS));
		} else if (memcmp(p + 4, "IDAT", 4) == 0) {
			sc_buf_append(packed, p + 8, size);
		} else if (memcmp(p + 4, "IEND", 4) == 0) {
			return packed->ok && packed->size != 0 &&
			       m->num_colors != 0;
		}
		at += size + 12;
	}
	return 0;
}

static u8 paeth(int left, int up, int corner)
{
	int guess = left + up - corner, a = abs(guess - left),
	    b = abs(guess - up), c = abs(guess - corner);

	return (u8)(a <= b && a <= c ? left : b <= c ? up : corner);
}

/* Undo the filter of a row; `above` is the previous one, already processed. */
static int unfilter(u8 *line, const u8 *above, u32 n, u32 filter)
{
	for (u32 i = 0; i < n; i++) {
		u8 left = i ? line[i - 1] : 0, up = above ? above[i] : 0,
		   corner = i && above ? above[i - 1] : 0;

		switch (filter) {
		case 0:
			return 1;
		case 1:
			line[i] = (u8)(line[i] + left);
			break;
		case 2:
			line[i] = (u8)(line[i] + up);
			break;
		case 3:
			line[i] = (u8)(line[i] + (left + up) / 2);
			break;
		case 4:
			line[i] = (u8)(line[i] + paeth(left, up, corner));
			break;
		default:
			return 0;
		}
	}
	return 1;
}

static int unpack(struct image *m, const struct sc_buffer *packed)
{
	u32 n = (m->width * m->depth + 7) / 8, size = (n + 1) * m->height;
	u8 *lines = malloc(size);
	int ok;

	m->pixels = malloc((size_t)m->width * m->height);
	ok = lines && m->pixels &&
	     sc_inflate(packed->data, packed->size, lines, size, SC_WRAP_ZLIB);
	for (u32 y = 0; ok && y < m->height; y++) {
		u8 *line = lines + (size_t)y * (n + 1) + 1;

		ok = unfilter(line, y ? line - (n + 1) : NULL, n, line[-1]);
		for (u32 x = 0; ok && x < m->width; x++) {
			u32 bit = x * m->depth;

			m->pixels[(size_t)y * m->width + x] =
				(u8)(line[bit / 8] >> (8 - m->depth - bit % 8) &
				     ((1u << m->depth) - 1));
		}
	}
	free(lines);
	if (ok)
		return 1;
	free(m->pixels);
	m->pixels = NULL;
	return 0;
}

/* m->pixels must be freed if the result is not 0. */
static int load_indexed(struct image *m, const struct sc_buffer *file)
{
	struct sc_buffer packed = { NULL, 0, 0, 1 };
	int ok;

	memset(m, 0, sizeof(*m));
	ok = read_chunks(m, file, &packed) && unpack(m, &packed);
	free(packed.data);
	return ok;
}

unsigned char *SolarLoadPNG(const char *FileName, unsigned int *Width,
			    unsigned int *Height, unsigned int *Palette,
			    unsigned int *NumColors)
{
	struct sc_buffer file;
	struct image m;
	int ok;

	if (!FileName || !Width || !Height || !sc_buf_load(&file, FileName))
		return NULL;
	ok = load_indexed(&m, &file);
	free(file.data);
	if (!ok)
		return NULL;
	*Width = m.width;
	*Height = m.height;
	if (Palette)
		memcpy(Palette, m.colors, sizeof(m.colors));
	if (NumColors)
		*NumColors = m.num_colors;
	return m.pixels;
}

/* Red, green, blue, opacity bytes; to be released with free. */
static u8 *load_rgba(const struct sc_buffer *file, u32 *width, u32 *height)
{
	/* Dimensions first: an oversized image is not decoded. */
	if (file->size < 24 ||
	    !valid_size(get32(file->data + 16), get32(file->data + 20)))
		return NULL;
	return sc_png_rgba(file->data, file->size, width, height);
}

unsigned int *SolarLoadPNG24(const char *FileName, unsigned int *Width,
			     unsigned int *Height)
{
	struct sc_buffer file;
	u32 width, height, *out = NULL;
	u8 *rgba;

	if (!FileName || !Width || !Height || !sc_buf_load(&file, FileName))
		return NULL;
	rgba = load_rgba(&file, &width, &height);
	free(file.data);
	if (rgba)
		out = malloc((size_t)width * height * sizeof(*out));
	if (out) {
		for (size_t i = 0; i < (size_t)width * height; i++)
			out[i] = get32(rgba + 4 * i) >> 8;
		*Width = width;
		*Height = height;
	}
	free(rgba);
	return out;
}

void SolarFreeImage(void *Image)
{
	free(Image);
}

/* -------------------------------- tiles -------------------------------- */

int SolarSaveTiles(const char *FileName, const unsigned char *PixelMap,
		   unsigned int NumTiles, unsigned int Columns,
		   const unsigned int *Palette, unsigned int NumColors,
		   unsigned int Flags)
{
	u32 rows, width;
	u8 *image;
	int ok;

	if (!PixelMap || NumTiles == 0 || Columns == 0 ||
	    Columns > SIDE_MAX / 8)
		return 0;
	rows = (NumTiles - 1) / Columns + 1;
	width = Columns * 8;
	if (rows > SIDE_MAX / 8 || !valid_size(width, rows * 8))
		return 0;
	image = calloc((size_t)width * rows, 8);
	if (!image)
		return 0;
	for (u32 t = 0; t < NumTiles; t++)
		for (u32 y = 0; y < 8; y++)
			memcpy(image + (size_t)(t / Columns * 8 + y) * width +
				       t % Columns * 8,
			       PixelMap + (size_t)t * PIXELS + y * 8, 8);
	ok = SolarSavePNG(FileName, image, width, rows * 8, Palette, NumColors,
			  Flags);
	free(image);
	return ok;
}

/* Number of the color in the palette, or SC_NIL. */
static u32 find_color(const u32 *palette, u32 count, u32 color)
{
	for (u32 i = 0; i < count; i++)
		if ((palette[i] & 0xffffff) == color)
			return i;
	return SC_NIL;
}

/* Replace the numbers of the file with those of the caller's palette. */
static int renumber(struct image *m, const u32 *palette, u32 count)
{
	u32 number[COLORS];

	for (u32 i = 0; i < COLORS; i++) {
		if (i < count && i < m->num_colors &&
		    m->colors[i] == (palette[i] & 0xffffff))
			number[i] = i;
		else if (m->opacity[i] < 0x80)
			number[i] = 0;
		else
			number[i] = i < m->num_colors ?
					    find_color(palette, count,
						       m->colors[i]) :
					    SC_NIL;
	}
	for (size_t i = 0; i < (size_t)m->width * m->height; i++) {
		if (number[m->pixels[i]] == SC_NIL)
			return 0;
		m->pixels[i] = (u8)number[m->pixels[i]];
	}
	return 1;
}

/* Same result from an image that has no palette. */
static int match_colors(struct image *m, const struct sc_buffer *file,
			const u32 *palette, u32 count)
{
	u8 *rgba = load_rgba(file, &m->width, &m->height);
	u32 color = SC_NIL, number = 0;
	size_t n;

	if (!rgba)
		return 0;
	n = (size_t)m->width * m->height;
	m->pixels = malloc(n);
	for (size_t i = 0; m->pixels && i < n; i++) {
		if (rgba[4 * i + 3] < 0x80) {
			m->pixels[i] = 0;
			continue;
		}
		if (get32(rgba + 4 * i) >> 8 != color) {
			color = get32(rgba + 4 * i) >> 8;
			number = find_color(palette, count, color);
		}
		if (number == SC_NIL) {
			free(m->pixels);
			m->pixels = NULL;
			break;
		}
		m->pixels[i] = (u8)number;
	}
	free(rgba);
	return m->pixels != NULL;
}

unsigned int SolarLoadTiles(const char *FileName, unsigned char *PixelMap,
			    unsigned int NumTiles, const unsigned int *Palette,
			    unsigned int NumColors)
{
	struct sc_buffer file;
	struct image m;
	u32 columns, count = 0;
	int ok;

	if (!FileName || !PixelMap || !Palette || NumColors == 0 ||
	    NumColors > COLORS || !sc_buf_load(&file, FileName))
		return 0;
	if (load_indexed(&m, &file))
		ok = renumber(&m, Palette, NumColors);
	else
		ok = match_colors(&m, &file, Palette, NumColors);
	free(file.data);
	if (ok && m.width % 8 == 0 && m.height % 8 == 0) {
		columns = m.width / 8;
		count = sc_min(NumTiles, columns * (m.height / 8));
		for (u32 i = 0; i < count * 8; i++)
			memcpy(PixelMap + (size_t)i * 8,
			       m.pixels +
				       (size_t)(i / 8 / columns * 8 + i % 8) *
					       m.width +
				       i / 8 % columns * 8,
			       8);
	}
	free(m.pixels);
	return count;
}
