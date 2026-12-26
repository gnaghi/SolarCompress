/*
 * test_search.c - recognizing formats, finding and replacing blocks, in a small
 * LoROM ROM made here.
 */
#include <stdio.h>
#include <string.h>

#include "solar_compress.h"
#include "testing.h"

#define ROM_SIZE 0x40000u
#define TABLE 0x8000u /* pointers of 3 bytes */
#define BLOCKS 0x10000u
#define NUM_BLOCKS 12u
#define BLOCK_SIZE 0x800u

static u8 rom[ROM_SIZE], before[ROM_SIZE];
static u8 clear[NUM_BLOCKS][BLOCK_SIZE];
static unsigned int address[NUM_BLOCKS + 1];

/* Tiles: gradients and shapes, closer to a game than noise. */
static void draw_tiles(u8 *p, unsigned int n, unsigned int kind)
{
	memset(p, 0, n);
	for (unsigned int i = 0; i + 1 < n; i += 2) {
		unsigned int y = i / 2 % 8, tile = i / 32,
			     w = (tile * 5 + kind + y) % 9;

		p[i] = (u8)(0xff00 >> w);
		p[i + 1] = i % 32 < 16 ? (u8)(p[i] ^ p[i] >> 1) :
					 (u8)(tile % 3 ? 0xffu >> y : rnd(4));
	}
}

static void set_pointer(unsigned int at, unsigned int target)
{
	unsigned int p = SolarPCtoSNES(target, SC_LOROM, SC_NOHEADER);

	rom[at] = (u8)p;
	rom[at + 1] = (u8)(p >> 8);
	rom[at + 2] = (u8)(p >> 16);
}

static unsigned int sum_of_rom(void)
{
	unsigned int sum = 0;

	for (unsigned int i = 0; i < ROM_SIZE; i++)
		sum += rom[i];
	return sum & 0xffff;
}

static void make_rom(unsigned int format)
{
	unsigned int at = BLOCKS;

	memset(rom, 0, sizeof(rom));
	seed = 7;
	/* noise everywhere before the blocks, except in the header */
	for (unsigned int i = 0; i < BLOCKS; i++)
		rom[i] = (u8)rnd(256);
	memset(rom + 0x7fb0, 0, 0x50);
	rom[0x7fd5] = 0x20;
	rom[0x7fd7] = 8;
	rom[0x7fdc] = rom[0x7fdd] = 0xff;
	for (unsigned int i = 0; i < NUM_BLOCKS; i++) {
		draw_tiles(clear[i], BLOCK_SIZE, i);
		address[i] = at;
		set_pointer(TABLE + 3 * i, at);
		at += SolarRecompress(clear[i], rom + at, BLOCK_SIZE, 0x1000,
				      format, 0);
	}
	address[NUM_BLOCKS] = at;
	SolarOpenRAMFile(rom, SC_READWRITE, ROM_SIZE);
	SolarFixChecksum();
	memcpy(before, rom, ROM_SIZE);
}

static void test_detect(unsigned int format)
{
	SolarBlock b[3];
	unsigned int n;

	make_rom(format);
	n = SolarDetect(address[3], b, 3);
	check(n >= 1 && b[0].Format == format && b[0].Address == address[3] &&
		      b[0].End == address[4] && b[0].Size == BLOCK_SIZE,
	      "first format", format, n ? b[0].Format : 0);
	check(n >= 1 && b[0].Score > 25 && b[0].Score <= 100, "score", format,
	      n ? b[0].Score : 0);
	for (unsigned int i = 1; i < n; i++)
		check(b[i].Score <= b[i - 1].Score, "order", format, i);
	check(SolarDetect(address[3], b, 0) == 0, "no room", format, 0);
	check(SolarDetect(ROM_SIZE, b, 3) == 0, "after the end", format, 0);
	n = SolarDetect(ROM_SIZE - 0x1000, b, 3);
	check(n == 0 || b[0].Score < 30, "zero bytes", format, 0);
	check(memcmp(rom, before, ROM_SIZE) == 0, "unchanged ROM", format, 0);
	SolarCloseFile();
	check(SolarDetect(0, b, 3) == 0, "nothing open", format, 0);
}

