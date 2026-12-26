/*
 * sc_address.c - conversions between SNES addresses and positions in the file.
 */
#include "sc_internal.h"

static u32 lorom_to_pc(u32 p, u32 mask)
{
	return (p & mask) >> 1 | (p & 0x7fff);
}

static u32 pc_to_lorom(u32 p, u32 mask)
{
	return (p * 2 & mask) | (p & 0xffff) | 0x8000;
}

unsigned int SolarSNEStoPC(unsigned int Pointer, unsigned int ROMType,
			   unsigned int Header)
{
	u32 p = Pointer, base = Header ? SC_HEADER_SIZE : 0;

	switch (ROMType) {
	case SC_LOROM:
	case SC_LOROM_2:
		return base + lorom_to_pc(p, 0x7f0000);
	case SC_HIROM:
	case SC_HIROM_2:
		return base + (p & 0x3fffff);
	case SC_EXHIROM:
		return base + (p & 0x3fffff) + (p < 0x800000 ? 0x400000 : 0);
	case SC_EXLOROM:
		return base + lorom_to_pc(p, 0x7f0000) +
		       (p < 0x800000 ? 0x400000 : 0);
	case SC_SUPERFXROM:
	case SC_SUPERFXROM_2:
		if (p < 0x400000)
			return base + lorom_to_pc(p, 0x3f0000);
		if (p < 0x600000)
			return base + (p & 0x1fffff);
		if (p < 0xc00000)
			return base + lorom_to_pc(p, 0x3f0000) + 0x200000;
		return base + (p & 0x3fffff) + 0x400000;
	default:
		return 0;
	}
}

unsigned int SolarPCtoSNES(unsigned int Pointer, unsigned int ROMType,
			   unsigned int Header)
{
	u32 p = Pointer - (Header ? SC_HEADER_SIZE : 0);

	switch (ROMType) {
	case SC_LOROM:
		/* Banks 70-7F are not ROM. */
		return pc_to_lorom(p, 0x7f0000) + (p < 0x380000 ? 0 : 0x800000);
	case SC_LOROM_2:
		return pc_to_lorom(p, 0x7f0000) + 0x800000;
	case SC_HIROM:
		return p | 0xc00000;
	case SC_HIROM_2:
		return p | (p < 0x300000 ? 0x400000 : 0xc00000);
	case SC_EXHIROM:
		if (p >= 0x7e0000)
			return p - 0x400000;
		return p < 0x400000 ? p | 0xc00000 : p;
	case SC_EXLOROM:
		return pc_to_lorom(p, 0x7f0000) + (p < 0x400000 ? 0x800000 : 0);
	case SC_SUPERFXROM:
	case SC_SUPERFXROM_2:
		if (p < 0x200000)
			return ROMType == SC_SUPERFXROM ?
				       pc_to_lorom(p, 0x3f0000) :
				       p | 0x400000;
		if (p < 0x400000)
			return pc_to_lorom(p, 0x3f0000) + 0x800000;
		return p | 0xc00000;
	default:
		return 0;
	}
}
