/*
 * test_images.c - PNG pictures and emulator save states, made here.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solar_compress.h"
#include "testing.h"

#define FILE_NAME "sample.png"
#define STATE_NAME "sample.state"
#define NUM_TILES 40u
#define FILE_MAX 0x60000u

static u8 file[FILE_MAX], packed[FILE_MAX + 0x100];
static unsigned int length;
static SolarState state, expected;

static void save(const u8 *p, unsigned int n)
{
	FILE *f = fopen(STATE_NAME, "wb");

	check(f && fwrite(p, 1, n, f) == n, "writing", 0, n);
	if (f)
		fclose(f);
}

static void make_palette(unsigned int *palette, unsigned int count)
{
	for (unsigned int i = 0; i < count; i++)
		palette[i] = SolarSNEStoPCRGB(i * 0x3a7 & 0x7fff);
}

/* ---------------------------------- PNG --------------------------------- */

static void test_indexed(unsigned int width, unsigned int height,
			 unsigned int colors)
{
	unsigned int palette[256], got[256], w = 0, h = 0, n = 0;
	u8 *pixels = malloc((size_t)width * height), *back;

	make_palette(palette, 256);
	for (unsigned int i = 0; i < width * height; i++)
		pixels[i] = (u8)(i % 7 ? rnd(colors) : colors - 1);
	check(SolarSavePNG(FILE_NAME, pixels, width, height, palette, colors,
			   SC_PNG_TRANSPARENT),
	      "SolarSavePNG", colors, width);
	back = SolarLoadPNG(FILE_NAME, &w, &h, got, &n);
	check(back && w == width && h == height && n == colors &&
		      memcmp(back, pixels, (size_t)width * height) == 0 &&
		      memcmp(got, palette, colors * sizeof(*got)) == 0,
	      "SolarLoadPNG", colors, width);
	SolarFreeImage(back);
	free(pixels);
}

static void test_true_color(void)
{
	static unsigned int bits[37 * 21];
	unsigned int w = 0, h = 0, *back;

	for (unsigned int i = 0; i < 37 * 21; i++)
		bits[i] = i * 0x01234567 & 0xffffff;
	check(SolarSavePNG24(FILE_NAME, bits, 37, 21), "SolarSavePNG24", 0, 0);
	back = SolarLoadPNG24(FILE_NAME, &w, &h);
	check(back && w == 37 && h == 21 &&
		      memcmp(back, bits, sizeof(bits)) == 0,
	      "SolarLoadPNG24", 0, 0);
	SolarFreeImage(back);
	check(!SolarLoadPNG(FILE_NAME, &w, &h, NULL, NULL),
	      "picture without a palette", 0, 0);
}

static void test_tiles(void)
{
	static u8 pixels[NUM_TILES * 64], back[NUM_TILES * 64];
	unsigned int palette[16], other[16], w, h, *bits;
	u8 *sheet;

	make_palette(palette, 16);
	for (unsigned int i = 0; i < sizeof(pixels); i++)
		pixels[i] = (u8)rnd(16);
	check(SolarSaveTiles(FILE_NAME, pixels, NUM_TILES, 16, palette, 16, 0),
	      "SolarSaveTiles", 0, 0);
	check(SolarLoadTiles(FILE_NAME, back, NUM_TILES, palette, 16) ==
			      NUM_TILES &&
		      memcmp(back, pixels, sizeof(back)) == 0,
	      "SolarLoadTiles", 0, 0);

	/* an editor that stores the palette in reverse */
	sheet = SolarLoadPNG(FILE_NAME, &w, &h, NULL, NULL);
	check(sheet && w == 128 && h == 24, "sheet", w, h);
	for (unsigned int i = 0; sheet && i < w * h; i++)
		sheet[i] = (u8)(15 - sheet[i]);
	for (unsigned int i = 0; i < 16; i++)
		other[i] = palette[15 - i];
	SolarSavePNG(FILE_NAME, sheet, w, h, other, 16, 0);
	SolarFreeImage(sheet);
	memset(back, 0, sizeof(back));
	check(SolarLoadTiles(FILE_NAME, back, NUM_TILES, palette, 16) ==
			      NUM_TILES &&
		      memcmp(back, pixels, sizeof(back)) == 0,
	      "palette in another order", 0, 0);

	/* an editor that drops the palette */
	bits = SolarLoadPNG24(FILE_NAME, &w, &h);
	SolarSavePNG24(FILE_NAME, bits, w, h);
	memset(back, 0, sizeof(back));
	check(SolarLoadTiles(FILE_NAME, back, NUM_TILES, palette, 16) ==
			      NUM_TILES &&
		      memcmp(back, pixels, sizeof(back)) == 0,
	      "picture converted to 24 bits", 0, 0);
	if (bits)
		bits[5] = 0x123456;
	SolarSavePNG24(FILE_NAME, bits, w, h);
	SolarFreeImage(bits);
	check(SolarLoadTiles(FILE_NAME, back, NUM_TILES, palette, 16) == 0,
	      "color outside the palette", 0, 0);
}

