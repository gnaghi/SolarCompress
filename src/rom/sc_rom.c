/*
 * sc_rom.c - ROM expansion and search for free space.
 */
#include <stdlib.h>
#include <string.h>

#include "sc_internal.h"

#define BANK 0x8000u

/*
 * Internal header of the ROM: positions for a LoROM. In HiROM, add BANK.
 */
#define ROM_TITLE 0x7fc0u /* 21 characters */
/*
 * memory map: 0 LoROM, 1 HiROM, 2 S-DD1, 3 SA-1, 5 ExHiROM (low nibble)
 */
#define ROM_MAP 0x7fd5u
#define ROM_SIZE 0x7fd7u /* size code; ROM_MAP + 1 = cartridge */
#define ROM_COMPLEMENT 0x7fdcu
#define ROM_CHECKSUM 0x7fdeu
#define ROM_SIZE_64_MBITS 0x0d
#define CHIP_SUPERFX 0x13
#define CHIP_SUPERFX_LAST 0x1a
#define SMW_BANK_TABLE 0xa60u /* Super Mario World SA-1: visible banks */

/* Options in the Mbits parameter (see SC_48_EXHIROM_1, SC_48_EXLOROM_1...). */
#define MBITS_MASK 0x000ffu
/* ExHiROM: duplicates the high half-banks */
#define COPY_LOW_HALVES 0x00100u
#define EXLOROM_MOVE 0x01000u /* ExLoROM_1: moves the old content */
#define EXLOROM_DUPLICATE 0x04000u /* ExLoROM_3: duplicates it */
#define EXLOROM_ANY 0x0f000u
#define EXPCHIP_ANY 0xf0000u

static void write_byte(u32 offset, u8 b)
{
	sc_seek(offset);
	sc_write(&b, 1);
}

/* Copy a 32 KB half-bank inside the ROM. */
static void copy_bank(u8 *buf, u32 from, u32 to)
{
	sc_seek(from);
	sc_read(buf, BANK);
	sc_seek(to);
	sc_write(buf, BANK);
}

/*
 * Checksum and complement: 0xffff between them if the internal header is there.
 */
static u32 checksum_or(u32 at)
{
	return sc_read16(at + ROM_CHECKSUM) | sc_read16(at + ROM_COMPLEMENT);
}

static u32 checksum_xor(u32 at)
{
	return sc_read16(at + ROM_CHECKSUM) ^ sc_read16(at + ROM_COMPLEMENT);
}

/* Read the memory map and the cartridge type from the internal header. */
static int read_rom_type(u32 h, u8 *map, u8 *chip)
{
	u32 at = h;
	u8 b[2] = { 0, 0 };

	if (checksum_or(h) != 0xffff) {
		at = h + BANK;
		if (checksum_or(at) != 0xffff)
			return 0;
	}
	sc_seek(at + ROM_MAP);
	sc_read(b, 2);
	*map = b[0];
	*chip = b[1];
	return 1;
}

/*
 * Super Mario World on SA-1: adapt the bank table to ROMs larger than 4 MB.
 */
static void fix_smw_banks(u32 h, u32 target)
{
	u8 b[0x15] = { 0 };
	static const u8 banks[4] = { 4, 5, 6, 7 };

	if (target <= 0x40ffff)
		return;
	sc_seek(h + ROM_TITLE);
	sc_read(b, sizeof(b));
	if (memcmp(b, "SUPER MARIOWORLD     ", sizeof(b)) != 0)
		return;
	sc_seek(h + SMW_BANK_TABLE);
	sc_read(b, 4);
	if (memcmp(b, "\x80\x81\x82\x83", 4) == 0 ||
	    memcmp(b, "\x00\x01\x02\x03", 4) == 0) {
		sc_seek(h + SMW_BANK_TABLE);
		sc_write(banks, 4);
	}
}

/* SA-1, S-DD1, SuperFX: lengthening the file is enough. */
static int expand_chip(u32 h, u32 size, u32 target)
{
	u8 map, chip;

	if (!read_rom_type(h, &map, &chip))
		return 0;
	/* SuperFX chips (13 to 15, 1A) recognized by the cartridge type. */
	if ((map & 0xf) != 2 && (map & 0xf) != 3 &&
	    !(chip >= 0x13 && chip <= 0x15) && chip != 0x1a)
		return 0;
	sc_fill(h + size, target - size);
	if (checksum_xor(h) == 0xffff) {
		write_byte(h + ROM_SIZE, ROM_SIZE_64_MBITS);
		if ((map & 0xf) == 3 && size < 0x410000)
			fix_smw_banks(h, target);
	} else if (checksum_xor(h + BANK) == 0xffff) {
		write_byte(h + BANK + ROM_SIZE, ROM_SIZE_64_MBITS);
	}
	return 1;
}

