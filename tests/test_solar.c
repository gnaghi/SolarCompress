/*
 * test_solar.c - standalone tests.
 *
 * The fingerprints of the `golden` table were computed with the original DLL
 * (version 2.00, x64) on the same data: they check that the compression stays
 * identical to the byte.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solar_compress.h"

#define SAMPLE_SIZE 0x1000u
#define SAMPLES 4
#define UNKNOWN_FORMAT 255 /* number still free */

typedef unsigned char u8;

static int failures, checks;

#define CHECK(cond)                                                      \
	do {                                                             \
		checks++;                                                \
		if (!(cond)) {                                           \
			failures++;                                      \
			printf("FAILED line %d: %s\n", __LINE__, #cond); \
		}                                                        \
	} while (0)

static unsigned int seed;

static unsigned int rnd(unsigned int n)
{
	seed = (seed * 1103515245u + 12345u) & 0xffffffffu;
	return (seed >> 8) % n;
}

/*
 * 0: various patterns; 1: few colors, many zeros; 2: noise;
 * 3: fixed bytes interleaved with noise, with periods of 2 to 4.
 */
static void make_sample(u8 *p, int kind)
{
	unsigned int i = 0;

	seed = 42u + (unsigned int)kind;
	while (kind == 3 && i < SAMPLE_SIZE) {
		unsigned int period = 2 + rnd(3), n = period * (2 + rnd(30)),
			     fixed = rnd(0x10000);
		for (unsigned int k = 0; k < n && i < SAMPLE_SIZE; k++, i++)
			p[i] = (u8)(k % period == period - 1 ?
					    rnd(256) :
					    fixed >> (k % period * 4));
	}
	while (i < SAMPLE_SIZE) {
		unsigned int n = 1 + rnd(40), type = rnd(kind == 2 ? 1 : 6),
			     a = rnd(kind ? 16 : 256);
		unsigned int back = i ? 1 + rnd(i) : 0;

		for (; n > 0 && i < SAMPLE_SIZE; n--, i++) {
			switch (type) {
			case 0:
				p[i] = (u8)rnd(kind == 1 ? 16 : 256);
				break;
			case 1:
				p[i] = (u8)a;
				break;
			case 2:
				p[i] = (u8)(a + (i & 1));
				break;
			case 3:
				p[i] = (u8)(a + i);
				break;
			case 4:
				p[i] = back ? p[i - back] : 0;
				break;
			default:
				p[i] = 0;
				break;
			}
		}
	}
}

static unsigned int fnv(const u8 *p, unsigned int n)
{
	unsigned int h = 2166136261u;

	while (n-- > 0)
		h = ((h ^ *p++) * 16777619u) & 0xffffffffu;
	return h;
}

static unsigned int format2_for(unsigned int format)
{
	if (format == SC_LZ16)
		return SAMPLE_SIZE / 0x200; /* height in tiles */
	return format == SC_LZ21 ? SAMPLE_SIZE : 0;
}

static const struct {
	unsigned int format, size[SAMPLES], hash[SAMPLES];
} golden[] = {
#include "data/golden.inc"
};

#ifndef SC_GENERATE_GOLDEN

static void test_codecs(void)
{
	static u8 src[SAMPLE_SIZE], packed[0x10000], out[0x10000];

	for (size_t i = 0; i < sizeof(golden) / sizeof(golden[0]); i++) {
		for (int k = 0; k < SAMPLES; k++) {
			unsigned int f = golden[i].format, f2 = format2_for(f),
				     n, m, last = 0;

			make_sample(src, k);
			n = SolarRecompress(src, packed, SAMPLE_SIZE,
					    sizeof(packed), f, f2);
			CHECK(n == golden[i].size[k]);
			CHECK(fnv(packed, n) == golden[i].hash[k]);

			SolarOpenRAMFile(packed, SC_READONLY, n);
			m = SolarDecompress(out, 0,
					    f >= SC_RLE1 ? SAMPLE_SIZE :
							   sizeof(out),
					    f, f2, &last);
			CHECK(m == SAMPLE_SIZE);
			CHECK(memcmp(out, src, SAMPLE_SIZE) == 0);
			CHECK(last == n);
			CHECK(SolarDecompress(NULL, 0, 0, UNKNOWN_FORMAT, 0,
					      NULL) == 0);
			SolarCloseFile();
		}
	}
}

/* A final literal one or two bytes too long for a single command. */
static void test_long_literals(void)
{
	static const unsigned int formats[] = { SC_LZ1,	 SC_LZ2, SC_LZ4,
						SC_LZ5,	 SC_LZ7, SC_LZ20,
						SC_RLE1, SC_RLE2 };
	static u8 src[0x500], packed[0x1000], out[0x10000];

	for (unsigned int i = 0; i < sizeof(src); i++)
		src[i] = (u8)(i * i * 37u + (i >> 3) * 91u + (i >> 7));
	for (size_t i = 0; i < sizeof(formats) / sizeof(formats[0]); i++) {
		for (unsigned int n = 1; n <= sizeof(src); n++) {
			unsigned int size = SolarRecompress(
				src, packed, n, sizeof(packed), formats[i], 0);
			SolarOpenRAMFile(packed, SC_READONLY, size);
			if (SolarDecompress(out, 0, n, formats[i], 0, NULL) !=
				    n ||
			    memcmp(out, src, n)) {
				printf("format %u, %u bytes\n", formats[i], n);
				CHECK(!"round trip");
				break;
			}
		}
	}
	SolarCloseFile();
}

static void test_addresses_and_colors(void)
{
	static const unsigned int types[] = { SC_LOROM,	     SC_HIROM,
					      SC_EXHIROM,    SC_EXLOROM,
					      SC_LOROM_2,    SC_HIROM_2,
					      SC_SUPERFXROM, SC_SUPERFXROM_2 };

	CHECK(SolarVersion() == 110);
	CHECK(SolarSNEStoPC(0x05d8e2, SC_LOROM, SC_HEADER) == 0x02dae2);
	CHECK(SolarPCtoSNES(0x02dae2, SC_LOROM, SC_HEADER) == 0x05d8e2);
	for (size_t t = 0; t < sizeof(types) / sizeof(types[0]); t++)
		for (unsigned int pc = 0; pc < 0x300000; pc += 0x1234)
			if (SolarSNEStoPC(SolarPCtoSNES(pc, types[t], 0),
					  types[t], 0) != pc) {
				CHECK(!"address round trip");
				break;
			}
	CHECK(SolarSNEStoPCRGB(0x7fff) == 0xffffff);
	CHECK(SolarSNEStoPCRGB(0x7fff | SC_RGB_OLD) == 0xf8f8f8);
	for (unsigned int c = 0; c < 0x8000; c++)
		if (SolarPCtoSNESRGB(SolarSNEStoPCRGB(c)) != c) {
			CHECK(!"color round trip");
			break;
		}
}

static void test_graphics(void)
{
	static u8 src[SAMPLE_SIZE], map[SAMPLE_SIZE * 8], back[SAMPLE_SIZE];
	unsigned int image[64], palette[256];

	make_sample(src, 0);
	for (unsigned int bpp = 1; bpp <= 9; bpp++) {
		unsigned int type = bpp == 9 ? SC_4BPP_GBA : bpp,
			     size = bpp == 9 ? 32 : bpp * 8;
		CHECK(SolarCreatePixelMap(src, map, 16, type) == 1);
		CHECK(SolarCreateBppMap(map, back, 16, type) == 1);
		CHECK(memcmp(src, back, (size_t)size * 16) == 0);
	}
	CHECK(SolarCreatePixelMap(src, map, 1, 99) == 0);

	memset(map, 0, 64);
	map[1] = 5;
	for (unsigned int i = 0; i < 256; i++)
		palette[i] = i;
	memset(image, 0, sizeof(image));
	CHECK(SolarRender8x8(image, 8, 8, 0, 0, map, palette, 0x0400,
			     SC_DRAW) == 1);
	CHECK(image[1] == 16 + 5 && image[0] == 0 && image[6] == 0);
	CHECK(SolarRender8x8(image, 8, 8, 0, 0, map, palette, 0x4400,
			     SC_DRAW) == 1);
	CHECK(image[6] == 16 + 5);
	CHECK(SolarRender8x8(image, 8, 8, 8, 0, map, palette, 0, SC_DRAW) == 0);
	CHECK(SolarRender8x8(image, 8, 8, 0, 0, map, palette, 0,
			     SC_PRIORITY_1) == 0);
}

static void test_rom_and_rats(void)
{
	static u8 rom[0x200000];
	u8 data[100], check[100];
	unsigned int a, b;

	memset(rom, 0xaa, 0x80000);
	memset(rom + 0x40000, 0, 0x10000);
	memset(data, 0x5a, sizeof(data));
	SolarSetFreeBytes(0);
	CHECK(SolarOpenRAMFile(rom, SC_READWRITE | SC_LOCKARRAYSIZE_2,
			       0x80000) == rom);
	CHECK(SolarGetFileSize() == 0x80000);
	CHECK(SolarVerifyFreeSpace(0x10, 0x80000, 0x100, SC_LOROM) == 0x40000);

	a = SolarWriteRatArea(data, sizeof(data), 0, 0, 0x80000,
			      RATF_LOROM | RATF_NOERRORLOG);
	CHECK(a == 0x40008);
	CHECK(memcmp(rom + 0x40000, "STAR\x63\x00\x9c\xff", 8) == 0);
	CHECK(SolarGetRatAreaSize(a, 0) == sizeof(data));
	b = SolarWriteRatArea(data, sizeof(data), 0, 0, 0x80000,
			      RATF_LOROM | RATF_NOERRORLOG);
	CHECK(b == a + sizeof(data) + 8);
	CHECK(SolarReadFile(check, sizeof(check), b, SC_SEEK) != 0);
	CHECK(memcmp(check, data, sizeof(data)) == 0);
	/* A requested area that is too large stops at the next tag. */
	CHECK(SolarEraseRatArea(a, 0, RATF_NOERRORLOG) == sizeof(data));
	CHECK(SolarGetRatAreaSize(a, 0) == 0 &&
	      SolarGetRatAreaSize(b, 0) == sizeof(data));
	CHECK(SolarEraseArea(b - 8, sizeof(data) + 8) == 1);
	CHECK(SolarVerifyFreeSpace(0x10, 0x80000, 0x8000, SC_LOROM) == 0x40000);

	/* fixed size */
	CHECK(SolarWriteFile(data, 1, 0x80000, SC_SEEK) == 0);
	CHECK(SolarExpandROM(8) == 8);
	CHECK(SolarGetFileSize() == 0x100000 && rom[0x80000] == 0);
	CHECK(SolarCloseFile() == 1);
	CHECK(SolarCloseFile() == 0);
	CHECK(SolarGetFileSize() == 0);
}

static void put_file(const char *name, const u8 *p, unsigned int n)
{
	CHECK(SolarOpenFile(name, SC_CREATEREADWRITE));
	CHECK(n == 0 || SolarWriteFile(p, n, 0, SC_SEEK) != 0);
	CHECK(SolarCloseFile());
}

/* Reads at most `max` bytes; returns the size of the file. */
static unsigned int get_file(const char *name, u8 *p, unsigned int max)
{
	unsigned int n;

	CHECK(SolarOpenFile(name, SC_READONLY));
	n = SolarGetFileSize();
	if (n != 0)
		CHECK(SolarReadFile(p, n < max ? n : max, 0, SC_SEEK) != 0);
	SolarCloseFile();
	return n;
}

static void test_files_and_ips(void)
{
	/*
	 * Difference at 0x454f46 ("EOF") followed by a run: the DLL looped
	 * forever there.
	 */
	enum { SIZE = 0x455000 };
	u8 *old = calloc(1, SIZE), *new = calloc(1, SIZE), *p;

	if (!old || !new) {
		CHECK(!"memory");
		free(old);
		free(new);
		return;
	}
	new[5] = 1;
	memset(new + 0x454f46, 7, 0x40);
	put_file("t_old.bin", old, SIZE);
	put_file("t_new.bin", new, SIZE);
	CHECK(SolarIPSCreate(NULL, "t.ips", "t_old.bin", "t_new.bin",
			     SC_IPSQUIET) == 1);
	CHECK(SolarIPSApply(NULL, "t.ips", "t_old.bin", SC_IPSQUIET) == 1);
	p = SolarOpenRAMFile((void *)"t_old.bin",
			     SC_CREATEARRAY | SC_READWRITE | SC_SAVEONCLOSE, 0);
	CHECK(p != NULL && SolarGetFileSize() == SIZE &&
	      memcmp(p, new, SIZE) == 0);
	if (p)
		p[0] = 0x77;
	CHECK(SolarCloseFile() == 1);
	CHECK(SolarOpenFile("t_old.bin", SC_READONLY));
	CHECK(SolarReadFile(old, 1, 0, SC_SEEK) != 0 && old[0] == 0x77);
	CHECK(SolarWriteFile(old, 1, 0, SC_SEEK) == 0);
	SolarCloseFile();
	CHECK(SolarOpenFile("missing-file", SC_READONLY) == 0);
	CHECK(SolarIPSApply(NULL, NULL, NULL, 0) == 0);
	remove("t_old.bin");
	remove("t_new.bin");
	remove("t.ips");
	free(old);
	free(new);
}

/* Patch written by hand, with the four commands and metadata. */
static void test_bps_apply(void)
{
	static const u8 source[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };
	static const char target[] = "ABxyzEFxyzEEFxyz";
	static const u8 patch[] = {
		'B',  'P',  'S',  '1',	0x88, 0x90,
		0x82, 'm',  'd',  0x84, /* SOURCE_READ 2     : AB */
		0x89, 'x',  'y',  'z', /* TARGET_READ 3     : xyz */
		0x86, 0x88, /* SOURCE_COPY 2, +4 : EF */
		0x8f, 0x84, /* TARGET_COPY 4, +2 : xyzE */
		0x93, 0x83, /* TARGET_COPY 5, -1 : EFxyz */
		0x1c, 0xb6, 0xdc, 0x68, 0x73, 0xda,
		0x0b, 0xc5, 0x8f, 0x5f, 0x4d, 0x2d
	};
	u8 bad[sizeof(patch)], out[32];

	put_file("t.bps", patch, sizeof(patch));
	put_file("t_rom.bin", source, sizeof(source));
	CHECK(SolarBPSApply(NULL, "t.bps", "t_rom.bin", SC_IPSQUIET) == 1);
	CHECK(get_file("t_rom.bin", out, sizeof(out)) == sizeof(target) - 1);
	CHECK(memcmp(out, target, sizeof(target) - 1) == 0);
	/* Already applied: refused, and the file stays unchanged. */
	CHECK(SolarBPSApply(NULL, "t.bps", "t_rom.bin", SC_IPSQUIET) == 0);
	CHECK(get_file("t_rom.bin", out, sizeof(out)) == sizeof(target) - 1);

	/* Any modified byte must be detected. */
	put_file("t_rom.bin", source, sizeof(source));
	for (size_t i = 0; i < sizeof(patch); i++) {
		memcpy(bad, patch, sizeof(patch));
		bad[i] ^= 0x11;
		put_file("t.bps", bad, sizeof(bad));
		CHECK(SolarBPSApply(NULL, "t.bps", "t_rom.bin", SC_IPSQUIET) ==
		      0);
	}
	CHECK(get_file("t_rom.bin", out, sizeof(out)) == sizeof(source));
	CHECK(memcmp(out, source, sizeof(source)) == 0);
	remove("t.bps");
	remove("t_rom.bin");
}

/* Creation then application, with different sizes, zero included. */
static void test_bps_create(void)
{
	static u8 a[SAMPLE_SIZE], b[SAMPLE_SIZE], out[SAMPLE_SIZE + 1];
	static const unsigned int sizes[][2] = { { SAMPLE_SIZE, SAMPLE_SIZE },
						 { SAMPLE_SIZE, 1000 },
						 { 1000, SAMPLE_SIZE },
						 { 0, 500 },
						 { 500, 0 },
						 { 0, 0 },
						 { 1, 1 },
						 { 3, 5 } };

	for (int k = 0; k < SAMPLES; k++) {
		make_sample(a, k);
		/*
		 * A moved block, a run and a few changed bytes.
		 */
		memcpy(b, a, sizeof(b));
		memcpy(b + 0x100, a + 0x900, 0x300);
		memset(b + 0x800, 0x55, 0x200);
		for (unsigned int i = 7; i < sizeof(b); i += 501)
			b[i] ^= 0xff;
		for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
			unsigned int from = sizes[i][0], to = sizes[i][1];

			put_file("t_old.bin", a, from);
			put_file("t_new.bin", b, to);
			CHECK(SolarBPSCreate(NULL, "t.bps", "t_old.bin",
					     "t_new.bin", SC_IPSQUIET) == 1);
			CHECK(SolarBPSApply(NULL, "t.bps", "t_old.bin",
					    SC_IPSQUIET) == 1);
			CHECK(get_file("t_old.bin", out, sizeof(out)) == to);
			CHECK(memcmp(out, b, to) == 0);
			if (from == to && to == SAMPLE_SIZE)
				CHECK(get_file("t.bps", out, sizeof(out)) <
				      0x200);
		}
	}
	CHECK(SolarBPSCreate(NULL, "t.bps", "t_old.bin", "t_old.bin",
			     SC_IPSQUIET) == 0);
	CHECK(SolarBPSCreate(NULL, "t.bps", "missing-file", "t_new.bin",
			     SC_IPSQUIET) == 0);
	CHECK(SolarBPSApply(NULL, "t_new.bin", "t_old.bin", SC_IPSQUIET) == 0);
	CHECK(SolarBPSApply(NULL, NULL, NULL, 0) == 0);
	remove("t_old.bin");
	remove("t_new.bin");
	remove("t.bps");
}

