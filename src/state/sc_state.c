/*
 * sc_state.c - emulator save states: memories and graphics registers.
 *
 * Mesen 2 names each value; Snes9x stores named blocks, one of which is the
 * sequence of its variables. Both formats were described from the public
 * sources of the emulators; no code is taken from them.
 */
#include <stdlib.h>
#include <string.h>

#include "graphics/sc_stb.h"
#include "rom/sc_buffer.h"

/* Largest decompressed save state accepted: protects from damaged files. */
#define UNPACKED_MAX 0x4000000u
#define NAME_MAX_SIZE 64u

/* A part of an array; data is NULL if it does not exist. */
struct span {
	const u8 *data;
	u32 size;
};

static u32 le32(const u8 *p)
{
	return sc_pair(p) | sc_pair(p + 2) << 16;
}

static u32 be16(const u8 *p)
{
	return (u32)p[0] << 8 | p[1];
}

static int starts_with(struct span s, const char *text)
{
	size_t n = strlen(text);

	return s.size >= n && memcmp(s.data, text, n) == 0;
}

/* Advance by n bytes; 0 if there are not enough of them. */
static int skip(struct span *s, u32 n)
{
	if (n > s->size)
		return 0;
	s->data += n;
	s->size -= n;
	return 1;
}

/* ------------------------------- registers ----------------------------- */

/* What the backgrounds owe to $2105, $2107 to $210A, $210B and $210C. */
static void set_layers(SolarState *s, u32 bgmode, const u8 *maps,
		       const u8 *tiles)
{
	static const u8 types[8][4] = {
		{ SC_2BPP, SC_2BPP, SC_2BPP, SC_2BPP },
		{ SC_4BPP, SC_4BPP, SC_2BPP, 0 },
		{ SC_4BPP, SC_4BPP, 0, 0 },
		{ SC_8BPP, SC_4BPP, 0, 0 },
		{ SC_8BPP, SC_2BPP, 0, 0 },
		{ SC_4BPP, SC_2BPP, 0, 0 },
		{ SC_4BPP, 0, 0, 0 },
		{ 0, 0, 0, 0 },
	};

	s->Mode = bgmode & 7;
	s->Layer3Priority = bgmode >> 3 & 1;
	for (u32 i = 0; i < 4; i++) {
		SolarLayer *l = &s->Layers[i];

		l->TileMap = (maps[i] & 0x7cu) << 9;
		l->Columns = maps[i] & 1 ? 64 : 32;
		l->Rows = maps[i] & 2 ? 64 : 32;
		l->Tiles = (tiles[i / 2] >> i % 2 * 4 & 7u) << 13;
		l->LargeTiles = bgmode >> (4 + i) & 1;
		l->GFXType = types[s->Mode][i];
		l->FirstColor = s->Mode == 0 ? i * 32 : 0;
	}
	if (s->Mode == 7) {
		s->Layers[0].TileMap = s->Layers[0].Tiles = 0;
		s->Layers[0].Columns = s->Layers[0].Rows = 128;
		s->Layers[0].LargeTiles = 0;
		s->Layers[0].GFXType = SC_MODE7_8BPP;
	}
}

/* $2101 */
static void set_sprites(SolarState *s, u32 obsel)
{
	s->SpriteTiles = (obsel & 7) << 14 & 0xffff;
	s->SpriteTiles2 = (s->SpriteTiles + (((obsel >> 3 & 3) + 1) << 13)) &
			  0xffff;
	s->SpriteSizes = obsel >> 5;
}

/* -------------------------------- Mesen -------------------------------- */

/*
 * Value of this name: a series of "name, zero, size on 32 bits, content".
 */
static struct span find_value(struct span s, const char *name)
{
	struct span none = { NULL, 0 }, v;

	while (s.size != 0) {
		const u8 *end = memchr(s.data, 0, s.size);
		const char *key = (const char *)s.data;

		if (!end || !skip(&s, (u32)(end - s.data) + 1) || s.size < 4)
			return none;
		v.size = le32(s.data);
		skip(&s, 4);
		v.data = s.data;
		if (!skip(&s, v.size))
			return none;
		if (strcmp(key, name) == 0)
			return v;
	}
	return none;
}

/* Integer of 1 to 4 bytes; 0 and *ok = 0 if it is missing. */
static u32 get_number(struct span s, const char *name, int *ok)
{
	struct span v = find_value(s, name);
	u32 n = 0;

	if (!v.data || v.size == 0 || v.size > 4) {
		*ok = 0;
		return 0;
	}
	for (u32 i = v.size; i-- > 0;)
		n = n << 8 | v.data[i];
	return n;
}

