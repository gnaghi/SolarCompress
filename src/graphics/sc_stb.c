/*
 * sc_stb.c - the only file that compiles stb_image and stb_image_write. Their
 * functions are static: a program can therefore use its own copy.
 */
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "graphics/sc_stb.h"

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpragmas"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wpedantic"
#endif

/* Most of the stb functions are not used here. */
#if defined(__GNUC__)
#define STBIDEF static __attribute__((unused))
#else
#define STBIDEF static
#endif
#define STBIWDEF STBIDEF

#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_GIF
#define STBI_NO_STDIO
#define STBI_NO_LINEAR
#define STBI_NO_HDR
#define STBI_NO_FAILURE_STRINGS
#include "third_party/stb_image.h"

#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STBI_WRITE_NO_STDIO
#include "third_party/stb_image_write.h"

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#define QUALITY 9

int sc_inflate(const u8 *in, u32 in_size, u8 *out, u32 out_size,
	       enum sc_wrap wrap)
{
	int n;

	if (in_size > INT_MAX || out_size > INT_MAX)
		return 0;
	if (wrap == SC_WRAP_ZLIB)
		n = stbi_zlib_decode_buffer((char *)out, (int)out_size,
					    (const char *)in, (int)in_size);
	else
		n = stbi_zlib_decode_noheader_buffer((char *)out, (int)out_size,
						     (const char *)in,
						     (int)in_size);
	return n >= 0 && (u32)n == out_size;
}

u8 *sc_deflate(const u8 *in, u32 in_size, u32 *out_size)
{
	int n = 0;
	u8 *out;

	if (in_size > INT_MAX / 2)
		return NULL;
	/* stb does not modify `in`, but does not declare it const */
	out = stbi_zlib_compress((u8 *)(uintptr_t)in, (int)in_size, &n,
				 QUALITY);
	*out_size = (u32)n;
	return out;
}

u8 *sc_png_rgba(const u8 *file, u32 size, u32 *width, u32 *height)
{
	int w = 0, h = 0, channels;
	u8 *out;

	if (size > INT_MAX)
		return NULL;
	out = stbi_load_from_memory(file, (int)size, &w, &h, &channels, 4);
	*width = (u32)w;
	*height = (u32)h;
	return out;
}

u8 *sc_png_from_rgb(const u8 *rgb, u32 width, u32 height, u32 *size)
{
	int n = 0;
	u8 *out;

	if (width == 0 || height == 0 || width > INT_MAX / 4 / height)
		return NULL;
	out = stbi_write_png_to_mem(rgb, (int)width * 3, (int)width,
				    (int)height, 3, &n);
	*size = (u32)n;
	return out;
}