static unsigned int load_file(const char *name)
{
	FILE *f = fopen(name, "rb");
	size_t n = f ? fread(file, 1, sizeof(file), f) : 0;

	if (f)
		fclose(f);
	return (unsigned int)n;
}

/* A damaged file must not cause anything worse than a failure. */
static void test_damaged_png(void)
{
	unsigned int n, w, h;

	test_indexed(16, 16, 16);
	n = load_file(FILE_NAME);
	for (unsigned int i = 0; i < 400; i++) {
		unsigned int size = i % 2 ? n : rnd(n);
		u8 kept = file[i % n];

		file[i % n] = (u8)(kept ^ (1 + rnd(255)));
		save(file, size);
		file[i % n] = kept;
		SolarFreeImage(SolarLoadPNG(STATE_NAME, &w, &h, NULL, NULL));
		SolarFreeImage(SolarLoadPNG24(STATE_NAME, &w, &h));
	}
	check(!SolarLoadPNG("missing.png", &w, &h, NULL, NULL), "missing file",
	      0, 0);
}

/* ----------------------------- save states ----------------------------- */

static void put(const void *p, unsigned int n)
{
	memcpy(file + length, p, n);
	length += n;
}

static void put_le32(unsigned int v)
{
	u8 b[4];

	set16(b, v & 0xffff);
	set16(b + 2, v >> 16);
	put(b, 4);
}

static void put_be16(unsigned int v)
{
	u8 b[2] = { (u8)(v >> 8), (u8)v };

	put(b, 2);
}

/* The state to find again: modes 0 to 7, and values that all differ. */
static void make_expected(unsigned int emulator, unsigned int mode)
{
	static const u8 types[8][4] = {
		{ 2, 2, 2, 2 }, { 4, 4, 2, 0 }, { 4, 4, 0, 0 }, { 8, 4, 0, 0 },
		{ 8, 2, 0, 0 }, { 4, 2, 0, 0 }, { 4, 0, 0, 0 }, { 0, 0, 0, 0 },
	};
	SolarState *e = &expected;

	memset(e, 0, sizeof(*e));
	e->Emulator = emulator;
	e->Mode = mode;
	e->Layer3Priority = 1;
	e->Brightness = 11;
	e->MainScreen = 0x17;
	e->SubScreen = 0x0a;
	for (unsigned int i = 0; i < 4; i++) {
		SolarLayer *l = &e->Layers[i];

		l->TileMap = (i * 5 + 3) * 0x800;
		l->Tiles = (i + 2) * 0x2000;
		l->Columns = i & 1 ? 64 : 32;
		l->Rows = i & 2 ? 64 : 32;
		l->LargeTiles = i == 2;
		l->ScrollX = 0x101 * i + 5;
		l->ScrollY = 0x3ff - i;
		l->GFXType = types[mode][i];
		l->FirstColor = mode == 0 ? i * 32 : 0;
	}
	e->Mode7.A = 0x100;
	e->Mode7.B = -3;
	e->Mode7.C = 0x7fff;
	e->Mode7.D = -0x8000;
	e->Mode7.CenterX = 0x123;
	e->Mode7.CenterY = 0x456;
	e->Mode7.ScrollX = 0x79;
	e->Mode7.ScrollY = 0x1ffe;
	e->Mode7.Select = 0xc2;
	e->SpriteTiles = 0xc000;
	e->SpriteTiles2 = 0x2000;
	e->SpriteSizes = 5;
	for (unsigned int i = 0; i < sizeof(e->Vram); i++)
		e->Vram[i] = (u8)(i % 5 ? rnd(256) : 0);
	for (unsigned int i = 0; i < sizeof(e->Cgram); i++)
		e->Cgram[i] = (u8)rnd(i % 2 ? 128 : 256);
	for (unsigned int i = 0; i < sizeof(e->Oam); i++)
		e->Oam[i] = (u8)rnd(256);
	for (unsigned int i = 0; i < sizeof(e->Wram); i++)
		e->Wram[i] = (u8)(i >> 4);
}