/* "ppu.layers[2].hscroll" */
static u32 layer_number(struct span s, u32 layer, const char *field, int *ok)
{
	char name[NAME_MAX_SIZE] = "ppu.layers[0].";

	name[11] = (char)('0' + layer);
	strncat(name, field, NAME_MAX_SIZE - strlen(name) - 1);
	return get_number(s, name, ok);
}

static void get_memory(struct span s, const char *name, u8 *out, u32 size,
		       int *ok)
{
	struct span v = find_value(s, name);

	if (v.data && v.size == size)
		memcpy(out, v.data, size);
	else
		*ok = 0;
}

static void mesen_layers(struct span s, SolarState *state, int *ok)
{
	u32 mode = get_number(s, "ppu.bgMode", ok) & 7;
	u8 maps[4], tiles[2] = { 0, 0 };

	mode |= get_number(s, "ppu.mode1Bg3Priority", ok) << 3;
	for (u32 i = 0; i < 4; i++) {
		/* Mesen counts in 16-bit words. */
		maps[i] = (u8)(layer_number(s, i, "tilemapAddress", ok) >> 8 &
			       0x7c);
		maps[i] |= (u8)(layer_number(s, i, "doubleWidth", ok) |
				layer_number(s, i, "doubleHeight", ok) << 1);
		tiles[i / 2] |=
			(u8)((layer_number(s, i, "chrAddress", ok) >> 12 & 7)
			     << i % 2 * 4);
		mode |= layer_number(s, i, "largeTiles", ok) << (4 + i);
		state->Layers[i].ScrollX = layer_number(s, i, "hscroll", ok) &
					   0x3ff;
		state->Layers[i].ScrollY = layer_number(s, i, "vscroll", ok) &
					   0x3ff;
	}
	set_layers(state, mode, maps, tiles);
}

static void mesen_mode7(struct span s, SolarMode7 *m, int *ok)
{
	m->A = (short)get_number(s, "ppu.mode7.matrix[0]", ok);
	m->B = (short)get_number(s, "ppu.mode7.matrix[1]", ok);
	m->C = (short)get_number(s, "ppu.mode7.matrix[2]", ok);
	m->D = (short)get_number(s, "ppu.mode7.matrix[3]", ok);
	m->CenterX = (short)get_number(s, "ppu.mode7.centerX", ok);
	m->CenterY = (short)get_number(s, "ppu.mode7.centerY", ok);
	m->ScrollX = (short)get_number(s, "ppu.mode7.hscroll", ok);
	m->ScrollY = (short)get_number(s, "ppu.mode7.vscroll", ok);
	m->Select = (u8)(get_number(s, "ppu.mode7.horizontalMirroring", ok) |
			 get_number(s, "ppu.mode7.verticalMirroring", ok) << 1 |
			 get_number(s, "ppu.mode7.fillWithTile0", ok) << 6 |
			 get_number(s, "ppu.mode7.largeMap", ok) << 7);
}

static int read_mesen_values(struct span s, SolarState *state)
{
	int ok = 1;
	u32 sprites;

	state->Emulator = SC_STATE_MESEN;
	get_memory(s, "ppu.vram", state->Vram, sizeof(state->Vram), &ok);
	get_memory(s, "ppu.cgram", state->Cgram, sizeof(state->Cgram), &ok);
	get_memory(s, "ppu.oamRam", state->Oam, sizeof(state->Oam), &ok);
	get_memory(s, "memoryManager.workRam", state->Wram, sizeof(state->Wram),
		   &ok);
	if (!ok)
		return 0;
	mesen_layers(s, state, &ok);
	mesen_mode7(s, &state->Mode7, &ok);
	if (!get_number(s, "ppu.forcedBlank", &ok))
		state->Brightness = get_number(s, "ppu.screenBrightness", &ok) &
				    15;
	state->MainScreen = get_number(s, "ppu.mainScreenLayers", &ok) & 0x1f;
	state->SubScreen = get_number(s, "ppu.subScreenLayers", &ok) & 0x1f;
	sprites = get_number(s, "ppu.oamBaseAddress", &ok) >> 13 & 7;
	sprites |=
		(((get_number(s, "ppu.oamAddressOffset", &ok) >> 12) - 1) & 3)
		<< 3;
	sprites |= (get_number(s, "ppu.oamMode", &ok) & 7) << 5;
	set_sprites(state, sprites);
	return ok;
}

