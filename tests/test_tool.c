/*
 * test_tool.c - the solar program, on a small LoROM ROM and game files made
 * here. The path of the program is the first argument.
 */
#include <solar_compress.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "testing.h"

#define ROM "tool.sfc"
#define NEW "tool_new.sfc"
#define GAME "tool.toml"
#define FOLDER "tool_files"

#define SIZE 0x40000u
#define TILES 32u /* per block */
#define BLOCK (TILES * 32)
#define PALETTE 0x8000u
#define TABLE24 0x8100u
#define TABLE16 0x8200u
#define SPLIT 0x8300u /* low, high and bank bytes, 0x10 bytes apart */
#define SINGLE 0x8400u /* pointer to a block alone */
#define RAW 0x9000u
#define BLOCKS 0x10000u
#define STEP 0x800u
#define FREE 0x20000u
#define FREE_END 0x24000u

static const char *program;
static u8 rom[SIZE], result[2 * 0x100000];
static u8 blocks[8][BLOCK];
static unsigned int ends[8], result_size;

/* ------------------------------ the ROM ------------------------------- */

static void set24(u8 *p, unsigned int v)
{
	set16(p, v & 0xffff);
	p[2] = (u8)(v >> 16);
}

static unsigned int snes(unsigned int address)
{
	return SolarPCtoSNES(address, SC_LOROM, SC_NOHEADER);
}

static unsigned int block_address(unsigned int n)
{
	return BLOCKS + n * STEP;
}

static void make_map_rom(void);
static void make_plane_rom(void);

static void make_rom(void)
{
	static const u8 table24[] = { 0, 1, 0 };

	for (unsigned int i = 0; i < SIZE; i++)
		rom[i] = (u8)(1 + rnd(255));
	memset(rom + FREE, 0, FREE_END - FREE);
	memset(rom + 0x7fc0, ' ', 21);
	rom[0x7fd5] = 0x20;
	rom[0x7fd7] = 8;
	set16(rom + 0x7fdc, 0xffff);
	set16(rom + 0x7fde, 0);
	for (unsigned int n = 0; n < 8; n++) {
		for (unsigned int i = 0; i < BLOCK; i++)
			blocks[n][i] = (u8)(i % 16 < 8 ? n + i / 32 : i % 3);
		ends[n] = SolarRecompress(blocks[n], rom + block_address(n),
					  BLOCK, STEP, SC_LZ2, SC_SMALLEST) +
			  block_address(n);
	}
	for (unsigned int i = 0; i < 16; i++) /* color 3 is the same as 5 */
		set16(rom + PALETTE + 2 * i, (i == 3 ? 5 : i) * 0x421);
	for (unsigned int i = 0; i < 3; i++)
		set24(rom + TABLE24 + 3 * i, snes(block_address(table24[i])));
	for (unsigned int i = 0; i < 2; i++) {
		unsigned int to = snes(block_address(4 + i));

		set16(rom + TABLE16 + 2 * i,
		      snes(block_address(2 + i)) & 0xffff);
		rom[SPLIT + i] = (u8)to;
		rom[SPLIT + 0x10 + i] = (u8)(to >> 8);
		rom[SPLIT + 0x20 + i] = (u8)(to >> 16);
	}
	make_map_rom();
	/* a mirror of the same banks, to be kept */
	set24(rom + SINGLE, snes(block_address(6)) | 0x800000);
}

static unsigned int crc_of_rom(void)
{
	unsigned int crc = 0xffffffffu;

	for (unsigned int i = 0; i < SIZE; i++) {
		crc ^= rom[i];
		for (unsigned int bit = 0; bit < 8; bit++)
			crc = crc >> 1 ^ (crc & 1 ? 0xedb88320u : 0);
	}
	return ~crc;
}

/* ------------------------------- files -------------------------------- */

static void write_file(const char *name, const void *data, size_t size)
{
	FILE *f = fopen(name, "wb");

	check(f && fwrite(data, 1, size, f) == size, "writing", 0, 0);
	if (f)
		fclose(f);
}

static unsigned int read_file(const char *name, u8 *p, unsigned int max)
{
	FILE *f = fopen(name, "rb");
	unsigned int n = f ? (unsigned int)fread(p, 1, max, f) : 0;

	if (f)
		fclose(f);
	return n;
}

static const char sections[] =
	"[[free]]\nstart = 0x20000\nend = 0x24000\n"
	"[[palette]] # colors\nname = 'main'\naddress = 0x8000\n"
	"[[table]]\nname = \"far\"\naddress = \"$01:8100\"\ncount = 3\n"
	"format = \"SC_LZ2\"\ntype = \"tiles\"\nbpp = 4\npalette = \"main\"\n"
	"order = [1, 0, 3,\n\t2, ] # by pairs\n"
	"[[table.entry]]\nnumber = 1\nname = \"second\"\npalette = 'main:0'\n"
	"[[table]]\nname = \"near\"\naddress = 0x8200\ncount = 2\npointer = 16\n"
	"bank = 0x02\nformat = 1\ntype = \"binary\"\n"
	"[[table]]\nname = \"split\"\nsplit = [0x8300, 0x8310, 0x8320]\n"
	"count = 2\nformat = \"SC_LZ2\"\ntype = \"binary\"\n"
	"[[table]]\nname = \"raw\"\naddress = 0x9000\nstride = 64\ncount = 4\n"
	"format = \"raw\"\ntype = \"tiles\"\nbpp = 2\ncolumns = 4\n"
	"[[block]]\nname = \"mirror\"\naddress = 0x13_000\nformat = \"SC_LZ2\"\n"
	"type = \"binary\"\npointers = [0x8400]\n"
	"[[block]]\nname = \"fixed\"\naddress = 0x13800\nformat = \"SC_LZ2\"\n"
	"type = \"binary\"\n";

