/*
 * sc_replace.c - replacement of a compressed block: in place if it fits,
 * otherwise elsewhere, updating the pointers that lead to it.
 */
#include <stdlib.h>
#include <string.h>

#include "sc_internal.h"

#define RATF_BANKS                                               \
	(RATF_LOROM | RATF_HIROM | RATF_EXHIROM | RATF_EXLOROM | \
	 RATF_EXHIROM_RANGE | RATF_EXLOROM_RANGE)

static int read_pointer(const SolarPointer *p, u32 *value)
{
	const u32 at[3] = { p->Low, p->High, p->Bank };

	*value = 0;
	for (u32 i = 0; i < 3; i++) {
		u8 b;

		if (i == 2 && at[i] == SC_NO_BANK_BYTE)
			break;
		sc_seek(at[i]);
		if (sc_read(&b, 1) != 1)
			return 0;
		*value |= (u32)b << 8 * i;
	}
	return 1;
}

static int write_pointer(const SolarPointer *p, u32 value)
{
	const u32 at[3] = { p->Low, p->High, p->Bank };
	int ok = 1;

	for (u32 i = 0; i < 3; i++) {
		u8 b = (u8)(value >> 8 * i);

		if (i == 2 && at[i] == SC_NO_BANK_BYTE)
			break;
		sc_seek(at[i]);
		ok &= sc_write(&b, 1) == 1;
	}
	return ok;
}

/* ----------------------------- replacement --------------------------- */

struct replace {
	SolarReplacement *r;
	u32 type, header; /* of the ROM */
	u32 size; /* bytes left by the old block */
	u8 *packed;
	u32 packed_size;
};

/* Each pointer must lead to the old block: otherwise, touch nothing. */
static int check_pointers(const struct replace *w)
{
	const SolarReplacement *r = w->r;
	u32 here = SolarPCtoSNES(r->Address, w->type, w->header), value;

	for (u32 i = 0; i < r->NumPointers; i++) {
		const SolarPointer *p = &r->Pointers[i];

		if (!read_pointer(p, &value))
			return 0;
		if (p->Bank == SC_NO_BANK_BYTE ?
			    value != (here & 0xffff) :
			    sc_pointer_target(value, w->type, w->header) !=
				    r->Address)
			return 0;
	}
	return 1;
}

/* Room taken by the old block: its RAT tag, or its size as read. */
static u32 old_size(const SolarReplacement *r)
{
	u32 size = r->OldSize, tagged, end = 0;

	if (size == 0 &&
	    SolarDecompress(NULL, r->Address, SC_BLOCK_MAX, r->Format,
			    r->Format2, &end) != 0 &&
	    end > r->Address && end <= sc_file_size())
		size = end - r->Address;
	tagged = SolarGetRatAreaSize(r->Address, 0);
	return size ? sc_max(size, tagged) : 0;
}

/* Does the block written at `address` give the data back? */
static int reads_back(const struct replace *w, u32 address)
{
	const SolarReplacement *r = w->r;
	u8 *out = malloc(SC_BLOCK_MAX);
	int ok = out &&
		 SolarDecompress(out, address, r->DataSize, r->Format,
				 r->NewFormat2, NULL) >= r->DataSize &&
		 memcmp(out, r->Source, r->DataSize) == 0;

	free(out);
	return ok;
}

static int write_at(u32 address, const u8 *p, u32 n)
{
	sc_seek(address);
	return sc_write(p, n) == n;
}

/* Write in place of the old block; on failure, put it back. */
static u32 write_in_place(const struct replace *w)
{
	const SolarReplacement *r = w->r;
	u8 *old = malloc(w->size);
	int ok;

	if (!old)
		return 0;
	sc_seek(r->Address);
	if (sc_read(old, w->size) != w->size) {
		free(old);
		return 0;
	}
	ok = write_at(r->Address, w->packed, w->packed_size) &&
	     reads_back(w, r->Address);
	if (!ok)
		write_at(r->Address, old, w->size);
	else if (!(r->Flags & RATF_NOERASEDATA))
		sc_fill(r->Address + w->packed_size, w->size - w->packed_size);
	free(old);
	return ok ? r->Address : 0;
}

static u32 bank_flags(u32 type)
{
	switch (type) {
	case SC_HIROM:
	case SC_HIROM_2:
		return RATF_HIROM;
	case SC_EXHIROM:
		return RATF_EXHIROM;
	case SC_EXLOROM:
		return RATF_EXLOROM;
	default:
		return RATF_LOROM;
	}
}

/*
 * Look for a place in [MinRange, MaxRange) without touching the old block, and
 * write the new one there.
 */