/* Arbitrary data must neither crash nor loop forever. */
static void test_corrupt_input(void)
{
	static u8 junk[300], out[0x10000];

	for (int round = 0; round < 300; round++) {
		seed = 1000u + (unsigned int)round;
		for (size_t i = 0; i < sizeof(junk); i++)
			junk[i] = (u8)rnd(round % 3 ? 256 : 8);
		SolarOpenRAMFile(junk, SC_READONLY, sizeof(junk));
		for (size_t i = 0; i < sizeof(golden) / sizeof(golden[0]); i++)
			if (SolarDecompress(out, 0, sizeof(out),
					    golden[i].format, 8,
					    NULL) > sizeof(out))
				CHECK(!"size");
	}
	SolarCloseFile();
	CHECK(1);
}

/* Screen -> tiles and map -> screen, for each number of colors. */
static void test_tile_maps(void)
{
	static const unsigned int types[] = { SC_2BPP, SC_3BPP, SC_4BPP,
					      SC_8BPP, SC_MODE7_8BPP };
	enum { W = 64, H = 32, COLS = W / 8, ROWS = H / 8, TILES = 64 };
	static unsigned int palette[256], image[W * H], again[W * H];
	static u8 pixels[TILES * 64], before[TILES * 64], reserved[TILES],
		map[COLS * ROWS * 2];

	for (unsigned int i = 0; i < 256; i++)
		palette[i] = i * 0x010203u;
	for (unsigned int k = 0; k < 5; k++) {
		unsigned int type = types[k],
			     cell = type == SC_MODE7_8BPP ? 1 : 2;

		/*
		 * Empty map; tile 0 is empty, tile 1 is used by another layer.
		 */
		memset(map, 0, sizeof(map));
		memset(pixels, 0, sizeof(pixels));
		memset(pixels + 64, 1, 64);
		memset(reserved, 0, sizeof(reserved));
		reserved[1] = 1;
		for (unsigned int i = 0; i < W * H; i++)
			image[i] = palette[0];
		image[0] = palette[3]; /* two symmetric tiles */
		image[15] = palette[3];
		image[W * 20 + 30] = palette[2];
		CHECK(SolarUpdateTileMap(image, W, H, 0, 0, map, COLS, ROWS,
					 pixels, palette, type, TILES,
					 reserved) == 0);
		CHECK(pixels[64] == 1 && pixels[127] == 1);
		CHECK(cell == 1 ?
			      map[0] != map[1] :
			      map[0] == map[2] && (map[1] ^ map[3]) == 0x40);
		for (unsigned int i = 0; i < W * H; i++)
			again[i] = palette[0];
		CHECK(SolarRenderTileMap(again, W, H, 0, 0, map, COLS, ROWS,
					 pixels, palette, type, SC_DRAW) == 1);
		CHECK(memcmp(image, again, sizeof(image)) == 0);

		/* Without a change, nothing moves. */
		memcpy(before, pixels, sizeof(pixels));
		CHECK(SolarUpdateTileMap(image, W, H, 0, 0, map, COLS, ROWS,
					 pixels, palette, type, TILES,
					 reserved) == 0);
		CHECK(memcmp(before, pixels, sizeof(pixels)) == 0);
		/* Missing color, then no free tile left. */
		image[W * 9] = 0xabcdef;
		CHECK(SolarUpdateTileMap(image, W, H, 0, 0, map, COLS, ROWS,
					 pixels, palette, type, TILES,
					 reserved) == 1);
		image[W * 9] = palette[1];
		memset(reserved, 1, sizeof(reserved));
		CHECK(SolarUpdateTileMap(image, W, H, 0, 0, map, COLS, ROWS,
					 pixels, palette, type, TILES,
					 reserved) == 1);
		CHECK(SolarUpdateTileMap(image, W, H, 8, 0, map, COLS, ROWS,
					 pixels, palette, type, TILES,
					 NULL) == 0xffffffffu);
	}
	/* Palette 2 in 4bpp: the requested color exists only there. */
	memset(map, 0, sizeof(map));
	memset(pixels, 0, sizeof(pixels));
	for (unsigned int i = 0; i < W * H; i++)
		image[i] = palette[0];
	image[5] = palette[0x25];
	CHECK(SolarUpdateTileMap(image, W, H, 0, 0, map, COLS, ROWS, pixels,
				 palette, SC_4BPP, TILES, NULL) == 0);
	CHECK((map[1] >> 2 & 7) == 2);
}