/* A game file: [game], `extra` lines in it, then `text`. */
static void write_game(const char *extra, const char *text)
{
	static char all[0x4000];
	int n = snprintf(all, sizeof(all),
			 "[game]\ntitle = \"Test\"\nsize = 0x%X\n"
			 "crc32 = 0x%08X\n%s%s",
			 SIZE, crc_of_rom(), extra, text);

	write_file(GAME, all, (size_t)n);
}

/* 1 if the program reports a success. */
static int run(const char *arguments)
{
	char command[1024];

	snprintf(command, sizeof(command), "\"%s\" %s > tool.log 2>&1", program,
		 arguments);
	return system(command) == 0;
}

/* 1 if it reports an error with a message of its own, and not a crash. */
static int refuses(const char *arguments)
{
	char log[64] = "";

	if (run(arguments))
		return 0;
	read_file("tool.log", (u8 *)log, sizeof(log) - 1);
	return strncmp(log, GAME ":", strlen(GAME) + 1) == 0 ||
	       strncmp(log, "solar: ", 7) == 0;
}

static int insert(void)
{
	int ok;

	remove(NEW);
	ok = run("insert " GAME " " ROM " " FOLDER " " NEW);
	result_size = read_file(NEW, result, sizeof(result));
	return ok;
}

static int extract(void)
{
	return run("extract -f " GAME " " ROM " " FOLDER);
}

/* ---------------------------- modifications --------------------------- */

/* Is block n found through this address, with this content? */
static int holds(unsigned int address, const u8 *data)
{
	static u8 out[BLOCK];
	int ok;

	SolarOpenRAMFile(result, SC_READONLY, result_size);
	ok = SolarDecompress(out, address, BLOCK, SC_LZ2, 0, NULL) == BLOCK &&
	     memcmp(out, data, BLOCK) == 0;
	SolarCloseFile();
	return ok;
}

static unsigned int pc(unsigned int address)
{
	return SolarSNEStoPC(address, SC_LOROM, SC_NOHEADER);
}

static unsigned int get(const u8 *p, unsigned int bytes)
{
	unsigned int v = 0;

	while (bytes-- > 0)
		v = v << 8 | p[bytes];
	return v;
}

static void make_noise(u8 *p)
{
	for (unsigned int i = 0; i < BLOCK; i++)
		p[i] = (u8)rnd(256);
}

static void test_unchanged(void)
{
	write_game("", sections);
	check(run("check " GAME " " ROM), "check", 0, 0);
	check(extract(), "extract", 0, 0);
	check(!run("extract " GAME " " ROM " " FOLDER), "existing files", 0, 0);
	check(insert() && result_size == SIZE && memcmp(result, rom, SIZE) == 0,
	      "same ROM", 0, 0);
	check(!run("insert " GAME " " ROM " " FOLDER " ./" ROM),
	      "original kept", 0, 0);
	check(read_file(ROM, result, SIZE) == SIZE &&
		      memcmp(result, rom, SIZE) == 0,
	      "original kept", 0, 0);
}

/* The picture as an editor would save it, without its palette. */
static void test_picture(void)
{
	static const char *const name = FOLDER "/far/000.png";
	unsigned int width, height, n, colors[256];
	unsigned int *image = SolarLoadPNG24(name, &width, &height);
	u8 *pixels;
	static u8 map[TILES * 64], expected[BLOCK];

	check(image && width == 128 && height == 16, "size of the sheet", 0, 0);
	if (!image)
		return;
	SolarSavePNG24(name, image, width, height);
	check(insert() && memcmp(result, rom, SIZE) == 0, "24-bit picture", 0,
	      0);
	SolarFreeImage(image);

	/* tile 1 is first on the sheet: its first pixel becomes color 9 */
	check(extract(), "extract", 0, 0);
	pixels = SolarLoadPNG(name, &width, &height, colors, &n);
	check(pixels && n == 16, "palette", 0, 0);
	if (!pixels)
		return;
	pixels[0] = 9;
	SolarSavePNG(name, pixels, width, height, colors, n, 0);
	SolarFreeImage(pixels);
	SolarCreatePixelMap(blocks[0], map, TILES, SC_4BPP);
	map[64] = 9;
	SolarCreateBppMap(map, expected, TILES, SC_4BPP);
	check(insert() && result_size == SIZE, "small change", 0, 0);
	check(holds(pc(get(result + TABLE24, 3)), expected), "new pixel", 0, 0);
	check(holds(block_address(1), blocks[1]), "other blocks", 0, 0);
	check((get(result + 0x7fdc, 2) ^ get(result + 0x7fde, 2)) == 0xffff,
	      "checksum", 0, 0);

	/* a color that the palette does not have */
	image = SolarLoadPNG24(name, &width, &height);
	if (image) {
		image[5] = 0x123456;
		SolarSavePNG24(name, image, width, height);
		SolarFreeImage(image);
	}
	check(!insert() && result_size == 0, "unknown color", 0, 0);
	check(extract(), "extract", 0, 0);
}