/* Skip the header, a copy of the screen and the name of the game. */
static int skip_mesen_header(struct span *s)
{
	u32 version;

	if (!skip(s, 3 + 4) || s->size < 8)
		return 0;
	version = le32(s->data);
	/* up to version 3, a hash of the ROM */
	if (!skip(s, version <= 3 ? 4 + 40 + 4 : 4 + 4))
		return 0;
	/* size, width, height and scale of the image, then compressed size */
	if (s->size < 20 || !skip(s, 16) || !skip(s, le32(s->data)) ||
	    !skip(s, 4))
		return 0;
	return s->size >= 4 && le32(s->data) <= s->size - 4 &&
	       skip(s, 4 + le32(s->data));
}

static int read_mesen(struct span s, SolarState *state)
{
	u32 size;
	u8 *values;
	int ok;

	if (!skip_mesen_header(&s) || s.size < 1)
		return 0;
	if (s.data[0] != 1) {
		skip(&s, 1);
		return read_mesen_values(s, state);
	}
	if (s.size < 9)
		return 0;
	size = le32(s.data + 1);
	if (size == 0 || size > UNPACKED_MAX || le32(s.data + 5) > s.size - 9)
		return 0;
	values = malloc(size);
	if (!values)
		return 0;
	ok = sc_inflate(s.data + 9, le32(s.data + 5), values, size,
			SC_WRAP_ZLIB);
	if (ok) {
		struct span v = { values, size };

		ok = read_mesen_values(v, state);
	}
	free(values);
	return ok;
}

/* -------------------------------- Snes9x ------------------------------- */

#define SNES9X_MAGIC "#!s9xsnp:"
#define SNES9X_HEADER 14u /* with the version number and the end of line */
#define SNES9X_FIRST 6u /* first version of the current format */
#define SNES9X_SAVED_BYTE 11u /* from this one on, one more byte */

/*
 * Positions in the PPU block, where everything is big-endian and without gaps.
 * CGDATA and what follows are shifted by one byte from version 11 on.
 */
#define PPU_LAYERS 14u
#define PPU_LAYER_SIZE 11u
#define PPU_LAYER_X 2u
#define PPU_LAYER_Y 4u
#define PPU_CGDATA 63u
#define PPU_OAM (PPU_CGDATA + 512 + 128 * 11 + 8 + 11)
#define PPU_MODE7 (PPU_OAM + 544 + 2 + 21 + 3)
#define PPU_USED (PPU_MODE7 + 16)

/* Registers written by the game, in the FIL block. */
#define REGISTERS 0x2100u

/*
 * Block of this name: "NAM:size in 6 digits:", then the content. A size that
 * does not fit is written "NAM:--abcd:" on 4 big-endian bytes.
 */
static struct span find_block(struct span s, const char *name)
{
	struct span none = { NULL, 0 }, v;

	while (s.size >= 11 && s.data[3] == ':') {
		const u8 *p = s.data;

		v.size = 0;
		if (p[4] == '-') {
			v.size = be16(p + 6) << 16 | be16(p + 8);
		} else {
			for (u32 i = 4; i < 10; i++) {
				if (p[i] < '0' || p[i] > '9')
					return none;
				v.size = v.size * 10 + p[i] - '0';
			}
		}
		skip(&s, 11);
		v.data = s.data;
		if (!skip(&s, v.size))
			return none;
		if (memcmp(p, name, 3) == 0)
			return v;
	}
	return none;
}

static int copy_block(struct span s, const char *name, u8 *out, u32 size)
{
	struct span v = find_block(s, name);

	if (!v.data || v.size < size)
		return 0;
	memcpy(out, v.data, size);
	return 1;
}

static void snes9x_mode7(const u8 *p, u32 select, SolarMode7 *m)
{
	m->A = (short)be16(p);
	m->B = (short)be16(p + 2);
	m->C = (short)be16(p + 4);
	m->D = (short)be16(p + 6);
	m->CenterX = (short)be16(p + 8);
	m->CenterY = (short)be16(p + 10);
	m->ScrollX = (short)be16(p + 12);
	m->ScrollY = (short)be16(p + 14);
	m->Select = (u8)select;
}

