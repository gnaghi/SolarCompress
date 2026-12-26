/*
 * sc_stb.h - what the library uses from stb_image and stb_image_write.
 */
#ifndef SC_STB_H
#define SC_STB_H

#include "sc_internal.h"

/* Wrapper of the data compressed with "deflate". */
enum sc_wrap { SC_WRAP_NONE, SC_WRAP_ZLIB };

/*
 * Decompress exactly `out_size` bytes to `out`. Return 0 if the data is damaged
 * or does not have this size.
 */
int sc_inflate(const u8 *in, u32 in_size, u8 *out, u32 out_size,
	       enum sc_wrap wrap);
/* Compress with the zlib wrapper. Result to be released with free, or NULL. */
u8 *sc_deflate(const u8 *in, u32 in_size, u32 *out_size);
/*
 * Read any PNG image as red, green, blue, opacity pixels. Result to be released
 * with free, or NULL.
 */
u8 *sc_png_rgba(const u8 *file, u32 size, u32 *width, u32 *height);
/* Make a 24-bit PNG from 3 bytes per pixel; free it afterwards. */
u8 *sc_png_from_rgb(const u8 *rgb, u32 width, u32 height, u32 *size);

#endif