/* Blocks that no longer fit: every kind of pointer must follow. */
static void test_moves(void)
{
	static u8 noise[4][BLOCK];

	for (unsigned int i = 0; i < 4; i++)
		make_noise(noise[i]);
	write_file(FOLDER "/split/001.bin", noise[0], BLOCK);
	write_file(FOLDER "/mirror.bin", noise[1], BLOCK);
	check(insert(), "moves", 0, 0);
	check(holds(pc(result[SPLIT + 1] |
		       (unsigned int)result[SPLIT + 0x11] << 8 |
		       (unsigned int)result[SPLIT + 0x21] << 16),
		    noise[0]),
	      "separate tables", 0, 0);
	check(holds(pc(get(result + SINGLE, 3)), noise[1]) &&
		      result[SINGLE + 2] >= 0x80,
	      "same mirror", 0, 0);
	for (unsigned int n = 0; n < 5; n++)
		check(memcmp(result + block_address(n), rom + block_address(n),
			     ends[n] - block_address(n)) == 0,
		      "other blocks", 0, n);

	/* the free space is not in the bank of the 16-bit pointers */
	write_file(FOLDER "/near/000.bin", noise[2], BLOCK);
	check(!insert() && result_size == 0, "bank out of reach", 0, 0);
	write_file(FOLDER "/near/000.bin", blocks[2], BLOCK);
	write_file(FOLDER "/fixed.bin", noise[3], BLOCK);
	check(!insert() && result_size == 0, "no pointer", 0, 0);
	write_file(FOLDER "/fixed.bin", blocks[7], BLOCK);
}

/* Without free space, the ROM grows; both pointers to a block follow. */
static void test_expansion(void)
{
	static u8 noise[BLOCK];
	const char *text = strstr(sections, "[[palette]]");

	write_game("", text);
	check(!insert() && result_size == 0, "no free space", 0, 0);
	write_game("expand = 0x100000\n", text);
	check(insert() && result_size == 0x100000, "larger ROM", 0,
	      result_size);

	write_game("expand = 0x100000\n",
		   "[[table]]\nname = \"far\"\naddress = 0x8100\ncount = 3\n"
		   "format = \"SC_LZ2\"\ntype = \"binary\"\n");
	make_noise(noise);
	check(extract(), "extract", 0, 0);
	write_file(FOLDER "/far/000.bin", noise, BLOCK);
	check(insert(), "shared block", 0, 0);
	check(get(result + TABLE24, 3) == get(result + TABLE24 + 6, 3) &&
		      get(result + TABLE24, 3) != get(rom + TABLE24, 3) &&
		      holds(pc(get(result + TABLE24, 3)), noise),
	      "both pointers", 0, 0);
	check(holds(pc(get(result + TABLE24 + 3, 3)), blocks[1]), "other entry",
	      0, 0);
}

/* A copier header is neither counted in the addresses nor lost. */
static void test_copier_header(void)
{
	static u8 file[SIZE + 512];

	write_game("", sections);
	for (unsigned int i = 0; i < 512; i++)
		file[i] = (u8)i;
	memcpy(file + 512, rom, SIZE);
	write_file(ROM, file, sizeof(file));
	check(extract() && insert() && result_size == sizeof(file) &&
		      memcmp(result, file, sizeof(file)) == 0,
	      "copier header", 0, 0);
	write_file(ROM, rom, SIZE);
}

/* -------------------------------- maps -------------------------------- */

#define MAP_TILES 0x24000u /* 64 tiles; the maps use 48 of them */
#define MAP_BLOCKS 0x26000u /* 256 blocks; the maps use 20 of them */
#define MAP_CELLS 0x27000u /* 8 x 4 blocks */
#define MAP_ATTRIBUTES 0x27100u
#define MAP_WORDS 0x27400u /* 16 x 8 tiles */
#define MAP_PALETTES 0x27600u /* two of them, of two rows */
#define MAP_WIDTH 128u /* of all the pictures, in pixels */
#define MAP_HEIGHT 64u
#define KEY 0xff00ffu

static const char map_data[] =
	"[[palette]]\nname = \"maps\"\naddress = 0x27600\ncolors = 32\n"
	"count = 2\n"
	"[[block]]\nname = \"cells\"\naddress = 0x27000\nformat = \"raw\"\n"
	"size = 32\ntype = \"binary\"\n"
	"[[block]]\nname = \"attributes\"\naddress = 0x27100\nformat = \"raw\"\n"
	"size = 512\ntype = \"binary\"\n"
	"[[block]]\nname = \"words\"\naddress = 0x27400\nformat = \"raw\"\n"
	"size = 256\ntype = \"binary\"\n"
	"[[tileset]]\nname = \"set\"\ntiles = [\"16:tiles\"]\n"
	"[[map]]\nname = \"maps/a\"\ntileset = \"set\"\ncells = \"cells\"\n"
	"blocks = \"blocks\"\nattributes = \"attributes\"\nwidth = 8\n"
	"height = 4\npalette = \"maps:0\"\nfirst_row = 2\n"
	"[[map]]\nname = \"w\"\ntileset = \"set\"\ncells = \"words\"\n"
	"width = 16\nheight = 8\npalette = \"maps:0\"\nfirst_row = 2\n";

/* The same cells as maps/a in other colors. */
static const char map_twin[] =
	"[[map]]\nname = \"maps/b\"\ntileset = \"set\"\ncells = \"cells\"\n"
	"blocks = \"blocks\"\nattributes = \"attributes\"\nwidth = 8\n"
	"height = 4\npalette = \"maps:1\"\nfirst_row = 2\n";