static void value(const char *name, unsigned int v, unsigned int size)
{
	u8 b[4] = { (u8)v, (u8)(v >> 8), (u8)(v >> 16), (u8)(v >> 24) };

	put(name, (unsigned int)strlen(name) + 1);
	put_le32(size);
	put(b, size);
}

static void array(const char *name, const u8 *p, unsigned int size)
{
	put(name, (unsigned int)strlen(name) + 1);
	put_le32(size);
	put(p, size);
}

static void layer_value(unsigned int layer, const char *field, unsigned int v,
			unsigned int size)
{
	char name[64];

	sprintf(name, "ppu.layers[%u].%s", layer, field);
	value(name, v, size);
}

static void mesen_values(void)
{
	const SolarState *e = &expected;
	const SolarMode7 *m = &e->Mode7;

	value("cpu.a", 0x1234, 2);
	array("memoryManager.workRam", e->Wram, sizeof(e->Wram));
	value("ppu.forcedBlank", 0, 1);
	value("ppu.screenBrightness", e->Brightness, 1);
	value("ppu.bgMode", e->Mode, 1);
	value("ppu.mode1Bg3Priority", e->Layer3Priority, 1);
	value("ppu.mainScreenLayers", e->MainScreen, 1);
	value("ppu.subScreenLayers", e->SubScreen, 1);
	value("ppu.oamMode", e->SpriteSizes, 1);
	value("ppu.oamBaseAddress", e->SpriteTiles / 2, 2);
	value("ppu.oamAddressOffset", 0x3000, 2);
	value("ppu.mode7.centerX", (unsigned int)m->CenterX, 2);
	value("ppu.mode7.centerY", (unsigned int)m->CenterY, 2);
	value("ppu.mode7.fillWithTile0", 1, 1);
	value("ppu.mode7.horizontalMirroring", 0, 1);
	value("ppu.mode7.hscroll", (unsigned int)m->ScrollX, 2);
	value("ppu.mode7.largeMap", 1, 1);
	value("ppu.mode7.matrix[0]", (unsigned int)m->A, 2);
	value("ppu.mode7.matrix[1]", (unsigned int)m->B, 2);
	value("ppu.mode7.matrix[2]", (unsigned int)m->C, 2);
	value("ppu.mode7.matrix[3]", (unsigned int)m->D, 2);
	value("ppu.mode7.verticalMirroring", 1, 1);
	value("ppu.mode7.vscroll", (unsigned int)m->ScrollY, 2);
	for (unsigned int i = 0; i < 4; i++) {
		unsigned int large = i == 2;

		layer_value(i, "chrAddress", (i + 2) * 0x1000, 2);
		layer_value(i, "doubleHeight", i >> 1, 1);
		layer_value(i, "doubleWidth", i & 1, 1);
		layer_value(i, "hscroll", 0x101 * i + 5, 2);
		layer_value(i, "largeTiles", large, 1);
		layer_value(i, "tilemapAddress", (i * 5 + 3) * 0x400, 2);
		layer_value(i, "vscroll", 0x3ff - i, 2);
	}
	array("ppu.vram", e->Vram, sizeof(e->Vram));
	array("ppu.oamRam", e->Oam, sizeof(e->Oam));
	array("ppu.cgram", e->Cgram, sizeof(e->Cgram));
}