static int count_calls(unsigned int percent, unsigned int blocks, void *user)
{
	unsigned int *calls = user;

	check(percent <= 100, "progress", percent, blocks);
	return ++calls[0] != calls[1];
}

/* All the blocks, and only them, with these `flags`. */
static void check_scan(unsigned int format, unsigned int flags,
		       const unsigned int *formats, unsigned int start,
		       unsigned int end)
{
	static SolarBlock b[64];
	unsigned int calls[2] = { 0, 0 }, n;

	n = SolarScan(start, end, formats, 1, flags, b, 64, count_calls, calls);
	/* Without a list of formats, noise may give a single false block. */
	if (!formats && n == NUM_BLOCKS + 1 && b[0].Address < BLOCKS)
		memmove(b, b + 1, --n * sizeof(*b));
	check(n == NUM_BLOCKS, "number of blocks", format, n);
	for (unsigned int i = 0; i < n && i < NUM_BLOCKS; i++)
		check(b[i].Address == address[i] &&
			      b[i].End == address[i + 1] &&
			      b[i].Format == format && b[i].Size == BLOCK_SIZE,
		      "block found", format, i);
	check(calls[0] != 0, "progress reported", format, 0);
}

static void test_scan(unsigned int format)
{
	SolarBlock b[2] = { { 0, 0, 0, 0, 0 }, { 0, 0, 77, 0, 0 } };
	unsigned int calls[2] = { 0, 1 };
	FILE *f;

	make_rom(format);
	check_scan(format, 0, NULL, 0, 0);
	check_scan(format, 0, &format, 0, 0);
	check(SolarScan(0, 0, &format, 1, 0, b, 1, NULL, NULL) == NUM_BLOCKS &&
		      b[0].Address == address[0] && b[1].Format == 77,
	      "limited room", format, 0);
	check(SolarScan(0, 0, &format, 1, 0, NULL, 0, count_calls, calls) <
		      NUM_BLOCKS,
	      "stop requested", format, 0);
	/* Without pointers: the first block is at the start of a bank. */
	memset(rom + TABLE, 0, 3 * NUM_BLOCKS);
	check_scan(format, 0, NULL, 0, 0);
	check_scan(format, SC_SCAN_EVERY_BYTE, &format, BLOCKS - 0x20,
		   BLOCKS + 0x6000);

	/* The same thing in a file. */
	memcpy(rom, before, ROM_SIZE);
	SolarCloseFile();
	f = fopen("search.tmp", "wb");
	check(f && fwrite(rom, 1, ROM_SIZE, f) == ROM_SIZE, "file", 0, 0);
	if (f)
		fclose(f);
	SolarOpenFile("search.tmp", SC_READONLY);
	check_scan(format, 0, &format, 0, 0);
	check(SolarGetFileSize() == ROM_SIZE, "file still open", 0, 0);
	SolarCloseFile();
	remove("search.tmp");
}

/* Content of the file written by SolarSaveBlocks. */
static const char *listing(const SolarBlock *b, unsigned int n,
			   unsigned int type)
{
	static char text[4096];
	size_t size = 0;
	FILE *f;

	check(SolarSaveBlocks(b, n, "report.tmp", type), "list written", type,
	      n);
	f = fopen("report.tmp", "rb");
	if (f) {
		size = fread(text, 1, sizeof(text) - 1, f);
		fclose(f);
	}
	text[size] = 0;
	remove("report.tmp");
	return text;
}