#define MAP_ITEMS(tiles, blocks)                                              \
	"[[block]]\nname = \"tiles\"\naddress = 0x24000\nformat = \"raw\"\n"  \
	"size = 2048\ntype = \"tiles\"\nbpp = 4\n" tiles                      \
	"[[block]]\nname = \"blocks\"\naddress = 0x26000\nformat = \"raw\"\n" \
	"size = 2048\ntype = \"binary\"\n" blocks

static void make_map_rom(void)
{
	for (unsigned int i = 0; i < 64; i++) /* in both rows, in both sets */
		set16(rom + MAP_PALETTES + 2 * i, (i * 0x3a7 + 0x111) & 0x7fff);
	/* only block 19, seen once, has tiles 36 to 39 */
	for (unsigned int i = 0; i < 4 * 256; i++) {
		unsigned int tile = i / 4 == 19 ? 36 + i % 4 : i % 36;

		set16(rom + MAP_BLOCKS + 2 * i,
		      (16 + tile) | (2 + i % 2) << 10 | (i & 4) << 11 |
			      (i & 24) << 11);
	}
	for (unsigned int i = 0; i < 32; i++)
		rom[MAP_CELLS + i] = i == 31 ? 19 : (u8)(i % 19);
	for (unsigned int i = 0; i < 128; i++)
		set16(rom + MAP_WORDS + 2 * i, (16 + 40 + i % 8) | 2 << 10);
	make_plane_rom();
}

static unsigned int map_word(const u8 *data, char map, unsigned int x,
			     unsigned int y)
{
	unsigned int block;

	if (map == 'w')
		return get(data + MAP_WORDS + 2 * (16 * y + x), 2);
	block = data[MAP_CELLS + y / 2 * 8 + x / 2];
	return get(data + MAP_BLOCKS + 8 * block + 2 * (y % 2 * 2 + x % 2), 2);
}

/* Draws a map without the program. */
static void draw_map(const u8 *data, char map, unsigned int *out)
{
	for (unsigned int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
		unsigned int x = i % MAP_WIDTH, y = i / MAP_WIDTH,
			     word = map_word(data, map, x / 8, y / 8),
			     column = word & 0x4000 ? x % 8 : 7 - x % 8,
			     row = word & 0x8000 ? 7 - y % 8 : y % 8, color = 0;
		const u8 *p =
			data + MAP_TILES + 32 * ((word & 0x3ff) - 16) + 2 * row;

		for (unsigned int bit = 0; bit < 4; bit++)
			color |= (p[bit / 2 * 16 + bit % 2] >> column & 1u)
				 << bit;
		p = data + MAP_PALETTES + (map == 'b' ? 64 : 0) +
		    2 * (((word >> 10 & 7) - 2) * 16 + color);
		out[i] = color ? SolarSNEStoPCRGB(get(p, 2)) : KEY;
	}
}

static const char *map_name(char map)
{
	return map == 'w' ? FOLDER "/w.png" :
	       map == 'a' ? FOLDER "/maps/a.png" :
			    FOLDER "/maps/b.png";
}

/* Puts squares of 16 pixels of the map of the ROM on others. */
static void paint(unsigned int *picture, unsigned int from, unsigned int to)
{
	for (unsigned int i = 0; i < 256; i++) {
		unsigned int at = i / 16 * MAP_WIDTH + i % 16;

		picture[to / 8 * 16 * MAP_WIDTH + to % 8 * 16 + at] =
			picture[from / 8 * 16 * MAP_WIDTH + from % 8 * 16 + at];
	}
}

/* Four new tiles, with colors of the first row. */
static void paint_new(unsigned int *picture, char map, unsigned int square)
{
	for (unsigned int i = 0; i < 256; i++) {
		unsigned int color = i % 23 % 16;
		const u8 *p =
			rom + MAP_PALETTES + (map == 'b' ? 64 : 0) + 2 * color;

		picture[(square / 8 * 16 + i / 16) * MAP_WIDTH +
			square % 8 * 16 + i % 16] =
			color ? SolarSNEStoPCRGB(get(p, 2)) : KEY;
	}
}

static unsigned int pictures[3][MAP_WIDTH * MAP_HEIGHT];

static void start_maps(const char *extra, const char *items, const char *more)
{
	static char text[0x2000];

	snprintf(text, sizeof(text), "%s%s%s", items, map_data, more);
	write_game(extra, text);
	check(run("extract -f " GAME " " ROM " " FOLDER), "extract maps", 0, 0);
	for (unsigned int i = 0; i < 3; i++)
		draw_map(rom, "abw"[i], pictures[i]);
}

static void save_map(unsigned int i)
{
	SolarSavePNG24(map_name("abw"[i]), pictures[i], MAP_WIDTH, MAP_HEIGHT);
}

/* Do the three maps of the new ROM look like `pictures`? */
static void check_maps(const char *what)
{
	static unsigned int now[MAP_WIDTH * MAP_HEIGHT];

	for (unsigned int i = 0; i < 3; i++) {
		draw_map(result, "abw"[i], now);
		check(memcmp(now, pictures[i], sizeof(now)) == 0, what, 0, i);
	}
}

