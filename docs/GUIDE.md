# Using the library

This guide goes from the first call to the insertion of modified data. Every function is described in
`include/solar_compress.h`; complete programs are in [examples/](../examples/README.md).

- [Building and linking](#building-and-linking)
- [The model: one open file](#the-model-one-open-file)
- [Decompressing](#decompressing)
- [Finding the format and the address](#finding-the-format-and-the-address)
- [Compressing](#compressing)
- [Putting data back in a ROM](#putting-data-back-in-a-rom)
- [SNES addresses](#snes-addresses)
- [Graphics](#graphics)
- [Texts](#texts)
- [Sounds](#sounds)
- [Patches](#patches)
- [Errors and limits](#errors-and-limits)

## Building and linking

```sh
make                                   # build/libsolarcompress.a and .so
make install PREFIX=/usr/local
cc prog.c -lsolarcompress              # after the installation
cc prog.c -Iinclude build/libsolarcompress.a      # without it
```

With CMake, `add_subdirectory(solarcompress)` then `target_link_libraries(prog PRIVATE solarcompress)`. The library is C99, has no
dependency, and its header can be included from C++.

## The model: one open file

`SolarDecompress` reads from the *current file*, opened beforehand. There is one for the whole process, as in the original DLL: opening
another closes the first.

| To read from | Call |
|---|---|
| a file, read-only | `SolarOpenFile(name, SC_READONLY)` |
| a file to modify | `SolarOpenFile(name, SC_READWRITE)` |
| an array of your program | `SolarOpenRAMFile(array, SC_READONLY, size)` |
| a file loaded in memory by the library | `SolarOpenRAMFile(name, SC_READONLY \| SC_CREATEARRAY, 0)` |

`SolarOpenRAMFile` returns the array, which gives direct access to the bytes. An array of `SC_CREATEARRAY` belongs to the library: it is freed as
soon as anything else is opened, or by `SolarCloseFile`. When an array of yours may be written to, add `SC_LOCKARRAYSIZE`, or a write
may go past its end.

Positions count from the start of the file, **copier header included**: if a ROM has one (its size modulo 0x8000 is 0x200), add 0x200 to the
addresses of [docs/games/](games/README.md).

## Decompressing

```c
/* Reads a block of Super Mario World. Returns its size, 0 on failure. */
unsigned int read_block(const char *rom, unsigned char data[0x10000])
{
	unsigned int size, end;

	if (!SolarOpenFile(rom, SC_READONLY))
		return 0;
	size = SolarDecompress(data, 0x5547e, 0x10000, SC_LZ2, 0, &end);
	SolarCloseFile();
	if (size > 0)
		printf("%u bytes; the block ends at 0x%X\n", size, end);
	return size;
}
```

- The result is the decompressed size, or 0. It **may be larger than `MaxDataSize`**: the output was then cut. No format gives more than 0x10000
  bytes, so an array of that size is always enough.
- `LastROMPosition` receives the position after the block: the start of the next one when blocks follow one another.
- With `Destination` = `NULL`, only the sizes are computed.

### `Format2`

Its meaning depends on the format. The common cases:

| `Format2` | Formats |
|---|---|
| 0 | most of them |
| decompressed size, when the block does not hold it | `SC_LZ21` (mandatory), `SC_SDD1`, `SC_SPC7110`, `SC_SKY_BLAZER`...: [list](FORMATS.md#formats-that-do-not-store-their-size) |
| a parameter of the game | `SC_LZ16` (height), `SC_TRIALS_OF_MANA_SPRITES` (mode)...: [other details](FORMATS.md#other-details) |

`SC_RLE2` has no end mark: it stops at `MaxDataSize`.

### A block inside a block

The library reads from one file at a time: open the first result as an array, decompress it, then open the ROM again. Load the ROM in an array of
your own, so that going back to it costs nothing.

```c
unsigned int unpack_twice(unsigned char *rom, unsigned int rom_size,
			  unsigned int address, unsigned char out[0x10000])
{
	static unsigned char inside[0x10000];
	unsigned int size;

	SolarOpenRAMFile(rom, SC_READONLY, rom_size);
	size = SolarDecompress(inside, address, sizeof(inside),
			       SC_TALES_OF_PHANTASIA, 0, NULL);
	if (size == 0)
		return 0;
	SolarOpenRAMFile(inside, SC_READONLY, size);
	size = SolarDecompress(out, 0, 0x10000, SC_TALES_TILEMAP, 0, NULL);
	SolarOpenRAMFile(rom, SC_READONLY, rom_size);
	return size;
}
```

## Finding the format and the address

1. [docs/games/](games/README.md) lists the blocks of 47 games, with the format and `Format2`.
2. For another game, `SolarScan` lists the blocks of the ROM, and `SolarDetect` gives the most likely formats at one address.
3. The [game index](FORMATS.md#game-index) gives the formats of 553 games, often with the address of the routine. The blocks are found through
   the pointers that the game gives to this routine: an emulator with a debugger shows them.

Many formats turn almost any data into something: a non-zero result of `SolarDecompress` proves nothing. Good signs are a round size (0x800,
0x1000...), a block that ends exactly where the next one starts, and tiles that look like tiles.

### At one address

```c
SolarBlock b[5];
unsigned int n = SolarDetect(address, b, 5);

for (unsigned int i = 0; i < n; i++)
	printf("format %u, %u%%: %u bytes, ends at 0x%X\n", b[i].Format,
	       b[i].Score, b[i].Size, b[i].End);
```

The answers are sorted, and `Score` is the estimated chance in percent. The function compares the information held by the block and by its result,
compresses the result again to see whether the size matches, and takes into account how easily each format accepts any data. It needs about a
second. Measured on 131 blocks of 31 games that were not used to adjust it: the right format comes first for 86% of them, and is among the first
three for 95%. When `Score` was 90 or more (50 blocks), it was always right.

- Several formats are variants that read the same block: `SC_LZ1` and `SC_LZ2` only differ by the order of two bytes, for example. Look at the
  first answers, not only at the best one, above all under 100 bytes.
- Not recognized: formats that need `Format2`, `SC_LZ15`, sounds, texts, S-DD1 and SPC7110.

### In a whole ROM

```c
static SolarBlock b[10000];
unsigned int n = SolarScan(0, 0, NULL, 0, 0, b, 10000, NULL, NULL);
```

`SolarScan` tries the addresses given by the tables of 3-byte pointers, the starts of the banks, the ends of the paddings, then the end of each
block, since blocks usually follow one another. A sample of these addresses shows which formats the game uses. It usually takes one to five minutes, sometimes more than 15, and accepts a function that
receives the progress and may stop it.

Results on 41 ROMs whose blocks are partly known (36,151 blocks), without giving any format; 3 scans were stopped after 15 minutes:

- 15,479 blocks found: 12,211 (79 %) start at a known block, 817 (5 %) overlap a known block at a wrong address, and 2,451 (16 %) are unverified:
  unknown blocks or errors.
- The result depends on the game. At least half of the known blocks are found in 20 games, but none in 11 games, among which *Super Mario RPG*,
  *NBA Jam* and *Dragon Quest V*. Only 41 of the 343 known blocks of *The Lost Vikings* are found.
- It does not look for the formats listed above as not recognized.
- Some formats read the same block in the same way (12 and 135, 176 and 177, LZ1 and LZ2): the number returned may be the other one.

`SolarSaveBlocks` writes the result to a file, or to the standard output if the name is `NULL`:

```c
SolarSaveBlocks(b, n, "blocks.json", SC_BLOCKS_JSON);
```

| Type | Contents |
|---|---|
| `SC_BLOCKS_TEXT` | aligned columns, one line per block |
| `SC_BLOCKS_JSON` | `count`, `rom_type`, and the array `blocks` |
| `SC_BLOCKS_C` | a header to include: the array `solar_blocks` and its length `SOLAR_BLOCKS_COUNT` |
| `SC_BLOCKS_CSV` | comma-separated values with a header line, for a spreadsheet |

```json
{"address": 285177, "end": 287281, "hex": "0x0459F9", "snes": "08:D9F9", "packed": 2104, "size": 3072, "score": 99, "format": 1, "name": "SC_LZ2"}
```

```c
	{ 0x0459F9, 0x046231, SC_LZ2, 3072, 99 }, /* $08:D9F9 */
```

`packed` is the compressed size, `size` the decompressed one. The SNES addresses are given only if the ROM is still open: call `SolarSaveBlocks` before
`SolarCloseFile`. If `SolarScan` returns more than `MaxResults`, pass `MaxResults`, the number of blocks in the array.
`SolarGetFormatName` gives the name of a format alone. Without writing a program: `examples/tools/scan -t json game.sfc > blocks.json`.

- When the format is known, give it: `SolarScan(0, 0, &format, 1, ...)` is faster and more reliable.
- With `SC_SCAN_EVERY_BYTE`, all the addresses are tried. This is for games without tables of 3-byte pointers; restrict the area and the formats.
- The result is an estimate: some blocks are missing, some may be wrong.

## Compressing

`SolarRecompress` works from array to array, without an open file (except for the [formats with a dictionary](#texts)).

```c
/* Compresses an array and checks the result. Returns its size, 0 on failure. */
unsigned int pack(const unsigned char *data, unsigned int size,
		  unsigned char out[0x10000])
{
	static unsigned char again[0x10000];
	unsigned int n = SolarRecompress(data, out, size, 0x10000, SC_LZ2,
					 SC_SMALLEST);

	if (n == 0 || n > 0x10000)
		return 0;
	SolarOpenRAMFile(out, SC_READONLY, n);
	if (SolarDecompress(again, 0, sizeof(again), SC_LZ2, 0, NULL) != size ||
	    memcmp(data, again, size) != 0)
		n = 0;
	SolarCloseFile();
	return n;
}
```

- Formats 0 to 20 and 100 to 103 give the same bytes as the original DLL. Add `SC_SMALLEST` to `Format2` to get the smallest block instead. The
  other formats always look for the smallest one.
- 0 means that the format cannot hold this data: over the limit of the format, more than 65536 bytes once compressed (large data without repetitions), not a whole number of tiles, a character
  missing from the tree of a text...
- As with `SolarDecompress`, a result larger than `MaxDataSize` means that the output was cut.
- Some games read the decompressed or compressed size elsewhere than in the block: it must then be corrected too.

## Putting data back in a ROM

**Always work on a copy.** `SolarReplaceBlock` compresses the new data and puts it in place of a block:

```c
/* Replaces a block; `pointer` is the file offset of the 3-byte pointer to it. */
unsigned int replace_block(unsigned int address, unsigned int pointer,
			   const void *data, unsigned int size)
{
	SolarPointer p = { pointer, pointer + 1, pointer + 2 };
	SolarReplacement r = { 0 };

	r.Source = data;
	r.DataSize = size;
	r.Address = address;
	r.Format = SC_LZ2;
	r.Pointers = &p;
	r.NumPointers = 1;
	r.Flags = RATF_EXPANDROM;
	return SolarReplaceBlock(&r); /* where the block is now, or 0 */
}
```

- If the new block is not larger than the old one, it takes its place. Otherwise it goes to free space with a RAT tag, and the pointers follow.
- It checks first that each pointer leads to the block, reads the result again, and leaves the ROM as it was on failure (it may have grown).
- The three bytes of a pointer may be in separate tables. `SC_NO_BANK_BYTE` means a 16-bit pointer: the block then stays in its bank.
- The checksum is corrected. The memory map is read in the header of the ROM (`SolarGetROMType`), or given in `ROMType`.
- `SolarFindPointers` looks for 3-byte pointers to an address. **Check them before use**: other data may look like a pointer by chance, and
  changing it would damage it. `SolarReplaceBlock` therefore never looks for pointers itself.

[examples/tools/replace.c](../examples/tools/replace.c) is a complete program. To do these steps yourself:

| Need | Function |
|---|---|
| find free space, without crossing a bank | `SolarVerifyFreeSpace`; `SolarSetFreeBytes` tells which bytes count as free |
| find, protect with a RAT tag, and write in one call | `SolarWriteRatArea` |
| free a protected area | `SolarEraseRatArea` |
| enlarge the ROM | `SolarExpandROM`, or `RATF_EXPANDROM` in `SolarWriteRatArea` |
| correct the checksum | `SolarFixChecksum`, after the last change |

A RAT tag is the word `STAR` and a size, in front of the data; tools for Super Mario World leave such areas alone. For formats 256 and up, do not use
`RATF_COMPRESSED`: their number does not fit in `RATF_FORMAT`.

[examples/basics/free_space.c](../examples/basics/free_space.c) does all this.

## SNES addresses

Pointers of a game are addresses of the console. `SolarSNEStoPC` and `SolarPCtoSNES` convert them; the type of the ROM comes from the
document of the game.

```c
void show_addresses(void)
{
	/* LoROM, without a copier header: 0x28000, then $05:8000 */
	printf("0x%X\n", SolarSNEStoPC(0x058000, SC_LOROM, SC_NOHEADER));
	printf("$%06X\n", SolarPCtoSNES(0x28000, SC_LOROM, SC_NOHEADER));
}
```

`SC_HIROM` is for most games of 64 KB banks; `SC_EXHIROM` for those over 4 MB (Tales of Phantasia, Trials of Mana).

## Graphics

Three steps: tiles to pixels, colors, drawing. Pictures are arrays of `unsigned int`, 0x00RRGGBB.

```c
/* Draws 256 tiles, 16 per line, in a picture of 128 x 128 pixels. */
void draw_tiles(const unsigned char *tiles, const unsigned char *colors,
		unsigned int picture[128 * 128])
{
	static unsigned char pixels[256 * 64];
	unsigned int palette[256] = { 0 };

	for (unsigned int i = 0; i < 16; i++)
		palette[i] = SolarSNEStoPCRGB(colors[2 * i] |
					      colors[2 * i + 1] << 8);
	SolarCreatePixelMap(tiles, pixels, 256, SC_4BPP);
	for (unsigned int t = 0; t < 256; t++)
		SolarRender8x8(picture, 128, 128, (int)(t % 16 * 8),
			       (int)(t / 16 * 8), pixels, palette, t,
			       SC_DRAW | SC_OPAQUE);
}
```

| Need | Function |
|---|---|
| a whole background, from its map | `SolarRenderTileMap`, once per priority: `SC_PRIORITY_0`, then `SC_PRIORITY_1` |
| a mode 7 plane, with rotation and zoom | `SolarRenderMode7` |
| a modified picture back to tiles and map | `SolarUpdateTileMap`, then `SolarCreateBppMap` |
| colors back to the console | `SolarPCtoSNESRGB` |

Good to know:

- The number of bits per pixel is not written anywhere: the game knows it. 2, 3 and 4 bpp are all common.
- Neither is the palette. The simplest way is a [save state](#save-states). Otherwise, it is found with the data that the game loads along with the graphics; the `map` examples show it for four games.
- Video memory stores a map of 64 columns as screens of 32 x 32 cells: put them back in lines first (see `world_map.c`).
- Before editing a picture, report the tiles used by other backgrounds and sprites through `Reserved` of `SolarUpdateTileMap`, or they may be overwritten.
- A game may change its mode, scrolling or matrix in the middle of the screen: draw it in bands of lines then.
- Combining several backgrounds with sprites and transparency is up to the program, with the options of `SolarRender8x8`.

### PNG pictures

`SolarSavePNG` writes a picture *with a palette*: the file keeps the color numbers of the tiles, which an editor of pixel art preserves.
`SolarSaveTiles` and `SolarLoadTiles` do the same for a sheet of tiles:

```c
/* Writes 256 tiles in 16 colors; edit the file, then call load_sheet. */
int save_sheet(const unsigned char *tiles, const unsigned int palette[16])
{
	static unsigned char pixels[256 * 64];

	SolarCreatePixelMap(tiles, pixels, 256, SC_4BPP);
	return SolarSaveTiles("tiles.png", pixels, 256, 16, palette, 16, 0);
}

int load_sheet(unsigned char *tiles, const unsigned int palette[16])
{
	static unsigned char pixels[256 * 64];

	return SolarLoadTiles("tiles.png", pixels, 256, palette, 16) == 256 &&
	       SolarCreateBppMap(pixels, tiles, 256, SC_4BPP);
}
```

- If the editor sorted the palette or dropped it, `SolarLoadTiles` finds the number of each color again. When two numbers have the same color, it
  can only keep the original one if the file still has its palette in order.
- It fails if the picture has a color that is not in the palette: turn off smoothing, and draw with the existing colors only.
- `SolarSavePNG24` writes what the drawing functions produce; `SolarLoadPNG24` reads any PNG file. Free loaded pictures with `SolarFreeImage`.

[examples/tools/tiles.c](../examples/tools/tiles.c) extracts the tiles of a block and puts them back in the ROM.

### Save states

Save the game in Mesen 2 (`.mss`) or Snes9x (`.000`, `.frz`...) while the graphics are on the screen. `SolarLoadState` recognizes the file, and gives the
colors, the video memory, the main memory, the sprites and the registers of the backgrounds:

```c
/* Draws the first background as the screen shows it. */
int draw_state(const char *name, unsigned int picture[256 * 224])
{
	static SolarState s; /* 200 KB: not on the stack */
	const SolarLayer *l = &s.Layers[0];

	return SolarLoadState(name, &s) &&
	       SolarRenderLayer(picture, 256, 224, &s, 0, (int)l->ScrollX,
				(int)l->ScrollY + 1, SC_DRAW);
}
```

- `SolarGetStatePalette` gives the 256 colors. Backgrounds use the first 128, sprites the last 128.
- Draw the backgrounds from back to front, once per priority, to rebuild a screen. In mode 1: 3, 2, 1 with `SC_PRIORITY_0`, then 2, 1 with
  `SC_PRIORITY_1`, with background 3 in front of all if `Layer3Priority` is set.
- Sprites, transparency, and what a game changes in the middle of the screen (scrolling, mode, colors) are not drawn.
- The bytes of `Vram` are the tiles as they are after decompression: search them in the result of `SolarDecompress` to find out which block they
  come from.
- Checked on 261 real files of Mesen 2, against the picture of the screen that they hold. For Snes9x, the reader follows the sources of the
  emulator (versions 6 to 12 of the format) and was only checked with files made by the tests. Other emulators, and RetroArch files, are not read.

[examples/tools/state.c](../examples/tools/state.c) writes the palettes, backgrounds and tiles of a save state as PNG pictures.

## Texts

Formats such as `SC_FF6_TEXT`, `SC_CHRONO_TRIGGER_TEXT` or `SC_TRIALS_OF_MANA_SCRIPT` read words or Huffman trees **in the ROM**. It must be open, even for
`SolarRecompress`, and must be the version for which the format was written.

The result is made of the character codes of the game, not of ASCII. Control codes (new line, name of the hero, pause...) are mixed with them. The examples of Chrono
Trigger, Final Fantasy VI and Trials of Mana hold a table of characters.

For Shadowrun, `SolarPackShadowrunTexts` compresses all the texts together, with a new Huffman tree. On those of the European version, the
result has 40896 bytes instead of 44422. It gives the new place of each text; correcting the pointers is up to the caller.
[examples/games/shadowrun/texts.c](../examples/games/shadowrun/texts.c) shows how to use it.

## Sounds

`SC_SNES_BRR` gives signed 16-bit samples, least significant byte first: the content of a WAV file, as
[examples/basics/sounds.c](../examples/basics/sounds.c) shows. This format loses quality: a sound compressed again is not identical.

## Patches

```c
int make_and_apply(void)
{
	return SolarBPSCreate(NULL, "hack.bps", "original.sfc", "modified.sfc",
			      SC_IPSQUIET) &&
	       SolarBPSApply(NULL, "hack.bps", "game.sfc", SC_IPSQUIET);
}
```

`SolarIPSCreate` and `SolarIPSApply` have the same parameters. Prefer BPS: it has no 16 MB limit and holds checksums, so a patch meant for another
file is refused before anything is written. `SC_IPS_CONSOLE` prints messages; `SC_IPSQUIET` prints none.

## Errors and limits

- Functions return 0 on failure, without a detailed code.
- Damaged data never makes the library read or write outside its buffers; the result is then 0, or meaningless.
- **Threads**: do not call functions that use the current file from several threads. `SolarRecompress` (except for formats with a dictionary), the
  conversions of addresses and colors, and the drawing functions have no global state.
- A block holds 64 KB at most once decompressed; some formats less: see *Limit* in [FORMATS.md](FORMATS.md).
- [The README](../README.md#differences-from-the-dll) lists the differences from the original DLL.