static u32 write_elsewhere(const struct replace *w, u32 flags)
{
	const SolarReplacement *r = w->r;
	u32 end = r->Address + w->size, min = r->MinRange,
	    max = r->MaxRange ? r->MaxRange : 0xffffffffu, address;

	for (u32 i = 0; i < r->NumPointers; i++) {
		u32 bank = flags & (RATF_HIROM | RATF_EXHIROM) ? 0x10000 :
								 0x8000,
		    h = sc_header_size(sc_file_size()), first;

		if (r->Pointers[i].Bank != SC_NO_BANK_BYTE)
			continue;
		/* 16-bit pointer: stay in the same bank */
		first = (r->Address - h) / bank * bank + h;
		min = sc_max(min, first);
		max = sc_min(max, first + bank);
		flags &= ~(u32)RATF_EXPANDROM;
	}
	/* The end of the ROM first: its zeros are more surely free. */
	address = SolarWriteRatArea(w->packed, w->packed_size, 0,
				    sc_max(min, end), max,
				    flags & ~(u32)RATF_EXPANDROM);
	if (address == 0)
		address = SolarWriteRatArea(w->packed, w->packed_size, 0, min,
					    sc_min(max, r->Address),
					    flags & ~(u32)RATF_EXPANDROM);
	if (address == 0 && flags & RATF_EXPANDROM) {
		u32 before = sc_file_size();

		address = SolarWriteRatArea(w->packed, w->packed_size, before,
					    before, 0xffffffffu, flags);
	}
	return address;
}

/*
 * Make the pointers lead to `address`, in the same mirror of the ROM as the
 * previous one when possible.
 */
static int move_pointers(const struct replace *w, u32 address)
{
	const SolarReplacement *r = w->r;
	u32 from = SolarPCtoSNES(r->Address, w->type, w->header),
	    to = SolarPCtoSNES(address, w->type, w->header), value, mirror;
	int ok = 1;

	for (u32 i = 0; i < r->NumPointers; i++) {
		if (!read_pointer(&r->Pointers[i], &value))
			return 0;
		mirror = to ^ (value ^ from);
		if (r->Pointers[i].Bank == SC_NO_BANK_BYTE ||
		    sc_pointer_target(mirror, w->type, w->header) != address)
			mirror = to;
		ok &= write_pointer(&r->Pointers[i], mirror);
	}
	return ok;
}

static u32 relocate(const struct replace *w)
{
	const SolarReplacement *r = w->r;
	u32 flags = r->Flags & ~(u32)(RATF_FORMAT | RATF_COMPRESSED |
				      RATF_NOWRITEDATA | RATF_NOWRITE),
	    address;

	if (r->NumPointers == 0)
		return 0;
	if (!(flags & RATF_BANKS))
		flags |= bank_flags(w->type);
	flags |= RATF_NOERRORLOG | RATF_NOSCANDATA;
	address = write_elsewhere(w, flags);
	if (address == 0)
		return 0;
	if (!reads_back(w, address) || !move_pointers(w, address)) {
		SolarEraseRatArea(address, w->packed_size,
				  flags & ~(u32)RATF_NOERASEDATA);
		return 0;
	}
	/* A forgotten pointer would lead to erased data. */
	if (!(flags & RATF_NOERASEDATA) &&
	    SolarFindPointers(r->Address, w->type, NULL, 0) == 0)
		SolarEraseRatArea(r->Address, w->size, flags);
	return address;
}

unsigned int SolarReplaceBlock(SolarReplacement *Replacement)
{
	SolarReplacement *r = Replacement;
	struct replace w;
	u32 address = 0;

	if (!r || !r->Source || r->DataSize == 0 ||
	    r->DataSize > SC_BLOCK_MAX || (r->NumPointers && !r->Pointers) ||
	    !sc_is_writable() || r->Address >= sc_file_size())
		return 0;
	r->PackedSize = 0;
	memset(&w, 0, sizeof(w));
	w.r = r;
	w.type = r->ROMType ? r->ROMType : SolarGetROMType();
	w.header = sc_header_flag();
	w.size = old_size(r);
	if (w.size == 0 || (r->NumPointers && (!w.type || !check_pointers(&w))))
		return 0;
	w.packed = malloc(SC_BLOCK_MAX);
	if (!w.packed)
		return 0;
	w.packed_size = SolarRecompress(r->Source, w.packed, r->DataSize,
					SC_BLOCK_MAX, r->Format,
					r->NewFormat2 | SC_SMALLEST);
	if (w.packed_size != 0 && w.packed_size <= SC_BLOCK_MAX) {
		r->PackedSize = w.packed_size;
		address = w.packed_size <= w.size ? write_in_place(&w) :
						    relocate(&w);
	}
	free(w.packed);
	if (address)
		SolarFixChecksum();
	return address;
}