static void test_map_pictures(void)
{
	start_maps("", MAP_ITEMS("", ""), map_twin);
	for (unsigned int i = 0; i < 3; i++) {
		unsigned int width, height;
		unsigned int *image =
			SolarLoadPNG24(map_name("abw"[i]), &width, &height);

		check(image && width == MAP_WIDTH && height == MAP_HEIGHT &&
			      memcmp(image, pictures[i], sizeof(pictures[i])) ==
				      0,
		      "picture of a map", 0, i);
		SolarFreeImage(image);
		save_map(i);
	}
	check(insert() && memcmp(result, rom, SIZE) == 0, "same maps", 0, 0);

	/* existing blocks: the tiles do not change, nor the blocks */
	paint(pictures[0], 5, 20);
	paint(pictures[0], 19, 31);
	paint(pictures[1], 5, 20);
	paint(pictures[1], 19, 31);
	save_map(0);
	check(!insert() && result_size == 0, "the other map would change", 0,
	      0);
	check(run("insert -s " GAME " " ROM " " FOLDER " " NEW), "accepted", 0,
	      0);
	read_file(NEW, result, sizeof(result));
	check_maps("copied blocks");
	save_map(1);
	check(insert(), "both maps", 0, 0);
	check_maps("copied blocks");
	check(memcmp(result + MAP_TILES, rom + MAP_TILES, 0x3000) == 0,
	      "tiles and blocks kept", 0, 0);
}

static void test_new_tiles(void)
{
	static const char spare[] =
		MAP_ITEMS("spare = [48, 49, 50, 51]\n", "spare = [200]\n");

	/* nothing can be replaced, then what the file lists */
	start_maps("", MAP_ITEMS("", ""), "");
	paint_new(pictures[0], 'a', 9);
	save_map(0);
	check(!insert() && result_size == 0, "no room for tiles", 0, 0);
	start_maps("", spare, "");
	paint_new(pictures[0], 'a', 9);
	save_map(0);
	check(insert(), "new block", 0, 0);
	draw_map(result, 'b', pictures[1]);
	check_maps("new block");
	check(result[MAP_CELLS + 9] == 200 &&
		      result[MAP_ATTRIBUTES + 200] == rom[MAP_ATTRIBUTES + 9],
	      "attributes follow", 0, 0);
	check(memcmp(result + MAP_TILES, rom + MAP_TILES, 48 * 32) == 0,
	      "used tiles kept", 0, 0);

	/* with "fixed", never */
	start_maps("",
		   MAP_ITEMS("spare = [48, 49, 50, 51]\nfixed = true\n",
			     "spare = [200]\n"),
		   "");
	paint_new(pictures[0], 'a', 9);
	save_map(0);
	check(!insert(), "fixed tiles", 0, 0);

	/* words instead of blocks */
	start_maps("", spare, map_twin);
	paint_new(pictures[2], 'w', 12);
	save_map(2);
	check(insert(), "new words", 0, 0);
	check_maps("new words");
}

/* What is not seen any more is replaced, if all the maps are described. */
static void test_replaced(void)
{
	start_maps("", MAP_ITEMS("", ""), "");
	paint_new(pictures[0], 'a', 31);
	save_map(0);
	check(!insert(), "perhaps used elsewhere", 0, 0);
	start_maps("all_maps = true\n", MAP_ITEMS("", ""), "");
	paint_new(pictures[0], 'a', 31);
	save_map(0);
	check(insert(), "replaced block", 0, 0);
	draw_map(result, 'b', pictures[1]);
	check_maps("replaced block");
	check(result[MAP_CELLS + 31] == 19, "same block", 0, 0);
	paint_new(pictures[0], 'a', 0); /* block 0 is seen twice */
	pictures[0][5] ^= 0x080808;
	save_map(0);
	check(!insert(), "still used", 0, 0);

	start_maps("all_maps = true\n", MAP_ITEMS("", ""), "");
	pictures[0][77] = 0x123456;
	save_map(0);
	check(!insert() && result_size == 0, "unknown color", 0, 0);
	SolarSavePNG24(map_name('a'), pictures[0], MAP_WIDTH, MAP_HEIGHT / 2);
	check(!insert() && result_size == 0, "size of a map", 0, 0);
}

static void test_map_file(void)
{
	static const char *const wrong[] = {
		"[[map]]\nname = \"maps/a\"\n", /* twice */
		"[[map]]\nname = \"x/y/z\"\n",
		"[[map]]\nname = \"c\"\ntileset = \"no\"\n",
		"[[map]]\nname = \"c\"\ntileset = \"set\"\n", /* cells */
		"[[map]]\nname = \"c\"\ntileset = \"set\"\ncells = \"tiles\"\n",
		"[[map]]\nname = \"c\"\ntileset = \"set\"\ncells = \"cells\"\n"
		"width = 8\nheight = 4\npalette = \"maps:0\"\n", /* too small */
		"[[map]]\nname = \"c\"\ntileset = \"set\"\ncells = \"words\"\n"
		"width = 8\nheight = 4\n", /* palette */
		"[[map]]\nname = \"c\"\ntileset = \"set\"\ncells = \"words\"\n"
		"width = 8\nheight = 4\npalette = \"maps:0\"\nfirst_row = 7\n",
		"[[map]]\nname = \"c\"\ntileset = \"set\"\ncells = \"words\"\n"
		"width = 300\nheight = 4\npalette = \"maps:0\"\n",
		"[[tileset]]\nname = \"set\"\ntiles = [\"0:tiles\"]\n",
		"[[tileset]]\nname = \"t\"\ntiles = [\"tiles\"]\n",
		"[[tileset]]\nname = \"t\"\ntiles = [\"0:cells\"]\n",
		"[[tileset]]\nname = \"t\"\ntiles = [\"0:tiles+64\"]\n",
		"[[tileset]]\nname = \"t\"\ntiles = [\"8:tiles\", \"0:tiles\"]\n",
	};
	static char text[0x2000];

	for (unsigned int i = 0; i < sizeof(wrong) / sizeof(wrong[0]); i++) {
		snprintf(text, sizeof(text), "%s%s%s", MAP_ITEMS("", ""),
			 map_data, wrong[i]);
		write_game("", text);
		check(refuses("check " GAME " " ROM), "mistake in a map", 0, i);
	}
	write_game("", MAP_ITEMS("spare = [64]\n", ""));
	check(run("check " GAME " " ROM), "spare tile of no map", 0, 0);

	/* the maps in another file */
	write_game("include = [\"more.toml\"]\n", MAP_ITEMS("", ""));
	write_file("more.toml", map_data, sizeof(map_data) - 1);
	check(run("check " GAME " " ROM), "included file", 0, 0);
	write_file("more.toml", "\n[[map]\n", 8);
	check(!run("check " GAME " " ROM), "mistake in an included file", 0, 0);
	read_file("tool.log", (u8 *)text, 12);
	check(memcmp(text, "more.toml:2:", 12) == 0, "its name and line", 0, 0);
	remove("more.toml");
	check(refuses("check " GAME " " ROM), "missing included file", 0, 0);
}

