# Solar Compress

A C library (C99, no dependencies to install) to read and modify the data of Super Nintendo games. It began as a rewrite of a Windows DLL,
called "the DLL" below, whose results it reproduces: 21 LZ formats, 4 RLE formats, files, SNES addresses, ROM expansion, RAT tags, IPS and
graphics tiles. It adds 161 more compression formats, finding the compressed blocks of a ROM and their format, replacing them, BPS patches,
PNG pictures, and reading the save states of Mesen and Snes9x.

With it comes a program, `solar`: from a [TOML](https://toml.io) file that describes a game, it extracts the graphics and the maps as PNG
pictures, and puts the modified ones back in a new ROM.

Functions are named `Solar...`, and constants `SC_...`.

| Document | Content |
|---|---|
| [docs/FEATURES.md](docs/FEATURES.md) | formats and features at a glance |
| [docs/GUIDE.md](docs/GUIDE.md) | how to use the library, step by step |
| [docs/GAME_FILES.md](docs/GAME_FILES.md) | the `solar` program and its TOML files: extracting the graphics and maps of a game, and putting them back |
| [examples/](examples/README.md) | complete programs: tools, basics, and nine games |
| [docs/FORMATS.md](docs/FORMATS.md) | the 186 formats, and which game uses which |
| [docs/formats/](docs/formats/README.md) | exact description of each format, enough to write a decompressor |
| [docs/games/](docs/games/README.md) | addresses of the compressed data in 47 games |

## Gallery

Drawn by the library from the data of the games: tiles and tilemaps decompressed from the ROM, with the palettes the games use. Sprites are not
shown, nor is the menu text of the Gradius III title screen. Some maps are cropped. The games and their graphics belong to their owners.

<table>
<tr>
<td align="center"><img src="docs/images/trials_of_mana_ship.png" width="256" alt="Trials of Mana"><br>Trials of Mana</td>
<td align="center"><img src="docs/images/chrono_trigger_black_omen.png" width="256" alt="Chrono Trigger"><br>Chrono Trigger</td>
<td align="center"><img src="docs/images/super_mario_world_map.png" width="256" alt="Super Mario World"><br>Super Mario World</td>
</tr>
<tr>
<td align="center"><img src="docs/images/tales_of_phantasia_white_town.png" width="256" alt="Tales of Phantasia"><br>Tales of Phantasia</td>
<td align="center"><img src="docs/images/secret_of_mana_mountain.png" width="256" alt="Secret of Mana"><br>Secret of Mana</td>
<td align="center"><img src="docs/images/harvest_moon_farm.png" width="256" alt="Harvest Moon"><br>Harvest Moon</td>
</tr>
<tr>
<td align="center"><img src="docs/images/gradius_iii_title.png" width="256" alt="Gradius III"><br>Gradius III</td>
<td align="center"><img src="docs/images/lost_vikings_2_title.png" width="256" alt="The Lost Vikings 2"><br>The Lost Vikings 2</td>
<td align="center"><img src="docs/images/slam_dunk_sd_title.png" width="256" alt="Slam Dunk SD Heat Up"><br>Slam Dunk SD Heat Up</td>
</tr>
<tr>
<td align="center"><img src="docs/images/final_fantasy_vi_narshe.png" width="256" alt="Final Fantasy VI"><br>Final Fantasy VI: Narshe</td>
<td align="center"><img src="docs/images/final_fantasy_vi_figaro_castle.png" width="256" alt="Final Fantasy VI"><br>Final Fantasy VI: Figaro Castle</td>
<td align="center"><img src="docs/images/final_fantasy_vi_doma_castle.png" width="256" alt="Final Fantasy VI"><br>Final Fantasy VI: Doma Castle</td>
</tr>
<tr>
<td align="center"><img src="docs/images/final_fantasy_vi_jidoor.png" width="256" alt="Final Fantasy VI"><br>Final Fantasy VI: Jidoor</td>
<td align="center"><img src="docs/images/final_fantasy_vi_opera_house.png" width="256" alt="Final Fantasy VI"><br>Final Fantasy VI: Opera House</td>
<td align="center"><img src="docs/images/trials_of_mana_forest.png" width="256" alt="Trials of Mana"><br>Trials of Mana</td>
</tr>
<tr>
<td align="center"><img src="docs/images/trials_of_mana_cliffs.png" width="256" alt="Trials of Mana"><br>Trials of Mana</td>
<td align="center"><img src="docs/images/trials_of_mana_flight.png" width="256" alt="Trials of Mana"><br>Trials of Mana</td>
<td align="center"><img src="docs/images/trials_of_mana_temple.png" width="256" alt="Trials of Mana"><br>Trials of Mana</td>
</tr>
<tr>
<td align="center"><img src="docs/images/secret_of_mana_winter_forest.png" width="256" alt="Secret of Mana"><br>Secret of Mana</td>
<td align="center"><img src="docs/images/secret_of_mana_sanctuary.png" width="256" alt="Secret of Mana"><br>Secret of Mana</td>
<td align="center"><img src="docs/images/secret_of_mana_palace.png" width="256" alt="Secret of Mana"><br>Secret of Mana</td>
</tr>
<tr>
<td align="center"><img src="docs/images/chrono_trigger_telepods.png" width="256" alt="Chrono Trigger"><br>Chrono Trigger</td>
<td align="center"><img src="docs/images/lost_vikings_title.png" width="256" alt="The Lost Vikings"><br>The Lost Vikings</td>
<td align="center"><img src="docs/images/batman_returns_title.png" width="256" alt="Batman Returns"><br>Batman Returns</td>
</tr>
</table>

## Editing a game

A game file, in TOML, says where the data of a game is and what it looks like. It holds addresses, nothing that belongs to the game:

```toml
[game]
title = "Final Fantasy III (USA)"
size = 0x300000
crc32 = 0xA27F1C7A
expand = 0x400000 # the ROM may grow to 4 MB

[[palette]]
name = "portraits"
address = "$ED:5860"
count = 19

[[table]]
name = "portraits"
address = "$ED:1D00"
stride = 800
count = 19
format = "raw" # or one of the 186 formats, such as "SC_LZ2"
type = "tiles"
bpp = 4
columns = 5
palette = "portraits:*"
```

```sh
build/solar extract examples/game_file/narshe.toml rom.sfc folder
# edit folder/narshe.png, a whole map, or the portraits
build/solar insert  examples/game_file/narshe.toml rom.sfc folder new.sfc
```

<table>
<tr>
<td align="center"><img src="docs/images/solar_narshe_before.png" width="256" alt="Narshe, original"><br>Original</td>
<td align="center"><img src="docs/images/solar_narshe_after.png" width="256" alt="Narshe, redrawn"><br>After drawing on the picture of the map</td>
</tr>
</table>

The original ROM is never modified. Only what was edited changes; a block that no longer fits is moved, and its pointers follow.

- [examples/game_file/narshe.toml](examples/game_file/narshe.toml): a small file with a comment for each part.
- [games/final_fantasy_iii_usa.toml](games/final_fantasy_iii_usa.toml): 403 layers of maps, 56 screens of battle scenes, portraits, characters
  and tiles of Final Fantasy VI.
- [games/super_mario_all_stars_and_world_europe.toml](games/super_mario_all_stars_and_world_europe.toml): the graphics of the five games, the
  world maps of Super Mario Bros. 3 and Super Mario World, and the backgrounds of the levels of the latter.
- [docs/GAME_FILES.md](docs/GAME_FILES.md): all the keys, and how to write a file for another game. The program reads a part of TOML: sections,
  texts on one line, whole numbers, booleans and arrays.

## Building

```sh
make                # build/libsolarcompress.a and .so, and the program build/solar
make examples       # the example programs, next to their sources
make -j4 test
make install PREFIX=/usr/local
```

or `cmake -S . -B build && cmake --build build && (cd build && ctest)` (`-DBUILD_SHARED_LIBS=ON` for the shared version,
`-DSOLARCOMPRESS_EXTRAS=OFF` without the program, examples and tests).

## First program

```c
#include <solar_compress.h>

int main(void)
{
	static unsigned char data[0x10000];
	unsigned int size = 0, end;

	if (SolarOpenFile("game.sfc", SC_READONLY)) {
		size = SolarDecompress(data, 0x40000, sizeof(data), SC_LZ2, 0, &end);
		SolarCloseFile();
	}
	return size == 0;
}
```

```sh
cc prog.c -lsolarcompress
```

`include/solar_compress.h` describes every function. Only one file is open at a time for the whole process, as in the
DLL: do not call the functions that use it from several threads at once.

## Layout

```
include/solar_compress.h   public interface
src/codec/                 SolarDecompress, SolarRecompress, tools shared by the formats
src/codec/solar/           formats of the DLL
src/codec/sfc/             formats written from sfc-comp and SNES-decompression-tools
src/codec/games/           formats studied in the games and chips
src/search/                recognizing formats, finding the blocks of a ROM
src/rom/                   current file, addresses, expansion, RAT tags, pointers, replacing blocks
src/patch/                 IPS and BPS
src/graphics/              tiles, screens, mode 7, PNG
src/state/                 save states of emulators
src/third_party/           stb_image and stb_image_write, unmodified
tests/                     tests, and their data in tests/data/
tools/solar/               the solar program: extracts and inserts data with a TOML game file
games/                     game files (TOML)
examples/                  example programs
docs/                      documentation
```

The objects of the DLL are replaced by structures and function pointers (`src/sc_internal.h`):

| Object | In C |
|---|---|
| codec class | `struct sc_codec`: one line of the `codecs[]` table (`decode`, `encode`) |
| decoder / encoder instance | `struct sc_dec` / `struct sc_enc`, passed as first parameter |
| shared methods | `sc_dec_*` and `sc_enc_*` functions of `src/codec/sc_codec.c`; commands, groups and searches common to several formats in `src/codec/solar/solar*.c` |
| open file or array | `struct sc_stream`, a single one, in `src/rom/sc_stream.c` |

To add a format:

1. write its functions: `(struct sc_job *)` ones as in `src/codec/games/codec_games.c`, declared in `src/codec/sfc_formats.h`;
2. add its `SC_XXX` constant to `include/solar_compress.h`, and its name to `src/codec/sc_names.c`;
3. add a line to the table of `src/codec/sfc_table.c`;
4. add tests in `tests/`, and its description in `docs/formats/`.

The build files find new sources by themselves. Formats of the DLL use `struct sc_dec` and `struct sc_enc`, and the `codecs[]` table of
`src/codec/sc_codec.c`. The others receive a `struct sc_job` (`src/codec/sfc_core.h`), and most of their encoders describe the commands with
`struct sc_cmd` tables, among which `sfc_plan.c` looks for the cheapest sequence.

In the encoders of the DLL formats, the order of comparisons and the thresholds reproduce those of the DLL: changing them
changes the data produced. `make test` detects it (`tests/data/golden.inc`).

## Differences from the DLL

On purpose:

- No windows: `hwnd` is ignored and IPS file names are mandatory. `SC_IPS_CONSOLE` writes messages to standard output.
- `SC_UTF8` has no effect: names are passed as they are to `fopen`.
- Source buffers are never modified (the DLL altered the caller's one in the 3bpp mode of LZ1/LZ2, and in
  `SolarWriteRatArea`).
- An array created by `SC_CREATEARRAY` cannot grow beyond its allocated size.

Defects of the DLL kept, so as not to change behaviour:

- A RAT tag found in the data to write is reported in `RATS.log` even with `RATF_NOERRORLOG`.
- `SolarEraseArea` returns 1 even if the write is incomplete.
- LZ6 silently ignores what exceeds 4096 bytes.
- LZ1/LZ2 in 3bpp mode: shifted result if the size is not a whole number of tiles.

Defects of the DLL not reproduced:

- LZ1, LZ2, LZ4, LZ5, LZ7, RLE1, RLE2: unreadable block when it ends with a literal one or two bytes over the maximum
  length.
- LZ4: copies at distance 1, which Super Mario RPG cannot read back (it copies two bytes at a time).
- `SolarIPSCreate`: possible endless loop around offset 0x454F46.
- `SolarIPSApply`: truncation of the file sometimes without effect.
- `SC_MODE7_8BPP` was refused by the graphics functions.
- Tiles: `SC_4BPP_GBA` and `SolarCreateBppMap` in 7bpp gave a wrong result.
- `SolarRender8x8`: priorities not matching the documentation, subtraction without saturation of red and green, incomplete
  tiles at the left or top edge of a small picture.
- LZ12: a block of 65536 bytes or more, whose size does not fit in the header, is refused; the DLL writes an unreadable one.
- LZ12: copies taken from before the start of the block; the DLL stops, here they give zeros, as sfc-comp's encoder assumes.
- Corrupted data: no read outside the buffer; the result may then differ.

## Licence

[MIT](LICENSE). Parts by others keep their own: `LICENSE-sfc-comp.txt` (MIT) and `LICENSE-stb.txt` (MIT or public domain). The formatting rules in
`.clang-format` are those of the Linux kernel (GPL-2.0); they are not part of the library.

## Credits

The first functions and formats come from the DLL Lunar Compress, by FuSoYa. The code was rewritten from an analysis of the DLL;
check its terms of use before publishing.

Formats 128 to 239 were written from [sfc-comp](https://github.com/sfc-comp/sfc-comp) (MIT licence, copyright 2023
sfc-comp; text in `LICENSE-sfc-comp.txt`), which only holds compressors: the decompressors are deduced from them.
`tests/data/sfc_vectors.inc` holds data produced by sfc-comp.

Formats 240 to 251 come from the study of
[SNES-decompression-tools](https://github.com/ProtonNoir/SNES-decompression-tools), by ProtonNoir. That repository has no
licence: its code was not reused.

Formats 104 to 121, 124 to 127, 252 to 254 and 256 to 265 were written from the study of the games' own routines. Formats 122 and 123 imitate the
S-DD1 and SPC7110 chips; the [ares](https://github.com/ares-emulator/ares) emulator served as the reference to check them. For Shadowrun, the notes of a translation project helped.
The list of blocks of The Adventures of Batman & Robin comes from the `kontool` project.

PNG pictures and the data of save states are compressed and decompressed by [stb](https://github.com/nothings/stb), by Sean Barrett. The layout of the
save states was read in the sources of [Mesen 2](https://github.com/SourMesen/Mesen2) and [Snes9x](https://github.com/snes9xgit/snes9x); none of
their code was reused.

## Coding style

The code follows the [Linux kernel coding style](https://docs.kernel.org/process/coding-style.html), except for the names of the
public interface. After a change:

```sh
find src include tests examples tools -name '*.[ch]' -not -path '*/third_party/*' -exec clang-format -i {} +
```