static void test_report(void)
{
	static const SolarBlock b[2] = { { 0x10000, 0x10123, SC_LZ2, 2048, 97 },
					 { 0x18000, 0x18010, 9999, 32, 5 } };
	static const char *const closed[] = {
		"address   end       snes     packed  size   chance  format\n"
		"0x010000  0x010123  -           291   2048     97%    1 SC_LZ2\n"
		"0x018000  0x018010  -            16     32      5%  9999 \n",
		"{\n  \"count\": 2,\n  \"rom_type\": null,\n  \"blocks\": [\n"
		"    {\"address\": 65536, \"end\": 65827, \"hex\": \"0x010000\", \"snes\": null, \"packed\": 291, \"size\": 2048, \"score\": 97, \"format\": 1, \"name\": \"SC_LZ2\"},\n"
		"    {\"address\": 98304, \"end\": 98320, \"hex\": \"0x018000\", \"snes\": null, \"packed\": 16, \"size\": 32, \"score\": 5, \"format\": 9999, \"name\": null}\n"
		"  ]\n}\n",
		"#ifndef SOLAR_BLOCKS_H\n#define SOLAR_BLOCKS_H\n\n"
		"#include <solar_compress.h>\n\n"
		"#define SOLAR_BLOCKS_COUNT 2\n\n"
		"/* Address, End, Format, Size, Score */\n"
		"static const SolarBlock solar_blocks[] = {\n"
		"\t{ 0x010000, 0x010123, SC_LZ2, 2048, 97 },\n"
		"\t{ 0x018000, 0x018010, 9999, 32, 5 },\n"
		"};\n\n#endif\n",
		"address,end,snes,packed,size,score,format,name\n"
		"0x010000,0x010123,,291,2048,97,1,SC_LZ2\n"
		"0x018000,0x018010,,16,32,5,9999,\n",
	};
	static const char *const snes[] = { " 02:8000 ",
					    "\"snes\": \"02:8000\"",
					    " /* $02:8000 */", ",02:8000," };

	for (unsigned int type = 0; type < 4; type++) {
		check(!strcmp(listing(b, 2, type), closed[type]),
		      "list without a ROM", type, 0);
		check(strlen(listing(NULL, 0, type)) > 20, "empty list", type,
		      0);
	}
	make_rom(SC_LZ2);
	for (unsigned int type = 0; type < 4; type++)
		check(strstr(listing(b, 2, type), snes[type]) != NULL,
		      "SNES address", type, 0);
	SolarCloseFile();
	check(!SolarSaveBlocks(b, 2, "report.tmp", 4), "unknown type", 4, 0);
	check(!SolarSaveBlocks(NULL, 2, "report.tmp", 0), "without blocks", 0,
	      0);
	check(!SolarSaveBlocks(b, 2, "missing/report.tmp", 0),
	      "impossible file", 0, 0);

	check(!strcmp(SolarGetFormatName(SC_FF6), "SC_FF6"), "name", SC_FF6, 0);
	check(SolarGetFormatName(255) == NULL, "without a name", 255, 0);
	for (unsigned int f = 0; f < 300; f++) {
		static u8 out[0x10000];
		static const u8 zeros[0x100];

		if (SolarRecompress(zeros, out, sizeof(zeros), sizeof(out), f,
				    0))
			check(SolarGetFormatName(f) != NULL, "name", f, 0);
	}
}

static SolarReplacement replacement(const void *source, unsigned int size,
				    unsigned int i, unsigned int format,
				    const SolarPointer *p, unsigned int n)
{
	SolarReplacement r;

	memset(&r, 0, sizeof(r));
	r.Source = source;
	r.DataSize = size;
	r.Address = address[i];
	r.Format = format;
	r.Pointers = p;
	r.NumPointers = n;
	return r;
}

static int holds(unsigned int at, unsigned int format, const u8 *data,
		 unsigned int size)
{
	static u8 out[0x10000];

	return SolarDecompress(out, at, sizeof(out), format, 0, NULL) == size &&
	       memcmp(out, data, size) == 0;
}

static int checksum_is_right(void)
{
	unsigned int sum = rom[0x7fde] | (unsigned int)rom[0x7fdf] << 8;

	return sum == sum_of_rom();
}

