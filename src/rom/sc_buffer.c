/*
 * sc_buffer.c - growable arrays, files loaded whole, CRC-32.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rom/sc_buffer.h"

int sc_buf_resize(struct sc_buffer *b, u32 size)
{
	if (size > b->capacity) {
		u32 capacity = size + size / 2 + 64;
		u8 *p = capacity > size ? realloc(b->data, capacity) : NULL;

		if (!p) {
			b->ok = 0;
			return 0;
		}
		b->data = p;
		b->capacity = capacity;
	}
	if (size > b->size)
		memset(b->data + b->size, 0, size - b->size);
	b->size = size;
	return 1;
}

void sc_buf_append(struct sc_buffer *b, const u8 *p, u32 n)
{
	u32 at = b->size;

	if (n != 0 && b->ok && sc_buf_resize(b, at + n))
		memcpy(b->data + at, p, n);
}

void sc_buf_append_u8(struct sc_buffer *b, u32 v)
{
	u8 c = (u8)v;

	sc_buf_append(b, &c, 1);
}

int sc_buf_load(struct sc_buffer *b, const char *name)
{
	FILE *f = fopen(name, "rb");
	long size;
	int ok = 0;

	memset(b, 0, sizeof(*b));
	b->ok = 1;
	if (!f)
		return 0;
	size = fseek(f, 0, SEEK_END) == 0 ? ftell(f) : -1;
	if (size >= 0 && (unsigned long)size <= SC_BUF_MAX &&
	    fseek(f, 0, SEEK_SET) == 0 && sc_buf_resize(b, (u32)size))
		ok = size == 0 || fread(b->data, 1, b->size, f) == b->size;
	fclose(f);
	if (!ok) {
		free(b->data);
		b->data = NULL;
	}
	return ok;
}

int sc_buf_save(const struct sc_buffer *b, const char *name)
{
	FILE *f = fopen(name, "wb");
	int ok;

	if (!f)
		return 0;
	ok = b->size == 0 || fwrite(b->data, 1, b->size, f) == b->size;
	return fclose(f) == 0 && ok;
}

u32 sc_crc32(const u8 *p, u32 n)
{
	u32 table[256], crc = 0xffffffffu;

	for (u32 i = 0; i < 256; i++) {
		u32 c = i;

		for (u32 bit = 0; bit < 8; bit++)
			c = c >> 1 ^ (c & 1 ? 0xedb88320u : 0);
		table[i] = c;
	}
	while (n-- > 0)
		crc = crc >> 8 ^ table[(crc ^ *p++) & 0xff];
	return ~crc;
}
