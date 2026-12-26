/*
 * sc_rat.c - areas protected by a RAT tag: "STAR", size-1 and its complement
 * (16 bits each), right before the data.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "sc_internal.h"

#define TAG_SIZE 8u
#define NO_RAT_FOUND 0x00800000u /* internal use */
/*
 * A tag located further back can no longer protect an address.
 */
#define TAG_REACH 0x10007u

/* Size protected by the tag at p, 0 if there is none. */
static u32 tag_size(const u8 *p)
{
	if (memcmp(p, "STAR", 4) != 0 ||
	    (sc_pair(p + 4) ^ sc_pair(p + 6)) != 0xffff)
		return 0;
	return sc_pair(p + 4) + 1;
}

static void log_error(u32 flags, const char *format, ...)
{
	time_t now = time(NULL);
	struct tm *t = localtime(&now);
	va_list args;
	FILE *f;

	if (flags & RATF_NOERRORLOG)
		return;
	f = fopen("RATS.log", "a+b");
	if (!f)
		return;
	if (t)
		fprintf(f, "%02d/%02d/%04d  %02d:%02d:%02d %cM  ",
			t->tm_mon + 1, t->tm_mday, t->tm_year + 1900,
			t->tm_hour % 12 ? t->tm_hour % 12 : 12, t->tm_min,
			t->tm_sec, t->tm_hour < 12 ? 'A' : 'P');
	fprintf(f, "Solar Compress 2.00\t");
	va_start(args, format);
	vfprintf(f, format, args);
	va_end(args);
	fputs("\r\n", f);
	fclose(f);
}

/* Load [from, to) followed by at most 7 bytes, padded with zeros. */
static u8 *load(u32 from, u32 to)
{
	u8 *buf = calloc(1, (size_t)(to - from) + TAG_SIZE);

	if (buf) {
		sc_seek(from);
		sc_read(buf, to - from + TAG_SIZE - 1);
	}
	return buf;
}

/*
 * Size of the area at `address`. *tagged = 1 if a tag gives it; otherwise it is
 * measured by decompressing (RATF_COMPRESSED), or is `fallback`.
 */
static u32 area_size(u32 address, u32 fallback, u32 flags, int *tagged)
{
	u8 tag[TAG_SIZE] = { 0 };
	u32 size = 0, last = 0;

	if (address >= TAG_SIZE) {
		sc_seek(address - TAG_SIZE);
		if (sc_read(tag, TAG_SIZE) == TAG_SIZE)
			size = tag_size(tag);
	}
	*tagged = size != 0;
	if (*tagged)
		return size;
	if ((flags & RATF_COMPRESSED) &&
	    SolarDecompress(NULL, address, 0, flags & RATF_FORMAT, 0, &last) !=
		    0)
		size = last - address;
	return size ? size : fallback;
}

/* Report that the requested erasure was reduced to [begin, end). */
static void log_repair(u32 address, u32 size, u32 begin, u32 end, u32 flags)
{
	if (begin != address || end - begin != size)
		log_error(
			flags,
			"%s%s%sRequested Address: %06X, Requested Size %06X  Repaired Address: %06X, Repaired Size %06X.",
			(flags & NO_RAT_FOUND) ? "Missing RAT!  " :
						 "Nested RAT!  ",
			begin != address ?
				"A request was made to erase data protected by an earlier RAT.  " :
				"",
			end != address + size ?
				"RAT protected data was found within the data requested to be erased.  " :
				"",
			(unsigned int)address, (unsigned int)size,
			(unsigned int)begin,
			(unsigned int)(begin < end ? end - begin : 0));
}

/* Reduce [*address, +*size) to what no other tag protects. */
static int exclude_protected(u32 *address, u32 *size, u32 file_size, u32 flags)
{
	u32 begin = *address, from, end;
	u8 *buf;

	if (*size == 0)
		return 0;
	from = begin < TAG_REACH ? 0 : begin - TAG_REACH;
	end = sc_min(begin + *size, file_size);
	buf = from < end ? load(from, end) : NULL;
	if (!buf)
		return 0;

	for (u32 p = from; p < end; p++) {
		u32 protected_size = tag_size(buf + (p - from));

		if (protected_size == 0)
			continue;
		if (p >= begin) {
			end = p;
			break;
		}
		begin = begin > p + TAG_SIZE + protected_size ?
				begin :
				p + TAG_SIZE + protected_size;
		if (begin >= end)
			break;
	}
	free(buf);

	log_repair(*address, *size, begin, end, flags);
	if (begin >= end)
		return 0;
	*address = begin;
	*size = end - begin;
	return 1;
}