static void mesen_header(unsigned int version)
{
	length = 0;
	put("MSS", 3);
	put_le32(0x20101);
	put_le32(version);
	if (version <= 3)
		put("0123456789012345678901234567890123456789", 40);
	put_le32(0); /* console */
	put_le32(4); /* picture: size, width, height, scale */
	put_le32(2);
	put_le32(1);
	put_le32(100);
	put_le32(5);
	put("image", 5);
	put_le32(8);
	put("game.sfc", 8);
}

/* "deflate" without compression: chunks of 64 KB at most. */
static unsigned int store(u8 *out, const u8 *p, unsigned int n)
{
	unsigned int at = 0;

	while (n != 0) {
		unsigned int part = n < 0xffff ? n : 0xffff;

		out[at++] = part == n;
		set16(out + at, part);
		set16(out + at + 2, part ^ 0xffff);
		memcpy(out + at + 4, p, part);
		at += 4 + part;
		p += part;
		n -= part;
	}
	return at;
}

static void make_mesen(unsigned int version, int compressed)
{
	unsigned int start, size, n;

	mesen_header(version);
	start = length;
	file[length++] = 0;
	mesen_values();
	if (!compressed)
		return;
	size = length - start - 1;
	packed[0] = 0x78;
	packed[1] = 0x01;
	n = 2 + store(packed + 2, file + start + 1, size);
	memset(packed + n, 0, 4); /* checksum, which stb does not read */
	length = start;
	file[length++] = 1;
	put_le32(size);
	put_le32(n + 4);
	put(packed, n + 4);
}

static void block(const char *name, const u8 *p, unsigned int size)
{
	char head[16];

	sprintf(head, "%s:%06u:", name, size);
	put(head, 11);
	if (p)
		put(p, size);
}

static void zeros(unsigned int n)
{
	memset(file + length, 0, n);
	length += n;
}

static void make_snes9x(unsigned int version)
{
	static u8 registers[0x8000];
	const SolarState *e = &expected;
	const SolarMode7 *m = &e->Mode7;
	unsigned int later = version >= 11, start;
	u8 *r = registers + 0x2100;
	char head[20];

	length = 0;
	sprintf(head, "#!s9xsnp:%04u\n", version);
	put(head, 14);
	block("NAM", (const u8 *)"Removed\0", 8);
	/* same content as the structure: see the order in sc_state.c */
	block("PPU", NULL, 2700);
	start = length;
	zeros(14);
	for (unsigned int i = 0; i < 4; i++) {
		put_be16(e->Layers[i].TileMap / 2);
		put_be16(e->Layers[i].ScrollX);
		put_be16(e->Layers[i].ScrollY);
		zeros(5);
	}
	zeros(5 + later);
	for (unsigned int i = 0; i < 256; i++)
		put_be16(e->Cgram[2 * i] | (unsigned int)e->Cgram[2 * i + 1]
						   << 8);
	zeros(128 * 11 + 8 + 11);
	put(e->Oam, sizeof(e->Oam));
	zeros(2 + 21 + 3);
	put_be16((unsigned int)m->A);
	put_be16((unsigned int)m->B);
	put_be16((unsigned int)m->C);
	put_be16((unsigned int)m->D);
	put_be16((unsigned int)m->CenterX);
	put_be16((unsigned int)m->CenterY);
	put_be16((unsigned int)m->ScrollX);
	put_be16((unsigned int)m->ScrollY);
	zeros(start + 2700 - length);

	r[0x00] = (u8)e->Brightness;
	r[0x01] = 5 << 5 | 2 << 3 | 3;
	r[0x05] = (u8)(e->Mode | 8 | 1 << 6);
	for (unsigned int i = 0; i < 4; i++)
		r[0x07 + i] = (u8)((i * 5 + 3) << 2 | i);
	r[0x0b] = 0x32;
	r[0x0c] = 0x54;
	r[0x1a] = m->Select;
	r[0x2c] = (u8)e->MainScreen;
	r[0x2d] = (u8)e->SubScreen;
	block("VRA", e->Vram, sizeof(e->Vram));
	block("RAM", e->Wram, sizeof(e->Wram));
	block("FIL", registers, sizeof(registers));
}

