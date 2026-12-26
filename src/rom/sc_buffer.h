/*
 * sc_buffer.h - growable arrays, files loaded whole, CRC-32.
 */
#ifndef SC_BUFFER_H
#define SC_BUFFER_H

#include "sc_internal.h"

/* Beyond this, a file is not loaded. */
#define SC_BUF_MAX 0x7ffffffeu

/*
 * Growable array; to be initialized to zero, except `ok`, which becomes 0 if
 * memory runs out.
 */
struct sc_buffer {
	u8 *data;
	u32 size, capacity;
	int ok;
};

/* the new part is zeroed */
int sc_buf_resize(struct sc_buffer *b, u32 size);
void sc_buf_append(struct sc_buffer *b, const u8 *p, u32 n);
void sc_buf_append_u8(struct sc_buffer *b, u32 v);
int sc_buf_load(struct sc_buffer *b, const char *name);
int sc_buf_save(const struct sc_buffer *b, const char *name);

/* CRC-32 of BPS and PNG files. */
u32 sc_crc32(const u8 *p, u32 n);

#endif