static int within(u32 v, u32 first, u32 last)
{
	return v >= first && v <= last;
}

/* Low halves of banks 7E and 7F: this is the RAM of the console. */
static int in_ram(u32 address)
{
	return within(address, 0x7e0000, 0x7e7fff) ||
	       within(address, 0x7f0000, 0x7f7fff);
}

/*
 * Check that `need` free bytes (tag included; `size` without it) found at `at`
 * can be used. `run`: free bytes counted from `at`; `h`: copier header. Return
 * 1 if so; otherwise *skip = number of bytes to skip before resuming (0: start
 * all over after the current position).
 */
static int acceptable(u32 at, u32 run, u32 need, u32 size, u32 h, u32 flags,
		      u32 *skip)
{
	u32 tag = need - size, rel = at - h, data = rel + tag, next;
	int bank_hi = (flags & (RATF_HIROM | RATF_EXHIROM)) != 0;
	int bank_lo = (flags & (RATF_LOROM | RATF_EXLOROM)) != 0;
	int range_hi = (flags & RATF_EXHIROM_RANGE) != 0;
	int range_lo = (flags & RATF_EXLOROM_RANGE) != 0;

	*skip = 0;
	if (((flags & RATF_EXHIROM) || range_hi) && in_ram(data)) {
		if (size <= 0x8000 && ((size + data) & 0xffff) >= 0x8000 - tag)
			*skip = 0x8000 - (data & 0x7fff);
		return 0;
	}
	if (range_hi && ((data < 0x7e0000 && data + size > 0x7e0000) ||
			 (data < 0x7f0000 && data + size > 0x7f0000)))
		return 0;
	if (((flags & RATF_EXLOROM) || range_lo) && data + size > 0x7f0000)
		return 0;

	if (bank_hi || bank_lo) {
		/*
		 * The data (not the tag) must fit in a single bank.
		 */
		u32 bank = bank_hi ? 0x10000 : 0x8000;

		next = (rel & (0x1000000 - bank)) + h + bank;
		if (at + need <= next || (tag != 0 && at == next - TAG_SIZE))
			return 1;
		if (tag != 0 && next - at > TAG_SIZE)
			next -= TAG_SIZE;
	} else if (range_hi || range_lo) {
		/* Only the 4 MB limit cannot be crossed. */
		u32 bank = range_hi ? 0x10000 : 0x8000;

		next = (rel & (0x1000000 - bank)) + h + bank;
		if (next != h + 0x400000 || at + run <= next)
			return 1;
	} else {
		return 1;
	}
	*skip = next - at;
	return 0;
}

static void write_tag(u32 at, u32 size)
{
	u8 tag[TAG_SIZE] = { 'S', 'T', 'A', 'R' };
	u32 v = (size - 1) | (~(size - 1) << 16);

	for (u32 i = 0; i < 4; i++)
		tag[4 + i] = (u8)(v >> (i * 8));
	sc_seek(at);
	sc_write(tag, TAG_SIZE);
}

/*
 * Look for `need` free bytes, outside the tags, in [start, end); `size` is the
 * size without the tag. Return 0 if nothing is suitable.
 */
static int scan_space(u32 start, u32 end, u32 need, u32 size, u32 h, u32 flags,
		      u32 *found)
{
	u32 from = start < TAG_REACH ? 0 : start - TAG_REACH;
	u32 floor = start, run = 0, at = 0;
	u8 *buf = load(from, end);

	if (!buf)
		return 0;
	for (u32 p = from; p < end; p++) {
		u32 protected_size = tag_size(buf + (p - from)), skip;

		if (protected_size != 0 &&
		    floor < p + TAG_SIZE + protected_size)
			floor = p + TAG_SIZE + protected_size;
		if (p < floor || !sc_is_free_byte(buf[p - from])) {
			run = 0;
			continue;
		}
		if (run++ == 0)
			at = p;
		if (run < need)
			continue;
		if (acceptable(at, run, need, size, h, flags, &skip))
			break;
		run -= skip ? skip : run;
		at += skip;
	}
	free(buf);
	*found = at;
	return run >= need;
}

/*
 * Look for a free place and write the tag there. Return the address of the
 * data.
 */