static int expand_exlorom(u8 *buf, u32 h, u32 size, u32 target, u32 flags)
{
	u8 map, chip;

	if (!read_rom_type(h, &map, &chip) || (map & 0xf) != 0)
		return 0;
	sc_fill(h + size, target - size);
	write_byte(h + ROM_SIZE, ROM_SIZE_64_MBITS);
	copy_bank(buf, h, h + 0x400000);
	if (size <= 0x400000 && (flags & (EXLOROM_MOVE | EXLOROM_DUPLICATE))) {
		size = sc_min(size, 0x380000);
		for (u32 i = 1; i < size / BANK; i++)
			copy_bank(buf, h + i * BANK, h + i * BANK + 0x400000);
		if ((flags & EXLOROM_MOVE) && size > BANK)
			sc_fill(h + BANK, size - BANK);
	}
	return 1;
}

static int expand_exhirom(u8 *buf, u32 h, u32 size, u32 target, u32 flags)
{
	u8 map, chip;

	if (!read_rom_type(h, &map, &chip))
		return 0;
	if ((map & 0xf) == 0) {
		/*
		 * LoROM: each half-bank moves to the top of a 64 KB bank.
		 */
		if (size > 0x100000)
			return 0;
		sc_fill(h + size, target - size);
		for (u32 i = 0; i < size / BANK; i++)
			copy_bank(buf, h + i * BANK,
				  h + i * 0x10000 + 0x408000);
		sc_fill(h, size);
		copy_bank(buf, h + 0x408000, h + 0x8000);
	} else if ((map & 0xf) == 1 || (map & 0xf) == 5) {
		sc_fill(h + size, target - size);
		if (flags & COPY_LOW_HALVES)
			for (u32 i = 0; i < (target - 0x400000) >> 16; i++)
				copy_bank(buf, h + i * 0x10000 + 0x8000,
					  h + i * 0x10000 + 0x408000);
	} else {
		return 0;
	}
	write_byte(h + BANK + ROM_MAP, (map & 0xf0) | 5);
	write_byte(h + BANK + ROM_SIZE, ROM_SIZE_64_MBITS);
	if (size <= 0x408000)
		copy_bank(buf, h + 0x8000, h + 0x408000);
	return 1;
}

/* Up to 4 MB: the ROM is simply extended. */
static int expand_plain(u32 h, u32 size, u32 target)
{
	/* size code (1 KB << code), with the thresholds of the DLL */
	static const u8 from[] = { 3, 7, 10, 20 };
	u8 code = 8;

	for (u32 i = 0; i < 4; i++)
		code += target >> 17 > from[i];
	sc_fill(h + size, target - size);
	if (checksum_or(h) == 0xffff)
		write_byte(h + ROM_SIZE, code);
	if (checksum_or(h + BANK) == 0xffff)
		write_byte(h + BANK + ROM_SIZE, code);
	return 1;
}

/* Beyond 4 MB: the layout of the ROM changes. */
static int expand_large(u32 h, u32 size, u32 target, u32 flags)
{
	u8 *buf = calloc(1, BANK);
	int ok;

	if (!buf)
		return 0;
	if (flags & EXPCHIP_ANY)
		ok = expand_chip(h, size, target);
	else if (flags & EXLOROM_ANY)
		ok = expand_exlorom(buf, h, size, target, flags);
	else
		ok = expand_exhirom(buf, h, size, target, flags);
	free(buf);
	return ok;
}

unsigned int SolarExpandROM(unsigned int Mbits)
{
	u32 mbits = Mbits & MBITS_MASK, target = mbits << 17;
	u32 file_size, h, size;
	int ok;

	if (!sc_is_open() || mbits > 0x40)
		return 0;
	file_size = sc_file_size();
	h = sc_header_size(file_size);
	size = file_size - h;
	if (target <= size)
		return size >> 17;
	if (!sc_begin_growth(h + target))
		return 0;
	if (target > 0x400000)
		ok = expand_large(h, size, target, Mbits);
	else
		ok = expand_plain(h, size, target);
	sc_end_growth();
	return ok ? mbits : 0;
}

/* Size of the banks that the area may not cross; 0: no limit. */
static u32 bank_size(u32 type)
{
	switch (type) {
	case SC_LOROM:
	case SC_EXLOROM:
	case SC_LOROM_2:
		return 0x8000;
	case SC_HIROM:
	case SC_EXHIROM:
	case SC_HIROM_2:
		return 0x10000;
	default:
		return 0;
	}
}

/*
 * First series of `size` free bytes in [start, end), or 0. `h`: copier header;
 * `buf`: 64 KB of work space.
 */