static void test_mode7(void)
{
	enum { W = 256, H = 224 };
	static unsigned int palette[256], image[W * H];
	static u8 map[128 * 128], pixels[256 * 64];
	SolarMode7 r = { 0x100, 0, 0, 0x100, 0, 0, 0, 0, 0 };

	for (unsigned int i = 0; i < 256; i++) {
		palette[i] = i;
		memset(pixels + i * 64, (int)i, 64);
	}
	for (unsigned int i = 0; i < sizeof(map); i++)
		map[i] = (u8)(i % 128 + i / 128 * 3 + 1);
#define PLANE_AT(x, y) ((((x) >> 3) + ((y) >> 3) * 3 + 1) & 0xff)
#define DRAW() \
	SolarRenderMode7(image, W, H, 0, H, &r, map, pixels, palette, SC_OPAQUE)

	CHECK(DRAW() == 1); /* line 0 is not visible */
	CHECK(image[0] == PLANE_AT(0, 1) &&
	      image[W * 100 + 77] == PLANE_AT(77, 101));
	r.ScrollX = 40;
	r.ScrollY = 24;
	DRAW();
	CHECK(image[W * 100 + 77] == PLANE_AT(117, 125));
	r.Select = 3; /* two mirrors */
	DRAW();
	CHECK(image[W * 100 + 77] == PLANE_AT(40 + 255 - 77, 24 + 154));
	/* quarter turn */
	r = (SolarMode7){ 0, 0x100, -0x100, 0, 128, 112, 0, 0, 0 };
	DRAW();
	CHECK(image[W * 100 + 77] ==
	      PLANE_AT(128 + 101 - 112, 112 - (77 - 128)));
	/* half the size */
	r = (SolarMode7){ 0x200, 0, 0, 0x200, 0, 0, 0, 0, 0 };
	DRAW();
	CHECK(image[W * 50 + 60] == PLANE_AT(120, 102));

	/* Outside the plane: repeated, nothing, or tile 0. */
	r = (SolarMode7){ 0x100, 0, 0, 0x100, 0, 0, -8, 0, 0 };
	DRAW();
	CHECK(image[0] == PLANE_AT(1016, 1));
	image[0] = 0x123456;
	r.Select = 0x80;
	DRAW();
	CHECK(image[0] == 0x123456 && image[8] == PLANE_AT(0, 1));
	r.Select = 0xc0;
	DRAW();
	CHECK(image[0] == 0);

	/* A single line; color 0 transparent. */
	memset(image, 0xff, sizeof(image));
	r.Select = 0;
	r.ScrollX = 0;
	map[0] = 0;
	CHECK(SolarRenderMode7(image, W, H, 0, 1, &r, map, pixels, palette,
			       0) == 1);
	CHECK(image[0] == 0xffffffffu && image[8] == PLANE_AT(8, 1) &&
	      image[W + 8] == 0xffffffffu);
	CHECK(SolarRenderMode7(image, W, H, 0, 1, NULL, map, pixels, palette,
			       0) == 0);
#undef DRAW
#undef PLANE_AT
}