static u32 find_space(u32 start, u32 end, u32 size, u32 file_size, u32 flags)
{
	u32 need = size + ((flags & RATF_NOWRITERAT) ? 0 : TAG_SIZE), at;

	if (start >= end || size == 0 || need < size)
		return 0;
	if (((flags & (RATF_HIROM | RATF_EXHIROM)) && size > 0x10000) ||
	    ((flags & (RATF_LOROM | RATF_EXLOROM)) && size > 0x8000))
		return 0;
	end = sc_min(end, file_size);
	if (start > end || need > end - start)
		return 0;
	if (!scan_space(start, end, need, size, sc_header_size(file_size),
			flags, &at))
		return 0;
	if (need != size && !(flags & RATF_NOWRITE))
		write_tag(at, size);
	return at + need - size;
}

/*
 * Write the data; a tag that it might contain is zeroed so as not to create
 * nested areas. (The DLL modified the caller's buffer.)
 */
static void write_data(u32 address, const u8 *data, u32 size, u32 flags)
{
	u8 *copy = NULL;

	if (!(flags & RATF_NOSCANDATA)) {
		for (u32 i = 0; i + TAG_SIZE <= size; i++) {
			if (tag_size((copy ? copy : data) + i) == 0)
				continue;
			if (!copy) {
				copy = malloc(size);
				if (!copy)
					break;
				memcpy(copy, data, size);
			}
			memset(copy + i, 0, TAG_SIZE);
			/*
			 * As in the DLL, this message ignores RATF_NOERRORLOG.
			 */
			log_error(
				0,
				"Embedded RAT!  A pre-existing RAT was detected within outgoing data to be saved, and has been removed to avoid creating a nested RAT situation.  Data Address: %06X, Removed RAT Address: %06X.",
				(unsigned int)address,
				(unsigned int)(address + i));
		}
	}
	if (!(flags & RATF_NOWRITEDATA)) {
		sc_seek(address);
		sc_write(copy ? copy : data, size);
	}
	free(copy);
}

unsigned int SolarWriteRatArea(const void *TheData, unsigned int Size,
			       unsigned int PreferredAddress,
			       unsigned int MinRange, unsigned int MaxRange,
			       unsigned int Flags)
{
	u32 size = Size ? Size : 1, flags = Flags, file_size, rom_size, address,
	    start;

	if (!sc_is_writable())
		return 0;
	file_size = sc_file_size();
	rom_size = file_size - sc_header_size(file_size);
	MaxRange = sc_min(MaxRange, file_size);
	if (MinRange >= MaxRange && !(flags & RATF_EXPANDROM))
		return 0;
	if (flags & RATF_NOWRITE)
		flags |= RATF_NOWRITEDATA;
	if (!TheData)
		flags |= RATF_NOWRITEDATA | RATF_NOSCANDATA;

	start = PreferredAddress;
	if (start < MinRange || start >= MaxRange)
		start = MinRange;
	address = find_space(start, MaxRange, size, file_size, flags);
	if (address == 0 && start != MinRange)
		address =
			find_space(MinRange, MaxRange, size, file_size, flags);
	if (address == 0 && (flags & RATF_EXPANDROM) && rom_size < 0x400000) {
		/* Next size: 8, 16, 24 or 32 Mbits. */
		if (SolarExpandROM((rom_size / 0x100000 + 1) * 8) != 0)
			address = find_space(file_size, sc_file_size(), size,
					     sc_file_size(), flags);
	}
	if (address != 0 && TheData)
		write_data(address, TheData, size, flags);
	return address;
}

unsigned int SolarEraseRatArea(unsigned int Address, unsigned int Size,
			       unsigned int Flags)
{
	u32 address = Address, flags = Flags, size;
	int tagged;

	if (!sc_is_writable())
		return 0;
	size = area_size(address, Size, flags, &tagged);
	if (!tagged)
		flags |= NO_RAT_FOUND;
	else if (!(flags & RATF_NOERASERAT))
		sc_fill(address - TAG_SIZE, TAG_SIZE);
	if (!exclude_protected(&address, &size, sc_file_size(), flags))
		return 0;
	if (!(flags & RATF_NOERASEDATA))
		sc_fill(address, size);
	return size;
}

unsigned int SolarGetRatAreaSize(unsigned int Address, unsigned int Flags)
{
	int tagged;

	return sc_is_open() ? area_size(Address, 0, Flags, &tagged) : 0;
}
