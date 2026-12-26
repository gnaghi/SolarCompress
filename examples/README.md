# Examples

```sh
make examples              # from the root of the project; or "make" here
make -C games/trials_of_mana     # one directory only
```

Each program is built next to its source, and prints its usage when run without parameters. ROMs are not provided. Unless stated otherwise,
they must not have a copier header, and must be the version named by the example: it stops if the size differs.

## `game_file/`: extracting and inserting without programming

`narshe.toml` describes the portraits and a map of Final Fantasy VI for the `solar` program:
see [GAME_FILES.md](../docs/GAME_FILES.md).

```sh
build/solar extract examples/game_file/narshe.toml rom.sfc folder     # from the root of the project
build/solar insert examples/game_file/narshe.toml rom.sfc folder new.sfc
```

## `tools/`: for any game

| Program | Purpose |
|---|---|
| `decomp` | extracts and decompresses a block |
| `recomp` | compresses a file and puts it in another one |
| `detect` | gives the most likely formats of the data at an address |
| `scan` | lists the compressed blocks of a ROM, as text, JSON, C or CSV |
| `replace` | puts modified data back in a copy of a ROM, and moves it if it is too large |
| `state` | palettes, backgrounds and tiles of a save state of Mesen or Snes9x, as PNG pictures |
| `tiles` | extracts tiles to a PNG picture, with the colors of a save state if one is given, and puts them back |

```sh
tools/decomp "Chrono Trigger (USA).sfc" out.bin 031200 12
tools/scan "Ardy Lightfoot (Europe).sfc" > blocks.txt
tools/scan -t json "Ardy Lightfoot (Europe).sfc" > blocks.json
tools/detect "Super Mario World (Europe).sfc" 0x46231
tools/replace game.sfc new.sfc 0x46231 1 new_tiles.bin
```

## `basics/`: one feature each

| Program | Shows |
|---|---|
| `memory` | compression and decompression in memory; needs no ROM |
| `patches` | IPS and BPS patches |
| `free_space` | inserting compressed data in the free space, with a RAT tag |
| `sounds` | a sound sample to a WAV file |

## `games/`: from compressed data to the result

| Program | Game | Shows |
|---|---|---|
| `super_mario_world/world_map` | Super Mario World (Europe) | tiles (`SC_LZ2`) and a map without an end mark (`SC_RLE2`) |
| `chrono_trigger/map` | Chrono Trigger (USA) | a place: tiles, blocks and map, all in `SC_LZ13` |
| `chrono_trigger/dialogue` | Chrono Trigger (USA) | texts with a dictionary (`SC_CHRONO_TRIGGER_TEXT`) |
| `final_fantasy_vi/dialogue` | Final Fantasy III (USA) or VI (Japan) | two formats for the same game |
| `final_fantasy_vi/map` | Final Fantasy III (USA) | a place: tables of blocks and layers in `SC_FF6`; lists the names of the places |
| `lost_vikings/title` | The Lost Vikings (Europe) or 2 (USA) | the simplest one: a 256-color screen in three blocks |
| `secret_of_mana/map` | Secret of Mana (France) | a map made of pieces, and tiles stored without their unused planes |
| `shadowrun/texts` | Shadowrun (Europe) | all the texts to a file, and back, smaller, with a new Huffman tree |
| `star_ocean/sprites` | Star Ocean (Japan) | a chain of S-DD1 blocks, with their size in `Format2` |
| `tales_of_phantasia/map` | Tales of Phantasia (Japan) | a block inside another one |
| `trials_of_mana/map` | Trials of Mana, French | three formats together, and flipped blocks |
| `trials_of_mana/sprites` | Trials of Mana, French | animation frames made of pieces |
| `trials_of_mana/texts` | Trials of Mana, French | printing and **replacing** texts, in a copy of the ROM |

```sh
games/super_mario_world/world_map "Super Mario World (Europe).sfc" map.bmp
games/chrono_trigger/map "Chrono Trigger (USA).sfc" 1 place.bmp
games/final_fantasy_vi/map "Final Fantasy III (USA).sfc"             # names of the places
games/final_fantasy_vi/map "Final Fantasy III (USA).sfc" 55 castle.bmp
games/secret_of_mana/map "Secret of Mana (France).sfc" 150 map.bmp
games/lost_vikings/title "Lost Vikings 2 (USA).sfc" title.bmp
games/tales_of_phantasia/map "Tales of Phantasia (Japan).sfc" 1 map.bmp
games/trials_of_mana/map trials.sfc 54 map.bmp
games/trials_of_mana/sprites trials.sfc 10 sheet.bmp
games/trials_of_mana/texts trials.sfc copy.sfc "Nouveau jeu" "New game"
games/shadowrun/texts "Shadowrun (Europe).sfc" texts.txt
games/shadowrun/texts "Shadowrun (Europe).sfc" texts.txt block.bin pointers.txt
games/star_ocean/sprites "Star Ocean (Japan).sfc" 0D30CE 30 64 sheet.bmp
```

`common/example.c` holds what they share: opening a ROM, layers of tiles, BMP pictures. "Trials of Mana, French" is the ROM of 6 MB of the
Collection of Mana.

## Adding an example

1. Create `games/<game>/<program>.c`, including `example.h`.
2. Write a `Makefile` next to it:

```make
TOP      = ../../..
PROGRAMS = program

include $(TOP)/examples/common.mk
```

The main `Makefile` and CMake find it by themselves.
