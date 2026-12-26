/*
 * rom.c - see rom.h.
 */
#include <solar_compress.h>
#include <stdlib.h>
#include <string.h>

#include "rom.h"

#define COPIER_HEADER 512u
#define ROOM (4 * MEGABYTE) /* beyond, the banks are arranged differently */

static void open_rom(const struct rom *r)
{
	if (!SolarOpenRAMFile(r->data, SC_READWRITE | SC_LOCKARRAYSIZE_2,
			      r->size))
		fail("%s: the library cannot open it", r->name);
}

void rom_load(struct rom *r, const char *name)
{
	u32 size = 0;
	u8 *file = load_file(name, &size);

	if (!file)
		fail("cannot read %s", name);
	memset(r, 0, sizeof(*r));
	r->name = name;
	r->header = size % 0x8000 == COPIER_HEADER ? COPIER_HEADER : 0;
	r->size = size - r->header;
	r->room = r->size > ROOM ? r->size : ROOM;
	if (r->size == 0)
		fail("%s is empty", name);
	r->file = get_memory(r->header + (size_t)r->room);
	memcpy(r->file, file, size);
	free(file);
	r->data = r->file + r->header;
	r->crc = crc32(r->data, r->size);
	open_rom(r);
}

int rom_set_type(struct rom *r, const char *name)
{
	static const struct {
		const char *name;
		u32 type;
	} types[] = {
		{ "lorom", SC_LOROM },	      { "hirom", SC_HIROM },
		{ "exlorom", SC_EXLOROM },    { "exhirom", SC_EXHIROM },
		{ "superfx", SC_SUPERFXROM },
	};

	if (!name) {
		r->type = SolarGetROMType();
		return r->type != SC_NOBANK;
	}
	for (u32 i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
		if (strcmp(types[i].name, name) == 0) {
			r->type = types[i].type;
			return 1;
		}
	}
	return 0;
}

void rom_expand(struct rom *r, u32 size)
{
	if (SolarExpandROM(size / (MEGABYTE / 8)) == 0 ||
	    SolarGetFileSize() != size)
		fail("cannot expand the ROM to %u bytes", size);
	r->size = size;
}

void rom_save(const struct rom *r, const char *name)
{
	if (same_file(r->name, name))
		fail("%s is the original ROM: choose another name", name);
	if (!save_file(name, r->file, r->header + r->size))
		fail("cannot write %s", name);
}

void rom_free(struct rom *r)
{
	SolarCloseFile();
	free(r->file);
}
