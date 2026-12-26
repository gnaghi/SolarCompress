/*
 * example.h - what the examples share: opening a ROM, reading numbers, drawing
 * 8x8 tiles, writing pictures.
 */
#ifndef EXAMPLE_H
#define EXAMPLE_H

#include <solar_compress.h>

#define BLOCK_MAX 0x10000u /* no format gives more than 64 KB */
#define TILE_PIXELS 64u

typedef unsigned char u8;

/* Prints a message and leaves the program. */
void fail(const char *format, ...);

/*
 * Loads a ROM without copier header in memory, opens it for the library, and
 * returns its bytes, which stay valid until the end of the program. A size other
 * than `size` ends the program: the addresses of the example would be wrong.
 */
const u8 *open_rom(const char *name, const char *title, unsigned int size);

unsigned int get16(const u8 *p);
unsigned int get24(const u8 *p);

/* SolarDecompress that ends the program on failure. */
unsigned int unpack(u8 *out, unsigned int address, unsigned int format,
		    unsigned int format2);

struct picture {
	unsigned int width, height;
	unsigned int *pixels; /* 0x00RRGGBB */
};

struct picture new_picture(unsigned int width, unsigned int height,
			   unsigned int color);
/* Writes a 24-bit BMP file and frees the pixels. */
void save_picture(struct picture *p, const char *name);

/* Converts `count` SNES colors. */
void read_colors(unsigned int *palette, const u8 *source, unsigned int count);

/*
 * One background layer: cells in the format of the console, one line after the
 * other, two bytes each.
 */
struct layer {
	unsigned int columns, rows;
	u8 *cells;
};

struct layer new_layer(unsigned int columns, unsigned int rows);
void set_cell(struct layer *l, unsigned int x, unsigned int y,
	      unsigned int cell);
/* Draws a layer in 16 colors; `priority` is SC_PRIORITY_0 or SC_PRIORITY_1. */
void draw_layer(struct picture *p, const struct layer *l, const u8 *pixel_map,
		const unsigned int *palette, unsigned int priority);

#endif