static int read_snes9x(struct span s, SolarState *state)
{
	u32 version = 0, shift;
	struct span ppu, registers;
	const u8 *r;

	if (s.size < SNES9X_HEADER)
		return 0;
	for (u32 i = 9; i < 13; i++)
		version = version * 10 + (u32)(s.data[i] - '0');
	if (version < SNES9X_FIRST || version > 9999)
		return 0;
	shift = version >= SNES9X_SAVED_BYTE;
	skip(&s, SNES9X_HEADER);

	ppu = find_block(s, "PPU");
	registers = find_block(s, "FIL");
	if (!ppu.data || ppu.size < PPU_USED + shift || !registers.data ||
	    registers.size < REGISTERS + 0x40 ||
	    !copy_block(s, "VRA", state->Vram, sizeof(state->Vram)) ||
	    !copy_block(s, "RAM", state->Wram, sizeof(state->Wram)))
		return 0;
	r = registers.data + REGISTERS;
	state->Emulator = SC_STATE_SNES9X;
	for (u32 i = 0; i < sizeof(state->Cgram); i++)
		state->Cgram[i] = ppu.data[PPU_CGDATA + shift + (i ^ 1)];
	memcpy(state->Oam, ppu.data + PPU_OAM + shift, sizeof(state->Oam));
	set_layers(state, r[0x05], r + 0x07, r + 0x0b);
	for (u32 i = 0; i < 4; i++) {
		const u8 *p = ppu.data + PPU_LAYERS + i * PPU_LAYER_SIZE;

		state->Layers[i].ScrollX = be16(p + PPU_LAYER_X) & 0x3ff;
		state->Layers[i].ScrollY = be16(p + PPU_LAYER_Y) & 0x3ff;
	}
	snes9x_mode7(ppu.data + PPU_MODE7 + shift, r[0x1a], &state->Mode7);
	state->Brightness = r[0] & 0x80 ? 0 : r[0] & 15;
	state->MainScreen = r[0x2c] & 0x1f;
	state->SubScreen = r[0x2d] & 0x1f;
	set_sprites(state, r[0x01]);
	return 1;
}

/* -------------------------------- reading ------------------------------ */

#define GZIP_CHECKSUM 0x02
#define GZIP_EXTRA 0x04
#define GZIP_NAME 0x08
#define GZIP_COMMENT 0x10

/* Skip the header of a gzip file: the compressed content remains. */
static int skip_gzip_header(struct span *s)
{
	u32 flags;

	if (s->size < 18 || s->data[2] != 8)
		return 0;
	flags = s->data[3];
	skip(s, 10);
	if ((flags & GZIP_EXTRA) &&
	    (s->size < 2 || !skip(s, 2 + sc_pair(s->data))))
		return 0;
	for (u32 bit = GZIP_NAME; bit <= GZIP_COMMENT; bit <<= 1) {
		const u8 *end;

		if (!(flags & bit))
			continue;
		end = memchr(s->data, 0, s->size);
		if (!end)
			return 0;
		skip(s, (u32)(end - s->data) + 1);
	}
	return (!(flags & GZIP_CHECKSUM) || skip(s, 2)) && s->size > 8;
}

/* Content of a gzip file, to be released with free; NULL if it is damaged. */
static u8 *gunzip(struct span s, u32 *size)
{
	u8 *out;

	if (!skip_gzip_header(&s))
		return NULL;
	*size = le32(s.data + s.size - 4);
	if (*size == 0 || *size > UNPACKED_MAX)
		return NULL;
	out = malloc(*size);
	if (out && (!sc_inflate(s.data, s.size - 8, out, *size, SC_WRAP_NONE) ||
		    sc_crc32(out, *size) != le32(s.data + s.size - 8))) {
		free(out);
		out = NULL;
	}
	return out;
}

int SolarLoadState(const char *FileName, SolarState *State)
{
	struct sc_buffer file;
	struct span s;
	u8 *inside = NULL;
	int ok = 0;

	if (!FileName || !State || !sc_buf_load(&file, FileName))
		return 0;
	memset(State, 0, sizeof(*State));
	s.data = file.data;
	s.size = file.size;
	if (starts_with(s, "\x1f\x8b")) {
		inside = gunzip(s, &s.size);
		s.data = inside;
	}
	if (s.data && starts_with(s, "MSS"))
		ok = read_mesen(s, State);
	else if (s.data && starts_with(s, SNES9X_MAGIC))
		ok = read_snes9x(s, State);
	if (!ok)
		memset(State, 0, sizeof(*State));
	free(inside);
	free(file.data);
	return ok;
}

void SolarGetStatePalette(const SolarState *State, unsigned int *PCPalette)
{
	for (u32 i = 0; i < 256; i++)
		PCPalette[i] = SolarSNEStoPCRGB(sc_pair(State->Cgram + 2 * i));
}