static u32 find_free(u8 *buf, u32 start, u32 end, u32 size, u32 h, u32 bank)
{
	u32 run = 0;

	for (u32 base = start; base < end;) {
		u32 n = bank ? bank - (base - h) % bank : 0x10000;

		sc_seek(base);
		n = sc_read(buf, sc_min(n, end - base));
		if (n == 0)
			break;
		for (u32 i = 0; i < n; i++) {
			if (!sc_is_free_byte(buf[i])) {
				run = 0;
				start = base + i + 1;
			} else if (++run >= size) {
				return start;
			}
		}
		base += n;
		if (bank) {
			run = 0;
			start = base;
		}
	}
	return 0;
}

unsigned int SolarVerifyFreeSpace(unsigned int AddressStart,
				  unsigned int AddressEnd, unsigned int Size,
				  unsigned int BankType)
{
	u32 file_size, h, end, found;
	/* 0 would mean "not found" */
	u32 start = AddressStart ? AddressStart : 1;
	u8 *buf;

	if (!sc_is_open())
		return 0;
	file_size = sc_file_size();
	h = sc_header_size(file_size);
	if (BankType != SC_NOBANK && start < h)
		start = h;
	end = sc_min(AddressEnd, file_size);
	if (start > end || Size > end - start)
		return 0;
	buf = malloc(0x10000);
	if (!buf)
		return 0;
	found = find_free(buf, start, end, Size, h, bank_size(BankType));
	free(buf);
	return found;
}

/* ------------------------------ checksum ----------------------------- */

/* ExHiROM, ExLoROM: the header that matters is after 4 MB */
#define EXTENDED 0x400000u

static int header_at(u32 at, int hirom)
{
	u8 map = 0;

	if (at + BANK > sc_file_size() || checksum_xor(at) != 0xffff)
		return 0;
	sc_seek(at + ROM_MAP);
	sc_read(&map, 1);
	return ((map & 0xf) == 1 || (map & 0xf) == 5) == hirom;
}

/* Position of the internal header, to which ROM_CHECKSUM, etc. are added. */
static u32 find_header(u32 h)
{
	static const u32 bases[] = { EXTENDED, 0 };

	for (u32 i = 0; i < 2; i++)
		for (u32 hirom = 0; hirom < 2; hirom++)
			if (header_at(h + bases[i] + hirom * BANK, (int)hirom))
				return h + bases[i] + hirom * BANK;
	return SC_NIL;
}

unsigned int SolarGetROMType(void)
{
	u32 size = sc_file_size(), h = sc_header_size(size), at;
	u8 b[2] = { 0, 0 };

	at = sc_is_open() && size > h ? find_header(h) : SC_NIL;
	if (at == SC_NIL)
		return SC_NOBANK;
	sc_seek(at + ROM_MAP);
	sc_read(b, 2);
	switch (b[0] & 0xf) {
	case 1:
	case 0xa: /* SPC7110 */
		return SC_HIROM;
	case 5:
		return SC_EXHIROM;
	case 0:
		if (b[1] >= CHIP_SUPERFX && b[1] <= CHIP_SUPERFX_LAST)
			return SC_SUPERFXROM;
		break;
	default:
		break;
	}
	return size - h > EXTENDED ? SC_EXLOROM : SC_LOROM;
}

static u32 sum_bytes(u32 at, u32 size)
{
	u8 buf[0x1000];
	u32 sum = 0, n;

	sc_seek(at);
	for (; size > 0; size -= n) {
		n = sc_read(buf, sc_min(size, sizeof(buf)));
		if (n == 0)
			break;
		for (u32 i = 0; i < n; i++)
			sum += buf[i];
	}
	return sum;
}

/*
 * The console sees the end of an incomplete ROM repeated up to the next power
 * of 2.
 */
static u32 sum_mirrored(u32 at, u32 size)
{
	u32 whole = 1, rest, mirror = 1;

	while (whole <= size / 2)
		whole *= 2;
	rest = size - whole;
	if (rest == 0)
		return sum_bytes(at, size);
	while (mirror < rest)
		mirror *= 2;
	return sum_bytes(at, whole) +
	       sum_mirrored(at + whole, rest) * (whole / mirror);
}

unsigned int SolarFixChecksum(void)
{
	static const u8 neutral[4] = { 0xff, 0xff, 0, 0 };
	u32 size = sc_file_size(), h = sc_header_size(size), at, sum;
	u8 b[4];

	if (!sc_is_writable() || size <= h)
		return 0;
	at = find_header(h);
	if (at == SC_NIL)
		return 0;
	at += ROM_COMPLEMENT;
	sc_seek(at);
	sc_write(neutral, 4);
	sum = sum_mirrored(h, size - h) & 0xffff;
	b[0] = (u8)~sum;
	b[1] = (u8)(~sum >> 8);
	b[2] = (u8)sum;
	b[3] = (u8)(sum >> 8);
	sc_seek(at);
	return sc_write(b, 4) == 4 ? sum : 0;
}