/* ---------------------------- parts of planes ------------------------- */

#define LOW 0x28000u /* SC_RLE2; 16 x 16 cells, in screens of 8 x 8 */
#define HIGH 0x28800u
#define TILES3 0x29000u /* 32 of them */
#define CELLS 0x2a000u /* 4 x 4 blocks, in screens of 2 x 2 */
#define COLUMNS 0x2a800u /* 256 blocks, column after column */
#define PLANE_WIDTH 64u /* of both pictures: 8 x 8 tiles */

static const char plane_data[] =
	"[[palette]]\nname = \"made\"\ncolors = 32\n"
	"[[palette.part]]\naddress = 0x27602\nto = 1\ncolors = 7\nrows = 2\n"
	"step = 0x20\n"
	"[[block]]\nname = \"low\"\naddress = 0x28000\nsize = 256\n"
	"format = \"SC_RLE2\"\ntype = \"binary\"\n"
	"[[block]]\nname = \"high\"\naddress = 0x28800\nsize = 256\n"
	"format = \"raw\"\ntype = \"binary\"\n"
	"[[block]]\nname = \"cells\"\naddress = 0x2a000\nsize = 16\n"
	"format = \"raw\"\ntype = \"binary\"\n"
	"[[block]]\nname = \"blocks\"\naddress = 0x2a800\nsize = 2048\n"
	"format = \"raw\"\ntype = \"binary\"\n"
	"[[block]]\nname = \"tiles3\"\naddress = 0x29000\nsize = 768\n"
	"format = \"raw\"\ntype = \"tiles\"\nbpp = 3\npalette = \"made\"\n"
	"first_color = 16\n"
	"[[tileset]]\nname = \"set\"\ntiles = [\"0:tiles3\"]\n";

static const char plane_maps[] =
	"[[map]]\nname = \"p\"\ntileset = \"set\"\ncells = \"low\"\n"
	"high = \"high\"\nplane = [16, 16]\nscreen = [8, 8]\nfrom = [4, 2]\n"
	"width = 8\nheight = 8\npalette = \"made\"\nfirst_row = 4\n"
	"[[map]]\nname = \"q\"\ntileset = \"set\"\ncells = \"cells\"\n"
	"blocks = \"blocks\"\nlayout = \"columns\"\nscreen = [2, 2]\n"
	"width = 4\nheight = 4\npalette = \"made\"\nfirst_row = 4\n";

static void make_plane_rom(void)
{
	u8 low[256];

	for (unsigned int i = 0; i < 256; i++) {
		/* hard to compress: a change does not make it larger */
		low[i] = (u8)((i * 11 + i / 7) % 32);
		rom[HIGH + i] = (u8)((4 + i % 2) << 2 | (i % 5 == 0) << 6);
	}
	SolarRecompress(low, rom + LOW, 256, 0x800, SC_RLE2, 0);
	for (unsigned int i = 0; i < 16; i++)
		rom[CELLS + i] = (u8)(3 * i);
	for (unsigned int i = 0; i < 1024; i++)
		set16(rom + COLUMNS + 2 * i, i % 32 | (4 + i / 4 % 2) << 10);
}

/* Place of (x, y) when screens of `side` x `side` follow one another. */
static unsigned int in_screens(unsigned int x, unsigned int y,
			       unsigned int side, unsigned int across)
{
	return ((y / side * across + x / side) * side + y % side) * side +
	       x % side;
}

static unsigned int plane_word(const u8 *low, const u8 *data, char map,
			       unsigned int x, unsigned int y)
{
	unsigned int at = in_screens(x + 4, y + 2, 8, 2);

	if (map == 'p')
		return low[at] | (unsigned int)data[HIGH + at] << 8;
	at = data[CELLS + in_screens(x / 2, y / 2, 2, 2)];
	return get(data + COLUMNS + 8 * at + 2 * (x % 2 * 2 + y % 2), 2);
}

