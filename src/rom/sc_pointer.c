/*
 * sc_pointer.c - 3-byte pointers to a position of the file.
 */
#include <stdlib.h>

#include "sc_internal.h"

u32 sc_header_flag(void)
{
	return sc_header_size(sc_file_size()) ? SC_HEADER : SC_NOHEADER;
}

u32 sc_pointer_target(u32 p, u32 type, u32 header)
{
	u32 bank = p >> 16;

	if (bank == 0x7e || bank == 0x7f)
		return SC_NO_TARGET; /* RAM */
	/* The low half of these banks is not ROM. */
	if ((p & 0x8000) == 0 &&
	    ((bank & 0x40) == 0 || type & (SC_LOROM | SC_LOROM_2 | SC_EXLOROM)))
		return SC_NO_TARGET;
	return SolarSNEStoPC(p, type, header);
}

unsigned int SolarFindPointers(unsigned int Address, unsigned int ROMType,
			       SolarPointer *Results, unsigned int MaxResults)
{
	u32 size = sc_file_size(), header = sc_header_flag(), found = 0;
	u8 *rom;

	if (!ROMType)
		ROMType = SolarGetROMType();
	if (!ROMType || size < 3 || Address >= size)
		return 0;
	rom = malloc(size);
	if (!rom)
		return 0;
	sc_seek(0);
	size = sc_read(rom, size);
	for (u32 i = 0; i + 3 <= size; i++) {
		u32 p = sc_pair(rom + i) | (u32)rom[i + 2] << 16;

		if (sc_pointer_target(p, ROMType, header) != Address)
			continue;
		if (Results && found < MaxResults) {
			Results[found].Low = i;
			Results[found].High = i + 1;
			Results[found].Bank = i + 2;
		}
		found++;
	}
	free(rom);
	return found;
}