static void test_replace(unsigned int format)
{
	static u8 noise[BLOCK_SIZE], flat[BLOCK_SIZE];
	SolarPointer p[4];
	SolarReplacement r;
	unsigned int at, n;

	for (unsigned int i = 0; i < BLOCK_SIZE; i++)
		noise[i] = (u8)rnd(256);

	make_rom(format);
	/* Sequences of bytes may look like a pointer by chance. */
	n = SolarFindPointers(address[2], 0, p, 4);
	check(n >= 1 && n <= 4 && p[0].Low == TABLE + 6 &&
		      p[0].High == TABLE + 7 && p[0].Bank == TABLE + 8,
	      "pointer", format, n);

	/* Smaller: in place, and the rest is erased. */
	r = replacement(flat, BLOCK_SIZE, 2, format, NULL, 0);
	check(SolarReplaceBlock(&r) == address[2], "in place", format, 0);
	check(holds(address[2], format, flat, BLOCK_SIZE), "read back", format,
	      0);
	check(rom[address[3] - 1] == 0 && r.PackedSize != 0 &&
		      rom[address[2] + r.PackedSize] == 0,
	      "rest erased", format, 0);
	check(holds(address[3], format, clear[3], BLOCK_SIZE), "next block",
	      format, 0);
	check(checksum_is_right(), "checksum", format, 0);

	/* Too large and without a pointer: nothing changes. */
	make_rom(format);
	r = replacement(noise, BLOCK_SIZE, 2, format, NULL, 0);
	check(SolarReplaceBlock(&r) == 0 && r.PackedSize > BLOCK_SIZE / 2 &&
		      memcmp(rom, before, ROM_SIZE) == 0,
	      "refused without a pointer", format, 0);
	/* A pointer that leads elsewhere. */
	p[1].Low = TABLE + 9;
	p[1].High = TABLE + 10;
	p[1].Bank = TABLE + 11;
	r = replacement(noise, BLOCK_SIZE, 2, format, p, 2);
	check(SolarReplaceBlock(&r) == 0 && memcmp(rom, before, ROM_SIZE) == 0,
	      "wrong pointer refused", format, 0);

	/* Too large: elsewhere, the pointer follows, the old one is erased. */
	r.NumPointers = 1;
	at = SolarReplaceBlock(&r);
	check(at >= address[NUM_BLOCKS] && holds(at, format, noise, BLOCK_SIZE),
	      "moved", format, at);
	check(SolarFindPointers(at, 0, p, 1) == 1 && p[0].Low == TABLE + 6,
	      "pointer moved", format, 0);
	n = SolarFindPointers(address[2], 0, NULL, 0);
	check(n != 0 || (rom[address[2]] == 0 && rom[address[3] - 1] == 0),
	      "old one erased", format, n);
	check(holds(address[1], format, clear[1], BLOCK_SIZE) &&
		      holds(address[3], format, clear[3], BLOCK_SIZE),
	      "neighbors", format, 0);
	check(SolarGetRatAreaSize(at, 0) == r.PackedSize, "tag", format, 0);
	check(checksum_is_right(), "checksum", format, 1);

	/* No room: nothing changes. */
	make_rom(format);
	r.Address = address[2];
	r.MinRange = 0x8100;
	r.MaxRange = 0xf000;
	check(SolarReplaceBlock(&r) == 0 && memcmp(rom, before, ROM_SIZE) == 0,
	      "refused without room", format, 0);
	SolarCloseFile();
}