static unsigned int crc32(const u8 *p, unsigned int n)
{
	unsigned int crc = 0xffffffff;

	while (n-- > 0) {
		crc ^= *p++;
		for (int i = 0; i < 8; i++)
			crc = crc >> 1 ^ (crc & 1 ? 0xedb88320 : 0);
	}
	return ~crc;
}

/* The file becomes a gzip archive, with a name. */
static void make_gzip(void)
{
	static const u8 head[] = { 0x1f, 0x8b, 8,   8,	 0,   0,   0, 0,
				   0,	 3,    'g', '.', '0', '0', 0 };
	unsigned int crc = crc32(file, length), size = length,
		     n = store(packed, file, length);

	length = 0;
	put(head, sizeof(head));
	put(packed, n);
	put_le32(crc);
	put_le32(size);
}

static void check_state(const char *what, unsigned int mode)
{
	const SolarState *a = &state, *b = &expected;
	int same;

	if (mode == 7) {
		SolarLayer *l = &expected.Layers[0];

		l->TileMap = l->Tiles = l->LargeTiles = 0;
		l->Columns = l->Rows = 128;
		l->GFXType = SC_MODE7_8BPP;
	}
	save(file, length);
	check(SolarLoadState(STATE_NAME, &state), what, mode, 0);
	/* none of these structures has padding, except at the end of Mode7 */
	same = a->Emulator == b->Emulator && a->Mode == b->Mode &&
	       a->Layer3Priority == b->Layer3Priority &&
	       a->Brightness == b->Brightness &&
	       a->MainScreen == b->MainScreen && a->SubScreen == b->SubScreen &&
	       a->SpriteTiles == b->SpriteTiles &&
	       a->SpriteTiles2 == b->SpriteTiles2 &&
	       a->SpriteSizes == b->SpriteSizes &&
	       a->Mode7.Select == b->Mode7.Select;
	check(same, "registers", mode, b->Emulator);
	check(memcmp(a->Layers, b->Layers, sizeof(a->Layers)) == 0,
	      "backgrounds", mode, b->Emulator);
	check(memcmp(&a->Mode7, &b->Mode7, 8 * sizeof(short)) == 0, "mode 7",
	      mode, b->Emulator);
	check(memcmp(a->Vram, b->Vram, sizeof(a->Vram)) == 0 &&
		      memcmp(a->Cgram, b->Cgram, sizeof(a->Cgram)) == 0 &&
		      memcmp(a->Oam, b->Oam, sizeof(a->Oam)) == 0 &&
		      memcmp(a->Wram, b->Wram, sizeof(a->Wram)) == 0,
	      "memories", mode, b->Emulator);
}

static void test_states(void)
{
	for (unsigned int mode = 0; mode < 8; mode++) {
		make_expected(SC_STATE_MESEN, mode);
		make_mesen(mode == 2 ? 3 : 4, mode % 2);
		check_state("Mesen", mode);
		make_expected(SC_STATE_SNES9X, mode);
		make_snes9x(mode % 3 ? 12 : 6);
		if (mode % 2)
			make_gzip();
		check_state("Snes9x", mode);
	}
}

