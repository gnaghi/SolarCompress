/*
 * example.c - see example.h.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define BMP_HEADER 54u

void fail(const char *format, ...)
{
	va_list args;

	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
	fputc('\n', stderr);
	exit(EXIT_FAILURE);
}

static void *allocate(size_t count, size_t size)
{
	void *p = calloc(count, size);

	if (!p)
		fail("not enough memory");
	return p;
}

/*
 * The library could load the file itself (SC_CREATEARRAY), but it would free
 * the array as soon as something else is opened.
 */
const u8 *open_rom(const char *name, const char *title, unsigned int size)
{
	u8 *rom = allocate(size, 1);
	FILE *f = fopen(name, "rb");

	if (!f)
		fail("cannot read %s", name);
	if (fread(rom, 1, size, f) != size || fgetc(f) != EOF)
		fail("%s: expected %s, %u bytes without a copier header", name,
		     title, size);
	fclose(f);
	if (!SolarOpenRAMFile(rom, SC_READONLY, size))
		fail("cannot open the ROM in memory");
	return rom;
}

unsigned int get16(const u8 *p)
{
	return p[0] | (unsigned int)p[1] << 8;
}

unsigned int get24(const u8 *p)
{
	return get16(p) | (unsigned int)p[2] << 16;
}

unsigned int unpack(u8 *out, unsigned int address, unsigned int format,
		    unsigned int format2)
{
	unsigned int size =
		SolarDecompress(out, address, BLOCK_MAX, format, format2, NULL);

	if (size == 0 || size > BLOCK_MAX)
		fail("no block of format %u at 0x%06X", format, address);
	return size;
}

struct picture new_picture(unsigned int width, unsigned int height,
			   unsigned int color)
{
	struct picture p = { width, height, NULL };

	p.pixels = allocate((size_t)width * height, sizeof(*p.pixels));
	for (size_t i = 0; i < (size_t)width * height; i++)
		p.pixels[i] = color;
	return p;
}

static void put32(u8 *p, unsigned int v)
{
	for (unsigned int i = 0; i < 4; i++)
		p[i] = (u8)(v >> 8 * i);
}

void save_picture(struct picture *p, const char *name)
{
	unsigned int line = (3 * p->width + 3) / 4 * 4;
	u8 header[BMP_HEADER] = { 'B', 'M' };
	u8 *row = allocate(line, 1);
	FILE *f = fopen(name, "wb");
	int ok;

	put32(header + 2, BMP_HEADER + line * p->height);
	put32(header + 10, BMP_HEADER);
	put32(header + 14, 40);
	put32(header + 18, p->width);
	put32(header + 22, p->height);
	put32(header + 26, 1 | 24u << 16); /* one plane, 24 bits */
	ok = f && fwrite(header, sizeof(header), 1, f) == 1;
	for (unsigned int y = p->height; ok && y-- > 0;) {
		for (unsigned int x = 0; x < p->width; x++) {
			unsigned int c = p->pixels[(size_t)y * p->width + x];

			row[3 * x] = (u8)c;
			row[3 * x + 1] = (u8)(c >> 8);
			row[3 * x + 2] = (u8)(c >> 16);
		}
		ok = fwrite(row, line, 1, f) == 1;
	}
	if (f)
		ok = fclose(f) == 0 && ok;
	if (!ok)
		fail("cannot write %s", name);
	printf("%s: %u x %u pixels\n", name, p->width, p->height);
	free(row);
	free(p->pixels);
	p->pixels = NULL;
}

void read_colors(unsigned int *palette, const u8 *source, unsigned int count)
{
	for (unsigned int i = 0; i < count; i++)
		palette[i] = SolarSNEStoPCRGB(get16(source + 2 * i));
}

struct layer new_layer(unsigned int columns, unsigned int rows)
{
	struct layer l = { columns, rows, NULL };

	l.cells = allocate((size_t)columns * rows, 2);
	return l;
}

void set_cell(struct layer *l, unsigned int x, unsigned int y,
	      unsigned int cell)
{
	u8 *p = l->cells + 2 * ((size_t)y * l->columns + x);

	p[0] = (u8)cell;
	p[1] = (u8)(cell >> 8);
}

void draw_layer(struct picture *p, const struct layer *l, const u8 *pixel_map,
		const unsigned int *palette, unsigned int priority)
{
	SolarRenderTileMap(p->pixels, (int)p->width, (int)p->height, 0, 0,
			   l->cells, l->columns, l->rows, pixel_map, palette,
			   SC_4BPP, priority);
}