/* Bytes in separate tables, then a pointer of 16 bits. */
static void test_pointer_kinds(void)
{
	static u8 noise[BLOCK_SIZE];
	SolarPointer p = { TABLE + 0x100, TABLE + 0x180, TABLE + 0x200 };
	SolarReplacement r;
	unsigned int at, value;

	for (unsigned int i = 0; i < BLOCK_SIZE; i++)
		noise[i] = (u8)rnd(256);
	make_rom(SC_LZ2);
	value = SolarPCtoSNES(address[2], SC_LOROM, SC_NOHEADER) | 0x800000;
	rom[p.Low] = (u8)value;
	rom[p.High] = (u8)(value >> 8);
	rom[p.Bank] = (u8)(value >> 16);
	r = replacement(noise, BLOCK_SIZE, 2, SC_LZ2, &p, 1);
	at = SolarReplaceBlock(&r);
	value = SolarPCtoSNES(at, SC_LOROM, SC_NOHEADER) | 0x800000;
	check(at != 0 && rom[p.Low] == (u8)value &&
		      rom[p.High] == (u8)(value >> 8) &&
		      rom[p.Bank] == (u8)(value >> 16),
	      "separate tables, banks 80 and up", SC_LZ2, at);
	/* The pointer of the table still leads to the old block. */
	check(holds(address[2], SC_LZ2, clear[2], BLOCK_SIZE),
	      "old one kept if still in use", SC_LZ2, 0);

	make_rom(SC_LZ2);
	p.Low = TABLE + 6;
	p.High = TABLE + 7;
	p.Bank = SC_NO_BANK_BYTE;
	r = replacement(noise, BLOCK_SIZE, 2, SC_LZ2, &p, 1);
	at = SolarReplaceBlock(&r);
	check(at != 0 && at / 0x8000 == address[2] / 0x8000 &&
		      holds(at, SC_LZ2, noise, BLOCK_SIZE) &&
		      SolarFindPointers(at, 0, NULL, 0) == 1,
	      "16 bits, same bank", SC_LZ2, at);

	/* A read-only ROM. */
	SolarOpenRAMFile(rom, SC_READONLY, ROM_SIZE);
	check(SolarReplaceBlock(&r) == 0, "read only", SC_LZ2, 0);
	SolarCloseFile();
}

/*
 * Two chains of blocks, separated by the zeros that end a bank. In this format,
 * they read as a block of 64 KiB, which covers the second chain.
 */
static void test_scan_padding(void)
{
	const unsigned int bank = BLOCKS + 0x8000, format = SC_GUN_HAZARD;
	unsigned int size, zeros, found, n, end = bank;
	static SolarBlock b[64];

	make_rom(format);
	size = address[NUM_BLOCKS] - BLOCKS;
	for (zeros = 5; zeros < 8; zeros++) {
		memset(rom + BLOCKS, 0, ROM_SIZE - BLOCKS);
		memset(rom + TABLE, 0, 3 * NUM_BLOCKS);
		memcpy(rom + bank - zeros - size, before + BLOCKS, size);
		memcpy(rom + bank, before + BLOCKS, size);
		SolarDecompress(NULL, bank - zeros, 0x10000, format, 0, &end);
		check(end > bank + size, "false block", format, zeros);
		n = SolarScan(0, 0, &format, 1, 0, b, 64, NULL, NULL);
		found = 0;
		for (unsigned int i = 0; i < n && i < 64; i++)
			for (unsigned int k = 0; k < NUM_BLOCKS; k++)
				found += b[i].Address ==
						 address[k] - BLOCKS + bank ||
					 b[i].Address == address[k] - BLOCKS +
								 bank - zeros -
								 size;
		check(found == 2 * NUM_BLOCKS, "blocks after padding", format,
		      found);
	}
	SolarCloseFile();
}

int main(void)
{
	static const unsigned int formats[] = { SC_LZ2, SC_LZ5,
						SC_TALES_OF_PHANTASIA };

	SolarSetFreeBytes(0);
	test_report();
	for (unsigned int i = 0; i < sizeof(formats) / sizeof(formats[0]);
	     i++) {
		test_detect(formats[i]);
		test_scan(formats[i]);
		test_replace(formats[i]);
	}
	test_scan_padding();
	test_pointer_kinds();
	return report();
}