static unsigned int rom_checksum(u8 *rom, unsigned int size,
				 unsigned int header, u8 map_mode)
{
	unsigned int sum;

	for (unsigned int i = 0; i < size; i++)
		rom[i] = (u8)(i * 7 + (i >> 9));
	rom[header + 0x15] = map_mode;
	memcpy(rom + header + 0x1c, "\xff\xff\0\0", 4);
	CHECK(SolarOpenRAMFile(rom, SC_READWRITE, size) != 0);
	sum = SolarFixChecksum();
	SolarCloseFile();
	CHECK(sum ==
	      (rom[header + 0x1e] | (unsigned int)rom[header + 0x1f] << 8));
	CHECK((rom[header + 0x1c] ^ rom[header + 0x1e]) == 0xff);
	return sum;
}

static unsigned int sum_of(const u8 *p, unsigned int n)
{
	unsigned int sum = 0;

	while (n-- > 0)
		sum += *p++;
	return sum;
}

static void test_checksum(void)
{
	static u8 rom[0x60000];

	CHECK(rom_checksum(rom, 0x40000, 0x7fc0, 0x20) ==
	      (sum_of(rom, 0x40000) & 0xffff));
	CHECK(rom_checksum(rom, 0x40000, 0xffc0, 0x21) ==
	      (sum_of(rom, 0x40000) & 0xffff));
	/* 3 Mbit: the third one counts twice. */
	CHECK(rom_checksum(rom, 0x60000, 0x7fc0, 0x20) ==
	      ((sum_of(rom, 0x40000) + 2 * sum_of(rom + 0x40000, 0x20000)) &
	       0xffff));
	memset(rom, 0, sizeof(rom));
	CHECK(SolarOpenRAMFile(rom, SC_READWRITE, 0x40000) != 0);
	CHECK(SolarFixChecksum() == 0); /* no internal header */
	SolarCloseFile();
}