static void draw_plane(const u8 *data, char map, unsigned int *out)
{
	u8 low[256];

	SolarOpenRAMFile((void *)(size_t)data, SC_READONLY, SIZE);
	SolarDecompress(low, LOW, 256, SC_RLE2, 0, NULL);
	SolarCloseFile();
	for (unsigned int i = 0; i < PLANE_WIDTH * PLANE_WIDTH; i++) {
		unsigned int x = i % PLANE_WIDTH, y = i / PLANE_WIDTH,
			     word = plane_word(low, data, map, x / 8, y / 8),
			     column = word & 0x4000 ? x % 8 : 7 - x % 8, color;
		const u8 *p = data + TILES3 + 24 * (word & 0x3ff);

		color = (p[2 * (y % 8)] >> column & 1) |
			(p[2 * (y % 8) + 1] >> column & 1) << 1 |
			(p[16 + y % 8] >> column & 1) << 2;
		p = data + MAP_PALETTES + 32 * ((word >> 10 & 7) - 4) +
		    2 * color;
		out[i] = color ? SolarSNEStoPCRGB(get(p, 2)) : KEY;
	}
}

static void copy_tile(unsigned int *picture, unsigned int from, unsigned int to)
{
	for (unsigned int i = 0; i < 64; i++) {
		unsigned int at = i / 8 * PLANE_WIDTH + i % 8;

		picture[to / 8 * 8 * PLANE_WIDTH + to % 8 * 8 + at] =
			picture[from / 8 * 8 * PLANE_WIDTH + from % 8 * 8 + at];
	}
}

static void test_planes(void)
{
	static const char *const names[] = { FOLDER "/p.png", FOLDER "/q.png" };
	static unsigned int image[2][PLANE_WIDTH * PLANE_WIDTH],
		now[PLANE_WIDTH * PLANE_WIDTH];
	static char text[0x2000];

	snprintf(text, sizeof(text), "%s%s", plane_data, plane_maps);
	write_game("", text);
	check(run("extract -f " GAME " " ROM " " FOLDER), "extract planes", 0,
	      0);
	for (unsigned int i = 0; i < 2; i++) {
		unsigned int width, height, *found;

		draw_plane(rom, "pq"[i], image[i]);
		found = SolarLoadPNG24(names[i], &width, &height);
		check(found && width == PLANE_WIDTH && height == PLANE_WIDTH &&
			      memcmp(found, image[i], sizeof(now)) == 0,
		      "picture of a plane", 0, i);
		SolarFreeImage(found);
	}
	check(insert() && memcmp(result, rom, SIZE) == 0, "same planes", 0, 0);

	copy_tile(image[0], 9, 60);
	for (unsigned int i = 0; i < 4; i++) /* a whole block */
		copy_tile(image[1], 2 + i % 2 + i / 2 * 8,
			  52 + i % 2 + i / 2 * 8);
	for (unsigned int i = 0; i < 2; i++)
		SolarSavePNG24(names[i], image[i], PLANE_WIDTH, PLANE_WIDTH);
	check(insert(), "modified planes", 0, 0);
	for (unsigned int i = 0; i < 2; i++) {
		draw_plane(result, "pq"[i], now);
		check(memcmp(now, image[i], sizeof(now)) == 0,
		      "cells of a plane", 0, i);
	}
	check(memcmp(result + TILES3, rom + TILES3, 768) == 0 &&
		      memcmp(result + COLUMNS, rom + COLUMNS, 2048) == 0,
	      "tiles and blocks kept", 0, 0);
}

static void test_plane_mistakes(void)
{
#define MAP_P "[[map]]\nname = \"p\"\ntileset = \"set\"\npalette = \"made\"\n"
	static const char *const wrong[] = {
		MAP_P "cells = \"low\"\nwidth = 16\nheight = 16\n", /* high */
		MAP_P "cells = \"low\"\nhigh = \"cells\"\nwidth = 16\n"
		      "height = 16\n",
		MAP_P "cells = \"cells\"\nhigh = \"high\"\nwidth = 4\n"
		      "height = 4\nblocks = \"blocks\"\n",
		MAP_P "cells = \"high\"\nwidth = 8\nheight = 8\n"
		      "plane = [16, 8]\nfrom = [9, 0]\n",
		MAP_P "cells = \"high\"\nwidth = 8\nheight = 8\n"
		      "screen = [3, 8]\n",
		MAP_P "cells = \"high\"\nwidth = 8\nheight = 8\n"
		      "screen = [0, 8]\n",
		MAP_P "cells = \"high\"\nwidth = 8\nheight = 8\n"
		      "screen = 8\n",
		MAP_P "cells = \"cells\"\nwidth = 4\nheight = 4\n"
		      "blocks = \"blocks\"\nlayout = \"rows\"\n",
		"[[palette]]\nname = \"x\"\n",
		"[[palette]]\nname = \"x\"\ncount = 2\n"
		"[[palette.part]]\naddress = 0\n",
		"[[palette]]\nname = \"x\"\n"
		"[[palette.part]]\naddress = 0\nto = 1\n",
		"[[palette]]\nname = \"x\"\ncolors = 32\n"
		"[[palette.part]]\naddress = 0\nrows = 3\n",
		"[[palette]]\nname = \"x\"\n"
		"[[palette.part]]\naddress = 0x3fff0\n",
		"[[palette.part]]\naddress = 0\n",
		"[[block]]\nname = \"x\"\naddress = 0\ntype = \"binary\"\n"
		"format = \"SC_RLE2\"\n",
	};
	static char text[0x2000];

	for (unsigned int i = 0; i < sizeof(wrong) / sizeof(wrong[0]); i++) {
		snprintf(text, sizeof(text), "%s%s", plane_data, wrong[i]);
		write_game("", text);
		check(refuses("check " GAME " " ROM), "mistake in a plane", 0,
		      i);
	}
}

/* ------------------------------ mistakes ------------------------------ */