static void damage(const char *what)
{
	unsigned int n = length;

	for (unsigned int i = 0; i < 150; i++) {
		/* mostly the headers, where the sizes are */
		unsigned int at = i % 3 ? rnd(120) : rnd(n);
		u8 kept = file[at];

		file[at] = (u8)rnd(256);
		save(file, i % 4 ? n : rnd(n));
		SolarLoadState(STATE_NAME, &state);
		file[at] = kept;
	}
	save(file, n / 2);
	check(!SolarLoadState(STATE_NAME, &state), what, 0, n);
	check(state.Emulator == 0 && state.Vram[1] == 0, "cleared", 0, 0);
}

static void test_damaged_states(void)
{
	make_expected(SC_STATE_MESEN, 1);
	make_mesen(4, 0);
	damage("truncated Mesen");
	make_mesen(4, 1);
	damage("truncated compressed Mesen");
	make_expected(SC_STATE_SNES9X, 1);
	make_snes9x(12);
	damage("truncated Snes9x");
	make_gzip();
	damage("truncated gzip");
}

/* Compares the drawing of a background with a pixel by pixel computation. */
static void test_layer(unsigned int mode, unsigned int layer)
{
	static unsigned int bits[256 * 64];
	const SolarLayer *l;
	unsigned int palette[256], bpp, w, h, bad = 0;

	make_expected(SC_STATE_MESEN, mode);
	expected.Layers[layer].LargeTiles = layer & 1;
	l = &expected.Layers[layer];
	bpp = l->GFXType;
	w = 8u << (l->LargeTiles || mode == 5 || mode == 6);
	h = 8u << l->LargeTiles;
	SolarGetStatePalette(&expected, palette);
	memset(bits, 0xff, sizeof(bits));
	check(SolarRenderLayer(bits, 256, 64, &expected, layer, 250, 501,
			       SC_DRAW | SC_OPAQUE),
	      "SolarRenderLayer", mode, layer);
	for (unsigned int i = 0; i < 256 * 64; i++) {
		unsigned int x = i % 256 + 250, y = i / 256 + 501,
			     cx = x / w % l->Columns, cy = y / h % l->Rows, at,
			     cell, tile, color = 0;

		at = l->TileMap + 2 * (cy % 32 * 32 + cx % 32) +
		     0x800 * (cx / 32 + cy / 32 * (l->Columns / 32));
		cell = expected.Vram[at & 0xffff] |
		       (unsigned int)expected.Vram[(at + 1) & 0xffff] << 8;
		x = cell & 0x4000 ? w - 1 - x % w : x % w;
		y = cell & 0x8000 ? h - 1 - y % h : y % h;
		tile = (cell + x / 8 + y / 8 * 16) & 0x3ff;
		for (unsigned int p = 0; p < bpp; p++)
			color |=
				(expected.Vram[(l->Tiles + tile * bpp * 8 +
						p / 2 * 16 + y % 8 * 2 + p % 2) &
					       0xffff] >>
					 (7 - x % 8) &
				 1u)
				<< p;
		if (bpp != 8)
			color += (cell >> 10 & 7) << bpp;
		bad += bits[i] != palette[l->FirstColor + color];
	}
	check(bad == 0, "pixels of the background", mode, layer);
}

static void test_layers(void)
{
	static unsigned int bits[64];

	for (unsigned int i = 0; i < 4; i++)
		test_layer(0, i);
	test_layer(1, 0);
	test_layer(1, 1);
	test_layer(1, 2);
	test_layer(3, 0);
	test_layer(5, 0);
	test_layer(6, 0);
	make_expected(SC_STATE_MESEN, 1);
	check(!SolarRenderLayer(bits, 8, 8, &expected, 3, 0, 0, SC_DRAW),
	      "missing background", 0, 0);
	check(!SolarRenderLayer(bits, 8, 8, &expected, 4, 0, 0, SC_DRAW),
	      "missing background", 0, 0);
}

int main(void)
{
	test_indexed(1, 1, 2);
	test_indexed(128, 256, 16);
	test_indexed(255, 33, 256);
	test_true_color();
	test_tiles();
	test_damaged_png();
	test_states();
	test_damaged_states();
	test_layers();
	remove(FILE_NAME);
	remove(STATE_NAME);
	return report();
}