/* SC_SMALLEST: never larger, same content, and extreme sizes. */
static void test_smallest(void)
{
	static const unsigned int sizes[] = { 1,    2,	   3,	       0x20,
					      0x21, 0x3ff, SAMPLE_SIZE };
	static u8 src[SAMPLE_SIZE], a[0x10000], b[0x10000], back[0x10000];

	for (size_t i = 0; i < sizeof(golden) / sizeof(golden[0]); i++)
		for (int kind = 0; kind < SAMPLES; kind++)
			for (size_t s = 0; s < sizeof(sizes) / sizeof(sizes[0]);
			     s++) {
				unsigned int f = golden[i].format, n = sizes[s],
					     f2 = format2_for(f), dll, best, m,
					     last = 0;

				make_sample(src, kind);
				if (f == SC_LZ21)
					f2 = n;
				dll = SolarRecompress(src, a, n, sizeof(a), f,
						      f2);
				best = SolarRecompress(src, b, n, sizeof(b), f,
						       f2 | SC_SMALLEST);
				CHECK((best == 0) == (dll == 0) && best <= dll);
				if (n != SAMPLE_SIZE &&
				    (f == SC_LZ16 || f == SC_LZ18))
					continue; /* incomplete tiles */
				CHECK(SolarOpenRAMFile(b, SC_READONLY, best) !=
				      0);
				m = SolarDecompress(back, 0,
						    f >= SC_RLE1 ? n :
								   sizeof(back),
						    f, f2 | SC_SMALLEST, &last);
				/* LZ6 and RLE3: whole groups */
				CHECK(m >= n && m < n + 16);
				CHECK(memcmp(back, src, n) == 0 &&
				      last == best);
				SolarCloseFile();
			}
}