#define DATA "format = \"SC_LZ2\"\ntype = \"binary\"\n"

static void test_mistakes(void)
{
	static const char *const wrong[] = {
		"[[block]]\nname = \"a\"\naddress = 0x10000\n", /* format */
		"[[block]]\nname = \"a\"\n" DATA, /* address */
		"[[block]]\naddress = 0x10000\n" DATA, /* name */
		"[[block]]\nname = \"../a\"\naddress = 0x10000\n" DATA,
		"[[block]]\nname = \"a\"\naddress = 0x40000\n" DATA,
		"[[block]]\nname = \"a\"\naddress = \"$C0:12\"\n" DATA,
		"[[block]]\nname = \"a\"\naddress = 0x10000\ncolour = 1\n" DATA,
		"[[block]]\nname = \"a\"\naddress = 0x10000\nformat = \"raw\"\n"
		"type = \"binary\"\n", /* size */
		"[[block]]\nname = \"a\"\naddress = 0x10000\n" DATA
		"pointers = [0x8300]\n", /* leads elsewhere */
		"[[block]]\nname = \"a\"\naddress = 0x10000\nformat = \"SC_LZ2\"\n"
		"type = \"tiles\"\nbpp = 5\n",
		"[[block]]\nname = \"a\"\naddress = 0x10000\nformat = \"SC_LZ2\"\n"
		"type = \"tiles\"\nbpp = 4\norder = [0, 0]\n",
		"[[block]]\nname = \"a\"\naddress = 0x10000\nformat = \"SC_LZ2\"\n"
		"type = \"tiles\"\nbpp = 4\npalette = \"none\"\n",
		"[[block]]\nname = \"a\"\naddress = 0x10000\n" DATA
		"[[block]]\nname = \"a\"\naddress = 0x10800\n" DATA,
		"[[block]]\nname = \"a\"\naddress = 0x10000\n" DATA
		"[[block]]\nname = \"b\"\naddress = 0x10000\n" DATA,
		"[[table]]\nname = \"a\"\naddress = 0x8200\ncount = 2\n"
		"pointer = 16\n" DATA, /* bank */
		"[[table]]\nname = \"a\"\naddress = 0x8100\ncount = 0\n" DATA,
		"[[table]]\nname = \"a\"\naddress = 0x3ffff\ncount = 9\n" DATA,
		"[[table]]\nname = \"a\"\naddress = 0x8100\ncount = 3\n" DATA
		"[[table.entry]]\nnumber = 3\n",
		"[[table]]\nname = \"a\"\naddress = 0x8100\ncount = 3\n" DATA
		"[[table.entry]]\nnumber = 2\nname = \"b\"\n", /* same as 0 */
		"[[table.entry]]\nnumber = 0\n",
		"[[free]]\nstart = 0x10000\nend = 0x10100\n", /* not free */
		"[block]\nname = \"a\"\n",
		"[[other]]\n",
		"[game]\n",
		"[[block]\n",
		"[[block]]\nname = \"a\n",
		"[[block]]\nname = \"a\" b\n",
		"[[block]]\nname = 1.5\n",
		"[[block]]\nname = 0x100000000\n",
		"[[block]]\nname = [1, 2\n",
		"[[block]]\nname\n",
		"[[block]]\nname = \"a\"\nname = \"b\"\n",
		"",
	};

	for (unsigned int i = 0; i < sizeof(wrong) / sizeof(wrong[0]); i++) {
		write_game("", wrong[i]);
		check(refuses("check " GAME " " ROM), "mistake accepted", 0, i);
	}
	write_game("crc32 = 1\n", sections);
	check(!run("check " GAME " " ROM), "two checksums", 0, 0);
	write_game("", sections);
	rom[SIZE - 1] ^= 1;
	write_file(ROM, rom, SIZE);
	check(!run("check " GAME " " ROM), "another ROM", 0, 0);
	check(!run("check " GAME " missing.sfc"), "missing ROM", 0, 0);
	check(!run("check missing.toml " ROM), "missing game", 0, 0);
	check(!run(""), "usage", 0, 0);
}

/* A game file with random changes may be refused, but not crash the program. */
static void test_damaged(const char *file)
{
	static char text[0x4000], damaged[0x4000];
	unsigned int size;

	write_game("", file);
	size = read_file(GAME, (u8 *)text, sizeof(text));
	for (unsigned int i = 0; i < 200; i++) {
		memcpy(damaged, text, size);
		for (unsigned int k = rnd(4) + 1; k > 0; k--)
			damaged[rnd(size)] = text[rnd(size)];
		write_file(GAME, damaged, i % 4 ? size : rnd(size));
		check(run("check " GAME " " ROM) ||
			      refuses("check " GAME " " ROM),
		      "crash", 0, i);
	}
}

int main(int argc, char **argv)
{
	static char maps[0x2000];

	if (argc != 2) {
		fprintf(stderr, "usage: %s path-of-solar\n", argv[0]);
		return 2;
	}
	program = argv[1];
	make_rom();
	write_file(ROM, rom, SIZE);
	test_unchanged();
	test_picture();
	test_moves();
	test_expansion();
	test_copier_header();
	test_map_pictures();
	test_new_tiles();
	test_replaced();
	test_planes();
	test_plane_mistakes();
	test_map_file();
	test_damaged(sections);
	snprintf(maps, sizeof(maps), "%s%s", MAP_ITEMS("spare = [50]\n", ""),
		 map_data);
	test_damaged(maps);
	test_mistakes();
	return report();
}
