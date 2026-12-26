/*
 * rom.h - the ROM being worked on, in memory: the file is never modified.
 * Addresses are positions in the ROM, without the copier header.
 */
#ifndef SOLAR_ROM_H
#define SOLAR_ROM_H

#include "util.h"

struct rom {
	const char *name;
	u8 *file; /* copier header included */
	u32 header; /* its size: 0 or 512 */
	u8 *data; /* after this header */
	u32 size, room; /* room: what the ROM can grow to */
	u32 crc;
	u32 type; /* SC_LOROM, etc. */
};

/* Loads the ROM and opens it for the library. */
void rom_load(struct rom *r, const char *name);
/* Name of a layout, or NULL to read it in the internal header. */
int rom_set_type(struct rom *r, const char *name);
/* Makes the ROM grow to `size` bytes. */
void rom_expand(struct rom *r, u32 size);
/* Writes the ROM to a new file; refuses the one it was loaded from. */
void rom_save(const struct rom *r, const char *name);
void rom_free(struct rom *r);

#endif