/* Size on 16 bits: 65536 bytes cannot be written. */
static void test_size_limits(void)
{
	static const unsigned int formats[] = { SC_LZ7, SC_LZ9, SC_LZ11,
						SC_LZ14 };
	static u8 src[0x10000];

	for (size_t i = 0; i < sizeof(formats) / sizeof(formats[0]); i++) {
		CHECK(SolarRecompress(src, NULL, 0x10000, 0, formats[i], 0) ==
		      0);
		CHECK(SolarRecompress(src, NULL, 0x10000, 0, formats[i],
				      SC_SMALLEST) == 0);
		CHECK(SolarRecompress(src, NULL, 0xffff, 0, formats[i],
				      SC_SMALLEST) != 0);
	}
}

/* SC_LZ12 with Format2: at least as small, and same content. */
static void test_lz12_best(void)
{
	static u8 src[SAMPLE_SIZE], a[0x4000], b[0x4000],
		back[SAMPLE_SIZE + 16];

	for (int kind = 0; kind < SAMPLES; kind++) {
		unsigned int dll, best;

		make_sample(src, kind);
		dll = SolarRecompress(src, a, sizeof(src), sizeof(a), SC_LZ12,
				      0);
		best = SolarRecompress(src, b, sizeof(src), sizeof(b), SC_LZ12,
				       1);
		CHECK(best != 0 && best <= dll);
		CHECK(SolarOpenRAMFile(b, SC_READONLY, best) != 0);
		CHECK(SolarDecompress(back, 0, sizeof(back), SC_LZ12, 0,
				      NULL) == sizeof(src));
		CHECK(memcmp(back, src, sizeof(src)) == 0);
		SolarCloseFile();
	}
}

int main(void)
{
	test_codecs();
	test_long_literals();
	test_addresses_and_colors();
	test_graphics();
	test_tile_maps();
	test_mode7();
	test_checksum();
	test_lz12_best();
	test_smallest();
	test_size_limits();
	test_rom_and_rats();
	test_files_and_ips();
	test_bps_apply();
	test_bps_create();
	test_corrupt_input();
	printf("%d checks, %d failed\n", checks, failures);
	return failures != 0;
}

#endif
