# Trials of Mana (World) (Fr) (Rev 1) (Collection of Mana)

Compressed data found in the ROM described below, the French version.

| ROM | |
|---|---|
| Size | 6291456 bytes (0x600000), no copier header |
| CRC-32 | `3D09832A` |
| SHA-1 | `241d5eea760fbdcffcfafd1064d68f18ec38fb94` |
| Mapping | ExHiROM |
| Listed in "Blocks" below | 3072 blocks, 1366159 bytes (22 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_TRIALS_OF_MANA_PIECE` | 112 | `$C2:4527` | 2271 | 452430 | 1455006 | map pieces |
| `SC_TRIALS_OF_MANA_SPRITES` | 109 | `$C2:397E` | 345 | 431480 | 538624 | map tiles, sprites |
| `SC_TRIALS_OF_MANA_CHAIN` | 264 | `$C3:1832` | 242 | 175773 | 402016 | scenery, animated tiles |
| `SC_TRIALS_OF_MANA_BLOCKS` | 113 | `$C2:418D` | 110 | 120608 | 225280 | tables of 16x16 blocks |
| `SC_TRIALS_OF_MANA_LZSS` | 111 | `$FD:8825` | 45 | 93361 | 195040 | files of a table |
| `SC_LZ7` | 6 | `$C0:52C7` | 42 | 35742 | 69944 | graphics, data |
| `SC_TRIALS_OF_MANA_XOR` | 262 | `$E8:C48B`, then `$E8:C4D1` | 10 | 31275 | 40096 | large pictures |
| `SC_SECRET_OF_MANA_TILES` | 106 | `$C2:3B87` | 7 | 25490 | 41472 | tiles |
| `SC_TRIALS_OF_MANA_TEXT` | 253 |  | 1832 |  |  | menu texts, not listed below |
| `SC_TRIALS_OF_MANA_SCRIPT` | 254 |  | 2427 |  |  | scripts and dialogue, not listed below |
| `SC_TRIALS_OF_MANA_FRAME` | 263 | `$FD:780F` | 5946 | 127908 | 398988 | frames of the sprites: [separate list](trials_of_mana_frames.md) |
| `SC_SNES_BRR` | 114 | sound chip | 35 | 153441 | 545568 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Tiles: table `$E9:6600`, 16-bit pointers to seven blocks. Each is preceded by a 16-bit word, the tile count; the addresses below already skip it, and `Format2` is the count times 32.
- Map tiles and sprites: table `$CD:02D0`, 384 entries.
- `SC_LZ7`: 39 words at `$D0:0000`, 2 words at `$E9:0000`, and the block at `$E9:0004`.
- Files: table `$FE:91E4`, 45 entries of 8 bytes: bank, address, compressed size, 1 = compressed. That size is `Format2` below.
- Maps: 1114 entries of 10 bytes at `$CB:73DC`: pointer to the list of pieces in bank `$CB`, tileset, palette, ... Tilesets: 7 bytes each at `$CD:0750`, the first two being the tables of blocks of the two layers.
- Tables of blocks: 72 pointers at `$CD:0000` for layer 1, 72 at `$CD:00D8` for layer 2.
- Texts and scripts: see [Texts of Trials of Mana](../formats/games.md#texts-of-trials-of-mana) for their tables.
- `SC_TRIALS_OF_MANA_XOR`: ten 16-bit pointers at `0x0A8000`, in the same bank half (`0x0A0000`). The game gives the number of tiles: 16, then 35 six times, 32, then 256 per call. The calls that start at `0x0A9B44` go on without resetting the XOR: three of them, 768 tiles, are listed as one block. Of the last picture, `0x0AEB38`, only the first 227 tiles, which the library packs again to the same bytes, are listed: this compilation no longer uses it and copies the plain tiles at `0x441000` instead.
- Frames of the sprites (characters, monsters, objects): one 16-bit word per sprite at `0x112A40` (162 of them). Four times this word, from `0x150000`, is the address of a byte (its low nibble + `$D8` is the bank of the tiles) followed by 16-bit pointers to the frames, in the same bank.
- `SC_TRIALS_OF_MANA_CHAIN`: tables at `0x378000` (34 entries of 3 bytes), `0x23E000` (3 of 3 bytes), `0x250000` (10 of 4 bytes) and `0x27CD00` (2 of 4 bytes); each entry starts with the distance of the block from the table, on 18 or 20 bits. At `0x2426C0`, `0x37D290`, `0x37E490` and `0x09C300`, 16-bit words lead to lists of such entries, 4 bytes each. The 22 other blocks were found by a search, because they fill the gaps between known ones or follow one another; the routine of the game reproduced each of them.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x0B0B0A` | `$CB:0B0A` | 4 | 11 | 10 |
| `0x0B0B5A` | `$CB:0B5A` | 4 | 11 | 11 |
| `0x0B0B8C` | `$CB:0B8C` | 4 | 11 | 11 |
| `0x0B0BE4` | `$CB:0BE4` | 4 | 9 | 9 |
| `0x0B0C0E` | `$CB:0C0E` | 6 | 15 | 7 |
| `0x0B0C18` | `$CB:0C18` | 3 | 21 | 6 |
| `0x0B0C1C` | `$CB:0C1C` | 3 | 21 | 6 |
| `0x0B0C92` | `$CB:0C92` | 3 | 21 | 6 |
| `0x0B0C96` | `$CB:0C96` | 3 | 21 | 6 |
| `0x0B0C9A` | `$CB:0C9A` | 6 | 13 | 6 |
| `0x0B0D18` | `$CB:0D18` | 10 | 16 | 7 |
| `0x0B0D6C` | `$CB:0D6C` | 4 | 4 | 4 |
| `0x0B0DB8` | `$CB:0DB8` | 4 | 19 | 11 |
| `0x0B0E32` | `$CB:0E32` | 4 | 5 | 5 |
| `0x0B0E56` | `$CB:0E56` | 4 | 7 | 7 |
| `0x0B0EA4` | `$CB:0EA4` | 4 | 15 | 12 |
| `0x0B0F5C` | `$CB:0F5C` | 4 | 11 | 11 |
| `0x0B0F9A` | `$CB:0F9A` | 4 | 6 | 6 |
| `0x0B0FE8` | `$CB:0FE8` | 4 | 8 | 6 |
| `0x0B1098` | `$CB:1098` | 4 | 12 | 7 |
| `0x0B10EC` | `$CB:10EC` | 4 | 11 | 11 |
| `0x0B111E` | `$CB:111E` | 4 | 14 | 11 |
| `0x0B115C` | `$CB:115C` | 4 | 5 | 5 |
| `0x0B1194` | `$CB:1194` | 4 | 5 | 5 |
| `0x0B11B8` | `$CB:11B8` | 4 | 15 | 9 |
| `0x0B127C` | `$CB:127C` | 3 | 41 | 11 |
| `0x0B1280` | `$CB:1280` | 3 | 41 | 11 |
| `0x0B1284` | `$CB:1284` | 3 | 41 | 10 |
| `0x0B131C` | `$CB:131C` | 3 | 33 | 9 |
| `0x0B1320` | `$CB:1320` | 3 | 33 | 9 |
| `0x0B1324` | `$CB:1324` | 3 | 33 | 9 |
| `0x0B13C6` | `$CB:13C6` | 3 | 21 | 6 |
| `0x0B13CA` | `$CB:13CA` | 3 | 21 | 6 |
| `0x0B13CE` | `$CB:13CE` | 6 | 15 | 7 |
| `0x0B143C` | `$CB:143C` | 3 | 53 | 14 |
| `0x0B1440` | `$CB:1440` | 3 | 53 | 14 |
| `0x0B1444` | `$CB:1444` | 3 | 49 | 13 |
| `0x0B1518` | `$CB:1518` | 4 | 16 | 13 |
| `0x0B1574` | `$CB:1574` | 4 | 11 | 11 |
| `0x0B15B0` | `$CB:15B0` | 4 | 9 | 6 |
| `0x0B15EE` | `$CB:15EE` | 10 | 4 | 4 |
| `0x0B1616` | `$CB:1616` | 4 | 12 | 9 |
| `0x0B164C` | `$CB:164C` | 4 | 6 | 6 |
| `0x0B177C` | `$CB:177C` | 4 | 5 | 5 |
| `0x0B184A` | `$CB:184A` | 4 | 11 | 9 |
| `0x0B187C` | `$CB:187C` | 4 | 5 | 5 |
| `0x0B18AA` | `$CB:18AA` | 3 | 37 | 10 |
| `0x0B18AE` | `$CB:18AE` | 3 | 33 | 9 |
| `0x0B18B2` | `$CB:18B2` | 3 | 33 | 9 |
| `0x0B194C` | `$CB:194C` | 4 | 4 | 4 |
| `0x0B1A38` | `$CB:1A38` | 4 | 22 | 8 |
| `0x0B1A96` | `$CB:1A96` | 4 | 4 | 4 |
| `0x0B1AD6` | `$CB:1AD6` | 4 | 6 | 6 |
| `0x0B1AF4` | `$CB:1AF4` | 4 | 4 | 4 |
| `0x0B1B18` | `$CB:1B18` | 4 | 6 | 6 |
| `0x0B1B52` | `$CB:1B52` | 3 | 25 | 7 |
| `0x0B1B56` | `$CB:1B56` | 3 | 25 | 7 |
| `0x0B1B5A` | `$CB:1B5A` | 3 | 25 | 7 |
| `0x0B1BD4` | `$CB:1BD4` | 3 | 29 | 8 |
| `0x0B1BD8` | `$CB:1BD8` | 3 | 29 | 8 |
| `0x0B1BDC` | `$CB:1BDC` | 3 | 25 | 7 |
| `0x0B1C4C` | `$CB:1C4C` | 4 | 4 | 4 |
| `0x0B1C98` | `$CB:1C98` | 4 | 6 | 6 |
| `0x0B1CE6` | `$CB:1CE6` | 4 | 10 | 10 |
| `0x0B1D14` | `$CB:1D14` | 4 | 4 | 4 |
| `0x0B1D46` | `$CB:1D46` | 3 | 21 | 6 |
| `0x0B1D4A` | `$CB:1D4A` | 3 | 21 | 6 |
| `0x0B1D4E` | `$CB:1D4E` | 6 | 12 | 6 |
| `0x0B1D9A` | `$CB:1D9A` | 3 | 29 | 8 |
| `0x0B1D9E` | `$CB:1D9E` | 3 | 29 | 8 |
| `0x0B1DA2` | `$CB:1DA2` | 3 | 25 | 7 |
| `0x0B1E06` | `$CB:1E06` | 3 | 45 | 12 |
| `0x0B1E0A` | `$CB:1E0A` | 3 | 45 | 12 |
| `0x0B1E3E` | `$CB:1E3E` | 3 | 25 | 7 |
| `0x0B1E98` | `$CB:1E98` | 4 | 11 | 6 |
| `0x0B1ECA` | `$CB:1ECA` | 4 | 16 | 13 |
| `0x0B1F1C` | `$CB:1F1C` | 4 | 19 | 13 |
| `0x0B1F8C` | `$CB:1F8C` | 4 | 13 | 6 |
| `0x0B1FF4` | `$CB:1FF4` | 4 | 20 | 15 |
| `0x0B204A` | `$CB:204A` | 3 | 21 | 6 |
| `0x0B204E` | `$CB:204E` | 4 | 14 | 10 |
| `0x0B2104` | `$CB:2104` | 4 | 8 | 8 |
| `0x0B212A` | `$CB:212A` | 3 | 49 | 13 |
| `0x0B212E` | `$CB:212E` | 3 | 49 | 13 |
| `0x0B2132` | `$CB:2132` | 3 | 45 | 12 |
| `0x0B220E` | `$CB:220E` | 4 | 5 | 5 |
| `0x0B224A` | `$CB:224A` | 4 | 4 | 4 |
| `0x0B2344` | `$CB:2344` | 4 | 9 | 6 |
| `0x0B237A` | `$CB:237A` | 4 | 11 | 11 |
| `0x0B23B6` | `$CB:23B6` | 4 | 9 | 6 |
| `0x0B241A` | `$CB:241A` | 4 | 37 | 23 |
| `0x0B2510` | `$CB:2510` | 4 | 13 | 6 |
| `0x0B2580` | `$CB:2580` | 4 | 7 | 7 |
| `0x0B25F2` | `$CB:25F2` | 4 | 19 | 16 |
| `0x0B2660` | `$CB:2660` | 4 | 9 | 6 |
| `0x0B2694` | `$CB:2694` | 4 | 11 | 11 |
| `0x0B26D0` | `$CB:26D0` | 4 | 33 | 15 |
| `0x0B275A` | `$CB:275A` | 4 | 9 | 6 |
| `0x0B27B6` | `$CB:27B6` | 4 | 9 | 9 |
| `0x0B2808` | `$CB:2808` | 8 | 16 | 6 |
| `0x0B296A` | `$CB:296A` | 4 | 9 | 5 |
| `0x0B2ABA` | `$CB:2ABA` | 4 | 4 | 4 |
| `0x0B2B74` | `$CB:2B74` | 10 | 17 | 7 |
| `0x0B2D26` | `$CB:2D26` | 4 | 5 | 5 |
| `0x0B2E6E` | `$CB:2E6E` | 4 | 5 | 5 |
| `0x0B2E94` | `$CB:2E94` | 10 | 9 | 5 |
| `0x0B2F76` | `$CB:2F76` | 10 | 5 | 5 |
| `0x0B307C` | `$CB:307C` | 5 | 19 | 8 |
| `0x0B3154` | `$CB:3154` | 4 | 5 | 5 |
| `0x0B3178` | `$CB:3178` | 4 | 5 | 5 |
| `0x0B3200` | `$CB:3200` | 4 | 4 | 4 |
| `0x0B351C` | `$CB:351C` | 4 | 11 | 11 |
| `0x0B357C` | `$CB:357C` | 4 | 7 | 7 |
| `0x0B35BC` | `$CB:35BC` | 4 | 9 | 9 |
| `0x0B35E6` | `$CB:35E6` | 10 | 12 | 6 |
| `0x0B3658` | `$CB:3658` | 10 | 7 | 4 |
| `0x0B36E0` | `$CB:36E0` | 4 | 8 | 8 |
| `0x0B3706` | `$CB:3706` | 4 | 17 | 14 |
| `0x0B38A0` | `$CB:38A0` | 4 | 18 | 12 |
| `0x0B3926` | `$CB:3926` | 4 | 5 | 5 |
| `0x0B394C` | `$CB:394C` | 6 | 12 | 6 |
| `0x0B3956` | `$CB:3956` | 3 | 21 | 6 |
| `0x0B395A` | `$CB:395A` | 3 | 21 | 6 |
| `0x0B3A44` | `$CB:3A44` | 4 | 4 | 4 |
| `0x0B3B7E` | `$CB:3B7E` | 10 | 11 | 6 |
| `0x0B3BEC` | `$CB:3BEC` | 4 | 28 | 14 |
| `0x0B3C66` | `$CB:3C66` | 8 | 11 | 5 |
| `0x0B3CC4` | `$CB:3CC4` | 4 | 11 | 8 |
| `0x0B3CF6` | `$CB:3CF6` | 4 | 4 | 4 |
| `0x0B3D0C` | `$CB:3D0C` | 4 | 8 | 6 |
| `0x0B3D32` | `$CB:3D32` | 4 | 9 | 9 |
| `0x0B3D7A` | `$CB:3D7A` | 4 | 5 | 5 |
| `0x0B3DA8` | `$CB:3DA8` | 4 | 9 | 6 |
| `0x0B3DDC` | `$CB:3DDC` | 4 | 9 | 6 |
| `0x0B3E32` | `$CB:3E32` | 3 | 25 | 7 |
| `0x0B3E36` | `$CB:3E36` | 3 | 21 | 6 |
| `0x0B3E3A` | `$CB:3E3A` | 3 | 21 | 6 |
| `0x0B3E8E` | `$CB:3E8E` | 4 | 5 | 5 |
| `0x0B3EB2` | `$CB:3EB2` | 4 | 5 | 5 |
| `0x0B3ECC` | `$CB:3ECC` | 5 | 11 | 6 |
| `0x0B3F06` | `$CB:3F06` | 10 | 11 | 8 |
| `0x0B3FBC` | `$CB:3FBC` | 4 | 17 | 11 |
| `0x0B40BA` | `$CB:40BA` | 4 | 10 | 7 |
| `0x0B43D2` | `$CB:43D2` | 4 | 7 | 7 |
| `0x0B444C` | `$CB:444C` | 16 | 4 | 4 |
| `0x0B44EC` | `$CB:44EC` | 4 | 16 | 13 |
| `0x0B455A` | `$CB:455A` | 8 | 26 | 8 |
| `0x0B4666` | `$CB:4666` | 4 | 4 | 4 |
| `0x0B46D8` | `$CB:46D8` | 4 | 15 | 6 |
| `0x0B471A` | `$CB:471A` | 4 | 22 | 14 |
| `0x0B480E` | `$CB:480E` | 4 | 27 | 13 |
| `0x0B489C` | `$CB:489C` | 4 | 13 | 12 |
| `0x0B48E0` | `$CB:48E0` | 4 | 4 | 4 |
| `0x0B4924` | `$CB:4924` | 4 | 7 | 7 |
| `0x0B4970` | `$CB:4970` | 4 | 10 | 8 |
| `0x0B499E` | `$CB:499E` | 10 | 4 | 4 |
| `0x0D0000` | `$CD:0000` | 3 | 144 | 107 |
| `0x0D02D0` | `$CD:02D0` | 3 | 345 | 345 |

## Not covered

- `0x38A800` holds timelines of animations, not a compression.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x09C312` | `$C9:C312` | TRIALS_OF_MANA_CHAIN | 622 | 2048 |  |  |  |
| `0x09C580` | `$C9:C580` | TRIALS_OF_MANA_CHAIN | 418 | 2048 |  |  |  |
| `0x09C722` | `$C9:C722` | TRIALS_OF_MANA_CHAIN | 897 | 2048 |  |  |  |
| `0x0A8014` | `$CA:8014` | TRIALS_OF_MANA_XOR | 194 | 512 | 512 | 4bpp |  |
| `0x0A80D6` | `$CA:80D6` | TRIALS_OF_MANA_XOR | 1002 | 1120 | 1120 | 4bpp |  |
| `0x0A84C0` | `$CA:84C0` | TRIALS_OF_MANA_XOR | 878 | 1120 | 1120 | 4bpp |  |
| `0x0A882E` | `$CA:882E` | TRIALS_OF_MANA_XOR | 844 | 1120 | 1120 | 4bpp |  |
| `0x0A8B7A` | `$CA:8B7A` | TRIALS_OF_MANA_XOR | 1121 | 1120 | 1120 |  |  |
| `0x0A8FDB` | `$CA:8FDB` | TRIALS_OF_MANA_XOR | 1018 | 1120 | 1120 | 4bpp |  |
| `0x0A93D5` | `$CA:93D5` | TRIALS_OF_MANA_XOR | 1139 | 1120 | 1120 | 4bpp |  |
| `0x0A9848` | `$CA:9848` | TRIALS_OF_MANA_XOR | 764 | 1024 | 1024 | 4bpp |  |
| `0x0A9B44` | `$CA:9B44` | TRIALS_OF_MANA_XOR | 20468 | 24576 | 24576 | 4bpp |  |
| `0x0AEB38` | `$CA:EB38` | TRIALS_OF_MANA_XOR | 3847 | 7264 | 7264 | 4bpp |  |
| `0x0BD9D2` | `$CB:D9D2` | TRIALS_OF_MANA_PIECE | 367 | 1346 |  |  | `0x0B4746` |
| `0x0BDB41` | `$CB:DB41` | TRIALS_OF_MANA_PIECE | 643 | 1346 |  |  | `0x0B474A` |
| `0x0BDDC4` | `$CB:DDC4` | TRIALS_OF_MANA_PIECE | 86 | 450 |  |  | `0x0B474E`, `0x0B476E` +2 |
| `0x0BDE1A` | `$CB:DE1A` | TRIALS_OF_MANA_PIECE | 172 | 450 |  |  | `0x0B475E`, `0x0B481E` +1 |
| `0x0BDEC6` | `$CB:DEC6` | TRIALS_OF_MANA_PIECE | 207 | 898 |  |  | `0x0B484E` |
| `0x0BDF95` | `$CB:DF95` | TRIALS_OF_MANA_PIECE | 367 | 898 |  |  | `0x0B4852` |
| `0x0BE104` | `$CB:E104` | TRIALS_OF_MANA_PIECE | 191 | 898 |  |  | `0x0B4856` |
| `0x0BE1C3` | `$CB:E1C3` | TRIALS_OF_MANA_PIECE | 404 | 898 |  |  | `0x0B485A` |
| `0x0CE20E` | `$CC:E20E` | TRIALS_OF_MANA_PIECE | 273 | 674 |  |  | `0x0B3EBA` |
| `0x0CE31F` | `$CC:E31F` | TRIALS_OF_MANA_PIECE | 308 | 674 |  |  | `0x0B3EBE` |
| `0x0CE453` | `$CC:E453` | TRIALS_OF_MANA_PIECE | 239 | 706 |  |  | `0x0B3EFE` |
| `0x0CE542` | `$CC:E542` | TRIALS_OF_MANA_PIECE | 319 | 706 |  |  |  |
| `0x0CE681` | `$CC:E681` | TRIALS_OF_MANA_PIECE | 206 | 450 |  |  | `0x0B3F10` |
| `0x0CE74F` | `$CC:E74F` | TRIALS_OF_MANA_PIECE | 253 | 610 |  |  | `0x0B3F1A` |
| `0x0CE84C` | `$CC:E84C` | TRIALS_OF_MANA_PIECE | 291 | 610 |  |  | `0x0B3F24` |
| `0x0CE96F` | `$CC:E96F` | TRIALS_OF_MANA_PIECE | 242 | 706 |  |  | `0x0B3F2E` |
| `0x0CEA61` | `$CC:EA61` | TRIALS_OF_MANA_PIECE | 319 | 706 |  |  | `0x0B40BA` |
| `0x0CEBA0` | `$CC:EBA0` | TRIALS_OF_MANA_PIECE | 193 | 450 |  |  |  |
| `0x0CEC61` | `$CC:EC61` | TRIALS_OF_MANA_PIECE | 310 | 898 |  |  | `0x0B3F56` |
| `0x0CED97` | `$CC:ED97` | TRIALS_OF_MANA_PIECE | 405 | 898 |  |  | `0x0B3F60` |
| `0x0CEF2C` | `$CC:EF2C` | TRIALS_OF_MANA_PIECE | 337 | 898 |  |  | `0x0B3F6A` |
| `0x0CF07D` | `$CC:F07D` | TRIALS_OF_MANA_PIECE | 385 | 898 |  |  |  |
| `0x0CF1FE` | `$CC:F1FE` | TRIALS_OF_MANA_PIECE | 1026 | 2594 |  |  | `0x0B49BC` |
| `0x0CF600` | `$CC:F600` | TRIALS_OF_MANA_PIECE | 1103 | 2594 |  |  |  |
| `0x0DBFDF` | `$CD:BFDF` | TRIALS_OF_MANA_PIECE | 290 | 962 |  |  | `0x0B3E96` |
| `0x0DC101` | `$CD:C101` | TRIALS_OF_MANA_PIECE | 424 | 962 |  |  | `0x0B3E9A` |
| `0x0DC2A9` | `$CD:C2A9` | TRIALS_OF_MANA_PIECE | 440 | 1154 |  |  | `0x0B3EC2` |
| `0x0DC461` | `$CD:C461` | TRIALS_OF_MANA_PIECE | 536 | 1154 |  |  | `0x0B3ECC` |
| `0x0DC679` | `$CD:C679` | TRIALS_OF_MANA_PIECE | 292 | 770 |  |  | `0x0B3ED6` |
| `0x0DC79D` | `$CD:C79D` | TRIALS_OF_MANA_PIECE | 356 | 770 |  |  | `0x0B3EE0` |
| `0x0DC901` | `$CD:C901` | TRIALS_OF_MANA_PIECE | 166 | 450 |  |  | `0x0B3EEA` |
| `0x0DC9A7` | `$CD:C9A7` | TRIALS_OF_MANA_PIECE | 179 | 450 |  |  | `0x0B3EF4` |
| `0x0E0000` | `$CE:0000` | TRIALS_OF_MANA_BLOCKS | 640 | 2048 |  |  | `0x0D00B4`, `0x0D00B7` +1 |
| `0x0E0280` | `$CE:0280` | TRIALS_OF_MANA_BLOCKS | 859 | 2048 |  |  | `0x0D018F` |
| `0x0E05DB` | `$CE:05DB` | TRIALS_OF_MANA_BLOCKS | 892 | 2048 |  |  | `0x0D005A` |
| `0x0E0957` | `$CE:0957` | TRIALS_OF_MANA_BLOCKS | 944 | 2048 |  |  | `0x0D0132` |
| `0x0E0D07` | `$CE:0D07` | TRIALS_OF_MANA_BLOCKS | 1227 | 2048 |  |  | `0x0D005D` |
| `0x0E11D2` | `$CE:11D2` | TRIALS_OF_MANA_BLOCKS | 1127 | 2048 |  |  | `0x0D0135` |
| `0x0E1639` | `$CE:1639` | TRIALS_OF_MANA_BLOCKS | 1328 | 2048 |  |  | `0x0D0027` |
| `0x0E1B69` | `$CE:1B69` | TRIALS_OF_MANA_BLOCKS | 1348 | 2048 |  |  | `0x0D00FF` |
| `0x0E20AD` | `$CE:20AD` | TRIALS_OF_MANA_BLOCKS | 1208 | 2048 |  |  | `0x0D001E` |
| `0x0E2565` | `$CE:2565` | TRIALS_OF_MANA_BLOCKS | 1202 | 2048 |  |  | `0x0D00F6` |
| `0x0E2A17` | `$CE:2A17` | TRIALS_OF_MANA_BLOCKS | 934 | 2048 |  |  | `0x0D0036` |
| `0x0E2DBD` | `$CE:2DBD` | TRIALS_OF_MANA_BLOCKS | 886 | 2048 |  |  | `0x0D010E` |
| `0x0E3133` | `$CE:3133` | TRIALS_OF_MANA_BLOCKS | 710 | 2048 |  |  |  |
| `0x0E33F9` | `$CE:33F9` | TRIALS_OF_MANA_BLOCKS | 751 | 2048 |  |  |  |
| `0x0E36E8` | `$CE:36E8` | TRIALS_OF_MANA_BLOCKS | 1093 | 2048 |  |  | `0x0D0045` |
| `0x0E3B2D` | `$CE:3B2D` | TRIALS_OF_MANA_BLOCKS | 1020 | 2048 |  |  | `0x0D011D` |
| `0x0E3F29` | `$CE:3F29` | TRIALS_OF_MANA_BLOCKS | 1372 | 2048 |  |  | `0x0D000F`, `0x0D00ED` |
| `0x0E4485` | `$CE:4485` | TRIALS_OF_MANA_BLOCKS | 1485 | 2048 |  |  | `0x0D0015`, `0x0D00E7` |
| `0x0E4A52` | `$CE:4A52` | TRIALS_OF_MANA_BLOCKS | 1375 | 2048 |  |  |  |
| `0x0E4FB1` | `$CE:4FB1` | TRIALS_OF_MANA_BLOCKS | 1353 | 2048 |  |  | `0x0D000C` |
| `0x0E54FA` | `$CE:54FA` | TRIALS_OF_MANA_BLOCKS | 935 | 2048 |  |  | `0x0D00E4` |
| `0x0E58A1` | `$CE:58A1` | TRIALS_OF_MANA_BLOCKS | 1304 | 2048 |  |  | `0x0D0021` |
| `0x0E5DB9` | `$CE:5DB9` | TRIALS_OF_MANA_BLOCKS | 1154 | 2048 |  |  | `0x0D00F9` |
| `0x0E623B` | `$CE:623B` | TRIALS_OF_MANA_BLOCKS | 1520 | 2048 |  |  | `0x0D0012` |
| `0x0E682B` | `$CE:682B` | TRIALS_OF_MANA_BLOCKS | 1262 | 2048 |  |  | `0x0D00EA` |
| `0x0E6D19` | `$CE:6D19` | TRIALS_OF_MANA_BLOCKS | 1209 | 2048 |  |  | `0x0D001B` |
| `0x0E71D2` | `$CE:71D2` | TRIALS_OF_MANA_BLOCKS | 808 | 2048 |  |  | `0x0D00F3` |
| `0x0E74FA` | `$CE:74FA` | TRIALS_OF_MANA_BLOCKS | 1167 | 2048 |  |  | `0x0D0024` |
| `0x0E7989` | `$CE:7989` | TRIALS_OF_MANA_BLOCKS | 1108 | 2048 |  |  | `0x0D00FC` |
| `0x0E7DDD` | `$CE:7DDD` | TRIALS_OF_MANA_BLOCKS | 1000 | 2048 |  |  | `0x0D0033`, `0x0D008A` |
| `0x0E81C5` | `$CE:81C5` | TRIALS_OF_MANA_BLOCKS | 967 | 2048 |  |  | `0x0D010B`, `0x0D0162` |
| `0x0E858C` | `$CE:858C` | TRIALS_OF_MANA_BLOCKS | 1465 | 2048 |  |  | `0x0D0018` |
| `0x0E8B45` | `$CE:8B45` | TRIALS_OF_MANA_BLOCKS | 1345 | 2048 |  |  | `0x0D00F0` |
| `0x0E9086` | `$CE:9086` | TRIALS_OF_MANA_BLOCKS | 1071 | 2048 |  |  | `0x0D0051`, `0x0D0129` |
| `0x0E94B5` | `$CE:94B5` | TRIALS_OF_MANA_BLOCKS | 1050 | 2048 |  |  | `0x0D00A2`, `0x0D017A` |
| `0x0E98CF` | `$CE:98CF` | TRIALS_OF_MANA_BLOCKS | 993 | 2048 |  |  | `0x0D004E`, `0x0D0126` |
| `0x0E9CB0` | `$CE:9CB0` | TRIALS_OF_MANA_BLOCKS | 1294 | 2048 |  |  | `0x0D00AE` |
| `0x0EA1BE` | `$CE:A1BE` | TRIALS_OF_MANA_BLOCKS | 1275 | 2048 |  |  | `0x0D0186` |
| `0x0EA6B9` | `$CE:A6B9` | TRIALS_OF_MANA_BLOCKS | 972 | 2048 |  |  | `0x0D002D`, `0x0D00BD` +6 |
| `0x0EAA85` | `$CE:AA85` | TRIALS_OF_MANA_BLOCKS | 987 | 2048 |  |  | `0x0D0105`, `0x0D0195` +6 |
| `0x0EAE60` | `$CE:AE60` | TRIALS_OF_MANA_BLOCKS | 914 | 2048 |  |  | `0x0D0039`, `0x0D017D` |
| `0x0EB1F2` | `$CE:B1F2` | TRIALS_OF_MANA_BLOCKS | 978 | 2048 |  |  | `0x0D00A5`, `0x0D0111` |
| `0x0EB5C4` | `$CE:B5C4` | TRIALS_OF_MANA_BLOCKS | 960 | 2048 |  |  | `0x0D00C0` |
| `0x0EB984` | `$CE:B984` | TRIALS_OF_MANA_BLOCKS | 931 | 2048 |  |  | `0x0D0198` |
| `0x0EBD27` | `$CE:BD27` | TRIALS_OF_MANA_BLOCKS | 1233 | 2048 |  |  | `0x0D0009` |
| `0x0EC1F8` | `$CE:C1F8` | TRIALS_OF_MANA_BLOCKS | 1167 | 2048 |  |  | `0x0D00E1` |
| `0x0EC687` | `$CE:C687` | TRIALS_OF_MANA_BLOCKS | 934 | 2048 |  |  | `0x0D0063` |
| `0x0ECA2D` | `$CE:CA2D` | TRIALS_OF_MANA_BLOCKS | 1115 | 2048 |  |  | `0x0D013B` |
| `0x0ECE88` | `$CE:CE88` | TRIALS_OF_MANA_BLOCKS | 949 | 2048 |  |  | `0x0D0081`, `0x0D0159` |
| `0x0ED23D` | `$CE:D23D` | TRIALS_OF_MANA_BLOCKS | 711 | 2048 |  |  | `0x0D0093` |
| `0x0ED504` | `$CE:D504` | TRIALS_OF_MANA_BLOCKS | 981 | 2048 |  |  | `0x0D016B` |
| `0x0ED8D9` | `$CE:D8D9` | TRIALS_OF_MANA_BLOCKS | 1097 | 2048 |  |  | `0x0D0048`, `0x0D015C` |
| `0x0EDD22` | `$CE:DD22` | TRIALS_OF_MANA_BLOCKS | 952 | 2048 |  |  | `0x0D0084`, `0x0D0120` |
| `0x0EE0DA` | `$CE:E0DA` | TRIALS_OF_MANA_BLOCKS | 941 | 2048 |  |  | `0x0D004B` |
| `0x0EE487` | `$CE:E487` | TRIALS_OF_MANA_BLOCKS | 749 | 2048 |  |  | `0x0D0123` |
| `0x0EE774` | `$CE:E774` | TRIALS_OF_MANA_BLOCKS | 1037 | 2048 |  |  | `0x0D009C` |
| `0x0EEB81` | `$CE:EB81` | TRIALS_OF_MANA_BLOCKS | 867 | 2048 |  |  | `0x0D0174` |
| `0x0EEEE4` | `$CE:EEE4` | TRIALS_OF_MANA_BLOCKS | 1324 | 2048 |  |  | `0x0D0000` |
| `0x0EF410` | `$CE:F410` | TRIALS_OF_MANA_BLOCKS | 1147 | 2048 |  |  | `0x0D00D8` |
| `0x0EF88B` | `$CE:F88B` | TRIALS_OF_MANA_BLOCKS | 1124 | 2048 |  |  | `0x0D008D` |
| `0x0EFCEF` | `$CE:FCEF` | TRIALS_OF_MANA_BLOCKS | 1318 | 2048 |  |  | `0x0D0165` |
| `0x0F0215` | `$CF:0215` | TRIALS_OF_MANA_BLOCKS | 1118 | 2048 |  |  | `0x0D003C` |
| `0x0F0673` | `$CF:0673` | TRIALS_OF_MANA_BLOCKS | 1090 | 2048 |  |  | `0x0D0114` |
| `0x0F0AB5` | `$CF:0AB5` | TRIALS_OF_MANA_BLOCKS | 689 | 2048 |  |  | `0x0D0192` |
| `0x0F0D66` | `$CF:0D66` | TRIALS_OF_MANA_BLOCKS | 1318 | 2048 |  |  | `0x0D0003` |
| `0x0F128C` | `$CF:128C` | TRIALS_OF_MANA_BLOCKS | 1374 | 2048 |  |  | `0x0D00DB` |
| `0x0F17EA` | `$CF:17EA` | TRIALS_OF_MANA_BLOCKS | 912 | 2048 |  |  | `0x0D0075` |
| `0x0F1B7A` | `$CF:1B7A` | TRIALS_OF_MANA_BLOCKS | 1032 | 2048 |  |  | `0x0D014D` |
| `0x0F1F82` | `$CF:1F82` | TRIALS_OF_MANA_BLOCKS | 942 | 2048 |  |  | `0x0D00C3` |
| `0x0F2330` | `$CF:2330` | TRIALS_OF_MANA_BLOCKS | 1072 | 2048 |  |  | `0x0D019B` |
| `0x0F2760` | `$CF:2760` | TRIALS_OF_MANA_BLOCKS | 997 | 2048 |  |  | `0x0D0078` |
| `0x0F2B45` | `$CF:2B45` | TRIALS_OF_MANA_BLOCKS | 980 | 2048 |  |  | `0x0D0150` |
| `0x0F2F19` | `$CF:2F19` | TRIALS_OF_MANA_BLOCKS | 751 | 2048 |  |  | `0x0D006F` |
| `0x0F3208` | `$CF:3208` | TRIALS_OF_MANA_BLOCKS | 755 | 2048 |  |  | `0x0D0147` |
| `0x0F34FB` | `$CF:34FB` | TRIALS_OF_MANA_BLOCKS | 1530 | 2048 |  |  | `0x0D006C` |
| `0x0F3AF5` | `$CF:3AF5` | TRIALS_OF_MANA_BLOCKS | 1332 | 2048 |  |  | `0x0D0144` |
| `0x0F4029` | `$CF:4029` | TRIALS_OF_MANA_BLOCKS | 1222 | 2048 |  |  | `0x0D0069` |
| `0x0F44EF` | `$CF:44EF` | TRIALS_OF_MANA_BLOCKS | 1511 | 2048 |  |  | `0x0D0141` |
| `0x0F4AD6` | `$CF:4AD6` | TRIALS_OF_MANA_BLOCKS | 1378 | 2048 |  |  | `0x0D0066` |
| `0x0F5038` | `$CF:5038` | TRIALS_OF_MANA_BLOCKS | 1246 | 2048 |  |  | `0x0D013E` |
| `0x0F5516` | `$CF:5516` | TRIALS_OF_MANA_BLOCKS | 899 | 2048 |  |  | `0x0D0030` |
| `0x0F5899` | `$CF:5899` | TRIALS_OF_MANA_BLOCKS | 941 | 2048 |  |  | `0x0D0108` |
| `0x0F5C46` | `$CF:5C46` | TRIALS_OF_MANA_BLOCKS | 1149 | 2048 |  |  | `0x0D0057` |
| `0x0F60C3` | `$CF:60C3` | TRIALS_OF_MANA_BLOCKS | 771 | 2048 |  |  | `0x0D012F` |
| `0x0F63C6` | `$CF:63C6` | TRIALS_OF_MANA_BLOCKS | 768 | 2048 |  |  | `0x0D00B1` |
| `0x0F66C6` | `$CF:66C6` | TRIALS_OF_MANA_BLOCKS | 1139 | 2048 |  |  | `0x0D0189` |
| `0x0F6B39` | `$CF:6B39` | TRIALS_OF_MANA_BLOCKS | 1056 | 2048 |  |  | `0x0D0042` |
| `0x0F6F59` | `$CF:6F59` | TRIALS_OF_MANA_BLOCKS | 1274 | 2048 |  |  | `0x0D011A`, `0x0D0168` |
| `0x0F7453` | `$CF:7453` | TRIALS_OF_MANA_BLOCKS | 1149 | 2048 |  |  | `0x0D009F` |
| `0x0F78D0` | `$CF:78D0` | TRIALS_OF_MANA_BLOCKS | 1191 | 2048 |  |  | `0x0D0177` |
| `0x0F7D77` | `$CF:7D77` | TRIALS_OF_MANA_BLOCKS | 1365 | 2048 |  |  | `0x0D0060`, `0x0D0087` +1 |
| `0x0F82CC` | `$CF:82CC` | TRIALS_OF_MANA_BLOCKS | 1245 | 2048 |  |  | `0x0D00A8`, `0x0D0138` +1 |
| `0x0F87A9` | `$CF:87A9` | TRIALS_OF_MANA_BLOCKS | 1283 | 2048 |  |  | `0x0D003F` |
| `0x0F8CAC` | `$CF:8CAC` | TRIALS_OF_MANA_BLOCKS | 1268 | 2048 |  |  | `0x0D0117` |
| `0x0F91A0` | `$CF:91A0` | TRIALS_OF_MANA_BLOCKS | 1008 | 2048 |  |  | `0x0D0006`, `0x0D0096` |
| `0x0F9590` | `$CF:9590` | TRIALS_OF_MANA_BLOCKS | 1074 | 2048 |  |  | `0x0D00DE`, `0x0D016E` |
| `0x0F99C2` | `$CF:99C2` | TRIALS_OF_MANA_BLOCKS | 1311 | 2048 |  |  | `0x0D018C` |
| `0x0F9EE1` | `$CF:9EE1` | TRIALS_OF_MANA_BLOCKS | 1239 | 2048 |  |  | `0x0D0072` |
| `0x0FA3B8` | `$CF:A3B8` | TRIALS_OF_MANA_BLOCKS | 1183 | 2048 |  |  | `0x0D014A` |
| `0x0FA857` | `$CF:A857` | TRIALS_OF_MANA_BLOCKS | 1328 | 2048 |  |  | `0x0D007B`, `0x0D0099` |
| `0x0FAD87` | `$CF:AD87` | TRIALS_OF_MANA_BLOCKS | 812 | 2048 |  |  | `0x0D0153`, `0x0D0171` |
| `0x0FB0B3` | `$CF:B0B3` | TRIALS_OF_MANA_BLOCKS | 1171 | 2048 |  |  | `0x0D007E` |
| `0x0FB546` | `$CF:B546` | TRIALS_OF_MANA_BLOCKS | 975 | 2048 |  |  | `0x0D0156` |
| `0x0FB915` | `$CF:B915` | TRIALS_OF_MANA_BLOCKS | 858 | 2048 |  |  | `0x0D00AB` |
| `0x0FBC6F` | `$CF:BC6F` | TRIALS_OF_MANA_BLOCKS | 1301 | 2048 |  |  | `0x0D0183` |
| `0x0FC184` | `$CF:C184` | TRIALS_OF_MANA_BLOCKS | 957 | 2048 |  |  | `0x0D0090` |
| `0x0FC541` | `$CF:C541` | TRIALS_OF_MANA_BLOCKS | 1012 | 2048 |  |  | `0x0D002A` |
| `0x0FC935` | `$CF:C935` | TRIALS_OF_MANA_BLOCKS | 1164 | 2048 |  |  | `0x0D0102` |
| `0x0FCDC1` | `$CF:CDC1` | TRIALS_OF_MANA_BLOCKS | 1219 | 2048 |  |  | `0x0D0054` |
| `0x0FD284` | `$CF:D284` | TRIALS_OF_MANA_BLOCKS | 1180 | 2048 |  |  | `0x0D012C` |
| `0x0FD720` | `$CF:D720` | TRIALS_OF_MANA_PIECE | 227 | 450 |  |  |  |
| `0x0FD803` | `$CF:D803` | TRIALS_OF_MANA_PIECE | 158 | 450 |  |  |  |
| `0x0FD8A1` | `$CF:D8A1` | TRIALS_OF_MANA_PIECE | 961 | 2066 |  |  | `0x0B43D2` |
| `0x0FDC62` | `$CF:DC62` | TRIALS_OF_MANA_PIECE | 650 | 2066 |  |  | `0x0B43D6` |
| `0x0FDEEC` | `$CF:DEEC` | TRIALS_OF_MANA_PIECE | 376 | 834 |  |  | `0x0B43DA` |
| `0x0FE064` | `$CF:E064` | TRIALS_OF_MANA_PIECE | 166 | 834 |  |  | `0x0B43DE` |
| `0x0FE10A` | `$CF:E10A` | TRIALS_OF_MANA_PIECE | 614 | 1122 |  |  | `0x0B43E2` |
| `0x0FE370` | `$CF:E370` | TRIALS_OF_MANA_PIECE | 309 | 1122 |  |  | `0x0B43E6` |
| `0x0FE4A5` | `$CF:E4A5` | TRIALS_OF_MANA_PIECE | 262 | 614 |  |  | `0x0B43EA` |
| `0x0FE5AB` | `$CF:E5AB` | TRIALS_OF_MANA_PIECE | 142 | 614 |  |  |  |
| `0x10004E` | `$D0:004E` | LZ7 | 17 | 12 |  |  |  |
| `0x10005F` | `$D0:005F` | LZ7 | 27 | 22 |  |  |  |
| `0x10007A` | `$D0:007A` | LZ7 | 220 | 384 |  |  |  |
| `0x100156` | `$D0:0156` | LZ7 | 56 | 52 |  |  |  |
| `0x10018E` | `$D0:018E` | LZ7 | 1219 | 3944 |  |  |  |
| `0x100651` | `$D0:0651` | LZ7 | 752 | 2809 |  |  |  |
| `0x100941` | `$D0:0941` | LZ7 | 452 | 777 |  | 4bpp |  |
| `0x100B05` | `$D0:0B05` | LZ7 | 17 | 12 |  |  |  |
| `0x100B16` | `$D0:0B16` | LZ7 | 51 | 49 |  |  |  |
| `0x100B49` | `$D0:0B49` | LZ7 | 51 | 49 |  |  |  |
| `0x100B7C` | `$D0:0B7C` | LZ7 | 1086 | 3619 |  |  |  |
| `0x100FBA` | `$D0:0FBA` | LZ7 | 46 | 43 |  |  |  |
| `0x100FE8` | `$D0:0FE8` | LZ7 | 51 | 49 |  |  |  |
| `0x10101B` | `$D0:101B` | LZ7 | 51 | 49 |  |  |  |
| `0x10104E` | `$D0:104E` | LZ7 | 51 | 49 |  |  |  |
| `0x101081` | `$D0:1081` | LZ7 | 51 | 49 |  |  |  |
| `0x1010B4` | `$D0:10B4` | LZ7 | 51 | 49 |  |  |  |
| `0x1010E7` | `$D0:10E7` | LZ7 | 51 | 49 |  |  |  |
| `0x10111A` | `$D0:111A` | LZ7 | 51 | 49 |  |  |  |
| `0x10114D` | `$D0:114D` | LZ7 | 51 | 49 |  |  |  |
| `0x101180` | `$D0:1180` | LZ7 | 517 | 1449 |  | 4bpp |  |
| `0x101385` | `$D0:1385` | LZ7 | 2813 | 4914 |  |  |  |
| `0x101E82` | `$D0:1E82` | LZ7 | 1455 | 3802 |  |  |  |
| `0x102431` | `$D0:2431` | LZ7 | 342 | 898 |  | 4bpp |  |
| `0x102587` | `$D0:2587` | LZ7 | 41 | 37 |  |  |  |
| `0x1025B0` | `$D0:25B0` | LZ7 | 32 | 27 |  |  |  |
| `0x1025D0` | `$D0:25D0` | LZ7 | 3432 | 7478 |  |  |  |
| `0x103338` | `$D0:3338` | LZ7 | 195 | 397 |  |  |  |
| `0x1033FB` | `$D0:33FB` | LZ7 | 3244 | 4938 |  |  |  |
| `0x1040A7` | `$D0:40A7` | LZ7 | 758 | 1854 |  | 4bpp |  |
| `0x10439D` | `$D0:439D` | LZ7 | 2473 | 5186 |  |  |  |
| `0x104D46` | `$D0:4D46` | LZ7 | 419 | 941 |  | 4bpp |  |
| `0x104EE9` | `$D0:4EE9` | LZ7 | 17 | 12 |  |  |  |
| `0x104EFA` | `$D0:4EFA` | LZ7 | 12 | 7 |  |  |  |
| `0x104F06` | `$D0:4F06` | LZ7 | 12 | 7 |  |  |  |
| `0x104F12` | `$D0:4F12` | LZ7 | 17 | 12 |  |  |  |
| `0x104F23` | `$D0:4F23` | LZ7 | 39 | 38 |  |  |  |
| `0x104F4A` | `$D0:4F4A` | LZ7 | 1589 | 2610 |  |  |  |
| `0x10557F` | `$D0:557F` | LZ7 | 412 | 1477 |  |  |  |
| `0x23E009` | `$E3:E009` | TRIALS_OF_MANA_CHAIN | 1583 | 2704 |  |  |  |
| `0x23E638` | `$E3:E638` | TRIALS_OF_MANA_CHAIN | 1531 | 2752 |  |  |  |
| `0x23EC33` | `$E3:EC33` | TRIALS_OF_MANA_CHAIN | 2805 | 4704 |  |  |  |
| `0x242974` | `$E4:2974` | TRIALS_OF_MANA_CHAIN | 654 | 2048 |  |  |  |
| `0x242C02` | `$E4:2C02` | TRIALS_OF_MANA_CHAIN | 232 | 2048 |  |  |  |
| `0x242CEA` | `$E4:2CEA` | TRIALS_OF_MANA_CHAIN | 234 | 2048 |  |  |  |
| `0x242DD4` | `$E4:2DD4` | TRIALS_OF_MANA_CHAIN | 290 | 2048 |  |  |  |
| `0x242EF6` | `$E4:2EF6` | TRIALS_OF_MANA_CHAIN | 458 | 2048 |  |  |  |
| `0x2430C0` | `$E4:30C0` | TRIALS_OF_MANA_CHAIN | 186 | 2048 |  |  |  |
| `0x24317A` | `$E4:317A` | TRIALS_OF_MANA_CHAIN | 126 | 1024 |  |  |  |
| `0x2431F8` | `$E4:31F8` | TRIALS_OF_MANA_CHAIN | 244 | 1024 |  |  |  |
| `0x2432EC` | `$E4:32EC` | TRIALS_OF_MANA_CHAIN | 289 | 1024 |  |  |  |
| `0x24340D` | `$E4:340D` | TRIALS_OF_MANA_CHAIN | 302 | 1024 |  |  |  |
| `0x24353B` | `$E4:353B` | TRIALS_OF_MANA_CHAIN | 322 | 1024 |  |  |  |
| `0x24367D` | `$E4:367D` | TRIALS_OF_MANA_CHAIN | 327 | 1024 |  |  |  |
| `0x2437C4` | `$E4:37C4` | TRIALS_OF_MANA_CHAIN | 307 | 1024 |  |  |  |
| `0x2438F7` | `$E4:38F7` | TRIALS_OF_MANA_CHAIN | 274 | 1024 |  |  |  |
| `0x243A09` | `$E4:3A09` | TRIALS_OF_MANA_CHAIN | 225 | 1024 |  |  |  |
| `0x243AEA` | `$E4:3AEA` | TRIALS_OF_MANA_CHAIN | 181 | 1024 |  |  |  |
| `0x243B9F` | `$E4:3B9F` | TRIALS_OF_MANA_CHAIN | 131 | 1024 |  |  |  |
| `0x243C22` | `$E4:3C22` | TRIALS_OF_MANA_CHAIN | 110 | 1024 |  |  |  |
| `0x243C90` | `$E4:3C90` | TRIALS_OF_MANA_CHAIN | 265 | 1024 |  |  |  |
| `0x243D99` | `$E4:3D99` | TRIALS_OF_MANA_CHAIN | 434 | 1024 |  |  |  |
| `0x243F4B` | `$E4:3F4B` | TRIALS_OF_MANA_CHAIN | 456 | 1024 |  |  |  |
| `0x244113` | `$E4:4113` | TRIALS_OF_MANA_CHAIN | 560 | 1024 |  |  |  |
| `0x244343` | `$E4:4343` | TRIALS_OF_MANA_CHAIN | 609 | 1024 |  |  |  |
| `0x2445A4` | `$E4:45A4` | TRIALS_OF_MANA_CHAIN | 663 | 1024 |  |  |  |
| `0x24483B` | `$E4:483B` | TRIALS_OF_MANA_CHAIN | 651 | 1024 |  |  |  |
| `0x244AC6` | `$E4:4AC6` | TRIALS_OF_MANA_CHAIN | 600 | 1024 |  |  |  |
| `0x244D1E` | `$E4:4D1E` | TRIALS_OF_MANA_CHAIN | 615 | 1024 |  |  |  |
| `0x244F85` | `$E4:4F85` | TRIALS_OF_MANA_CHAIN | 500 | 1024 |  |  |  |
| `0x245179` | `$E4:5179` | TRIALS_OF_MANA_CHAIN | 512 | 1024 |  |  |  |
| `0x245379` | `$E4:5379` | TRIALS_OF_MANA_CHAIN | 460 | 1024 |  |  |  |
| `0x245545` | `$E4:5545` | TRIALS_OF_MANA_CHAIN | 422 | 1024 |  |  |  |
| `0x2456EB` | `$E4:56EB` | TRIALS_OF_MANA_CHAIN | 398 | 1024 |  |  |  |
| `0x245879` | `$E4:5879` | TRIALS_OF_MANA_CHAIN | 333 | 1024 |  |  |  |
| `0x2459C6` | `$E4:59C6` | TRIALS_OF_MANA_CHAIN | 241 | 1024 |  |  |  |
| `0x245AB7` | `$E4:5AB7` | TRIALS_OF_MANA_CHAIN | 201 | 1024 |  |  |  |
| `0x245B80` | `$E4:5B80` | TRIALS_OF_MANA_CHAIN | 203 | 1024 |  |  |  |
| `0x245C4B` | `$E4:5C4B` | TRIALS_OF_MANA_CHAIN | 161 | 1024 |  |  |  |
| `0x245CEC` | `$E4:5CEC` | TRIALS_OF_MANA_CHAIN | 137 | 1024 |  |  |  |
| `0x245D75` | `$E4:5D75` | TRIALS_OF_MANA_CHAIN | 97 | 1024 |  |  |  |
| `0x245DD6` | `$E4:5DD6` | TRIALS_OF_MANA_CHAIN | 102 | 1024 |  |  |  |
| `0x245E3C` | `$E4:5E3C` | TRIALS_OF_MANA_CHAIN | 111 | 1024 |  |  |  |
| `0x245EAB` | `$E4:5EAB` | TRIALS_OF_MANA_CHAIN | 135 | 1024 |  |  |  |
| `0x245F32` | `$E4:5F32` | TRIALS_OF_MANA_CHAIN | 171 | 1024 |  |  |  |
| `0x245FDD` | `$E4:5FDD` | TRIALS_OF_MANA_CHAIN | 205 | 1024 |  |  |  |
| `0x2460AA` | `$E4:60AA` | TRIALS_OF_MANA_CHAIN | 221 | 1024 |  |  |  |
| `0x246187` | `$E4:6187` | TRIALS_OF_MANA_CHAIN | 290 | 1024 |  |  |  |
| `0x2462A9` | `$E4:62A9` | TRIALS_OF_MANA_CHAIN | 346 | 1024 |  |  |  |
| `0x246403` | `$E4:6403` | TRIALS_OF_MANA_CHAIN | 371 | 1024 |  |  |  |
| `0x246576` | `$E4:6576` | TRIALS_OF_MANA_CHAIN | 403 | 1024 |  |  |  |
| `0x246709` | `$E4:6709` | TRIALS_OF_MANA_CHAIN | 415 | 1024 |  |  |  |
| `0x2468A8` | `$E4:68A8` | TRIALS_OF_MANA_CHAIN | 430 | 1024 |  |  |  |
| `0x246A56` | `$E4:6A56` | TRIALS_OF_MANA_CHAIN | 429 | 1024 |  |  |  |
| `0x246C03` | `$E4:6C03` | TRIALS_OF_MANA_CHAIN | 422 | 1024 |  |  |  |
| `0x246DA9` | `$E4:6DA9` | TRIALS_OF_MANA_CHAIN | 432 | 1024 |  |  |  |
| `0x246F59` | `$E4:6F59` | TRIALS_OF_MANA_CHAIN | 317 | 2048 |  |  |  |
| `0x247096` | `$E4:7096` | TRIALS_OF_MANA_CHAIN | 401 | 2048 |  |  |  |
| `0x247227` | `$E4:7227` | TRIALS_OF_MANA_CHAIN | 322 | 2048 |  |  |  |
| `0x247369` | `$E4:7369` | TRIALS_OF_MANA_CHAIN | 189 | 2048 |  |  |  |
| `0x247426` | `$E4:7426` | TRIALS_OF_MANA_CHAIN | 366 | 2048 |  | 4bpp |  |
| `0x247594` | `$E4:7594` | TRIALS_OF_MANA_CHAIN | 478 | 2048 |  |  |  |
| `0x247772` | `$E4:7772` | TRIALS_OF_MANA_CHAIN | 361 | 2048 |  |  |  |
| `0x2478DB` | `$E4:78DB` | TRIALS_OF_MANA_CHAIN | 262 | 2048 |  |  |  |
| `0x2479E1` | `$E4:79E1` | TRIALS_OF_MANA_CHAIN | 161 | 2048 |  |  |  |
| `0x247A82` | `$E4:7A82` | TRIALS_OF_MANA_CHAIN | 171 | 2048 |  |  |  |
| `0x247B2D` | `$E4:7B2D` | TRIALS_OF_MANA_CHAIN | 194 | 2048 |  | 3bpp |  |
| `0x247BEF` | `$E4:7BEF` | TRIALS_OF_MANA_CHAIN | 214 | 2048 |  |  |  |
| `0x247CC5` | `$E4:7CC5` | TRIALS_OF_MANA_CHAIN | 245 | 2048 |  |  |  |
| `0x247DBA` | `$E4:7DBA` | TRIALS_OF_MANA_CHAIN | 200 | 2048 |  |  |  |
| `0x247E82` | `$E4:7E82` | TRIALS_OF_MANA_CHAIN | 420 | 1024 |  |  |  |
| `0x248026` | `$E4:8026` | TRIALS_OF_MANA_CHAIN | 407 | 1024 |  |  |  |
| `0x2481BD` | `$E4:81BD` | TRIALS_OF_MANA_CHAIN | 341 | 1024 |  |  |  |
| `0x248312` | `$E4:8312` | TRIALS_OF_MANA_CHAIN | 312 | 1024 |  |  |  |
| `0x24844A` | `$E4:844A` | TRIALS_OF_MANA_CHAIN | 346 | 1024 |  |  |  |
| `0x2485A4` | `$E4:85A4` | TRIALS_OF_MANA_CHAIN | 368 | 1024 |  |  |  |
| `0x248714` | `$E4:8714` | TRIALS_OF_MANA_CHAIN | 385 | 1024 |  |  |  |
| `0x248895` | `$E4:8895` | TRIALS_OF_MANA_CHAIN | 456 | 1024 |  |  |  |
| `0x248A5D` | `$E4:8A5D` | TRIALS_OF_MANA_CHAIN | 317 | 1024 |  |  |  |
| `0x248B9A` | `$E4:8B9A` | TRIALS_OF_MANA_CHAIN | 406 | 1024 |  |  |  |
| `0x248D30` | `$E4:8D30` | TRIALS_OF_MANA_CHAIN | 419 | 1024 |  |  |  |
| `0x248ED3` | `$E4:8ED3` | TRIALS_OF_MANA_CHAIN | 364 | 1024 |  |  |  |
| `0x24903F` | `$E4:903F` | TRIALS_OF_MANA_CHAIN | 360 | 1024 |  |  |  |
| `0x2491A7` | `$E4:91A7` | TRIALS_OF_MANA_CHAIN | 413 | 1024 |  |  |  |
| `0x249344` | `$E4:9344` | TRIALS_OF_MANA_CHAIN | 410 | 1024 |  |  |  |
| `0x2494DE` | `$E4:94DE` | TRIALS_OF_MANA_CHAIN | 447 | 1024 |  |  |  |
| `0x24969D` | `$E4:969D` | TRIALS_OF_MANA_CHAIN | 362 | 1024 |  |  |  |
| `0x249807` | `$E4:9807` | TRIALS_OF_MANA_CHAIN | 431 | 1024 |  |  |  |
| `0x2499B6` | `$E4:99B6` | TRIALS_OF_MANA_CHAIN | 257 | 2048 |  |  |  |
| `0x249AB7` | `$E4:9AB7` | TRIALS_OF_MANA_CHAIN | 256 | 2048 |  |  |  |
| `0x249BB7` | `$E4:9BB7` | TRIALS_OF_MANA_CHAIN | 302 | 2048 |  |  |  |
| `0x249CE5` | `$E4:9CE5` | TRIALS_OF_MANA_CHAIN | 158 | 2048 |  |  |  |
| `0x249D83` | `$E4:9D83` | TRIALS_OF_MANA_CHAIN | 175 | 2048 |  |  |  |
| `0x249E32` | `$E4:9E32` | TRIALS_OF_MANA_CHAIN | 166 | 2048 |  |  |  |
| `0x249ED8` | `$E4:9ED8` | TRIALS_OF_MANA_CHAIN | 157 | 2048 |  |  |  |
| `0x249F75` | `$E4:9F75` | TRIALS_OF_MANA_CHAIN | 168 | 2048 |  |  |  |
| `0x24A01D` | `$E4:A01D` | TRIALS_OF_MANA_CHAIN | 176 | 2048 |  |  |  |
| `0x24A0CD` | `$E4:A0CD` | TRIALS_OF_MANA_CHAIN | 191 | 2048 |  |  |  |
| `0x24A18C` | `$E4:A18C` | TRIALS_OF_MANA_CHAIN | 251 | 2048 |  |  |  |
| `0x24A287` | `$E4:A287` | TRIALS_OF_MANA_CHAIN | 344 | 2048 |  |  |  |
| `0x24A3DF` | `$E4:A3DF` | TRIALS_OF_MANA_CHAIN | 418 | 2048 |  |  |  |
| `0x24A581` | `$E4:A581` | TRIALS_OF_MANA_CHAIN | 480 | 2048 |  |  |  |
| `0x24A761` | `$E4:A761` | TRIALS_OF_MANA_CHAIN | 541 | 2048 |  |  |  |
| `0x24A97E` | `$E4:A97E` | TRIALS_OF_MANA_CHAIN | 587 | 2048 |  |  |  |
| `0x24ABC9` | `$E4:ABC9` | TRIALS_OF_MANA_CHAIN | 633 | 2048 |  |  |  |
| `0x24AE42` | `$E4:AE42` | TRIALS_OF_MANA_CHAIN | 315 | 2048 |  |  |  |
| `0x24AF7D` | `$E4:AF7D` | TRIALS_OF_MANA_CHAIN | 314 | 2048 |  |  |  |
| `0x24B0B7` | `$E4:B0B7` | TRIALS_OF_MANA_CHAIN | 570 | 1024 |  |  |  |
| `0x24B2F1` | `$E4:B2F1` | TRIALS_OF_MANA_CHAIN | 556 | 1024 |  |  |  |
| `0x24B51D` | `$E4:B51D` | TRIALS_OF_MANA_CHAIN | 559 | 1024 |  |  |  |
| `0x24B74C` | `$E4:B74C` | TRIALS_OF_MANA_CHAIN | 513 | 1024 |  |  |  |
| `0x24B94D` | `$E4:B94D` | TRIALS_OF_MANA_CHAIN | 510 | 1024 |  |  |  |
| `0x24BB4B` | `$E4:BB4B` | TRIALS_OF_MANA_CHAIN | 494 | 1024 |  |  |  |
| `0x24BD39` | `$E4:BD39` | TRIALS_OF_MANA_CHAIN | 526 | 1024 |  |  |  |
| `0x24BF47` | `$E4:BF47` | TRIALS_OF_MANA_CHAIN | 497 | 1024 |  |  |  |
| `0x24C138` | `$E4:C138` | TRIALS_OF_MANA_CHAIN | 545 | 1024 |  |  |  |
| `0x24C359` | `$E4:C359` | TRIALS_OF_MANA_CHAIN | 533 | 1024 |  |  |  |
| `0x24C56E` | `$E4:C56E` | TRIALS_OF_MANA_CHAIN | 555 | 1024 |  |  |  |
| `0x24C799` | `$E4:C799` | TRIALS_OF_MANA_CHAIN | 536 | 1024 |  |  |  |
| `0x24C9B1` | `$E4:C9B1` | TRIALS_OF_MANA_CHAIN | 269 | 2048 |  |  |  |
| `0x24CABE` | `$E4:CABE` | TRIALS_OF_MANA_CHAIN | 392 | 2048 |  |  |  |
| `0x24CC46` | `$E4:CC46` | TRIALS_OF_MANA_CHAIN | 236 | 2048 |  |  |  |
| `0x24CD32` | `$E4:CD32` | TRIALS_OF_MANA_CHAIN | 446 | 2048 |  |  |  |
| `0x24CEF0` | `$E4:CEF0` | TRIALS_OF_MANA_CHAIN | 501 | 2048 |  |  |  |
| `0x24D0E5` | `$E4:D0E5` | TRIALS_OF_MANA_CHAIN | 382 | 1024 |  |  |  |
| `0x24D263` | `$E4:D263` | TRIALS_OF_MANA_CHAIN | 400 | 1024 |  |  |  |
| `0x24D3F3` | `$E4:D3F3` | TRIALS_OF_MANA_CHAIN | 145 | 1024 |  |  |  |
| `0x24D484` | `$E4:D484` | TRIALS_OF_MANA_CHAIN | 308 | 1024 |  |  |  |
| `0x24D5B8` | `$E4:D5B8` | TRIALS_OF_MANA_CHAIN | 363 | 1024 |  |  |  |
| `0x24D723` | `$E4:D723` | TRIALS_OF_MANA_CHAIN | 473 | 1024 |  |  |  |
| `0x24D8FC` | `$E4:D8FC` | TRIALS_OF_MANA_CHAIN | 440 | 1024 |  |  |  |
| `0x24DAB4` | `$E4:DAB4` | TRIALS_OF_MANA_CHAIN | 409 | 1024 |  |  |  |
| `0x24DC4D` | `$E4:DC4D` | TRIALS_OF_MANA_CHAIN | 448 | 1024 |  |  |  |
| `0x24DE0D` | `$E4:DE0D` | TRIALS_OF_MANA_CHAIN | 502 | 1024 |  |  |  |
| `0x24E003` | `$E4:E003` | TRIALS_OF_MANA_CHAIN | 518 | 1024 |  |  |  |
| `0x24E209` | `$E4:E209` | TRIALS_OF_MANA_CHAIN | 572 | 1024 |  |  |  |
| `0x24E445` | `$E4:E445` | TRIALS_OF_MANA_CHAIN | 566 | 1024 |  |  |  |
| `0x24E67B` | `$E4:E67B` | TRIALS_OF_MANA_CHAIN | 590 | 1024 |  |  |  |
| `0x24E8C9` | `$E4:E8C9` | TRIALS_OF_MANA_CHAIN | 496 | 1024 |  |  |  |
| `0x24EAB9` | `$E4:EAB9` | TRIALS_OF_MANA_CHAIN | 437 | 1024 |  |  |  |
| `0x24EC6E` | `$E4:EC6E` | TRIALS_OF_MANA_CHAIN | 494 | 1024 |  |  |  |
| `0x24EE5C` | `$E4:EE5C` | TRIALS_OF_MANA_CHAIN | 456 | 1024 |  |  |  |
| `0x24F024` | `$E4:F024` | TRIALS_OF_MANA_CHAIN | 394 | 1024 |  |  |  |
| `0x24F1AE` | `$E4:F1AE` | TRIALS_OF_MANA_CHAIN | 379 | 1024 |  |  |  |
| `0x24F329` | `$E4:F329` | TRIALS_OF_MANA_CHAIN | 314 | 1024 |  |  |  |
| `0x24F463` | `$E4:F463` | TRIALS_OF_MANA_CHAIN | 187 | 1024 |  |  |  |
| `0x24F51E` | `$E4:F51E` | TRIALS_OF_MANA_CHAIN | 105 | 1024 |  |  |  |
| `0x24F587` | `$E4:F587` | TRIALS_OF_MANA_CHAIN | 219 | 1024 |  |  |  |
| `0x24F662` | `$E4:F662` | TRIALS_OF_MANA_CHAIN | 158 | 1024 |  |  |  |
| `0x24F700` | `$E4:F700` | TRIALS_OF_MANA_CHAIN | 261 | 1024 |  |  |  |
| `0x24F805` | `$E4:F805` | TRIALS_OF_MANA_CHAIN | 118 | 1024 |  |  |  |
| `0x24F87B` | `$E4:F87B` | TRIALS_OF_MANA_CHAIN | 176 | 1024 |  |  |  |
| `0x24F92B` | `$E4:F92B` | TRIALS_OF_MANA_CHAIN | 140 | 1024 |  |  |  |
| `0x24F9B7` | `$E4:F9B7` | TRIALS_OF_MANA_CHAIN | 117 | 1024 |  |  |  |
| `0x24FA2C` | `$E4:FA2C` | TRIALS_OF_MANA_CHAIN | 323 | 2048 |  |  |  |
| `0x24FB6F` | `$E4:FB6F` | TRIALS_OF_MANA_CHAIN | 210 | 2048 |  |  |  |
| `0x24FC41` | `$E4:FC41` | TRIALS_OF_MANA_CHAIN | 328 | 1024 |  |  |  |
| `0x24FD89` | `$E4:FD89` | TRIALS_OF_MANA_CHAIN | 379 | 2048 |  |  |  |
| `0x250028` | `$E5:0028` | TRIALS_OF_MANA_CHAIN | 5416 | 5632 |  | 4bpp |  |
| `0x251550` | `$E5:1550` | TRIALS_OF_MANA_CHAIN | 3485 | 4736 |  | 4bpp |  |
| `0x2522ED` | `$E5:22ED` | TRIALS_OF_MANA_CHAIN | 6896 | 8192 |  | 4bpp |  |
| `0x253DDD` | `$E5:3DDD` | TRIALS_OF_MANA_CHAIN | 4804 | 5856 |  | 4bpp |  |
| `0x2550A1` | `$E5:50A1` | TRIALS_OF_MANA_CHAIN | 7445 | 8192 |  | 4bpp |  |
| `0x256DB6` | `$E5:6DB6` | TRIALS_OF_MANA_CHAIN | 5680 | 6112 |  | 4bpp |  |
| `0x2583E6` | `$E5:83E6` | TRIALS_OF_MANA_CHAIN | 7062 | 8192 |  | 4bpp |  |
| `0x259F7C` | `$E5:9F7C` | TRIALS_OF_MANA_CHAIN | 3619 | 4000 |  | 4bpp |  |
| `0x25AD9F` | `$E5:AD9F` | TRIALS_OF_MANA_CHAIN | 3909 | 4480 |  | 4bpp |  |
| `0x25BCE4` | `$E5:BCE4` | TRIALS_OF_MANA_CHAIN | 2360 | 2656 |  | 4bpp |  |
| `0x25C61C` | `$E5:C61C` | TRIALS_OF_MANA_CHAIN | 2923 | 4256 |  | 4bpp |  |
| `0x25D187` | `$E5:D187` | TRIALS_OF_MANA_CHAIN | 3937 | 4832 |  | 4bpp |  |
| `0x25E0E8` | `$E5:E0E8` | TRIALS_OF_MANA_CHAIN | 6280 | 7040 |  | 4bpp |  |
| `0x27CD08` | `$E7:CD08` | TRIALS_OF_MANA_CHAIN | 6143 | 7264 |  | 4bpp |  |
| `0x27E507` | `$E7:E507` | TRIALS_OF_MANA_CHAIN | 6018 | 6272 |  | 4bpp |  |
| `0x28B000` | `$E8:B000` | TRIALS_OF_MANA_PIECE | 273 | 1122 |  |  | `0x0B450C` |
| `0x28B111` | `$E8:B111` | TRIALS_OF_MANA_PIECE | 308 | 1122 |  |  | `0x0B4510` |
| `0x28B245` | `$E8:B245` | TRIALS_OF_MANA_PIECE | 129 | 450 |  |  | `0x0B4520` |
| `0x28B2C6` | `$E8:B2C6` | TRIALS_OF_MANA_PIECE | 159 | 450 |  |  | `0x0B4524` |
| `0x28B365` | `$E8:B365` | TRIALS_OF_MANA_PIECE | 339 | 1298 |  |  | `0x0B4528`, `0x0B45A2` |
| `0x28B4B8` | `$E8:B4B8` | TRIALS_OF_MANA_PIECE | 320 | 1298 |  |  | `0x0B45B2` |
| `0x28B5F8` | `$E8:B5F8` | TRIALS_OF_MANA_PIECE | 315 | 1298 |  |  | `0x0B455A` |
| `0x28B733` | `$E8:B733` | TRIALS_OF_MANA_PIECE | 316 | 1298 |  |  | `0x0B456A` |
| `0x28B86F` | `$E8:B86F` | TRIALS_OF_MANA_PIECE | 214 | 674 |  |  |  |
| `0x28B945` | `$E8:B945` | TRIALS_OF_MANA_PIECE | 190 | 674 |  |  |  |
| `0x28BA03` | `$E8:BA03` | TRIALS_OF_MANA_PIECE | 218 | 674 |  |  | `0x0B4582` |
| `0x28BADD` | `$E8:BADD` | TRIALS_OF_MANA_PIECE | 202 | 674 |  |  |  |
| `0x28BBA7` | `$E8:BBA7` | TRIALS_OF_MANA_PIECE | 108 | 590 |  |  | `0x0B45D2` |
| `0x28BC13` | `$E8:BC13` | TRIALS_OF_MANA_PIECE | 150 | 642 |  |  | `0x0B45F2` |
| `0x28BCA9` | `$E8:BCA9` | TRIALS_OF_MANA_PIECE | 113 | 590 |  |  |  |
| `0x28BD1A` | `$E8:BD1A` | TRIALS_OF_MANA_PIECE | 105 | 578 |  |  |  |
| `0x28BD83` | `$E8:BD83` | TRIALS_OF_MANA_PIECE | 152 | 578 |  |  |  |
| `0x290004` | `$E9:0004` | LZ7 | 10523 | 15104 |  | 4bpp |  |
| `0x29291F` | `$E9:291F` | LZ7 | 1405 | 1984 |  | 4bpp |  |
| `0x292E9C` | `$E9:2E9C` | LZ7 | 1593 | 4608 |  | 4bpp |  |
| `0x296610` | `$E9:6610` | SECRET_OF_MANA_TILES | 6647 | 10944 | 10944 | 4bpp |  |
| `0x298009` | `$E9:8009` | SECRET_OF_MANA_TILES | 7234 | 11072 | 11072 | 4bpp |  |
| `0x299C4D` | `$E9:9C4D` | SECRET_OF_MANA_TILES | 4403 | 8192 | 8192 | 4bpp |  |
| `0x29AD82` | `$E9:AD82` | SECRET_OF_MANA_TILES | 1234 | 2048 | 2048 | 4bpp |  |
| `0x29B256` | `$E9:B256` | SECRET_OF_MANA_TILES | 590 | 1024 | 1024 | 4bpp |  |
| `0x29B4A6` | `$E9:B4A6` | SECRET_OF_MANA_TILES | 2471 | 4096 | 4096 | 4bpp |  |
| `0x29BE4F` | `$E9:BE4F` | SECRET_OF_MANA_TILES | 2911 | 4096 | 4096 | 4bpp |  |
| `0x2A0000` | `$EA:0000` | TRIALS_OF_MANA_PIECE | 47 | 642 |  |  | `0x0B0B12` |
| `0x2A002F` | `$EA:002F` | TRIALS_OF_MANA_PIECE | 71 | 642 |  |  | `0x0B0B16` |
| `0x2A0076` | `$EA:0076` | TRIALS_OF_MANA_PIECE | 35 | 514 |  |  | `0x0B0B0A`, `0x0B0B0E` |
| `0x2A0099` | `$EA:0099` | TRIALS_OF_MANA_PIECE | 524 | 8194 |  |  | `0x0B0B1A` |
| `0x2A02A5` | `$EA:02A5` | TRIALS_OF_MANA_PIECE | 558 | 8194 |  |  | `0x0B0B1E` |
| `0x2A04D3` | `$EA:04D3` | TRIALS_OF_MANA_PIECE | 45 | 514 |  |  | `0x0B0B26` |
| `0x2A0500` | `$EA:0500` | TRIALS_OF_MANA_PIECE | 131 | 962 |  |  | `0x0B0B2A` |
| `0x2A0583` | `$EA:0583` | TRIALS_OF_MANA_PIECE | 163 | 962 |  |  | `0x0B0B2E` |
| `0x2A0626` | `$EA:0626` | TRIALS_OF_MANA_PIECE | 1193 | 4226 |  |  | `0x0B0B32` |
| `0x2A0ACF` | `$EA:0ACF` | TRIALS_OF_MANA_PIECE | 1957 | 4226 |  |  | `0x0B0B5A`, `0x0B2F76` |
| `0x2A1274` | `$EA:1274` | TRIALS_OF_MANA_PIECE | 22 | 34 |  |  |  |
| `0x2A128A` | `$EA:128A` | TRIALS_OF_MANA_PIECE | 48 | 86 |  |  |  |
| `0x2A12BA` | `$EA:12BA` | TRIALS_OF_MANA_PIECE | 152 | 338 |  |  |  |
| `0x2A1352` | `$EA:1352` | TRIALS_OF_MANA_PIECE | 27 | 42 |  |  |  |
| `0x2A136D` | `$EA:136D` | TRIALS_OF_MANA_PIECE | 87 | 164 |  |  |  |
| `0x2A13C4` | `$EA:13C4` | TRIALS_OF_MANA_PIECE | 64 | 128 |  |  |  |
| `0x2A1404` | `$EA:1404` | TRIALS_OF_MANA_PIECE | 700 | 1946 |  |  | `0x0B0B5E` |
| `0x2A16C0` | `$EA:16C0` | TRIALS_OF_MANA_PIECE | 816 | 1946 |  |  | `0x0B0B62` |
| `0x2A19F0` | `$EA:19F0` | TRIALS_OF_MANA_PIECE | 265 | 650 |  |  | `0x0B0B66` |
| `0x2A1AF9` | `$EA:1AF9` | TRIALS_OF_MANA_PIECE | 246 | 650 |  |  | `0x0B0B6A` |
| `0x2A1BEF` | `$EA:1BEF` | TRIALS_OF_MANA_PIECE | 697 | 1946 |  |  | `0x0B0B6E` |
| `0x2A1EA8` | `$EA:1EA8` | TRIALS_OF_MANA_PIECE | 653 | 1946 |  |  | `0x0B0B72` |
| `0x2A2135` | `$EA:2135` | TRIALS_OF_MANA_PIECE | 289 | 962 |  |  | `0x0B0B76` |
| `0x2A2256` | `$EA:2256` | TRIALS_OF_MANA_PIECE | 417 | 962 |  |  | `0x0B0B7A` |
| `0x2A23F7` | `$EA:23F7` | TRIALS_OF_MANA_PIECE | 466 | 1298 |  |  | `0x0B0B7E` |
| `0x2A25C9` | `$EA:25C9` | TRIALS_OF_MANA_PIECE | 565 | 1298 |  |  | `0x0B0B82` |
| `0x2A27FE` | `$EA:27FE` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2A2803` | `$EA:2803` | TRIALS_OF_MANA_PIECE | 510 | 1218 |  |  | `0x0B0B8C` |
| `0x2A2A01` | `$EA:2A01` | TRIALS_OF_MANA_PIECE | 600 | 1218 |  |  | `0x0B0B90` |
| `0x2A2C59` | `$EA:2C59` | TRIALS_OF_MANA_PIECE | 205 | 706 |  |  | `0x0B0B94` |
| `0x2A2D26` | `$EA:2D26` | TRIALS_OF_MANA_PIECE | 340 | 706 |  |  | `0x0B0B98` |
| `0x2A2E7A` | `$EA:2E7A` | TRIALS_OF_MANA_PIECE | 191 | 898 |  |  | `0x0B0B9C` |
| `0x2A2F39` | `$EA:2F39` | TRIALS_OF_MANA_PIECE | 302 | 898 |  |  | `0x0B0BA0` |
| `0x2A3067` | `$EA:3067` | TRIALS_OF_MANA_PIECE | 82 | 450 |  |  | `0x0B0BA4` |
| `0x2A30B9` | `$EA:30B9` | TRIALS_OF_MANA_PIECE | 190 | 450 |  |  | `0x0B0BA8` |
| `0x2A3177` | `$EA:3177` | TRIALS_OF_MANA_PIECE | 218 | 898 |  |  | `0x0B0BAC` |
| `0x2A3251` | `$EA:3251` | TRIALS_OF_MANA_PIECE | 365 | 898 |  |  | `0x0B0BB0` |
| `0x2A33BE` | `$EA:33BE` | TRIALS_OF_MANA_PIECE | 90 | 450 |  |  | `0x0B0BB4` |
| `0x2A3418` | `$EA:3418` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2A341C` | `$EA:341C` | TRIALS_OF_MANA_PIECE | 179 | 450 |  |  |  |
| `0x2A34CF` | `$EA:34CF` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2A34D4` | `$EA:34D4` | TRIALS_OF_MANA_PIECE | 209 | 898 |  |  |  |
| `0x2A35A5` | `$EA:35A5` | TRIALS_OF_MANA_PIECE | 381 | 898 |  |  |  |
| `0x2A3722` | `$EA:3722` | TRIALS_OF_MANA_PIECE | 109 | 450 |  |  |  |
| `0x2A378F` | `$EA:378F` | TRIALS_OF_MANA_PIECE | 201 | 450 |  |  |  |
| `0x2A3858` | `$EA:3858` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2A385C` | `$EA:385C` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2A3862` | `$EA:3862` | TRIALS_OF_MANA_PIECE | 595 | 1410 |  |  | `0x0B0BE4` |
| `0x2A3AB5` | `$EA:3AB5` | TRIALS_OF_MANA_PIECE | 303 | 1410 |  |  | `0x0B0BE8` |
| `0x2A3BE4` | `$EA:3BE4` | TRIALS_OF_MANA_PIECE | 131 | 450 |  |  | `0x0B0BEC` |
| `0x2A3C67` | `$EA:3C67` | TRIALS_OF_MANA_PIECE | 195 | 450 |  |  | `0x0B0BF0` |
| `0x2A3D2A` | `$EA:3D2A` | TRIALS_OF_MANA_PIECE | 86 | 450 |  |  | `0x0B0BF4` |
| `0x2A3D80` | `$EA:3D80` | TRIALS_OF_MANA_PIECE | 225 | 450 |  |  | `0x0B0BF8` |
| `0x2A3E61` | `$EA:3E61` | TRIALS_OF_MANA_PIECE | 199 | 898 |  |  | `0x0B0BFC` |
| `0x2A3F28` | `$EA:3F28` | TRIALS_OF_MANA_PIECE | 418 | 898 |  |  | `0x0B0C00` |
| `0x2A40CA` | `$EA:40CA` | TRIALS_OF_MANA_PIECE | 147 | 770 |  |  | `0x0B0C04` |
| `0x2A415D` | `$EA:415D` | TRIALS_OF_MANA_PIECE | 390 | 770 |  |  | `0x0B0C0E` |
| `0x2A42E3` | `$EA:42E3` | TRIALS_OF_MANA_PIECE | 13 | 22 |  |  |  |
| `0x2A42F0` | `$EA:42F0` | TRIALS_OF_MANA_PIECE | 16 | 26 |  |  |  |
| `0x2A4300` | `$EA:4300` | TRIALS_OF_MANA_PIECE | 432 | 1282 |  |  | `0x0B0C18` |
| `0x2A44B0` | `$EA:44B0` | TRIALS_OF_MANA_PIECE | 665 | 1282 |  |  | `0x0B0C1C` |
| `0x2A4749` | `$EA:4749` | TRIALS_OF_MANA_PIECE | 845 | 2562 |  |  | `0x0B0C20` |
| `0x2A4A96` | `$EA:4A96` | TRIALS_OF_MANA_PIECE | 1058 | 2562 |  |  | `0x0B0C24` |
| `0x2A4EB8` | `$EA:4EB8` | TRIALS_OF_MANA_PIECE | 99 | 450 |  |  | `0x0B0C28` |
| `0x2A4F1B` | `$EA:4F1B` | TRIALS_OF_MANA_PIECE | 140 | 450 |  |  | `0x0B0C2C` |
| `0x2A4FA7` | `$EA:4FA7` | TRIALS_OF_MANA_PIECE | 107 | 450 |  |  | `0x0B0C30` |
| `0x2A5012` | `$EA:5012` | TRIALS_OF_MANA_PIECE | 194 | 450 |  |  | `0x0B0C34` |
| `0x2A50D4` | `$EA:50D4` | TRIALS_OF_MANA_PIECE | 116 | 450 |  |  | `0x0B0C38` |
| `0x2A5148` | `$EA:5148` | TRIALS_OF_MANA_PIECE | 195 | 450 |  |  | `0x0B0C3C` |
| `0x2A520B` | `$EA:520B` | TRIALS_OF_MANA_PIECE | 126 | 514 |  |  | `0x0B0C40` |
| `0x2A5289` | `$EA:5289` | TRIALS_OF_MANA_PIECE | 196 | 514 |  |  | `0x0B0C44` |
| `0x2A534D` | `$EA:534D` | TRIALS_OF_MANA_PIECE | 139 | 578 |  |  | `0x0B0C48` |
| `0x2A53D8` | `$EA:53D8` | TRIALS_OF_MANA_PIECE | 265 | 578 |  |  | `0x0B0C4C` |
| `0x2A54E1` | `$EA:54E1` | TRIALS_OF_MANA_PIECE | 113 | 450 |  |  | `0x0B0C50` |
| `0x2A5552` | `$EA:5552` | TRIALS_OF_MANA_PIECE | 204 | 450 |  |  | `0x0B0C54` |
| `0x2A561E` | `$EA:561E` | TRIALS_OF_MANA_PIECE | 773 | 2050 |  |  |  |
| `0x2A5923` | `$EA:5923` | TRIALS_OF_MANA_PIECE | 846 | 2050 |  |  |  |
| `0x2A5C71` | `$EA:5C71` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2A5C74` | `$EA:5C74` | TRIALS_OF_MANA_PIECE | 157 | 542 |  |  | `0x0B0C92` |
| `0x2A5D11` | `$EA:5D11` | TRIALS_OF_MANA_PIECE | 252 | 542 |  |  | `0x0B0C96` |
| `0x2A5E0D` | `$EA:5E0D` | TRIALS_OF_MANA_PIECE | 134 | 506 |  |  | `0x0B0C9A` |
| `0x2A5E93` | `$EA:5E93` | TRIALS_OF_MANA_PIECE | 217 | 506 |  |  | `0x0B0C9E` |
| `0x2A5F6C` | `$EA:5F6C` | TRIALS_OF_MANA_PIECE | 133 | 450 |  |  | `0x0B0CA2` |
| `0x2A5FF1` | `$EA:5FF1` | TRIALS_OF_MANA_PIECE | 211 | 450 |  |  | `0x0B0CA6` |
| `0x2A60C4` | `$EA:60C4` | TRIALS_OF_MANA_PIECE | 116 | 450 |  |  | `0x0B0CAA` |
| `0x2A6138` | `$EA:6138` | TRIALS_OF_MANA_PIECE | 153 | 450 |  |  | `0x0B0CAE` |
| `0x2A61D1` | `$EA:61D1` | TRIALS_OF_MANA_PIECE | 185 | 642 |  |  | `0x0B0CB2` |
| `0x2A628A` | `$EA:628A` | TRIALS_OF_MANA_PIECE | 264 | 642 |  |  | `0x0B0CB6` |
| `0x2A6392` | `$EA:6392` | TRIALS_OF_MANA_PIECE | 121 | 450 |  |  | `0x0B0CBA` |
| `0x2A640B` | `$EA:640B` | TRIALS_OF_MANA_PIECE | 198 | 450 |  |  | `0x0B0CBE` |
| `0x2A64D1` | `$EA:64D1` | TRIALS_OF_MANA_PIECE | 122 | 450 |  |  | `0x0B0CC2` |
| `0x2A654B` | `$EA:654B` | TRIALS_OF_MANA_PIECE | 190 | 450 |  |  | `0x0B0CC6` |
| `0x2A6609` | `$EA:6609` | TRIALS_OF_MANA_PIECE | 105 | 450 |  |  | `0x0B0CCA` |
| `0x2A6672` | `$EA:6672` | TRIALS_OF_MANA_PIECE | 141 | 450 |  |  | `0x0B0CCE` |
| `0x2A66FF` | `$EA:66FF` | TRIALS_OF_MANA_PIECE | 292 | 1026 |  |  | `0x0B0CD2` |
| `0x2A6823` | `$EA:6823` | TRIALS_OF_MANA_PIECE | 318 | 1026 |  |  | `0x0B0CE2` |
| `0x2A6961` | `$EA:6961` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2A6966` | `$EA:6966` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2A696B` | `$EA:696B` | TRIALS_OF_MANA_PIECE | 613 | 2818 |  |  |  |
| `0x2A6BD0` | `$EA:6BD0` | TRIALS_OF_MANA_PIECE | 921 | 2818 |  |  |  |
| `0x2A6F69` | `$EA:6F69` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2A6F71` | `$EA:6F71` | TRIALS_OF_MANA_PIECE | 247 | 802 |  |  |  |
| `0x2A7068` | `$EA:7068` | TRIALS_OF_MANA_PIECE | 269 | 802 |  |  |  |
| `0x2A7175` | `$EA:7175` | TRIALS_OF_MANA_PIECE | 310 | 802 |  |  |  |
| `0x2A72AB` | `$EA:72AB` | TRIALS_OF_MANA_PIECE | 261 | 802 |  |  | `0x0B0D18` |
| `0x2A73B0` | `$EA:73B0` | TRIALS_OF_MANA_PIECE | 353 | 1826 |  |  | `0x0B0D22` |
| `0x2A7511` | `$EA:7511` | TRIALS_OF_MANA_PIECE | 420 | 1826 |  |  |  |
| `0x2A76B5` | `$EA:76B5` | TRIALS_OF_MANA_PIECE | 284 | 1570 |  |  | `0x0B2F94` |
| `0x2A77D1` | `$EA:77D1` | TRIALS_OF_MANA_PIECE | 384 | 1570 |  |  | `0x0B0D40`, `0x0B2F9E` |
| `0x2A7951` | `$EA:7951` | TRIALS_OF_MANA_PIECE | 131 | 834 |  |  |  |
| `0x2A79D4` | `$EA:79D4` | TRIALS_OF_MANA_PIECE | 142 | 834 |  |  | `0x0B0D54` |
| `0x2A7A62` | `$EA:7A62` | TRIALS_OF_MANA_PIECE | 137 | 834 |  |  | `0x0B0D5E` |
| `0x2A7AEB` | `$EA:7AEB` | TRIALS_OF_MANA_PIECE | 143 | 834 |  |  |  |
| `0x2A7B7A` | `$EA:7B7A` | TRIALS_OF_MANA_PIECE | 292 | 1730 |  |  | `0x0B0D6C` |
| `0x2A7C9E` | `$EA:7C9E` | TRIALS_OF_MANA_PIECE | 413 | 1730 |  |  | `0x0B0D70` |
| `0x2A7E3B` | `$EA:7E3B` | TRIALS_OF_MANA_PIECE | 218 | 1218 |  |  | `0x0B0D74` |
| `0x2A7F15` | `$EA:7F15` | TRIALS_OF_MANA_PIECE | 303 | 1218 |  |  | `0x0B0D78` |
| `0x2A8044` | `$EA:8044` | TRIALS_OF_MANA_PIECE | 216 | 1346 |  |  |  |
| `0x2A811C` | `$EA:811C` | TRIALS_OF_MANA_PIECE | 266 | 1346 |  |  | `0x0B0D86` |
| `0x2A8226` | `$EA:8226` | TRIALS_OF_MANA_PIECE | 187 | 882 |  |  |  |
| `0x2A82E1` | `$EA:82E1` | TRIALS_OF_MANA_PIECE | 273 | 882 |  |  |  |
| `0x2A83F2` | `$EA:83F2` | TRIALS_OF_MANA_PIECE | 203 | 882 |  |  |  |
| `0x2A84BD` | `$EA:84BD` | TRIALS_OF_MANA_PIECE | 236 | 882 |  |  | `0x0B0DAE` |
| `0x2A85A9` | `$EA:85A9` | TRIALS_OF_MANA_PIECE | 234 | 1474 |  |  | `0x0B0DB8` |
| `0x2A8693` | `$EA:8693` | TRIALS_OF_MANA_PIECE | 321 | 1474 |  |  | `0x0B0DBC` |
| `0x2A87D4` | `$EA:87D4` | TRIALS_OF_MANA_PIECE | 1103 | 4610 |  |  | `0x0B0C58` |
| `0x2A8C23` | `$EA:8C23` | TRIALS_OF_MANA_PIECE | 1108 | 4610 |  |  | `0x0B0C62` |
| `0x2A9077` | `$EA:9077` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2A907B` | `$EA:907B` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2A907F` | `$EA:907F` | TRIALS_OF_MANA_PIECE | 261 | 1378 |  |  | `0x0B0DC0` |
| `0x2A9184` | `$EA:9184` | TRIALS_OF_MANA_PIECE | 326 | 1378 |  |  | `0x0B0DC4` |
| `0x2A92CA` | `$EA:92CA` | TRIALS_OF_MANA_PIECE | 243 | 1058 |  |  | `0x0B0DC8`, `0x0B0DD0` |
| `0x2A93BD` | `$EA:93BD` | TRIALS_OF_MANA_PIECE | 253 | 1058 |  |  | `0x0B0DCC`, `0x0B0DE0` |
| `0x2A94BA` | `$EA:94BA` | TRIALS_OF_MANA_PIECE | 16 | 122 |  |  |  |
| `0x2A94CA` | `$EA:94CA` | TRIALS_OF_MANA_PIECE | 19 | 122 |  |  |  |
| `0x2A94DD` | `$EA:94DD` | TRIALS_OF_MANA_PIECE | 6 | 16 |  |  |  |
| `0x2A94E3` | `$EA:94E3` | TRIALS_OF_MANA_PIECE | 6 | 16 |  |  |  |
| `0x2A94E9` | `$EA:94E9` | TRIALS_OF_MANA_PIECE | 166 | 882 |  |  | `0x0B0DF0` |
| `0x2A958F` | `$EA:958F` | TRIALS_OF_MANA_PIECE | 248 | 882 |  |  | `0x0B0DF4` |
| `0x2A9687` | `$EA:9687` | TRIALS_OF_MANA_PIECE | 194 | 1010 |  |  | `0x0B0DF8` |
| `0x2A9749` | `$EA:9749` | TRIALS_OF_MANA_PIECE | 245 | 1010 |  |  | `0x0B0DFC` |
| `0x2A983E` | `$EA:983E` | TRIALS_OF_MANA_PIECE | 396 | 1122 |  |  | `0x0B0E32` |
| `0x2A99CA` | `$EA:99CA` | TRIALS_OF_MANA_PIECE | 437 | 1122 |  |  | `0x0B0E36` |
| `0x2A9B7F` | `$EA:9B7F` | TRIALS_OF_MANA_PIECE | 259 | 706 |  |  | `0x0B0E3A` |
| `0x2A9C82` | `$EA:9C82` | TRIALS_OF_MANA_PIECE | 344 | 706 |  |  | `0x0B0E3E` |
| `0x2A9DDA` | `$EA:9DDA` | TRIALS_OF_MANA_PIECE | 368 | 1026 |  |  | `0x0B0E42` |
| `0x2A9F4A` | `$EA:9F4A` | TRIALS_OF_MANA_PIECE | 416 | 1026 |  |  |  |
| `0x2AA0EA` | `$EA:A0EA` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2AA0FC` | `$EA:A0FC` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2AA108` | `$EA:A108` | TRIALS_OF_MANA_PIECE | 199 | 514 |  |  | `0x0B0E56` |
| `0x2AA1CF` | `$EA:A1CF` | TRIALS_OF_MANA_PIECE | 225 | 514 |  |  | `0x0B0E5A` |
| `0x2AA2B0` | `$EA:A2B0` | TRIALS_OF_MANA_PIECE | 319 | 866 |  |  | `0x0B0E5E` |
| `0x2AA3EF` | `$EA:A3EF` | TRIALS_OF_MANA_PIECE | 403 | 866 |  |  | `0x0B0E62` |
| `0x2AA582` | `$EA:A582` | TRIALS_OF_MANA_PIECE | 224 | 514 |  |  | `0x0B0E66` |
| `0x2AA662` | `$EA:A662` | TRIALS_OF_MANA_PIECE | 221 | 514 |  |  | `0x0B0E6A` |
| `0x2AA73F` | `$EA:A73F` | TRIALS_OF_MANA_PIECE | 412 | 1154 |  |  | `0x0B0E6E` |
| `0x2AA8DB` | `$EA:A8DB` | TRIALS_OF_MANA_PIECE | 468 | 1154 |  |  |  |
| `0x2AAAAF` | `$EA:AAAF` | TRIALS_OF_MANA_PIECE | 25 | 52 |  |  |  |
| `0x2AAAC8` | `$EA:AAC8` | TRIALS_OF_MANA_PIECE | 27 | 52 |  |  |  |
| `0x2AAAE3` | `$EA:AAE3` | TRIALS_OF_MANA_PIECE | 178 | 674 |  |  |  |
| `0x2AAB95` | `$EA:AB95` | TRIALS_OF_MANA_PIECE | 283 | 674 |  |  |  |
| `0x2AACB0` | `$EA:ACB0` | TRIALS_OF_MANA_PIECE | 19 | 72 |  |  |  |
| `0x2AACC3` | `$EA:ACC3` | TRIALS_OF_MANA_PIECE | 52 | 82 |  |  |  |
| `0x2AACF7` | `$EA:ACF7` | TRIALS_OF_MANA_PIECE | 20 | 42 |  |  |  |
| `0x2AAD0B` | `$EA:AD0B` | TRIALS_OF_MANA_PIECE | 228 | 706 |  |  | `0x0B0EA4` |
| `0x2AADEF` | `$EA:ADEF` | TRIALS_OF_MANA_PIECE | 259 | 706 |  |  | `0x0B0EA8` |
| `0x2AAEF2` | `$EA:AEF2` | TRIALS_OF_MANA_PIECE | 124 | 450 |  |  | `0x0B0EAC` |
| `0x2AAF6E` | `$EA:AF6E` | TRIALS_OF_MANA_PIECE | 203 | 450 |  |  | `0x0B0EB0` |
| `0x2AB039` | `$EA:B039` | TRIALS_OF_MANA_PIECE | 141 | 450 |  |  | `0x0B0EB4` |
| `0x2AB0C6` | `$EA:B0C6` | TRIALS_OF_MANA_PIECE | 191 | 450 |  |  | `0x0B0EB8` |
| `0x2AB185` | `$EA:B185` | TRIALS_OF_MANA_PIECE | 140 | 450 |  |  | `0x0B0EBC` |
| `0x2AB211` | `$EA:B211` | TRIALS_OF_MANA_PIECE | 216 | 450 |  |  | `0x0B0EC0` |
| `0x2AB2E9` | `$EA:B2E9` | TRIALS_OF_MANA_PIECE | 145 | 450 |  |  | `0x0B0EC4` |
| `0x2AB37A` | `$EA:B37A` | TRIALS_OF_MANA_PIECE | 218 | 450 |  |  | `0x0B0EC8` |
| `0x2AB454` | `$EA:B454` | TRIALS_OF_MANA_PIECE | 281 | 802 |  |  | `0x0B0ECC` |
| `0x2AB56D` | `$EA:B56D` | TRIALS_OF_MANA_PIECE | 340 | 802 |  |  | `0x0B0EDC` |
| `0x2AB6C1` | `$EA:B6C1` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2AB6CE` | `$EA:B6CE` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2AB6DD` | `$EA:B6DD` | TRIALS_OF_MANA_PIECE | 17 | 26 |  |  |  |
| `0x2AB6EE` | `$EA:B6EE` | TRIALS_OF_MANA_PIECE | 188 | 674 |  |  |  |
| `0x2AB7AA` | `$EA:B7AA` | TRIALS_OF_MANA_PIECE | 329 | 674 |  |  |  |
| `0x2AB8F3` | `$EA:B8F3` | TRIALS_OF_MANA_PIECE | 358 | 1002 |  |  |  |
| `0x2ABA59` | `$EA:BA59` | TRIALS_OF_MANA_PIECE | 408 | 1002 |  |  |  |
| `0x2ABBF1` | `$EA:BBF1` | TRIALS_OF_MANA_PIECE | 33 | 62 |  |  |  |
| `0x2ABC12` | `$EA:BC12` | TRIALS_OF_MANA_PIECE | 31 | 62 |  |  |  |
| `0x2ABC31` | `$EA:BC31` | TRIALS_OF_MANA_PIECE | 133 | 450 |  |  | `0x0B0F5C` |
| `0x2ABCB6` | `$EA:BCB6` | TRIALS_OF_MANA_PIECE | 194 | 450 |  |  | `0x0B0F60` |
| `0x2ABD78` | `$EA:BD78` | TRIALS_OF_MANA_PIECE | 317 | 914 |  |  | `0x0B0F64` |
| `0x2ABEB5` | `$EA:BEB5` | TRIALS_OF_MANA_PIECE | 390 | 914 |  |  | `0x0B0F68` |
| `0x2AC03B` | `$EA:C03B` | TRIALS_OF_MANA_PIECE | 446 | 1730 |  |  | `0x0B0F6C` |
| `0x2AC1F9` | `$EA:C1F9` | TRIALS_OF_MANA_PIECE | 613 | 1730 |  |  | `0x0B0F70` |
| `0x2AC45E` | `$EA:C45E` | TRIALS_OF_MANA_PIECE | 94 | 450 |  |  | `0x0B0F74` |
| `0x2AC4BC` | `$EA:C4BC` | TRIALS_OF_MANA_PIECE | 117 | 450 |  |  | `0x0B0F78` |
| `0x2AC531` | `$EA:C531` | TRIALS_OF_MANA_PIECE | 223 | 770 |  |  | `0x0B0F7C` |
| `0x2AC610` | `$EA:C610` | TRIALS_OF_MANA_PIECE | 325 | 770 |  |  | `0x0B0F80` |
| `0x2AC755` | `$EA:C755` | TRIALS_OF_MANA_PIECE | 262 | 898 |  |  | `0x0B0F84` |
| `0x2AC85B` | `$EA:C85B` | TRIALS_OF_MANA_PIECE | 277 | 674 |  |  | `0x0B0F9A` |
| `0x2AC970` | `$EA:C970` | TRIALS_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x2AC978` | `$EA:C978` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2AC97D` | `$EA:C97D` | TRIALS_OF_MANA_PIECE | 48 | 242 |  |  |  |
| `0x2AC9AD` | `$EA:C9AD` | TRIALS_OF_MANA_PIECE | 155 | 450 |  |  | `0x0B0F9E` |
| `0x2ACA48` | `$EA:CA48` | TRIALS_OF_MANA_PIECE | 106 | 450 |  |  | `0x0B0FA2` |
| `0x2ACAB2` | `$EA:CAB2` | TRIALS_OF_MANA_PIECE | 139 | 450 |  |  | `0x0B0FA6` |
| `0x2ACB3D` | `$EA:CB3D` | TRIALS_OF_MANA_PIECE | 197 | 450 |  |  | `0x0B0FAA` |
| `0x2ACC02` | `$EA:CC02` | TRIALS_OF_MANA_PIECE | 220 | 898 |  |  | `0x0B0FAE` |
| `0x2ACCDE` | `$EA:CCDE` | TRIALS_OF_MANA_PIECE | 411 | 898 |  |  |  |
| `0x2ACE79` | `$EA:CE79` | TRIALS_OF_MANA_PIECE | 31 | 82 |  |  |  |
| `0x2ACE98` | `$EA:CE98` | TRIALS_OF_MANA_PIECE | 41 | 82 |  |  |  |
| `0x2ACEC1` | `$EA:CEC1` | TRIALS_OF_MANA_PIECE | 197 | 674 |  |  |  |
| `0x2ACF86` | `$EA:CF86` | TRIALS_OF_MANA_PIECE | 270 | 674 |  |  |  |
| `0x2AD094` | `$EA:D094` | TRIALS_OF_MANA_PIECE | 453 | 1794 |  |  |  |
| `0x2AD259` | `$EA:D259` | TRIALS_OF_MANA_PIECE | 918 | 1794 |  |  |  |
| `0x2AD5EF` | `$EA:D5EF` | TRIALS_OF_MANA_PIECE | 848 | 2690 |  |  |  |
| `0x2AD93F` | `$EA:D93F` | TRIALS_OF_MANA_PIECE | 724 | 2690 |  |  | `0x0B0FE8` |
| `0x2ADC13` | `$EA:DC13` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2ADC22` | `$EA:DC22` | TRIALS_OF_MANA_PIECE | 19 | 26 |  |  |  |
| `0x2ADC35` | `$EA:DC35` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2ADC3D` | `$EA:DC3D` | TRIALS_OF_MANA_PIECE | 235 | 938 |  |  | `0x0B0FF0`, `0x0B0FF8` +13 |
| `0x2ADD28` | `$EA:DD28` | TRIALS_OF_MANA_PIECE | 1700 | 3586 |  |  | `0x0B0FEC` |
| `0x2AE3CC` | `$EA:E3CC` | TRIALS_OF_MANA_PIECE | 376 | 770 |  |  | `0x0B1004` |
| `0x2AE544` | `$EA:E544` | TRIALS_OF_MANA_PIECE | 235 | 450 |  |  | `0x0B0FF4` |
| `0x2AE62F` | `$EA:E62F` | TRIALS_OF_MANA_PIECE | 341 | 802 |  |  | `0x0B0FFC` |
| `0x2AE784` | `$EA:E784` | TRIALS_OF_MANA_PIECE | 384 | 770 |  |  |  |
| `0x2AE904` | `$EA:E904` | TRIALS_OF_MANA_PIECE | 218 | 590 |  |  | `0x0B30CC` |
| `0x2AE9DE` | `$EA:E9DE` | TRIALS_OF_MANA_PIECE | 16 | 30 |  |  |  |
| `0x2AE9EE` | `$EA:E9EE` | TRIALS_OF_MANA_PIECE | 292 | 898 |  |  | `0x0B109C` |
| `0x2AEB12` | `$EA:EB12` | TRIALS_OF_MANA_PIECE | 503 | 1666 |  |  | `0x0B10EC` |
| `0x2AED09` | `$EA:ED09` | TRIALS_OF_MANA_PIECE | 849 | 1922 |  |  | `0x0B10A4` |
| `0x2AF05A` | `$EA:F05A` | TRIALS_OF_MANA_PIECE | 238 | 514 |  |  | `0x0B10AC` |
| `0x2AF148` | `$EA:F148` | TRIALS_OF_MANA_PIECE | 360 | 706 |  |  | `0x0B10B4` |
| `0x2AF2B0` | `$EA:F2B0` | TRIALS_OF_MANA_PIECE | 326 | 642 |  |  | `0x0B10BC` |
| `0x2AF3F6` | `$EA:F3F6` | TRIALS_OF_MANA_PIECE | 37 | 134 |  |  |  |
| `0x2AF41B` | `$EA:F41B` | TRIALS_OF_MANA_PIECE | 62 | 134 |  |  |  |
| `0x2AF459` | `$EA:F459` | TRIALS_OF_MANA_PIECE | 52 | 198 |  |  |  |
| `0x2AF48D` | `$EA:F48D` | TRIALS_OF_MANA_PIECE | 93 | 198 |  |  |  |
| `0x2AF4EA` | `$EA:F4EA` | TRIALS_OF_MANA_PIECE | 1379 | 4226 |  |  | `0x0B10F4` |
| `0x2AFA4D` | `$EA:FA4D` | TRIALS_OF_MANA_PIECE | 1139 | 4226 |  |  | `0x0B10F8` |
| `0x2AFEC0` | `$EA:FEC0` | TRIALS_OF_MANA_PIECE | 212 | 770 |  |  | `0x0B10FC` |
| `0x2AFF94` | `$EA:FF94` | TRIALS_OF_MANA_PIECE | 335 | 770 |  |  | `0x0B1100` |
| `0x2B00E3` | `$EB:00E3` | TRIALS_OF_MANA_PIECE | 347 | 1026 |  |  | `0x0B1104` |
| `0x2B023E` | `$EB:023E` | TRIALS_OF_MANA_PIECE | 394 | 1026 |  |  | `0x0B1108` |
| `0x2B03C8` | `$EB:03C8` | TRIALS_OF_MANA_PIECE | 168 | 770 |  |  | `0x0B110C` |
| `0x2B0470` | `$EB:0470` | TRIALS_OF_MANA_PIECE | 346 | 770 |  |  | `0x0B1110` |
| `0x2B05CA` | `$EB:05CA` | TRIALS_OF_MANA_PIECE | 349 | 898 |  |  | `0x0B1114` |
| `0x2B0727` | `$EB:0727` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2B072F` | `$EB:072F` | TRIALS_OF_MANA_PIECE | 255 | 898 |  |  | `0x0B111E` |
| `0x2B082E` | `$EB:082E` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2B0834` | `$EB:0834` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2B0838` | `$EB:0838` | TRIALS_OF_MANA_PIECE | 459 | 1454 |  |  | `0x0B112E` |
| `0x2B0A03` | `$EB:0A03` | TRIALS_OF_MANA_PIECE | 643 | 1454 |  |  | `0x0B1132` |
| `0x2B0C86` | `$EB:0C86` | TRIALS_OF_MANA_PIECE | 440 | 1250 |  |  | `0x0B1136` |
| `0x2B0E3E` | `$EB:0E3E` | TRIALS_OF_MANA_PIECE | 509 | 1250 |  |  | `0x0B113A` |
| `0x2B103B` | `$EB:103B` | TRIALS_OF_MANA_PIECE | 332 | 866 |  |  | `0x0B113E` |
| `0x2B1187` | `$EB:1187` | TRIALS_OF_MANA_PIECE | 431 | 866 |  |  | `0x0B1142` |
| `0x2B1336` | `$EB:1336` | TRIALS_OF_MANA_PIECE | 434 | 1282 |  |  | `0x0B1146` |
| `0x2B14E8` | `$EB:14E8` | TRIALS_OF_MANA_PIECE | 661 | 1282 |  |  | `0x0B114A` |
| `0x2B177D` | `$EB:177D` | TRIALS_OF_MANA_PIECE | 229 | 514 |  |  | `0x0B114E` |
| `0x2B1862` | `$EB:1862` | TRIALS_OF_MANA_PIECE | 220 | 514 |  |  | `0x0B1152` |
| `0x2B193E` | `$EB:193E` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2B1942` | `$EB:1942` | TRIALS_OF_MANA_PIECE | 293 | 642 |  |  | `0x0B115C` |
| `0x2B1A67` | `$EB:1A67` | TRIALS_OF_MANA_PIECE | 311 | 642 |  |  | `0x0B1160` |
| `0x2B1B9E` | `$EB:1B9E` | TRIALS_OF_MANA_PIECE | 217 | 614 |  |  | `0x0B1164` |
| `0x2B1C77` | `$EB:1C77` | TRIALS_OF_MANA_PIECE | 269 | 614 |  |  | `0x0B1168` |
| `0x2B1D84` | `$EB:1D84` | TRIALS_OF_MANA_PIECE | 323 | 770 |  |  | `0x0B116C` |
| `0x2B1EC7` | `$EB:1EC7` | TRIALS_OF_MANA_PIECE | 434 | 770 |  |  |  |
| `0x2B2079` | `$EB:2079` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2B207F` | `$EB:207F` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2B2087` | `$EB:2087` | TRIALS_OF_MANA_PIECE | 162 | 514 |  |  |  |
| `0x2B2129` | `$EB:2129` | TRIALS_OF_MANA_PIECE | 231 | 514 |  |  |  |
| `0x2B2210` | `$EB:2210` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2B221A` | `$EB:221A` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2B2220` | `$EB:2220` | TRIALS_OF_MANA_PIECE | 379 | 898 |  |  | `0x0B1194` |
| `0x2B239B` | `$EB:239B` | TRIALS_OF_MANA_PIECE | 408 | 898 |  |  | `0x0B1198` |
| `0x2B2533` | `$EB:2533` | TRIALS_OF_MANA_PIECE | 595 | 1346 |  |  | `0x0B119C` |
| `0x2B2786` | `$EB:2786` | TRIALS_OF_MANA_PIECE | 620 | 1346 |  |  | `0x0B11A0` |
| `0x2B29F2` | `$EB:29F2` | TRIALS_OF_MANA_PIECE | 187 | 514 |  |  | `0x0B11A4` |
| `0x2B2AAD` | `$EB:2AAD` | TRIALS_OF_MANA_PIECE | 298 | 514 |  |  |  |
| `0x2B2BD7` | `$EB:2BD7` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2B2BDF` | `$EB:2BDF` | TRIALS_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x2B2BE8` | `$EB:2BE8` | TRIALS_OF_MANA_PIECE | 493 | 1026 |  |  | `0x0B11B8` |
| `0x2B2DD5` | `$EB:2DD5` | TRIALS_OF_MANA_PIECE | 507 | 1026 |  |  | `0x0B11BC` |
| `0x2B2FD0` | `$EB:2FD0` | TRIALS_OF_MANA_PIECE | 408 | 898 |  |  | `0x0B11C0` |
| `0x2B3168` | `$EB:3168` | TRIALS_OF_MANA_PIECE | 358 | 898 |  |  | `0x0B11D0` |
| `0x2B32CE` | `$EB:32CE` | TRIALS_OF_MANA_PIECE | 10 | 14 |  |  |  |
| `0x2B32D8` | `$EB:32D8` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2B32DD` | `$EB:32DD` | TRIALS_OF_MANA_PIECE | 455 | 970 |  |  | `0x0B11E0` |
| `0x2B34A4` | `$EB:34A4` | TRIALS_OF_MANA_PIECE | 501 | 970 |  |  | `0x0B11E4` |
| `0x2B3699` | `$EB:3699` | TRIALS_OF_MANA_PIECE | 399 | 962 |  |  | `0x0B11E8` |
| `0x2B3828` | `$EB:3828` | TRIALS_OF_MANA_PIECE | 563 | 962 |  |  | `0x0B11EC` |
| `0x2B3A5B` | `$EB:3A5B` | TRIALS_OF_MANA_PIECE | 132 | 450 |  |  | `0x0B184A` |
| `0x2B3ADF` | `$EB:3ADF` | TRIALS_OF_MANA_PIECE | 176 | 450 |  |  | `0x0B184E` |
| `0x2B3B8F` | `$EB:3B8F` | TRIALS_OF_MANA_PIECE | 5 | 22 |  |  |  |
| `0x2B3B94` | `$EB:3B94` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2B3B9A` | `$EB:3B9A` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2B3BA0` | `$EB:3BA0` | TRIALS_OF_MANA_PIECE | 264 | 1026 |  |  |  |
| `0x2B3CA8` | `$EB:3CA8` | TRIALS_OF_MANA_PIECE | 418 | 1026 |  |  |  |
| `0x2B3E4A` | `$EB:3E4A` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2B3E5C` | `$EB:3E5C` | TRIALS_OF_MANA_PIECE | 12 | 26 |  |  |  |
| `0x2B3E68` | `$EB:3E68` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2B3E75` | `$EB:3E75` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2B3E89` | `$EB:3E89` | TRIALS_OF_MANA_PIECE | 251 | 898 |  |  | `0x0B3E7A` |
| `0x2B3F84` | `$EB:3F84` | TRIALS_OF_MANA_PIECE | 372 | 898 |  |  |  |
| `0x2B40F8` | `$EB:40F8` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2B4102` | `$EB:4102` | TRIALS_OF_MANA_PIECE | 146 | 514 |  |  | `0x0B11F0` |
| `0x2B4194` | `$EB:4194` | TRIALS_OF_MANA_PIECE | 204 | 514 |  |  |  |
| `0x2B4260` | `$EB:4260` | TRIALS_OF_MANA_PIECE | 144 | 562 |  |  | `0x0B127C`, `0x0B1D5E` |
| `0x2B42F0` | `$EB:42F0` | TRIALS_OF_MANA_PIECE | 162 | 562 |  |  | `0x0B1280`, `0x0B1D62` |
| `0x2B4392` | `$EB:4392` | TRIALS_OF_MANA_PIECE | 594 | 1474 |  |  | `0x0B1284` |
| `0x2B45E4` | `$EB:45E4` | TRIALS_OF_MANA_PIECE | 471 | 1474 |  |  | `0x0B1288` |
| `0x2B47BB` | `$EB:47BB` | TRIALS_OF_MANA_PIECE | 125 | 450 |  |  | `0x0B128C` |
| `0x2B4838` | `$EB:4838` | TRIALS_OF_MANA_PIECE | 180 | 450 |  |  | `0x0B1290` |
| `0x2B48EC` | `$EB:48EC` | TRIALS_OF_MANA_PIECE | 102 | 450 |  |  | `0x0B1294` |
| `0x2B4952` | `$EB:4952` | TRIALS_OF_MANA_PIECE | 176 | 450 |  |  | `0x0B1298` |
| `0x2B4A02` | `$EB:4A02` | TRIALS_OF_MANA_PIECE | 282 | 962 |  |  | `0x0B129C` |
| `0x2B4B1C` | `$EB:4B1C` | TRIALS_OF_MANA_PIECE | 346 | 962 |  |  | `0x0B12A0` |
| `0x2B4C76` | `$EB:4C76` | TRIALS_OF_MANA_PIECE | 186 | 674 |  |  | `0x0B12A4` |
| `0x2B4D30` | `$EB:4D30` | TRIALS_OF_MANA_PIECE | 241 | 674 |  |  | `0x0B12A8` |
| `0x2B4E21` | `$EB:4E21` | TRIALS_OF_MANA_PIECE | 226 | 1154 |  |  | `0x0B12AC` |
| `0x2B4F03` | `$EB:4F03` | TRIALS_OF_MANA_PIECE | 308 | 1154 |  |  | `0x0B12B0` |
| `0x2B5037` | `$EB:5037` | TRIALS_OF_MANA_PIECE | 133 | 450 |  |  | `0x0B12B4`, `0x0B12FC` |
| `0x2B50BC` | `$EB:50BC` | TRIALS_OF_MANA_PIECE | 150 | 450 |  |  | `0x0B12B8` |
| `0x2B5152` | `$EB:5152` | TRIALS_OF_MANA_PIECE | 355 | 1922 |  |  | `0x0B12BC` |
| `0x2B52B5` | `$EB:52B5` | TRIALS_OF_MANA_PIECE | 422 | 1922 |  |  | `0x0B12C0` |
| `0x2B545B` | `$EB:545B` | TRIALS_OF_MANA_PIECE | 110 | 450 |  |  | `0x0B12C4` |
| `0x2B54C9` | `$EB:54C9` | TRIALS_OF_MANA_PIECE | 173 | 450 |  |  | `0x0B12C8` |
| `0x2B5576` | `$EB:5576` | TRIALS_OF_MANA_PIECE | 146 | 450 |  |  | `0x0B12CC` |
| `0x2B5608` | `$EB:5608` | TRIALS_OF_MANA_PIECE | 194 | 450 |  |  | `0x0B12D0` |
| `0x2B56CA` | `$EB:56CA` | TRIALS_OF_MANA_PIECE | 199 | 674 |  |  | `0x0B12D4` |
| `0x2B5791` | `$EB:5791` | TRIALS_OF_MANA_PIECE | 295 | 674 |  |  | `0x0B12D8` |
| `0x2B58B8` | `$EB:58B8` | TRIALS_OF_MANA_PIECE | 117 | 450 |  |  | `0x0B12DC` |
| `0x2B592D` | `$EB:592D` | TRIALS_OF_MANA_PIECE | 176 | 450 |  |  | `0x0B12E0` |
| `0x2B59DD` | `$EB:59DD` | TRIALS_OF_MANA_PIECE | 123 | 450 |  |  | `0x0B12E4` |
| `0x2B5A58` | `$EB:5A58` | TRIALS_OF_MANA_PIECE | 166 | 450 |  |  | `0x0B12E8` |
| `0x2B5AFE` | `$EB:5AFE` | TRIALS_OF_MANA_PIECE | 194 | 770 |  |  | `0x0B12EC` |
| `0x2B5BC0` | `$EB:5BC0` | TRIALS_OF_MANA_PIECE | 197 | 770 |  |  | `0x0B12F0` |
| `0x2B5C85` | `$EB:5C85` | TRIALS_OF_MANA_PIECE | 271 | 962 |  |  | `0x0B12F4`, `0x0B10C4` |
| `0x2B5D94` | `$EB:5D94` | TRIALS_OF_MANA_PIECE | 381 | 962 |  |  | `0x0B12F8` |
| `0x2B5F11` | `$EB:5F11` | TRIALS_OF_MANA_PIECE | 13 | 50 |  |  |  |
| `0x2B5F1E` | `$EB:5F1E` | TRIALS_OF_MANA_PIECE | 39 | 66 |  |  |  |
| `0x2B5F45` | `$EB:5F45` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2B5F4B` | `$EB:5F4B` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2B5F51` | `$EB:5F51` | TRIALS_OF_MANA_PIECE | 243 | 450 |  |  |  |
| `0x2B6044` | `$EB:6044` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2B6056` | `$EB:6056` | TRIALS_OF_MANA_PIECE | 152 | 722 |  |  | `0x0B131C` |
| `0x2B60EE` | `$EB:60EE` | TRIALS_OF_MANA_PIECE | 258 | 722 |  |  | `0x0B1320` |
| `0x2B61F0` | `$EB:61F0` | TRIALS_OF_MANA_PIECE | 273 | 1250 |  |  | `0x0B1324` |
| `0x2B6301` | `$EB:6301` | TRIALS_OF_MANA_PIECE | 476 | 1250 |  |  | `0x0B1328` |
| `0x2B64DD` | `$EB:64DD` | TRIALS_OF_MANA_PIECE | 197 | 770 |  |  | `0x0B132C` |
| `0x2B65A2` | `$EB:65A2` | TRIALS_OF_MANA_PIECE | 272 | 770 |  |  | `0x0B1330` |
| `0x2B66B2` | `$EB:66B2` | TRIALS_OF_MANA_PIECE | 127 | 578 |  |  | `0x0B1334` |
| `0x2B6731` | `$EB:6731` | TRIALS_OF_MANA_PIECE | 196 | 578 |  |  | `0x0B1338` |
| `0x2B67F5` | `$EB:67F5` | TRIALS_OF_MANA_PIECE | 193 | 962 |  |  | `0x0B133C` |
| `0x2B68B6` | `$EB:68B6` | TRIALS_OF_MANA_PIECE | 348 | 962 |  |  | `0x0B1340` |
| `0x2B6A12` | `$EB:6A12` | TRIALS_OF_MANA_PIECE | 213 | 962 |  |  | `0x0B1344` |
| `0x2B6AE7` | `$EB:6AE7` | TRIALS_OF_MANA_PIECE | 332 | 962 |  |  | `0x0B1348` |
| `0x2B6C33` | `$EB:6C33` | TRIALS_OF_MANA_PIECE | 348 | 1154 |  |  | `0x0B134C` |
| `0x2B6D8F` | `$EB:6D8F` | TRIALS_OF_MANA_PIECE | 439 | 1154 |  |  | `0x0B1350` |
| `0x2B6F46` | `$EB:6F46` | TRIALS_OF_MANA_PIECE | 139 | 450 |  |  | `0x0B1354` |
| `0x2B6FD1` | `$EB:6FD1` | TRIALS_OF_MANA_PIECE | 148 | 450 |  |  | `0x0B1358` |
| `0x2B7065` | `$EB:7065` | TRIALS_OF_MANA_PIECE | 142 | 450 |  |  | `0x0B135C` |
| `0x2B70F3` | `$EB:70F3` | TRIALS_OF_MANA_PIECE | 156 | 450 |  |  | `0x0B1360` |
| `0x2B718F` | `$EB:718F` | TRIALS_OF_MANA_PIECE | 155 | 450 |  |  | `0x0B1364` |
| `0x2B722A` | `$EB:722A` | TRIALS_OF_MANA_PIECE | 184 | 450 |  |  | `0x0B1368` |
| `0x2B72E2` | `$EB:72E2` | TRIALS_OF_MANA_PIECE | 136 | 450 |  |  | `0x0B136C` |
| `0x2B736A` | `$EB:736A` | TRIALS_OF_MANA_PIECE | 185 | 450 |  |  | `0x0B1370` |
| `0x2B7423` | `$EB:7423` | TRIALS_OF_MANA_PIECE | 111 | 450 |  |  | `0x0B1374` |
| `0x2B7492` | `$EB:7492` | TRIALS_OF_MANA_PIECE | 160 | 450 |  |  | `0x0B1378` |
| `0x2B7532` | `$EB:7532` | TRIALS_OF_MANA_PIECE | 201 | 602 |  |  | `0x0B137C` |
| `0x2B75FB` | `$EB:75FB` | TRIALS_OF_MANA_PIECE | 245 | 602 |  |  | `0x0B1380` |
| `0x2B76F0` | `$EB:76F0` | TRIALS_OF_MANA_PIECE | 165 | 674 |  |  | `0x0B1384` |
| `0x2B7795` | `$EB:7795` | TRIALS_OF_MANA_PIECE | 305 | 674 |  |  |  |
| `0x2B78C6` | `$EB:78C6` | TRIALS_OF_MANA_PIECE | 32 | 66 |  |  |  |
| `0x2B78E6` | `$EB:78E6` | TRIALS_OF_MANA_PIECE | 34 | 66 |  |  |  |
| `0x2B7908` | `$EB:7908` | TRIALS_OF_MANA_PIECE | 1989 | 4898 |  |  |  |
| `0x2B80CD` | `$EB:80CD` | TRIALS_OF_MANA_PIECE | 1752 | 4898 |  |  |  |
| `0x2B87A5` | `$EB:87A5` | TRIALS_OF_MANA_PIECE | 963 | 2378 |  |  | `0x0B13C6` |
| `0x2B8B68` | `$EB:8B68` | TRIALS_OF_MANA_PIECE | 925 | 2378 |  |  | `0x0B13CA` |
| `0x2B8F05` | `$EB:8F05` | TRIALS_OF_MANA_PIECE | 128 | 542 |  |  | `0x0B13CE` |
| `0x2B8F85` | `$EB:8F85` | TRIALS_OF_MANA_PIECE | 151 | 542 |  |  | `0x0B13D2` |
| `0x2B901C` | `$EB:901C` | TRIALS_OF_MANA_PIECE | 240 | 610 |  |  | `0x0B13D6` |
| `0x2B910C` | `$EB:910C` | TRIALS_OF_MANA_PIECE | 219 | 610 |  |  | `0x0B13DA` |
| `0x2B91E7` | `$EB:91E7` | TRIALS_OF_MANA_PIECE | 185 | 546 |  |  | `0x0B13DE` |
| `0x2B92A0` | `$EB:92A0` | TRIALS_OF_MANA_PIECE | 197 | 546 |  |  | `0x0B13E2` |
| `0x2B9365` | `$EB:9365` | TRIALS_OF_MANA_PIECE | 126 | 450 |  |  | `0x0B13E6` |
| `0x2B93E3` | `$EB:93E3` | TRIALS_OF_MANA_PIECE | 113 | 450 |  |  | `0x0B13EA` |
| `0x2B9454` | `$EB:9454` | TRIALS_OF_MANA_PIECE | 231 | 642 |  |  | `0x0B13EE` |
| `0x2B953B` | `$EB:953B` | TRIALS_OF_MANA_PIECE | 194 | 642 |  |  | `0x0B13F2` |
| `0x2B95FD` | `$EB:95FD` | TRIALS_OF_MANA_PIECE | 171 | 514 |  |  | `0x0B13F6` |
| `0x2B96A8` | `$EB:96A8` | TRIALS_OF_MANA_PIECE | 158 | 514 |  |  | `0x0B13FA` |
| `0x2B9746` | `$EB:9746` | TRIALS_OF_MANA_PIECE | 1089 | 3698 |  |  | `0x0B13FE` |
| `0x2B9B87` | `$EB:9B87` | TRIALS_OF_MANA_PIECE | 1435 | 3698 |  |  | `0x0B1402` |
| `0x2BA122` | `$EB:A122` | TRIALS_OF_MANA_PIECE | 433 | 1490 |  |  | `0x0B1406` |
| `0x2BA2D3` | `$EB:A2D3` | TRIALS_OF_MANA_PIECE | 10 | 32 |  |  |  |
| `0x2BA2DD` | `$EB:A2DD` | TRIALS_OF_MANA_PIECE | 557 | 1490 |  |  | `0x0B1410` |
| `0x2BA50A` | `$EB:A50A` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2BA50F` | `$EB:A50F` | TRIALS_OF_MANA_PIECE | 1772 | 6498 |  |  |  |
| `0x2BABFB` | `$EB:ABFB` | TRIALS_OF_MANA_PIECE | 1747 | 6498 |  |  |  |
| `0x2BB2CE` | `$EB:B2CE` | TRIALS_OF_MANA_PIECE | 481 | 1602 |  |  | `0x0B1422` |
| `0x2BB4AF` | `$EB:B4AF` | TRIALS_OF_MANA_PIECE | 586 | 1602 |  |  |  |
| `0x2BB6F9` | `$EB:B6F9` | TRIALS_OF_MANA_PIECE | 6 | 8 |  |  |  |
| `0x2BB6FF` | `$EB:B6FF` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2BB704` | `$EB:B704` | TRIALS_OF_MANA_PIECE | 288 | 1106 |  |  | `0x0B1912` |
| `0x2BB824` | `$EB:B824` | TRIALS_OF_MANA_PIECE | 500 | 1106 |  |  | `0x0B1916` |
| `0x2BBA18` | `$EB:BA18` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2BBA1C` | `$EB:BA1C` | TRIALS_OF_MANA_PIECE | 34 | 370 |  |  |  |
| `0x2BBA3E` | `$EB:BA3E` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2BBA44` | `$EB:BA44` | TRIALS_OF_MANA_PIECE | 7 | 14 |  |  |  |
| `0x2BBA4B` | `$EB:BA4B` | TRIALS_OF_MANA_PIECE | 189 | 450 |  |  | `0x0B143C` |
| `0x2BBB08` | `$EB:BB08` | TRIALS_OF_MANA_PIECE | 229 | 450 |  |  | `0x0B1440` |
| `0x2BBBED` | `$EB:BBED` | TRIALS_OF_MANA_PIECE | 382 | 898 |  |  | `0x0B1444` |
| `0x2BBD6B` | `$EB:BD6B` | TRIALS_OF_MANA_PIECE | 376 | 898 |  |  | `0x0B1448` |
| `0x2BBEE3` | `$EB:BEE3` | TRIALS_OF_MANA_PIECE | 413 | 994 |  |  | `0x0B144C` |
| `0x2BC080` | `$EB:C080` | TRIALS_OF_MANA_PIECE | 461 | 994 |  |  | `0x0B1450` |
| `0x2BC24D` | `$EB:C24D` | TRIALS_OF_MANA_PIECE | 435 | 994 |  |  | `0x0B1454` |
| `0x2BC400` | `$EB:C400` | TRIALS_OF_MANA_PIECE | 452 | 994 |  |  | `0x0B1458` |
| `0x2BC5C4` | `$EB:C5C4` | TRIALS_OF_MANA_PIECE | 347 | 994 |  |  | `0x0B145C` |
| `0x2BC71F` | `$EB:C71F` | TRIALS_OF_MANA_PIECE | 464 | 994 |  |  | `0x0B1460` |
| `0x2BC8EF` | `$EB:C8EF` | TRIALS_OF_MANA_PIECE | 192 | 450 |  |  | `0x0B1464` |
| `0x2BC9AF` | `$EB:C9AF` | TRIALS_OF_MANA_PIECE | 194 | 450 |  |  | `0x0B1468` |
| `0x2BCA71` | `$EB:CA71` | TRIALS_OF_MANA_PIECE | 461 | 994 |  |  | `0x0B146C` |
| `0x2BCC3E` | `$EB:CC3E` | TRIALS_OF_MANA_PIECE | 492 | 994 |  |  | `0x0B1470` |
| `0x2BCE2A` | `$EB:CE2A` | TRIALS_OF_MANA_PIECE | 310 | 770 |  |  | `0x0B1474` |
| `0x2BCF60` | `$EB:CF60` | TRIALS_OF_MANA_PIECE | 351 | 770 |  |  | `0x0B1478` |
| `0x2BD0BF` | `$EB:D0BF` | TRIALS_OF_MANA_PIECE | 204 | 450 |  |  | `0x0B147C` |
| `0x2BD18B` | `$EB:D18B` | TRIALS_OF_MANA_PIECE | 167 | 450 |  |  | `0x0B1480` |
| `0x2BD232` | `$EB:D232` | TRIALS_OF_MANA_PIECE | 193 | 450 |  |  | `0x0B1484` |
| `0x2BD2F3` | `$EB:D2F3` | TRIALS_OF_MANA_PIECE | 190 | 450 |  |  | `0x0B1488` |
| `0x2BD3B1` | `$EB:D3B1` | TRIALS_OF_MANA_PIECE | 384 | 898 |  |  | `0x0B148C` |
| `0x2BD531` | `$EB:D531` | TRIALS_OF_MANA_PIECE | 362 | 898 |  |  | `0x0B1490` |
| `0x2BD69B` | `$EB:D69B` | TRIALS_OF_MANA_PIECE | 330 | 898 |  |  | `0x0B1494` |
| `0x2BD7E5` | `$EB:D7E5` | TRIALS_OF_MANA_PIECE | 436 | 898 |  |  | `0x0B1498` |
| `0x2BD999` | `$EB:D999` | TRIALS_OF_MANA_PIECE | 84 | 450 |  |  | `0x0B149C` |
| `0x2BD9ED` | `$EB:D9ED` | TRIALS_OF_MANA_PIECE | 190 | 450 |  |  | `0x0B14A0` |
| `0x2BDAAB` | `$EB:DAAB` | TRIALS_OF_MANA_PIECE | 88 | 450 |  |  | `0x0B14A4` |
| `0x2BDB03` | `$EB:DB03` | TRIALS_OF_MANA_PIECE | 190 | 450 |  |  | `0x0B14A8` |
| `0x2BDBC1` | `$EB:DBC1` | TRIALS_OF_MANA_PIECE | 102 | 450 |  |  | `0x0B14AC` |
| `0x2BDC27` | `$EB:DC27` | TRIALS_OF_MANA_PIECE | 202 | 450 |  |  | `0x0B14B0` |
| `0x2BDCF1` | `$EB:DCF1` | TRIALS_OF_MANA_PIECE | 148 | 898 |  |  | `0x0B14B4` |
| `0x2BDD85` | `$EB:DD85` | TRIALS_OF_MANA_PIECE | 381 | 898 |  |  | `0x0B14B8` |
| `0x2BDF02` | `$EB:DF02` | TRIALS_OF_MANA_PIECE | 347 | 898 |  |  | `0x0B14BC` |
| `0x2BE05D` | `$EB:E05D` | TRIALS_OF_MANA_PIECE | 366 | 898 |  |  | `0x0B14C0`, `0x0B14C8` |
| `0x2BE1CB` | `$EB:E1CB` | TRIALS_OF_MANA_PIECE | 444 | 898 |  |  | `0x0B14C4` |
| `0x2BE387` | `$EB:E387` | TRIALS_OF_MANA_PIECE | 500 | 994 |  |  | `0x0B14CC` |
| `0x2BE57B` | `$EB:E57B` | TRIALS_OF_MANA_PIECE | 337 | 994 |  |  | `0x0B14D0` |
| `0x2BE6CC` | `$EB:E6CC` | TRIALS_OF_MANA_PIECE | 206 | 450 |  |  | `0x0B14D4` |
| `0x2BE79A` | `$EB:E79A` | TRIALS_OF_MANA_PIECE | 193 | 450 |  |  | `0x0B14D8` |
| `0x2BE85B` | `$EB:E85B` | TRIALS_OF_MANA_PIECE | 1377 | 5378 |  |  | `0x0B14DC` |
| `0x2BEDBC` | `$EB:EDBC` | TRIALS_OF_MANA_PIECE | 1852 | 5378 |  |  |  |
| `0x2BF4F8` | `$EB:F4F8` | TRIALS_OF_MANA_PIECE | 8 | 20 |  |  |  |
| `0x2BF500` | `$EB:F500` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2BF505` | `$EB:F505` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2BF509` | `$EB:F509` | TRIALS_OF_MANA_PIECE | 33 | 62 |  |  |  |
| `0x2BF52A` | `$EB:F52A` | TRIALS_OF_MANA_PIECE | 1315 | 4322 |  |  | `0x0B1518` |
| `0x2BFA4D` | `$EB:FA4D` | TRIALS_OF_MANA_PIECE | 1592 | 4322 |  |  | `0x0B151C` |
| `0x2C0085` | `$EC:0085` | TRIALS_OF_MANA_PIECE | 7 | 10 |  |  |  |
| `0x2C008C` | `$EC:008C` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2C0092` | `$EC:0092` | TRIALS_OF_MANA_PIECE | 134 | 482 |  |  | `0x0B152C` |
| `0x2C0118` | `$EC:0118` | TRIALS_OF_MANA_PIECE | 144 | 482 |  |  | `0x0B1530` |
| `0x2C01A8` | `$EC:01A8` | TRIALS_OF_MANA_PIECE | 114 | 482 |  |  | `0x0B1534` |
| `0x2C021A` | `$EC:021A` | TRIALS_OF_MANA_PIECE | 104 | 482 |  |  | `0x0B1538` |
| `0x2C0282` | `$EC:0282` | TRIALS_OF_MANA_PIECE | 92 | 514 |  |  | `0x0B153C` |
| `0x2C02DE` | `$EC:02DE` | TRIALS_OF_MANA_PIECE | 93 | 514 |  |  | `0x0B1540` |
| `0x2C033B` | `$EC:033B` | TRIALS_OF_MANA_PIECE | 109 | 642 |  |  | `0x0B1544` |
| `0x2C03A8` | `$EC:03A8` | TRIALS_OF_MANA_PIECE | 116 | 642 |  |  | `0x0B1548` |
| `0x2C041C` | `$EC:041C` | TRIALS_OF_MANA_PIECE | 347 | 2354 |  |  | `0x0B154C` |
| `0x2C0577` | `$EC:0577` | TRIALS_OF_MANA_PIECE | 433 | 2354 |  |  | `0x0B1550` |
| `0x2C0728` | `$EC:0728` | TRIALS_OF_MANA_PIECE | 120 | 482 |  |  | `0x0B1554` |
| `0x2C07A0` | `$EC:07A0` | TRIALS_OF_MANA_PIECE | 135 | 482 |  |  |  |
| `0x2C0827` | `$EC:0827` | TRIALS_OF_MANA_PIECE | 5 | 22 |  |  |  |
| `0x2C082C` | `$EC:082C` | TRIALS_OF_MANA_PIECE | 8 | 50 |  |  |  |
| `0x2C0834` | `$EC:0834` | TRIALS_OF_MANA_PIECE | 148 | 1802 |  |  |  |
| `0x2C08C8` | `$EC:08C8` | TRIALS_OF_MANA_PIECE | 7 | 42 |  |  |  |
| `0x2C08CF` | `$EC:08CF` | TRIALS_OF_MANA_PIECE | 131 | 482 |  |  | `0x0B1574` |
| `0x2C0952` | `$EC:0952` | TRIALS_OF_MANA_PIECE | 149 | 482 |  |  | `0x0B1578` |
| `0x2C09E7` | `$EC:09E7` | TRIALS_OF_MANA_PIECE | 141 | 546 |  |  | `0x0B157C` |
| `0x2C0A74` | `$EC:0A74` | TRIALS_OF_MANA_PIECE | 187 | 546 |  |  | `0x0B1580` |
| `0x2C0B2F` | `$EC:0B2F` | TRIALS_OF_MANA_PIECE | 124 | 546 |  |  | `0x0B1584` |
| `0x2C0BAB` | `$EC:0BAB` | TRIALS_OF_MANA_PIECE | 162 | 546 |  |  | `0x0B1588` |
| `0x2C0C4D` | `$EC:0C4D` | TRIALS_OF_MANA_PIECE | 111 | 514 |  |  | `0x0B158C` |
| `0x2C0CBC` | `$EC:0CBC` | TRIALS_OF_MANA_PIECE | 149 | 514 |  |  | `0x0B1590` |
| `0x2C0D51` | `$EC:0D51` | TRIALS_OF_MANA_PIECE | 267 | 1802 |  |  | `0x0B1594` |
| `0x2C0E5C` | `$EC:0E5C` | TRIALS_OF_MANA_PIECE | 345 | 1802 |  |  | `0x0B1598` |
| `0x2C0FB5` | `$EC:0FB5` | TRIALS_OF_MANA_PIECE | 72 | 200 |  |  |  |
| `0x2C0FFD` | `$EC:0FFD` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2C1008` | `$EC:1008` | TRIALS_OF_MANA_PIECE | 164 | 578 |  |  | `0x0B159C`, `0x0B15B0` |
| `0x2C10AC` | `$EC:10AC` | TRIALS_OF_MANA_PIECE | 169 | 578 |  |  | `0x0B15B4` |
| `0x2C1155` | `$EC:1155` | TRIALS_OF_MANA_PIECE | 439 | 1682 |  |  | `0x0B15B8` |
| `0x2C130C` | `$EC:130C` | TRIALS_OF_MANA_PIECE | 600 | 1682 |  |  | `0x0B15BC` |
| `0x2C1564` | `$EC:1564` | TRIALS_OF_MANA_PIECE | 2279 | 8194 |  |  | `0x0B1602` |
| `0x2C1E4B` | `$EC:1E4B` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2C1E59` | `$EC:1E59` | TRIALS_OF_MANA_PIECE | 35 | 62 |  |  |  |
| `0x2C1E7C` | `$EC:1E7C` | TRIALS_OF_MANA_PIECE | 2721 | 8194 |  |  | `0x0B160C` |
| `0x2C291D` | `$EC:291D` | TRIALS_OF_MANA_PIECE | 239 | 962 |  |  | `0x0B1616` |
| `0x2C2A0C` | `$EC:2A0C` | TRIALS_OF_MANA_PIECE | 289 | 962 |  |  | `0x0B161A` |
| `0x2C2B2D` | `$EC:2B2D` | TRIALS_OF_MANA_PIECE | 132 | 450 |  |  | `0x0B161E` |
| `0x2C2BB1` | `$EC:2BB1` | TRIALS_OF_MANA_PIECE | 182 | 450 |  |  | `0x0B1622` |
| `0x2C2C67` | `$EC:2C67` | TRIALS_OF_MANA_PIECE | 226 | 898 |  |  | `0x0B1626` |
| `0x2C2D49` | `$EC:2D49` | TRIALS_OF_MANA_PIECE | 321 | 898 |  |  | `0x0B1636` |
| `0x2C2E8A` | `$EC:2E8A` | TRIALS_OF_MANA_PIECE | 11 | 114 |  |  |  |
| `0x2C2E95` | `$EC:2E95` | TRIALS_OF_MANA_PIECE | 132 | 450 |  |  | `0x0B163A` |
| `0x2C2F19` | `$EC:2F19` | TRIALS_OF_MANA_PIECE | 176 | 450 |  |  | `0x0B163E` |
| `0x2C2FC9` | `$EC:2FC9` | TRIALS_OF_MANA_PIECE | 58 | 218 |  |  |  |
| `0x2C3003` | `$EC:3003` | TRIALS_OF_MANA_PIECE | 120 | 450 |  |  | `0x0B1650` |
| `0x2C307B` | `$EC:307B` | TRIALS_OF_MANA_PIECE | 149 | 450 |  |  | `0x0B1654` |
| `0x2C3110` | `$EC:3110` | TRIALS_OF_MANA_PIECE | 261 | 962 |  |  | `0x0B1658` |
| `0x2C3215` | `$EC:3215` | TRIALS_OF_MANA_PIECE | 339 | 962 |  |  | `0x0B165C` |
| `0x2C3368` | `$EC:3368` | TRIALS_OF_MANA_PIECE | 160 | 2048 |  |  |  |
| `0x2C3408` | `$EC:3408` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2C3419` | `$EC:3419` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2C3427` | `$EC:3427` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2C342C` | `$EC:342C` | TRIALS_OF_MANA_PIECE | 11 | 32 |  |  |  |
| `0x2C34C9` | `$EC:34C9` | TRIALS_OF_MANA_PIECE | 477 | 1562 |  |  | `0x0B1660` |
| `0x2C36A6` | `$EC:36A6` | TRIALS_OF_MANA_PIECE | 624 | 1562 |  |  |  |
| `0x2C3916` | `$EC:3916` | TRIALS_OF_MANA_PIECE | 36 | 66 |  |  |  |
| `0x2C393A` | `$EC:393A` | TRIALS_OF_MANA_PIECE | 27 | 50 |  |  |  |
| `0x2C3955` | `$EC:3955` | TRIALS_OF_MANA_PIECE | 513 | 1794 |  |  |  |
| `0x2C3B56` | `$EC:3B56` | TRIALS_OF_MANA_PIECE | 727 | 1794 |  |  |  |
| `0x2C3E2D` | `$EC:3E2D` | TRIALS_OF_MANA_PIECE | 227 | 898 |  |  | `0x0B177C` |
| `0x2C3F10` | `$EC:3F10` | TRIALS_OF_MANA_PIECE | 335 | 898 |  |  | `0x0B1780` |
| `0x2C405F` | `$EC:405F` | TRIALS_OF_MANA_PIECE | 227 | 794 |  |  | `0x0B1784` |
| `0x2C4142` | `$EC:4142` | TRIALS_OF_MANA_PIECE | 334 | 794 |  |  | `0x0B1788` |
| `0x2C4290` | `$EC:4290` | TRIALS_OF_MANA_PIECE | 834 | 2690 |  |  | `0x0B178C` |
| `0x2C45D2` | `$EC:45D2` | TRIALS_OF_MANA_PIECE | 1110 | 2690 |  |  |  |
| `0x2C4A28` | `$EC:4A28` | TRIALS_OF_MANA_PIECE | 229 | 1058 |  |  | `0x0B1852` |
| `0x2C4B0D` | `$EC:4B0D` | TRIALS_OF_MANA_PIECE | 363 | 1058 |  |  | `0x0B1856` |
| `0x2C4C78` | `$EC:4C78` | TRIALS_OF_MANA_PIECE | 356 | 866 |  |  |  |
| `0x2C4DDC` | `$EC:4DDC` | TRIALS_OF_MANA_PIECE | 283 | 866 |  |  |  |
| `0x2C4EF7` | `$EC:4EF7` | TRIALS_OF_MANA_PIECE | 11 | 30 |  |  |  |
| `0x2C4F02` | `$EC:4F02` | TRIALS_OF_MANA_PIECE | 9 | 18 |  |  |  |
| `0x2C4F0B` | `$EC:4F0B` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2C4F19` | `$EC:4F19` | TRIALS_OF_MANA_PIECE | 14 | 30 |  |  |  |
| `0x2C4F27` | `$EC:4F27` | TRIALS_OF_MANA_PIECE | 16 | 98 |  |  |  |
| `0x2C4F37` | `$EC:4F37` | TRIALS_OF_MANA_PIECE | 11 | 122 |  |  |  |
| `0x2C4F42` | `$EC:4F42` | TRIALS_OF_MANA_PIECE | 10 | 102 |  |  |  |
| `0x2C4F4C` | `$EC:4F4C` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2C4F54` | `$EC:4F54` | TRIALS_OF_MANA_PIECE | 10 | 20 |  |  |  |
| `0x2C4F5E` | `$EC:4F5E` | TRIALS_OF_MANA_PIECE | 14 | 20 |  |  |  |
| `0x2C4F6C` | `$EC:4F6C` | TRIALS_OF_MANA_PIECE | 11 | 34 |  |  |  |
| `0x2C4F86` | `$EC:4F86` | TRIALS_OF_MANA_PIECE | 18 | 30 |  |  |  |
| `0x2C4F98` | `$EC:4F98` | TRIALS_OF_MANA_PIECE | 20 | 34 |  |  |  |
| `0x2C4FAC` | `$EC:4FAC` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2C4FB4` | `$EC:4FB4` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2C4FB9` | `$EC:4FB9` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2C4FC1` | `$EC:4FC1` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2C4FC9` | `$EC:4FC9` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2C4FCC` | `$EC:4FCC` | TRIALS_OF_MANA_PIECE | 8 | 34 |  |  |  |
| `0x2C4FD4` | `$EC:4FD4` | TRIALS_OF_MANA_PIECE | 5 | 34 |  |  |  |
| `0x2C4FD9` | `$EC:4FD9` | TRIALS_OF_MANA_PIECE | 7 | 34 |  |  |  |
| `0x2C4FE0` | `$EC:4FE0` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2C4FF2` | `$EC:4FF2` | TRIALS_OF_MANA_PIECE | 14 | 34 |  |  |  |
| `0x2C5000` | `$EC:5000` | TRIALS_OF_MANA_PIECE | 530 | 1026 |  |  | `0x0B185A` |
| `0x2C5212` | `$EC:5212` | TRIALS_OF_MANA_PIECE | 344 | 770 |  |  | `0x0B1862` |
| `0x2C536A` | `$EC:536A` | TRIALS_OF_MANA_PIECE | 950 | 2178 |  |  | `0x0B186A` |
| `0x2C5720` | `$EC:5720` | TRIALS_OF_MANA_PIECE | 239 | 562 |  |  | `0x0B1872` |
| `0x2C580F` | `$EC:580F` | TRIALS_OF_MANA_PIECE | 12 | 18 |  |  |  |
| `0x2C581B` | `$EC:581B` | TRIALS_OF_MANA_PIECE | 1078 | 3362 |  |  | `0x0B1880` |
| `0x2C5C51` | `$EC:5C51` | TRIALS_OF_MANA_PIECE | 1490 | 3362 |  |  | `0x0B1884` |
| `0x2C6223` | `$EC:6223` | TRIALS_OF_MANA_PIECE | 185 | 450 |  |  | `0x0B1888` |
| `0x2C62DC` | `$EC:62DC` | TRIALS_OF_MANA_PIECE | 189 | 450 |  |  | `0x0B188C` |
| `0x2C6399` | `$EC:6399` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2C639E` | `$EC:639E` | TRIALS_OF_MANA_PIECE | 293 | 1090 |  |  | `0x0B18AA` |
| `0x2C64C3` | `$EC:64C3` | TRIALS_OF_MANA_PIECE | 334 | 1090 |  |  | `0x0B18AE` |
| `0x2C6611` | `$EC:6611` | TRIALS_OF_MANA_PIECE | 239 | 842 |  |  | `0x0B18B2` |
| `0x2C6700` | `$EC:6700` | TRIALS_OF_MANA_PIECE | 282 | 842 |  |  | `0x0B18B6` |
| `0x2C681A` | `$EC:681A` | TRIALS_OF_MANA_PIECE | 113 | 514 |  |  | `0x0B18BA` |
| `0x2C688B` | `$EC:688B` | TRIALS_OF_MANA_PIECE | 130 | 514 |  |  | `0x0B18BE` |
| `0x2C690D` | `$EC:690D` | TRIALS_OF_MANA_PIECE | 88 | 482 |  |  | `0x0B18C2` |
| `0x2C6965` | `$EC:6965` | TRIALS_OF_MANA_PIECE | 129 | 482 |  |  | `0x0B18C6` |
| `0x2C69E6` | `$EC:69E6` | TRIALS_OF_MANA_PIECE | 240 | 818 |  |  | `0x0B18CA` |
| `0x2C6AD6` | `$EC:6AD6` | TRIALS_OF_MANA_PIECE | 287 | 818 |  |  | `0x0B18CE` |
| `0x2C6BF5` | `$EC:6BF5` | TRIALS_OF_MANA_PIECE | 241 | 954 |  |  | `0x0B18D2` |
| `0x2C6CE6` | `$EC:6CE6` | TRIALS_OF_MANA_PIECE | 316 | 954 |  |  | `0x0B18D6` |
| `0x2C6E22` | `$EC:6E22` | TRIALS_OF_MANA_PIECE | 221 | 1046 |  |  | `0x0B18DA` |
| `0x2C6EFF` | `$EC:6EFF` | TRIALS_OF_MANA_PIECE | 256 | 1046 |  |  | `0x0B18DE` |
| `0x2C6FFF` | `$EC:6FFF` | TRIALS_OF_MANA_PIECE | 259 | 1180 |  |  | `0x0B18E2` |
| `0x2C7102` | `$EC:7102` | TRIALS_OF_MANA_PIECE | 306 | 1180 |  |  | `0x0B18E6` |
| `0x2C7234` | `$EC:7234` | TRIALS_OF_MANA_PIECE | 131 | 482 |  |  | `0x0B18EA` |
| `0x2C72B7` | `$EC:72B7` | TRIALS_OF_MANA_PIECE | 141 | 482 |  |  | `0x0B18EE` |
| `0x2C7344` | `$EC:7344` | TRIALS_OF_MANA_PIECE | 133 | 610 |  |  | `0x0B18F2` |
| `0x2C73C9` | `$EC:73C9` | TRIALS_OF_MANA_PIECE | 149 | 610 |  |  | `0x0B18F6` |
| `0x2C745E` | `$EC:745E` | TRIALS_OF_MANA_PIECE | 211 | 866 |  |  | `0x0B18FA` |
| `0x2C7531` | `$EC:7531` | TRIALS_OF_MANA_PIECE | 278 | 866 |  |  | `0x0B18FE` |
| `0x2C7647` | `$EC:7647` | TRIALS_OF_MANA_PIECE | 206 | 784 |  |  | `0x0B1902` |
| `0x2C7715` | `$EC:7715` | TRIALS_OF_MANA_PIECE | 242 | 784 |  |  | `0x0B1906` |
| `0x2C7807` | `$EC:7807` | TRIALS_OF_MANA_PIECE | 230 | 1042 |  |  | `0x0B190A` |
| `0x2C78ED` | `$EC:78ED` | TRIALS_OF_MANA_PIECE | 269 | 1042 |  |  | `0x0B190E` |
| `0x2C79FA` | `$EC:79FA` | TRIALS_OF_MANA_PIECE | 1638 | 3890 |  |  |  |
| `0x2C8060` | `$EC:8060` | TRIALS_OF_MANA_PIECE | 1098 | 3890 |  |  |  |
| `0x2C84AA` | `$EC:84AA` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2C84B5` | `$EC:84B5` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2C84C0` | `$EC:84C0` | TRIALS_OF_MANA_PIECE | 344 | 1460 |  |  | `0x0B1954` |
| `0x2C8618` | `$EC:8618` | TRIALS_OF_MANA_PIECE | 384 | 1460 |  |  | `0x0B1958` |
| `0x2C8798` | `$EC:8798` | TRIALS_OF_MANA_PIECE | 335 | 1502 |  |  |  |
| `0x2C88E7` | `$EC:88E7` | TRIALS_OF_MANA_PIECE | 400 | 1502 |  |  |  |
| `0x2C8A77` | `$EC:8A77` | TRIALS_OF_MANA_PIECE | 10 | 20 |  |  |  |
| `0x2C8A81` | `$EC:8A81` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2C8A89` | `$EC:8A89` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2C8A91` | `$EC:8A91` | TRIALS_OF_MANA_PIECE | 316 | 1124 |  |  |  |
| `0x2C8BCD` | `$EC:8BCD` | TRIALS_OF_MANA_PIECE | 364 | 1124 |  |  |  |
| `0x2C8D39` | `$EC:8D39` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2C8D41` | `$EC:8D41` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2C8D4C` | `$EC:8D4C` | TRIALS_OF_MANA_PIECE | 86 | 450 |  |  |  |
| `0x2C8DA2` | `$EC:8DA2` | TRIALS_OF_MANA_PIECE | 98 | 450 |  |  |  |
| `0x2C8E04` | `$EC:8E04` | TRIALS_OF_MANA_PIECE | 137 | 618 |  |  |  |
| `0x2C8E8D` | `$EC:8E8D` | TRIALS_OF_MANA_PIECE | 138 | 618 |  |  |  |
| `0x2C8F17` | `$EC:8F17` | TRIALS_OF_MANA_PIECE | 17 | 86 |  |  |  |
| `0x2C8F28` | `$EC:8F28` | TRIALS_OF_MANA_PIECE | 61 | 114 |  |  |  |
| `0x2C8F65` | `$EC:8F65` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2C8F6D` | `$EC:8F6D` | TRIALS_OF_MANA_PIECE | 8 | 30 |  |  |  |
| `0x2C8F75` | `$EC:8F75` | TRIALS_OF_MANA_PIECE | 109 | 514 |  |  |  |
| `0x2C8FE2` | `$EC:8FE2` | TRIALS_OF_MANA_PIECE | 132 | 514 |  |  |  |
| `0x2C9066` | `$EC:9066` | TRIALS_OF_MANA_PIECE | 328 | 1146 |  |  |  |
| `0x2C91AE` | `$EC:91AE` | TRIALS_OF_MANA_PIECE | 320 | 1146 |  |  |  |
| `0x2C92EE` | `$EC:92EE` | TRIALS_OF_MANA_PIECE | 287 | 802 |  |  | `0x0B1A38`, `0x0B1A68` |
| `0x2C940D` | `$EC:940D` | TRIALS_OF_MANA_PIECE | 289 | 802 |  |  | `0x0B1A48`, `0x0B1A78` |
| `0x2C952E` | `$EC:952E` | TRIALS_OF_MANA_PIECE | 27 | 382 |  |  |  |
| `0x2C9549` | `$EC:9549` | TRIALS_OF_MANA_PIECE | 9 | 16 |  |  |  |
| `0x2C9552` | `$EC:9552` | TRIALS_OF_MANA_PIECE | 293 | 1002 |  |  | `0x0B1A4C` |
| `0x2C9677` | `$EC:9677` | TRIALS_OF_MANA_PIECE | 299 | 1002 |  |  | `0x0B1A50` |
| `0x2C97A2` | `$EC:97A2` | TRIALS_OF_MANA_PIECE | 156 | 786 |  |  | `0x0B1A54` |
| `0x2C983E` | `$EC:983E` | TRIALS_OF_MANA_PIECE | 248 | 786 |  |  | `0x0B1A58` |
| `0x2C9936` | `$EC:9936` | TRIALS_OF_MANA_PIECE | 9 | 16 |  |  |  |
| `0x2C993F` | `$EC:993F` | TRIALS_OF_MANA_PIECE | 264 | 970 |  |  | `0x0B1A7C` |
| `0x2C9A47` | `$EC:9A47` | TRIALS_OF_MANA_PIECE | 21 | 274 |  |  |  |
| `0x2C9A5C` | `$EC:9A5C` | TRIALS_OF_MANA_PIECE | 32 | 282 |  |  |  |
| `0x2C9A7C` | `$EC:9A7C` | TRIALS_OF_MANA_PIECE | 270 | 970 |  |  | `0x0B1A8C` |
| `0x2C9B8A` | `$EC:9B8A` | TRIALS_OF_MANA_PIECE | 23 | 74 |  |  |  |
| `0x2C9BA1` | `$EC:9BA1` | TRIALS_OF_MANA_PIECE | 113 | 514 |  |  | `0x0B1A96` |
| `0x2C9C12` | `$EC:9C12` | TRIALS_OF_MANA_PIECE | 86 | 514 |  |  | `0x0B1A9A` |
| `0x2C9C68` | `$EC:9C68` | TRIALS_OF_MANA_PIECE | 174 | 706 |  |  | `0x0B1A9E` |
| `0x2C9D16` | `$EC:9D16` | TRIALS_OF_MANA_PIECE | 213 | 706 |  |  | `0x0B1AA2` |
| `0x2C9DEB` | `$EC:9DEB` | TRIALS_OF_MANA_PIECE | 163 | 642 |  |  |  |
| `0x2C9E8E` | `$EC:9E8E` | TRIALS_OF_MANA_PIECE | 201 | 642 |  |  |  |
| `0x2C9F57` | `$EC:9F57` | TRIALS_OF_MANA_PIECE | 273 | 1570 |  |  | `0x0B0E00` |
| `0x2CA068` | `$EC:A068` | TRIALS_OF_MANA_PIECE | 245 | 1570 |  |  |  |
| `0x2CA15D` | `$EC:A15D` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2CA163` | `$EC:A163` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2CA169` | `$EC:A169` | TRIALS_OF_MANA_PIECE | 154 | 514 |  |  |  |
| `0x2CA203` | `$EC:A203` | TRIALS_OF_MANA_PIECE | 153 | 514 |  |  |  |
| `0x2CA29C` | `$EC:A29C` | TRIALS_OF_MANA_PIECE | 111 | 450 |  |  | `0x0B1AD6` |
| `0x2CA30B` | `$EC:A30B` | TRIALS_OF_MANA_PIECE | 90 | 450 |  |  | `0x0B1ADA` |
| `0x2CA365` | `$EC:A365` | TRIALS_OF_MANA_PIECE | 181 | 838 |  |  |  |
| `0x2CA41A` | `$EC:A41A` | TRIALS_OF_MANA_PIECE | 296 | 838 |  |  |  |
| `0x2CA542` | `$EC:A542` | TRIALS_OF_MANA_PIECE | 102 | 478 |  |  | `0x0B1B18` |
| `0x2CA5A8` | `$EC:A5A8` | TRIALS_OF_MANA_PIECE | 135 | 478 |  |  | `0x0B1B1C` |
| `0x2CA62F` | `$EC:A62F` | TRIALS_OF_MANA_PIECE | 216 | 1352 |  |  | `0x0B1B20` |
| `0x2CA707` | `$EC:A707` | TRIALS_OF_MANA_PIECE | 343 | 1352 |  |  | `0x0B1B24` |
| `0x2CA85E` | `$EC:A85E` | TRIALS_OF_MANA_PIECE | 105 | 450 |  |  | `0x0B1B28` |
| `0x2CA8C7` | `$EC:A8C7` | TRIALS_OF_MANA_PIECE | 151 | 450 |  |  | `0x0B1B2C` |
| `0x2CA95E` | `$EC:A95E` | TRIALS_OF_MANA_PIECE | 152 | 938 |  |  |  |
| `0x2CA9F6` | `$EC:A9F6` | TRIALS_OF_MANA_PIECE | 235 | 938 |  |  |  |
| `0x2CAAE1` | `$EC:AAE1` | TRIALS_OF_MANA_PIECE | 251 | 898 |  |  |  |
| `0x2CABDC` | `$EC:ABDC` | TRIALS_OF_MANA_PIECE | 340 | 898 |  |  |  |
| `0x2CAD30` | `$EC:AD30` | TRIALS_OF_MANA_PIECE | 16 | 42 |  |  |  |
| `0x2CAD40` | `$EC:AD40` | TRIALS_OF_MANA_PIECE | 89 | 198 |  |  |  |
| `0x2CAD99` | `$EC:AD99` | TRIALS_OF_MANA_PIECE | 822 | 2050 |  |  | `0x0B1B52` |
| `0x2CB0CF` | `$EC:B0CF` | TRIALS_OF_MANA_PIECE | 708 | 2050 |  |  | `0x0B1B56` |
| `0x2CB393` | `$EC:B393` | TRIALS_OF_MANA_PIECE | 118 | 450 |  |  | `0x0B1B5A` |
| `0x2CB409` | `$EC:B409` | TRIALS_OF_MANA_PIECE | 162 | 450 |  |  | `0x0B1B5E` |
| `0x2CB4AB` | `$EC:B4AB` | TRIALS_OF_MANA_PIECE | 129 | 514 |  |  | `0x0B1B62` |
| `0x2CB52C` | `$EC:B52C` | TRIALS_OF_MANA_PIECE | 168 | 514 |  |  | `0x0B1B66` |
| `0x2CB5D4` | `$EC:B5D4` | TRIALS_OF_MANA_PIECE | 185 | 562 |  |  | `0x0B1B6A` |
| `0x2CB68D` | `$EC:B68D` | TRIALS_OF_MANA_PIECE | 201 | 562 |  |  | `0x0B1B6E` |
| `0x2CB756` | `$EC:B756` | TRIALS_OF_MANA_PIECE | 244 | 648 |  |  | `0x0B1B72` |
| `0x2CB84A` | `$EC:B84A` | TRIALS_OF_MANA_PIECE | 221 | 648 |  |  | `0x0B1B76` |
| `0x2CB927` | `$EC:B927` | TRIALS_OF_MANA_PIECE | 130 | 506 |  |  | `0x0B1B7A` |
| `0x2CB9A9` | `$EC:B9A9` | TRIALS_OF_MANA_PIECE | 147 | 506 |  |  | `0x0B1B7E` |
| `0x2CBA3C` | `$EC:BA3C` | TRIALS_OF_MANA_PIECE | 229 | 650 |  |  | `0x0B1B82` |
| `0x2CBB21` | `$EC:BB21` | TRIALS_OF_MANA_PIECE | 220 | 650 |  |  | `0x0B1B86` |
| `0x2CBBFD` | `$EC:BBFD` | TRIALS_OF_MANA_PIECE | 79 | 450 |  |  | `0x0B1B8A`, `0x0B2F80` |
| `0x2CBC4C` | `$EC:BC4C` | TRIALS_OF_MANA_PIECE | 140 | 450 |  |  | `0x0B1B8E`, `0x0B2F8A` |
| `0x2CBCD8` | `$EC:BCD8` | TRIALS_OF_MANA_PIECE | 1155 | 3954 |  |  | `0x0B1B92` |
| `0x2CC15B` | `$EC:C15B` | TRIALS_OF_MANA_PIECE | 1012 | 3954 |  |  | `0x0B1B96` |
| `0x2CC54F` | `$EC:C54F` | TRIALS_OF_MANA_PIECE | 189 | 1026 |  |  | `0x0B1B9A` |
| `0x2CC60C` | `$EC:C60C` | TRIALS_OF_MANA_PIECE | 200 | 1026 |  |  | `0x0B1B9E` |
| `0x2CC6D4` | `$EC:C6D4` | TRIALS_OF_MANA_PIECE | 965 | 2858 |  |  | `0x0B1BD4` |
| `0x2CCA99` | `$EC:CA99` | TRIALS_OF_MANA_PIECE | 912 | 2858 |  |  | `0x0B1BD8` |
| `0x2CCE29` | `$EC:CE29` | TRIALS_OF_MANA_PIECE | 138 | 482 |  |  | `0x0B1BDC` |
| `0x2CCEB3` | `$EC:CEB3` | TRIALS_OF_MANA_PIECE | 177 | 482 |  |  | `0x0B1BE0` |
| `0x2CCF64` | `$EC:CF64` | TRIALS_OF_MANA_PIECE | 143 | 450 |  |  | `0x0B1BE4` |
| `0x2CCFF3` | `$EC:CFF3` | TRIALS_OF_MANA_PIECE | 170 | 450 |  |  | `0x0B1BE8` |
| `0x2CD09D` | `$EC:D09D` | TRIALS_OF_MANA_PIECE | 88 | 482 |  |  | `0x0B1BEC` |
| `0x2CD0F5` | `$EC:D0F5` | TRIALS_OF_MANA_PIECE | 90 | 482 |  |  | `0x0B1BF0` |
| `0x2CD14F` | `$EC:D14F` | TRIALS_OF_MANA_PIECE | 214 | 642 |  |  | `0x0B1BF4` |
| `0x2CD225` | `$EC:D225` | TRIALS_OF_MANA_PIECE | 188 | 642 |  |  | `0x0B1BF8` |
| `0x2CD2E1` | `$EC:D2E1` | TRIALS_OF_MANA_PIECE | 214 | 642 |  |  | `0x0B1BFC` |
| `0x2CD3B7` | `$EC:D3B7` | TRIALS_OF_MANA_PIECE | 217 | 642 |  |  | `0x0B1C00` |
| `0x2CD490` | `$EC:D490` | TRIALS_OF_MANA_PIECE | 134 | 450 |  |  | `0x0B1C04` |
| `0x2CD516` | `$EC:D516` | TRIALS_OF_MANA_PIECE | 172 | 450 |  |  | `0x0B1C08` |
| `0x2CD5C2` | `$EC:D5C2` | TRIALS_OF_MANA_PIECE | 295 | 1014 |  |  | `0x0B1C0C` |
| `0x2CD6E9` | `$EC:D6E9` | TRIALS_OF_MANA_PIECE | 324 | 1014 |  |  | `0x0B1C10` |
| `0x2CD82D` | `$EC:D82D` | TRIALS_OF_MANA_PIECE | 122 | 450 |  |  | `0x0B1C24` |
| `0x2CD8A7` | `$EC:D8A7` | TRIALS_OF_MANA_PIECE | 142 | 450 |  |  | `0x0B1C28` |
| `0x2CD935` | `$EC:D935` | TRIALS_OF_MANA_PIECE | 298 | 1002 |  |  | `0x0B1C14` |
| `0x2CDA5F` | `$EC:DA5F` | TRIALS_OF_MANA_PIECE | 278 | 1002 |  |  | `0x0B1C18` |
| `0x2CDB75` | `$EC:DB75` | TRIALS_OF_MANA_PIECE | 145 | 450 |  |  | `0x0B1C1C` |
| `0x2CDC06` | `$EC:DC06` | TRIALS_OF_MANA_PIECE | 128 | 450 |  |  | `0x0B1C20` |
| `0x2CDC86` | `$EC:DC86` | TRIALS_OF_MANA_PIECE | 255 | 1010 |  |  | `0x0B1C2C` |
| `0x2CDD85` | `$EC:DD85` | TRIALS_OF_MANA_PIECE | 297 | 1010 |  |  |  |
| `0x2CDEAE` | `$EC:DEAE` | TRIALS_OF_MANA_PIECE | 51 | 86 |  |  |  |
| `0x2CDEE1` | `$EC:DEE1` | TRIALS_OF_MANA_PIECE | 51 | 86 |  |  |  |
| `0x2CDF14` | `$EC:DF14` | TRIALS_OF_MANA_PIECE | 171 | 898 |  |  | `0x0B1C4C` |
| `0x2CDFBF` | `$EC:DFBF` | TRIALS_OF_MANA_PIECE | 247 | 898 |  |  | `0x0B1C50` |
| `0x2CE0B6` | `$EC:E0B6` | TRIALS_OF_MANA_PIECE | 159 | 706 |  |  | `0x0B1C54` |
| `0x2CE155` | `$EC:E155` | TRIALS_OF_MANA_PIECE | 253 | 706 |  |  | `0x0B1C58` |
| `0x2CE252` | `$EC:E252` | TRIALS_OF_MANA_PIECE | 100 | 450 |  |  |  |
| `0x2CE2B6` | `$EC:E2B6` | TRIALS_OF_MANA_PIECE | 133 | 450 |  |  |  |
| `0x2CE33B` | `$EC:E33B` | TRIALS_OF_MANA_PIECE | 252 | 1090 |  |  |  |
| `0x2CE437` | `$EC:E437` | TRIALS_OF_MANA_PIECE | 362 | 1090 |  |  |  |
| `0x2CE5A1` | `$EC:E5A1` | TRIALS_OF_MANA_PIECE | 165 | 872 |  |  | `0x0B1C98` |
| `0x2CE646` | `$EC:E646` | TRIALS_OF_MANA_PIECE | 248 | 872 |  |  | `0x0B1C9C` |
| `0x2CE73E` | `$EC:E73E` | TRIALS_OF_MANA_PIECE | 97 | 514 |  |  | `0x0B1CA0` |
| `0x2CE79F` | `$EC:E79F` | TRIALS_OF_MANA_PIECE | 131 | 514 |  |  | `0x0B1CA4` |
| `0x2CE822` | `$EC:E822` | TRIALS_OF_MANA_PIECE | 104 | 450 |  |  | `0x0B1CA8` |
| `0x2CE88A` | `$EC:E88A` | TRIALS_OF_MANA_PIECE | 98 | 450 |  |  | `0x0B1CAC` |
| `0x2CE8EC` | `$EC:E8EC` | TRIALS_OF_MANA_PIECE | 90 | 642 |  |  |  |
| `0x2CE946` | `$EC:E946` | TRIALS_OF_MANA_PIECE | 154 | 642 |  |  |  |
| `0x2CE9E0` | `$EC:E9E0` | TRIALS_OF_MANA_PIECE | 190 | 738 |  |  |  |
| `0x2CEA9E` | `$EC:EA9E` | TRIALS_OF_MANA_PIECE | 281 | 738 |  |  |  |
| `0x2CEBB7` | `$EC:EBB7` | TRIALS_OF_MANA_PIECE | 262 | 962 |  |  |  |
| `0x2CECBD` | `$EC:ECBD` | TRIALS_OF_MANA_PIECE | 10 | 26 |  |  |  |
| `0x2CECC7` | `$EC:ECC7` | TRIALS_OF_MANA_PIECE | 254 | 962 |  |  |  |
| `0x2CEDC5` | `$EC:EDC5` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2CEDCA` | `$EC:EDCA` | TRIALS_OF_MANA_PIECE | 855 | 3474 |  |  | `0x0B1CE6` |
| `0x2CF121` | `$EC:F121` | TRIALS_OF_MANA_PIECE | 1171 | 3474 |  |  | `0x0B1CEA` |
| `0x2CF5B4` | `$EC:F5B4` | TRIALS_OF_MANA_PIECE | 234 | 1010 |  |  | `0x0B1CEE` |
| `0x2CF69E` | `$EC:F69E` | TRIALS_OF_MANA_PIECE | 278 | 1010 |  |  | `0x0B1CF2` |
| `0x2CF7B4` | `$EC:F7B4` | TRIALS_OF_MANA_PIECE | 235 | 1010 |  |  | `0x0B1CF6` |
| `0x2CF89F` | `$EC:F89F` | TRIALS_OF_MANA_PIECE | 353 | 1010 |  |  | `0x0B1CFA` |
| `0x2CFA00` | `$EC:FA00` | TRIALS_OF_MANA_PIECE | 485 | 1802 |  |  | `0x0B1CFE` |
| `0x2CFBE5` | `$EC:FBE5` | TRIALS_OF_MANA_PIECE | 653 | 1802 |  |  | `0x0B1D02` |
| `0x2CFE72` | `$EC:FE72` | TRIALS_OF_MANA_PIECE | 321 | 1452 |  |  | `0x0B1D06` |
| `0x2CFFB3` | `$EC:FFB3` | TRIALS_OF_MANA_PIECE | 462 | 1452 |  |  | `0x0B1D0A` |
| `0x2D0181` | `$ED:0181` | TRIALS_OF_MANA_PIECE | 85 | 590 |  |  | `0x0B1D14` |
| `0x2D01D6` | `$ED:01D6` | TRIALS_OF_MANA_PIECE | 155 | 590 |  |  | `0x0B1D18` |
| `0x2D0271` | `$ED:0271` | TRIALS_OF_MANA_PIECE | 129 | 706 |  |  | `0x0B1D1C` |
| `0x2D02F2` | `$ED:02F2` | TRIALS_OF_MANA_PIECE | 196 | 706 |  |  | `0x0B1D20` |
| `0x2D03B6` | `$ED:03B6` | TRIALS_OF_MANA_PIECE | 21 | 62 |  |  |  |
| `0x2D03CB` | `$ED:03CB` | TRIALS_OF_MANA_PIECE | 34 | 62 |  |  |  |
| `0x2D04B6` | `$ED:04B6` | TRIALS_OF_MANA_PIECE | 119 | 450 |  |  | `0x0B1D46` |
| `0x2D052D` | `$ED:052D` | TRIALS_OF_MANA_PIECE | 127 | 450 |  |  | `0x0B1D4A` |
| `0x2D05AC` | `$ED:05AC` | TRIALS_OF_MANA_PIECE | 66 | 450 |  |  | `0x0B1D4E` |
| `0x2D05EE` | `$ED:05EE` | TRIALS_OF_MANA_PIECE | 60 | 450 |  |  | `0x0B1D52` |
| `0x2D062A` | `$ED:062A` | TRIALS_OF_MANA_PIECE | 90 | 450 |  |  | `0x0B1D56` |
| `0x2D0684` | `$ED:0684` | TRIALS_OF_MANA_PIECE | 90 | 450 |  |  | `0x0B1D5A` |
| `0x2D06DE` | `$ED:06DE` | TRIALS_OF_MANA_PIECE | 204 | 866 |  |  | `0x0B1D66` |
| `0x2D07AA` | `$ED:07AA` | TRIALS_OF_MANA_PIECE | 266 | 866 |  |  | `0x0B1D6A` |
| `0x2D08B4` | `$ED:08B4` | TRIALS_OF_MANA_PIECE | 163 | 674 |  |  | `0x0B1D6E` |
| `0x2D0957` | `$ED:0957` | TRIALS_OF_MANA_PIECE | 223 | 674 |  |  | `0x0B1D72` |
| `0x2D0A36` | `$ED:0A36` | TRIALS_OF_MANA_PIECE | 374 | 2606 |  |  | `0x0B1D76` |
| `0x2D0BAC` | `$ED:0BAC` | TRIALS_OF_MANA_PIECE | 428 | 2606 |  |  | `0x0B1D7A` |
| `0x2D0D58` | `$ED:0D58` | TRIALS_OF_MANA_PIECE | 139 | 682 |  |  | `0x0B1D86`, `0x0B1D7E` |
| `0x2D0DE3` | `$ED:0DE3` | TRIALS_OF_MANA_PIECE | 215 | 682 |  |  | `0x0B1D82`, `0x0B1D90` |
| `0x2D0EBA` | `$ED:0EBA` | TRIALS_OF_MANA_PIECE | 82 | 362 |  |  |  |
| `0x2D0F0C` | `$ED:0F0C` | TRIALS_OF_MANA_PIECE | 25 | 74 |  |  |  |
| `0x2D0F25` | `$ED:0F25` | TRIALS_OF_MANA_PIECE | 166 | 722 |  |  | `0x0B1D9A` |
| `0x2D0FCB` | `$ED:0FCB` | TRIALS_OF_MANA_PIECE | 198 | 722 |  |  | `0x0B1D9E` |
| `0x2D1091` | `$ED:1091` | TRIALS_OF_MANA_PIECE | 140 | 722 |  |  | `0x0B1DA2` |
| `0x2D111D` | `$ED:111D` | TRIALS_OF_MANA_PIECE | 194 | 722 |  |  | `0x0B1DA6` |
| `0x2D11DF` | `$ED:11DF` | TRIALS_OF_MANA_PIECE | 416 | 1682 |  |  | `0x0B1DAA` |
| `0x2D137F` | `$ED:137F` | TRIALS_OF_MANA_PIECE | 491 | 1682 |  |  | `0x0B1DAE` |
| `0x2D156A` | `$ED:156A` | TRIALS_OF_MANA_PIECE | 119 | 546 |  |  | `0x0B1DB2` |
| `0x2D15E1` | `$ED:15E1` | TRIALS_OF_MANA_PIECE | 138 | 546 |  |  | `0x0B1DB6` |
| `0x2D166B` | `$ED:166B` | TRIALS_OF_MANA_PIECE | 146 | 716 |  |  | `0x0B1DBA` |
| `0x2D16FD` | `$ED:16FD` | TRIALS_OF_MANA_PIECE | 251 | 716 |  |  | `0x0B1DBE` |
| `0x2D17F8` | `$ED:17F8` | TRIALS_OF_MANA_PIECE | 199 | 716 |  |  | `0x0B1DC2` |
| `0x2D18BF` | `$ED:18BF` | TRIALS_OF_MANA_PIECE | 182 | 716 |  |  | `0x0B1DC6` |
| `0x2D1975` | `$ED:1975` | TRIALS_OF_MANA_PIECE | 156 | 962 |  |  | `0x0B1DCA` |
| `0x2D1A11` | `$ED:1A11` | TRIALS_OF_MANA_PIECE | 220 | 962 |  |  | `0x0B1DCE` |
| `0x2D1AED` | `$ED:1AED` | TRIALS_OF_MANA_PIECE | 178 | 962 |  |  | `0x0B1DD2` |
| `0x2D1B9F` | `$ED:1B9F` | TRIALS_OF_MANA_PIECE | 243 | 962 |  |  | `0x0B1DD6` |
| `0x2D1C92` | `$ED:1C92` | TRIALS_OF_MANA_PIECE | 165 | 786 |  |  | `0x0B1DDA` |
| `0x2D1D37` | `$ED:1D37` | TRIALS_OF_MANA_PIECE | 149 | 786 |  |  | `0x0B1DDE` |
| `0x2D1DCC` | `$ED:1DCC` | TRIALS_OF_MANA_PIECE | 108 | 546 |  |  | `0x0B1DE2` |
| `0x2D1E38` | `$ED:1E38` | TRIALS_OF_MANA_PIECE | 133 | 546 |  |  | `0x0B1DE6` |
| `0x2D1EBD` | `$ED:1EBD` | TRIALS_OF_MANA_PIECE | 110 | 546 |  |  | `0x0B1DEA` |
| `0x2D1F2B` | `$ED:1F2B` | TRIALS_OF_MANA_PIECE | 154 | 546 |  |  | `0x0B1DEE` |
| `0x2D1FC5` | `$ED:1FC5` | TRIALS_OF_MANA_PIECE | 331 | 1354 |  |  | `0x0B1DF2` |
| `0x2D2110` | `$ED:2110` | TRIALS_OF_MANA_PIECE | 360 | 1354 |  |  |  |
| `0x2D2278` | `$ED:2278` | TRIALS_OF_MANA_PIECE | 53 | 86 |  |  |  |
| `0x2D22AD` | `$ED:22AD` | TRIALS_OF_MANA_PIECE | 5 | 18 |  |  |  |
| `0x2D22B2` | `$ED:22B2` | TRIALS_OF_MANA_PIECE | 107 | 514 |  |  | `0x0B1E06` |
| `0x2D231D` | `$ED:231D` | TRIALS_OF_MANA_PIECE | 146 | 514 |  |  | `0x0B1E0A` |
| `0x2D23AF` | `$ED:23AF` | TRIALS_OF_MANA_PIECE | 120 | 514 |  |  |  |
| `0x2D2427` | `$ED:2427` | TRIALS_OF_MANA_PIECE | 139 | 514 |  |  | `0x0B1E12` |
| `0x2D24B2` | `$ED:24B2` | TRIALS_OF_MANA_PIECE | 118 | 514 |  |  | `0x0B1E16` |
| `0x2D2528` | `$ED:2528` | TRIALS_OF_MANA_PIECE | 137 | 514 |  |  |  |
| `0x2D25B1` | `$ED:25B1` | TRIALS_OF_MANA_PIECE | 233 | 1090 |  |  | `0x0B1E1E` |
| `0x2D269A` | `$ED:269A` | TRIALS_OF_MANA_PIECE | 262 | 1090 |  |  | `0x0B1E22` |
| `0x2D27A0` | `$ED:27A0` | TRIALS_OF_MANA_PIECE | 120 | 546 |  |  |  |
| `0x2D2818` | `$ED:2818` | TRIALS_OF_MANA_PIECE | 144 | 546 |  |  | `0x0B1E2A` |
| `0x2D2DBA` | `$ED:2DBA` | TRIALS_OF_MANA_PIECE | 655 | 1122 |  |  | `0x0B394C` |
| `0x2D3049` | `$ED:3049` | TRIALS_OF_MANA_PIECE | 12 | 20 |  |  |  |
| `0x2D3146` | `$ED:3146` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2D3153` | `$ED:3153` | TRIALS_OF_MANA_PIECE | 20 | 34 |  |  |  |
| `0x2D3167` | `$ED:3167` | TRIALS_OF_MANA_PIECE | 26 | 26 |  |  |  |
| `0x2D3181` | `$ED:3181` | TRIALS_OF_MANA_PIECE | 25 | 34 |  |  |  |
| `0x2D319A` | `$ED:319A` | TRIALS_OF_MANA_PIECE | 252 | 994 |  |  | `0x0B1ADE` |
| `0x2D3296` | `$ED:3296` | TRIALS_OF_MANA_PIECE | 323 | 994 |  |  | `0x0B1AE2` |
| `0x2D33D9` | `$ED:33D9` | TRIALS_OF_MANA_PIECE | 151 | 482 |  |  | `0x0B1AE6` |
| `0x2D3470` | `$ED:3470` | TRIALS_OF_MANA_PIECE | 172 | 482 |  |  | `0x0B1AEA` |
| `0x2D351C` | `$ED:351C` | TRIALS_OF_MANA_PIECE | 150 | 482 |  |  | `0x0B1AF4` |
| `0x2D35B2` | `$ED:35B2` | TRIALS_OF_MANA_PIECE | 140 | 482 |  |  | `0x0B1AF8` |
| `0x2D363E` | `$ED:363E` | TRIALS_OF_MANA_PIECE | 174 | 514 |  |  | `0x0B1AFC` |
| `0x2D36EC` | `$ED:36EC` | TRIALS_OF_MANA_PIECE | 177 | 514 |  |  | `0x0B1B00` |
| `0x2D379D` | `$ED:379D` | TRIALS_OF_MANA_PIECE | 606 | 2562 |  |  | `0x0B1E36` |
| `0x2D39FB` | `$ED:39FB` | TRIALS_OF_MANA_PIECE | 1043 | 2562 |  |  | `0x0B1E3A` |
| `0x2D3E0E` | `$ED:3E0E` | TRIALS_OF_MANA_PIECE | 177 | 1538 |  |  | `0x0B1E42` |
| `0x2D3EBF` | `$ED:3EBF` | TRIALS_OF_MANA_PIECE | 90 | 450 |  |  | `0x0B1E46` |
| `0x2D3F19` | `$ED:3F19` | TRIALS_OF_MANA_PIECE | 134 | 450 |  |  | `0x0B1E4A` |
| `0x2D3F9F` | `$ED:3F9F` | TRIALS_OF_MANA_PIECE | 93 | 450 |  |  | `0x0B1E4E` |
| `0x2D3FFC` | `$ED:3FFC` | TRIALS_OF_MANA_PIECE | 134 | 450 |  |  | `0x0B1E52` |
| `0x2D4082` | `$ED:4082` | TRIALS_OF_MANA_PIECE | 89 | 450 |  |  | `0x0B1E56` |
| `0x2D40DB` | `$ED:40DB` | TRIALS_OF_MANA_PIECE | 128 | 450 |  |  | `0x0B1E5A` |
| `0x2D415B` | `$ED:415B` | TRIALS_OF_MANA_PIECE | 89 | 450 |  |  | `0x0B1E5E` |
| `0x2D41B4` | `$ED:41B4` | TRIALS_OF_MANA_PIECE | 125 | 450 |  |  | `0x0B1E62` |
| `0x2D4231` | `$ED:4231` | TRIALS_OF_MANA_PIECE | 85 | 450 |  |  | `0x0B1E66` |
| `0x2D4286` | `$ED:4286` | TRIALS_OF_MANA_PIECE | 130 | 450 |  |  | `0x0B1E6A` |
| `0x2D4308` | `$ED:4308` | TRIALS_OF_MANA_PIECE | 115 | 450 |  |  | `0x0B1E6E` |
| `0x2D437B` | `$ED:437B` | TRIALS_OF_MANA_PIECE | 150 | 450 |  |  | `0x0B1E72` |
| `0x2D4411` | `$ED:4411` | TRIALS_OF_MANA_PIECE | 106 | 450 |  |  | `0x0B1E76` |
| `0x2D447B` | `$ED:447B` | TRIALS_OF_MANA_PIECE | 149 | 450 |  |  | `0x0B1E7A` |
| `0x2D4510` | `$ED:4510` | TRIALS_OF_MANA_PIECE | 174 | 642 |  |  | `0x0B1E7E` |
| `0x2D45BE` | `$ED:45BE` | TRIALS_OF_MANA_PIECE | 270 | 642 |  |  | `0x0B1E82` |
| `0x2D46CC` | `$ED:46CC` | TRIALS_OF_MANA_PIECE | 243 | 674 |  |  | `0x0B1E86` |
| `0x2D47BF` | `$ED:47BF` | TRIALS_OF_MANA_PIECE | 198 | 674 |  |  | `0x0B1E8A` |
| `0x2D4885` | `$ED:4885` | TRIALS_OF_MANA_PIECE | 136 | 450 |  |  | `0x0B1E8E`, `0x0B1EB8` |
| `0x2D490D` | `$ED:490D` | TRIALS_OF_MANA_PIECE | 208 | 450 |  |  | `0x0B1E98`, `0x0B1EBC` |
| `0x2D49DD` | `$ED:49DD` | TRIALS_OF_MANA_PIECE | 415 | 898 |  |  | `0x0B1EA8`, `0x0B1EC0` |
| `0x2D4B7C` | `$ED:4B7C` | TRIALS_OF_MANA_PIECE | 349 | 898 |  |  | `0x0B1EAC`, `0x0B1ECA` |
| `0x2D4CD9` | `$ED:4CD9` | TRIALS_OF_MANA_PIECE | 188 | 450 |  |  | `0x0B1EB0`, `0x0B1EDA` |
| `0x2D4D95` | `$ED:4D95` | TRIALS_OF_MANA_PIECE | 188 | 450 |  |  | `0x0B1EB4`, `0x0B1EDE` |
| `0x2D4E51` | `$ED:4E51` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2D4E5C` | `$ED:4E5C` | TRIALS_OF_MANA_PIECE | 12 | 20 |  |  |  |
| `0x2D4E68` | `$ED:4E68` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2D4E70` | `$ED:4E70` | TRIALS_OF_MANA_PIECE | 52 | 86 |  |  |  |
| `0x2D4EA4` | `$ED:4EA4` | TRIALS_OF_MANA_PIECE | 36 | 72 |  |  |  |
| `0x2D4EC8` | `$ED:4EC8` | TRIALS_OF_MANA_PIECE | 13 | 18 |  |  |  |
| `0x2D4ED5` | `$ED:4ED5` | TRIALS_OF_MANA_PIECE | 150 | 450 |  |  | `0x0B1EE2` |
| `0x2D4F6B` | `$ED:4F6B` | TRIALS_OF_MANA_PIECE | 201 | 450 |  |  | `0x0B1EE6` |
| `0x2D5034` | `$ED:5034` | TRIALS_OF_MANA_PIECE | 256 | 642 |  |  | `0x0B1EEA` |
| `0x2D5134` | `$ED:5134` | TRIALS_OF_MANA_PIECE | 300 | 642 |  |  | `0x0B1EEE` |
| `0x2D5260` | `$ED:5260` | TRIALS_OF_MANA_PIECE | 274 | 770 |  |  | `0x0B1EF2`, `0x0B1F1C` |
| `0x2D5372` | `$ED:5372` | TRIALS_OF_MANA_PIECE | 317 | 770 |  |  | `0x0B1EF6`, `0x0B1F2C` |
| `0x2D54AF` | `$ED:54AF` | TRIALS_OF_MANA_PIECE | 209 | 866 |  |  | `0x0B1EFA` |
| `0x2D5580` | `$ED:5580` | TRIALS_OF_MANA_PIECE | 397 | 866 |  |  | `0x0B1EFE` |
| `0x2D570D` | `$ED:570D` | TRIALS_OF_MANA_PIECE | 264 | 1026 |  |  | `0x0B1F02` |
| `0x2D5815` | `$ED:5815` | TRIALS_OF_MANA_PIECE | 472 | 1026 |  |  | `0x0B1F06` |
| `0x2D59ED` | `$ED:59ED` | TRIALS_OF_MANA_PIECE | 13 | 30 |  |  |  |
| `0x2D59FA` | `$ED:59FA` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2D5A04` | `$ED:5A04` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2D5A0A` | `$ED:5A0A` | TRIALS_OF_MANA_PIECE | 20 | 98 |  |  |  |
| `0x2D5A1E` | `$ED:5A1E` | TRIALS_OF_MANA_PIECE | 42 | 82 |  |  |  |
| `0x2D5A48` | `$ED:5A48` | TRIALS_OF_MANA_PIECE | 57 | 178 |  |  |  |
| `0x2D5A81` | `$ED:5A81` | TRIALS_OF_MANA_PIECE | 90 | 178 |  |  |  |
| `0x2D5ADB` | `$ED:5ADB` | TRIALS_OF_MANA_PIECE | 361 | 1090 |  |  | `0x0B1F3C` |
| `0x2D5C44` | `$ED:5C44` | TRIALS_OF_MANA_PIECE | 497 | 1090 |  |  | `0x0B1F40` |
| `0x2D5E35` | `$ED:5E35` | TRIALS_OF_MANA_PIECE | 160 | 578 |  |  | `0x0B1F44` |
| `0x2D5ED5` | `$ED:5ED5` | TRIALS_OF_MANA_PIECE | 275 | 578 |  |  | `0x0B1F48` |
| `0x2D5FE8` | `$ED:5FE8` | TRIALS_OF_MANA_PIECE | 119 | 514 |  |  | `0x0B1F4C` |
| `0x2D605F` | `$ED:605F` | TRIALS_OF_MANA_PIECE | 254 | 514 |  |  | `0x0B1F50` |
| `0x2D615D` | `$ED:615D` | TRIALS_OF_MANA_PIECE | 151 | 450 |  |  | `0x0B1F54`, `0x0B1F9C` |
| `0x2D61F4` | `$ED:61F4` | TRIALS_OF_MANA_PIECE | 197 | 450 |  |  | `0x0B1F58`, `0x0B1FAC` |
| `0x2D62B9` | `$ED:62B9` | TRIALS_OF_MANA_PIECE | 473 | 1250 |  |  | `0x0B1F5C` |
| `0x2D6492` | `$ED:6492` | TRIALS_OF_MANA_PIECE | 531 | 1250 |  |  | `0x0B1F60` |
| `0x2D66A5` | `$ED:66A5` | TRIALS_OF_MANA_PIECE | 279 | 898 |  |  | `0x0B1F64` |
| `0x2D67BC` | `$ED:67BC` | TRIALS_OF_MANA_PIECE | 440 | 898 |  |  |  |
| `0x2D6974` | `$ED:6974` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2D698E` | `$ED:698E` | TRIALS_OF_MANA_PIECE | 30 | 50 |  |  |  |
| `0x2D69AC` | `$ED:69AC` | TRIALS_OF_MANA_PIECE | 264 | 770 |  |  | `0x0B1F8C` |
| `0x2D6AB4` | `$ED:6AB4` | TRIALS_OF_MANA_PIECE | 379 | 770 |  |  | `0x0B1F90` |
| `0x2D6C2F` | `$ED:6C2F` | TRIALS_OF_MANA_PIECE | 134 | 450 |  |  | `0x0B1F94`, `0x0B1FBC` |
| `0x2D6CB5` | `$ED:6CB5` | TRIALS_OF_MANA_PIECE | 183 | 450 |  |  | `0x0B1F98` |
| `0x2D6D6C` | `$ED:6D6C` | TRIALS_OF_MANA_PIECE | 419 | 1010 |  |  | `0x0B1FF4` |
| `0x2D6F0F` | `$ED:6F0F` | TRIALS_OF_MANA_PIECE | 410 | 1010 |  |  | `0x0B1FF8` |
| `0x2D70A9` | `$ED:70A9` | TRIALS_OF_MANA_PIECE | 28 | 56 |  |  |  |
| `0x2D70C5` | `$ED:70C5` | TRIALS_OF_MANA_PIECE | 30 | 56 |  |  |  |
| `0x2D70E3` | `$ED:70E3` | TRIALS_OF_MANA_PIECE | 18 | 62 |  |  |  |
| `0x2D70F5` | `$ED:70F5` | TRIALS_OF_MANA_PIECE | 32 | 62 |  |  |  |
| `0x2D7115` | `$ED:7115` | TRIALS_OF_MANA_PIECE | 30 | 58 |  |  |  |
| `0x2D7133` | `$ED:7133` | TRIALS_OF_MANA_PIECE | 31 | 58 |  |  |  |
| `0x2D7152` | `$ED:7152` | TRIALS_OF_MANA_PIECE | 23 | 44 |  |  |  |
| `0x2D7169` | `$ED:7169` | TRIALS_OF_MANA_PIECE | 20 | 44 |  |  |  |
| `0x2D717D` | `$ED:717D` | TRIALS_OF_MANA_PIECE | 30 | 62 |  |  |  |
| `0x2D719B` | `$ED:719B` | TRIALS_OF_MANA_PIECE | 28 | 62 |  |  |  |
| `0x2D71B7` | `$ED:71B7` | TRIALS_OF_MANA_PIECE | 29 | 62 |  |  |  |
| `0x2D71D4` | `$ED:71D4` | TRIALS_OF_MANA_PIECE | 29 | 62 |  |  |  |
| `0x2D71F1` | `$ED:71F1` | TRIALS_OF_MANA_PIECE | 37 | 72 |  |  |  |
| `0x2D7216` | `$ED:7216` | TRIALS_OF_MANA_PIECE | 39 | 72 |  |  |  |
| `0x2D723D` | `$ED:723D` | TRIALS_OF_MANA_PIECE | 408 | 1026 |  |  | `0x0B194C` |
| `0x2D73D5` | `$ED:73D5` | TRIALS_OF_MANA_PIECE | 252 | 1026 |  |  | `0x0B1950` |
| `0x2D74D1` | `$ED:74D1` | TRIALS_OF_MANA_PIECE | 318 | 1282 |  |  | `0x0B1FFC` |
| `0x2D760F` | `$ED:760F` | TRIALS_OF_MANA_PIECE | 341 | 1282 |  |  | `0x0B2000` |
| `0x2D7764` | `$ED:7764` | TRIALS_OF_MANA_PIECE | 255 | 1058 |  |  | `0x0B2004` |
| `0x2D7863` | `$ED:7863` | TRIALS_OF_MANA_PIECE | 302 | 1058 |  |  | `0x0B2008` |
| `0x2D7991` | `$ED:7991` | TRIALS_OF_MANA_PIECE | 140 | 618 |  |  | `0x0B200C` |
| `0x2D7A1D` | `$ED:7A1D` | TRIALS_OF_MANA_PIECE | 169 | 618 |  |  | `0x0B2010` |
| `0x2D7AC6` | `$ED:7AC6` | TRIALS_OF_MANA_PIECE | 138 | 514 |  |  | `0x0B2014` |
| `0x2D7B50` | `$ED:7B50` | TRIALS_OF_MANA_PIECE | 203 | 514 |  |  | `0x0B2018` |
| `0x2D7C1B` | `$ED:7C1B` | TRIALS_OF_MANA_PIECE | 195 | 922 |  |  | `0x0B201C` |
| `0x2D7CDE` | `$ED:7CDE` | TRIALS_OF_MANA_PIECE | 206 | 922 |  |  | `0x0B2020` |
| `0x2D7DAC` | `$ED:7DAC` | TRIALS_OF_MANA_PIECE | 136 | 514 |  |  | `0x0B2024`, `0x0B202C` |
| `0x2D7E34` | `$ED:7E34` | TRIALS_OF_MANA_PIECE | 188 | 514 |  |  | `0x0B2028`, `0x0B203C` |
| `0x2D7EF0` | `$ED:7EF0` | TRIALS_OF_MANA_PIECE | 334 | 1674 |  |  | `0x0B2040` |
| `0x2D803E` | `$ED:803E` | TRIALS_OF_MANA_PIECE | 354 | 1674 |  |  | `0x0B204A` |
| `0x2D81A0` | `$ED:81A0` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2D81A4` | `$ED:81A4` | TRIALS_OF_MANA_PIECE | 124 | 514 |  |  | `0x0B204E` |
| `0x2D8220` | `$ED:8220` | TRIALS_OF_MANA_PIECE | 128 | 514 |  |  | `0x0B2052` |
| `0x2D82A0` | `$ED:82A0` | TRIALS_OF_MANA_PIECE | 163 | 866 |  |  | `0x0B2056` |
| `0x2D8343` | `$ED:8343` | TRIALS_OF_MANA_PIECE | 284 | 866 |  |  | `0x0B205A` |
| `0x2D845F` | `$ED:845F` | TRIALS_OF_MANA_PIECE | 167 | 514 |  |  | `0x0B2086`, `0x0B205E` |
| `0x2D8506` | `$ED:8506` | TRIALS_OF_MANA_PIECE | 151 | 514 |  |  | `0x0B2062` |
| `0x2D859D` | `$ED:859D` | TRIALS_OF_MANA_PIECE | 166 | 794 |  |  | `0x0B2066` |
| `0x2D8643` | `$ED:8643` | TRIALS_OF_MANA_PIECE | 141 | 794 |  |  | `0x0B206A` |
| `0x2D86D0` | `$ED:86D0` | TRIALS_OF_MANA_PIECE | 128 | 770 |  |  | `0x0B206E`, `0x0B3090` |
| `0x2D8750` | `$ED:8750` | TRIALS_OF_MANA_PIECE | 120 | 770 |  |  | `0x0B2072`, `0x0B309A` |
| `0x2D87C8` | `$ED:87C8` | TRIALS_OF_MANA_PIECE | 180 | 770 |  |  | `0x0B2076` |
| `0x2D887C` | `$ED:887C` | TRIALS_OF_MANA_PIECE | 230 | 770 |  |  | `0x0B207A` |
| `0x2D8962` | `$ED:8962` | TRIALS_OF_MANA_PIECE | 405 | 2050 |  |  | `0x0B207E` |
| `0x2D8AF7` | `$ED:8AF7` | TRIALS_OF_MANA_PIECE | 458 | 2050 |  |  | `0x0B2082` |
| `0x2D8CC1` | `$ED:8CC1` | TRIALS_OF_MANA_PIECE | 301 | 2050 |  |  |  |
| `0x2D8DEE` | `$ED:8DEE` | TRIALS_OF_MANA_PIECE | 374 | 2050 |  |  |  |
| `0x2D8F64` | `$ED:8F64` | TRIALS_OF_MANA_PIECE | 240 | 1026 |  |  |  |
| `0x2D9054` | `$ED:9054` | TRIALS_OF_MANA_PIECE | 8 | 18 |  |  |  |
| `0x2D905C` | `$ED:905C` | TRIALS_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x2D9065` | `$ED:9065` | TRIALS_OF_MANA_PIECE | 379 | 1026 |  |  |  |
| `0x2D91E0` | `$ED:91E0` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2D91E5` | `$ED:91E5` | TRIALS_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x2D91F7` | `$ED:91F7` | TRIALS_OF_MANA_PIECE | 8 | 26 |  |  |  |
| `0x2D91FF` | `$ED:91FF` | TRIALS_OF_MANA_PIECE | 32 | 66 |  |  |  |
| `0x2D921F` | `$ED:921F` | TRIALS_OF_MANA_PIECE | 27 | 66 |  |  |  |
| `0x2D923A` | `$ED:923A` | TRIALS_OF_MANA_PIECE | 74 | 322 |  |  |  |
| `0x2D9284` | `$ED:9284` | TRIALS_OF_MANA_PIECE | 57 | 226 |  |  |  |
| `0x2D92BD` | `$ED:92BD` | TRIALS_OF_MANA_PIECE | 128 | 578 |  |  | `0x0B2104` |
| `0x2D933D` | `$ED:933D` | TRIALS_OF_MANA_PIECE | 140 | 578 |  |  | `0x0B2108` |
| `0x2D93C9` | `$ED:93C9` | TRIALS_OF_MANA_PIECE | 166 | 1026 |  |  | `0x0B210C` |
| `0x2D946F` | `$ED:946F` | TRIALS_OF_MANA_PIECE | 203 | 1026 |  |  | `0x0B2110` |
| `0x2D953A` | `$ED:953A` | TRIALS_OF_MANA_PIECE | 139 | 562 |  |  | `0x0B2114` |
| `0x2D95C5` | `$ED:95C5` | TRIALS_OF_MANA_PIECE | 155 | 562 |  |  | `0x0B2118` |
| `0x2D9660` | `$ED:9660` | TRIALS_OF_MANA_PIECE | 190 | 1026 |  |  | `0x0B211C` |
| `0x2D971E` | `$ED:971E` | TRIALS_OF_MANA_PIECE | 321 | 1026 |  |  | `0x0B2120` |
| `0x2D985F` | `$ED:985F` | TRIALS_OF_MANA_PIECE | 12 | 14 |  |  |  |
| `0x2D986B` | `$ED:986B` | TRIALS_OF_MANA_PIECE | 181 | 898 |  |  | `0x0B212A` |
| `0x2D9920` | `$ED:9920` | TRIALS_OF_MANA_PIECE | 427 | 898 |  |  | `0x0B212E` |
| `0x2D9ACB` | `$ED:9ACB` | TRIALS_OF_MANA_PIECE | 171 | 450 |  |  | `0x0B2132` |
| `0x2D9B76` | `$ED:9B76` | TRIALS_OF_MANA_PIECE | 195 | 450 |  |  | `0x0B2136` |
| `0x2D9C39` | `$ED:9C39` | TRIALS_OF_MANA_PIECE | 180 | 450 |  |  | `0x0B213A` |
| `0x2D9CED` | `$ED:9CED` | TRIALS_OF_MANA_PIECE | 179 | 450 |  |  | `0x0B213E` |
| `0x2D9DA0` | `$ED:9DA0` | TRIALS_OF_MANA_PIECE | 298 | 674 |  |  | `0x0B2142` |
| `0x2D9ECA` | `$ED:9ECA` | TRIALS_OF_MANA_PIECE | 252 | 674 |  |  | `0x0B2146` |
| `0x2D9FC6` | `$ED:9FC6` | TRIALS_OF_MANA_PIECE | 327 | 898 |  |  | `0x0B214A` |
| `0x2DA10D` | `$ED:A10D` | TRIALS_OF_MANA_PIECE | 314 | 898 |  |  | `0x0B214E` |
| `0x2DA247` | `$ED:A247` | TRIALS_OF_MANA_PIECE | 153 | 450 |  |  | `0x0B2152` |
| `0x2DA2E0` | `$ED:A2E0` | TRIALS_OF_MANA_PIECE | 196 | 450 |  |  | `0x0B2156` |
| `0x2DA3A4` | `$ED:A3A4` | TRIALS_OF_MANA_PIECE | 209 | 450 |  |  | `0x0B215A` |
| `0x2DA475` | `$ED:A475` | TRIALS_OF_MANA_PIECE | 168 | 450 |  |  | `0x0B215E` |
| `0x2DA51D` | `$ED:A51D` | TRIALS_OF_MANA_PIECE | 297 | 898 |  |  | `0x0B2162` |
| `0x2DA646` | `$ED:A646` | TRIALS_OF_MANA_PIECE | 380 | 898 |  |  | `0x0B2166` |
| `0x2DA7C2` | `$ED:A7C2` | TRIALS_OF_MANA_PIECE | 323 | 770 |  |  | `0x0B216A` |
| `0x2DA905` | `$ED:A905` | TRIALS_OF_MANA_PIECE | 318 | 770 |  |  | `0x0B216E` |
| `0x2DAA43` | `$ED:AA43` | TRIALS_OF_MANA_PIECE | 251 | 898 |  |  | `0x0B2172` |
| `0x2DAB3E` | `$ED:AB3E` | TRIALS_OF_MANA_PIECE | 380 | 898 |  |  | `0x0B2176` |
| `0x2DACBA` | `$ED:ACBA` | TRIALS_OF_MANA_PIECE | 177 | 450 |  |  | `0x0B217A` |
| `0x2DAD6B` | `$ED:AD6B` | TRIALS_OF_MANA_PIECE | 198 | 450 |  |  | `0x0B217E` |
| `0x2DAE31` | `$ED:AE31` | TRIALS_OF_MANA_PIECE | 137 | 962 |  |  | `0x0B2182` |
| `0x2DAEBA` | `$ED:AEBA` | TRIALS_OF_MANA_PIECE | 472 | 962 |  |  | `0x0B2186` |
| `0x2DB092` | `$ED:B092` | TRIALS_OF_MANA_PIECE | 82 | 450 |  |  | `0x0B218A` |
| `0x2DB0E4` | `$ED:B0E4` | TRIALS_OF_MANA_PIECE | 170 | 450 |  |  | `0x0B218E` |
| `0x2DB18E` | `$ED:B18E` | TRIALS_OF_MANA_PIECE | 89 | 450 |  |  | `0x0B2192` |
| `0x2DB1E7` | `$ED:B1E7` | TRIALS_OF_MANA_PIECE | 235 | 450 |  |  | `0x0B2196` |
| `0x2DB2D2` | `$ED:B2D2` | TRIALS_OF_MANA_PIECE | 158 | 962 |  |  | `0x0B219A` |
| `0x2DB370` | `$ED:B370` | TRIALS_OF_MANA_PIECE | 469 | 962 |  |  | `0x0B219E` |
| `0x2DB545` | `$ED:B545` | TRIALS_OF_MANA_PIECE | 69 | 450 |  |  | `0x0B21A2` |
| `0x2DB58A` | `$ED:B58A` | TRIALS_OF_MANA_PIECE | 216 | 450 |  |  | `0x0B21A6` |
| `0x2DB662` | `$ED:B662` | TRIALS_OF_MANA_PIECE | 111 | 450 |  |  | `0x0B21AA` |
| `0x2DB6D1` | `$ED:B6D1` | TRIALS_OF_MANA_PIECE | 206 | 450 |  |  | `0x0B21AE` |
| `0x2DB79F` | `$ED:B79F` | TRIALS_OF_MANA_PIECE | 105 | 450 |  |  | `0x0B21B2` |
| `0x2DB808` | `$ED:B808` | TRIALS_OF_MANA_PIECE | 218 | 450 |  |  | `0x0B21B6` |
| `0x2DB8E2` | `$ED:B8E2` | TRIALS_OF_MANA_PIECE | 451 | 898 |  |  | `0x0B21BE` |
| `0x2DBAA5` | `$ED:BAA5` | TRIALS_OF_MANA_PIECE | 21 | 34 |  |  |  |
| `0x2DBABA` | `$ED:BABA` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2DBAC8` | `$ED:BAC8` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2DBACD` | `$ED:BACD` | TRIALS_OF_MANA_PIECE | 202 | 770 |  |  | `0x0B220E` |
| `0x2DBB97` | `$ED:BB97` | TRIALS_OF_MANA_PIECE | 259 | 770 |  |  | `0x0B2212` |
| `0x2DBC9A` | `$ED:BC9A` | TRIALS_OF_MANA_PIECE | 192 | 770 |  |  | `0x0B2216` |
| `0x2DBD5A` | `$ED:BD5A` | TRIALS_OF_MANA_PIECE | 288 | 770 |  |  | `0x0B221A` |
| `0x2DBE7A` | `$ED:BE7A` | TRIALS_OF_MANA_PIECE | 69 | 450 |  |  | `0x0B221E`, `0x0B2354` |
| `0x2DBEBF` | `$ED:BEBF` | TRIALS_OF_MANA_PIECE | 24 | 50 |  |  |  |
| `0x2DBED7` | `$ED:BED7` | TRIALS_OF_MANA_PIECE | 18 | 32 |  |  |  |
| `0x2DBEE9` | `$ED:BEE9` | TRIALS_OF_MANA_PIECE | 21 | 32 |  |  |  |
| `0x2DBEFE` | `$ED:BEFE` | TRIALS_OF_MANA_PIECE | 191 | 450 |  |  | `0x0B2364` |
| `0x2DBFBD` | `$ED:BFBD` | TRIALS_OF_MANA_PIECE | 43 | 86 |  |  |  |
| `0x2DBFE8` | `$ED:BFE8` | TRIALS_OF_MANA_PIECE | 22 | 32 |  |  |  |
| `0x2DBFFE` | `$ED:BFFE` | TRIALS_OF_MANA_PIECE | 199 | 674 |  |  | `0x0B224A` |
| `0x2DC0C5` | `$ED:C0C5` | TRIALS_OF_MANA_PIECE | 245 | 674 |  |  | `0x0B224E` |
| `0x2DC1BA` | `$ED:C1BA` | TRIALS_OF_MANA_PIECE | 145 | 450 |  |  | `0x0B2252` |
| `0x2DC24B` | `$ED:C24B` | TRIALS_OF_MANA_PIECE | 210 | 450 |  |  | `0x0B2256` |
| `0x2DC31D` | `$ED:C31D` | TRIALS_OF_MANA_PIECE | 245 | 706 |  |  |  |
| `0x2DC412` | `$ED:C412` | TRIALS_OF_MANA_PIECE | 252 | 706 |  |  |  |
| `0x2DC50E` | `$ED:C50E` | TRIALS_OF_MANA_PIECE | 109 | 450 |  |  |  |
| `0x2DC57B` | `$ED:C57B` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2DC583` | `$ED:C583` | TRIALS_OF_MANA_PIECE | 33 | 66 |  |  |  |
| `0x2DC5A4` | `$ED:C5A4` | TRIALS_OF_MANA_PIECE | 21 | 42 |  |  |  |
| `0x2DC5B9` | `$ED:C5B9` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2DC5BE` | `$ED:C5BE` | TRIALS_OF_MANA_PIECE | 278 | 1060 |  |  |  |
| `0x2DC6D4` | `$ED:C6D4` | TRIALS_OF_MANA_PIECE | 343 | 1060 |  |  |  |
| `0x2DC82B` | `$ED:C82B` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2DC83C` | `$ED:C83C` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2DC84D` | `$ED:C84D` | TRIALS_OF_MANA_PIECE | 14 | 32 |  |  |  |
| `0x2DC85B` | `$ED:C85B` | TRIALS_OF_MANA_PIECE | 15 | 32 |  |  |  |
| `0x2DC86A` | `$ED:C86A` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2DC875` | `$ED:C875` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2DC880` | `$ED:C880` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2DC88B` | `$ED:C88B` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2DC896` | `$ED:C896` | TRIALS_OF_MANA_PIECE | 34 | 82 |  |  |  |
| `0x2DC8B8` | `$ED:C8B8` | TRIALS_OF_MANA_PIECE | 27 | 56 |  |  |  |
| `0x2DC8D3` | `$ED:C8D3` | TRIALS_OF_MANA_PIECE | 37 | 72 |  |  |  |
| `0x2DC8F8` | `$ED:C8F8` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2DC904` | `$ED:C904` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2DC90A` | `$ED:C90A` | TRIALS_OF_MANA_PIECE | 179 | 618 |  |  |  |
| `0x2DC9BD` | `$ED:C9BD` | TRIALS_OF_MANA_PIECE | 281 | 618 |  |  |  |
| `0x2DCAD6` | `$ED:CAD6` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2DCAE2` | `$ED:CAE2` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2DCAEE` | `$ED:CAEE` | TRIALS_OF_MANA_PIECE | 11 | 22 |  |  |  |
| `0x2DCAF9` | `$ED:CAF9` | TRIALS_OF_MANA_PIECE | 11 | 22 |  |  |  |
| `0x2DCB04` | `$ED:CB04` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2DCB0C` | `$ED:CB0C` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2DCB14` | `$ED:CB14` | TRIALS_OF_MANA_PIECE | 7 | 14 |  |  |  |
| `0x2DCB1B` | `$ED:CB1B` | TRIALS_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x2DCB24` | `$ED:CB24` | TRIALS_OF_MANA_PIECE | 137 | 450 |  |  | `0x0B24AA` |
| `0x2DCBAD` | `$ED:CBAD` | TRIALS_OF_MANA_PIECE | 6 | 26 |  |  |  |
| `0x2DCBB3` | `$ED:CBB3` | TRIALS_OF_MANA_PIECE | 184 | 450 |  |  |  |
| `0x2DCC6B` | `$ED:CC6B` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2DCC79` | `$ED:CC79` | TRIALS_OF_MANA_PIECE | 159 | 450 |  |  | `0x0B2344` |
| `0x2DCD18` | `$ED:CD18` | TRIALS_OF_MANA_PIECE | 183 | 450 |  |  | `0x0B2348` |
| `0x2DCDCF` | `$ED:CDCF` | TRIALS_OF_MANA_PIECE | 250 | 994 |  |  | `0x0B234C` |
| `0x2DCEC9` | `$ED:CEC9` | TRIALS_OF_MANA_PIECE | 438 | 994 |  |  | `0x0B2350` |
| `0x2DD07F` | `$ED:D07F` | TRIALS_OF_MANA_PIECE | 5 | 20 |  |  |  |
| `0x2DD084` | `$ED:D084` | TRIALS_OF_MANA_PIECE | 26 | 98 |  |  |  |
| `0x2DD09E` | `$ED:D09E` | TRIALS_OF_MANA_PIECE | 43 | 86 |  |  |  |
| `0x2DD0C9` | `$ED:D0C9` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2DD0DD` | `$ED:D0DD` | TRIALS_OF_MANA_PIECE | 155 | 450 |  |  | `0x0B237A` |
| `0x2DD178` | `$ED:D178` | TRIALS_OF_MANA_PIECE | 188 | 450 |  |  | `0x0B237E` |
| `0x2DD234` | `$ED:D234` | TRIALS_OF_MANA_PIECE | 261 | 770 |  |  | `0x0B2382` |
| `0x2DD339` | `$ED:D339` | TRIALS_OF_MANA_PIECE | 307 | 770 |  |  | `0x0B2386` |
| `0x2DD46C` | `$ED:D46C` | TRIALS_OF_MANA_PIECE | 15 | 18 |  |  |  |
| `0x2DD47B` | `$ED:D47B` | TRIALS_OF_MANA_PIECE | 14 | 18 |  |  |  |
| `0x2DD489` | `$ED:D489` | TRIALS_OF_MANA_PIECE | 17 | 26 |  |  |  |
| `0x2DD49A` | `$ED:D49A` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2DD4A9` | `$ED:D4A9` | TRIALS_OF_MANA_PIECE | 264 | 674 |  |  | `0x0B238A` |
| `0x2DD5B1` | `$ED:D5B1` | TRIALS_OF_MANA_PIECE | 283 | 674 |  |  | `0x0B238E` |
| `0x2DD6CC` | `$ED:D6CC` | TRIALS_OF_MANA_PIECE | 173 | 450 |  |  | `0x0B2392` |
| `0x2DD779` | `$ED:D779` | TRIALS_OF_MANA_PIECE | 193 | 450 |  |  | `0x0B2396` |
| `0x2DD83A` | `$ED:D83A` | TRIALS_OF_MANA_PIECE | 251 | 674 |  |  | `0x0B239A` |
| `0x2DD935` | `$ED:D935` | TRIALS_OF_MANA_PIECE | 271 | 674 |  |  | `0x0B239E` |
| `0x2DDA44` | `$ED:DA44` | TRIALS_OF_MANA_PIECE | 112 | 450 |  |  | `0x0B23A2`, `0x0B23C6` |
| `0x2DDAB4` | `$ED:DAB4` | TRIALS_OF_MANA_PIECE | 182 | 450 |  |  | `0x0B23D6` |
| `0x2DDB6A` | `$ED:DB6A` | TRIALS_OF_MANA_PIECE | 242 | 674 |  |  | `0x0B23B6` |
| `0x2DDC5C` | `$ED:DC5C` | TRIALS_OF_MANA_PIECE | 257 | 674 |  |  | `0x0B23BA` |
| `0x2DDD5D` | `$ED:DD5D` | TRIALS_OF_MANA_PIECE | 391 | 1010 |  |  | `0x0B23BE` |
| `0x2DDEE4` | `$ED:DEE4` | TRIALS_OF_MANA_PIECE | 362 | 1010 |  |  | `0x0B23C2` |
| `0x2DE04E` | `$ED:E04E` | TRIALS_OF_MANA_PIECE | 41 | 122 |  |  |  |
| `0x2DE077` | `$ED:E077` | TRIALS_OF_MANA_PIECE | 48 | 122 |  |  |  |
| `0x2DE0A7` | `$ED:E0A7` | TRIALS_OF_MANA_PIECE | 5 | 26 |  |  |  |
| `0x2DE0AC` | `$ED:E0AC` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2DE0BA` | `$ED:E0BA` | TRIALS_OF_MANA_PIECE | 235 | 674 |  |  |  |
| `0x2DE1A5` | `$ED:E1A5` | TRIALS_OF_MANA_PIECE | 279 | 674 |  |  |  |
| `0x2DE2BC` | `$ED:E2BC` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2DE2D6` | `$ED:E2D6` | TRIALS_OF_MANA_PIECE | 216 | 674 |  |  | `0x0B241A` |
| `0x2DE3AE` | `$ED:E3AE` | TRIALS_OF_MANA_PIECE | 297 | 674 |  |  | `0x0B241E` |
| `0x2DE4D7` | `$ED:E4D7` | TRIALS_OF_MANA_PIECE | 153 | 450 |  |  | `0x0B2422`, `0x0B246A` |
| `0x2DE570` | `$ED:E570` | TRIALS_OF_MANA_PIECE | 214 | 450 |  |  | `0x0B2432`, `0x0B247A` |
| `0x2DE646` | `$ED:E646` | TRIALS_OF_MANA_PIECE | 246 | 674 |  |  | `0x0B2442` |
| `0x2DE73C` | `$ED:E73C` | TRIALS_OF_MANA_PIECE | 267 | 674 |  |  | `0x0B2446` |
| `0x2DE847` | `$ED:E847` | TRIALS_OF_MANA_PIECE | 178 | 450 |  |  | `0x0B244A` |
| `0x2DE8F9` | `$ED:E8F9` | TRIALS_OF_MANA_PIECE | 182 | 450 |  |  | `0x0B244E` |
| `0x2DE9AF` | `$ED:E9AF` | TRIALS_OF_MANA_PIECE | 168 | 450 |  |  | `0x0B2452` |
| `0x2DEA57` | `$ED:EA57` | TRIALS_OF_MANA_PIECE | 197 | 450 |  |  | `0x0B2456` |
| `0x2DEB1C` | `$ED:EB1C` | TRIALS_OF_MANA_PIECE | 143 | 450 |  |  | `0x0B245A` |
| `0x2DEBAB` | `$ED:EBAB` | TRIALS_OF_MANA_PIECE | 186 | 450 |  |  | `0x0B245E` |
| `0x2DEC65` | `$ED:EC65` | TRIALS_OF_MANA_PIECE | 96 | 450 |  |  | `0x0B2462`, `0x0B2520` +1 |
| `0x2DECC5` | `$ED:ECC5` | TRIALS_OF_MANA_PIECE | 198 | 450 |  |  | `0x0B2466`, `0x0B2530` |
| `0x2DED8B` | `$ED:ED8B` | TRIALS_OF_MANA_PIECE | 19 | 58 |  |  |  |
| `0x2DED9E` | `$ED:ED9E` | TRIALS_OF_MANA_PIECE | 28 | 58 |  |  |  |
| `0x2DEDBA` | `$ED:EDBA` | TRIALS_OF_MANA_PIECE | 208 | 706 |  |  | `0x0B248A` |
| `0x2DEE8A` | `$ED:EE8A` | TRIALS_OF_MANA_PIECE | 277 | 706 |  |  | `0x0B248E` |
| `0x2DEF9F` | `$ED:EF9F` | TRIALS_OF_MANA_PIECE | 187 | 926 |  |  | `0x0B2492` |
| `0x2DF05A` | `$ED:F05A` | TRIALS_OF_MANA_PIECE | 374 | 926 |  |  | `0x0B2496` |
| `0x2DF1D0` | `$ED:F1D0` | TRIALS_OF_MANA_PIECE | 148 | 450 |  |  | `0x0B249A` |
| `0x2DF264` | `$ED:F264` | TRIALS_OF_MANA_PIECE | 175 | 450 |  |  | `0x0B249E`, `0x0B30C2` |
| `0x2DF313` | `$ED:F313` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2DF31B` | `$ED:F31B` | TRIALS_OF_MANA_PIECE | 167 | 674 |  |  | `0x0B24A2` |
| `0x2DF3C2` | `$ED:F3C2` | TRIALS_OF_MANA_PIECE | 272 | 674 |  |  | `0x0B24A6` |
| `0x2DF4D2` | `$ED:F4D2` | TRIALS_OF_MANA_PIECE | 55 | 102 |  |  |  |
| `0x2DF509` | `$ED:F509` | TRIALS_OF_MANA_PIECE | 49 | 102 |  |  |  |
| `0x2DF53A` | `$ED:F53A` | TRIALS_OF_MANA_PIECE | 223 | 674 |  |  |  |
| `0x2DF619` | `$ED:F619` | TRIALS_OF_MANA_PIECE | 274 | 674 |  |  |  |
| `0x2DF72B` | `$ED:F72B` | TRIALS_OF_MANA_PIECE | 165 | 450 |  |  |  |
| `0x2DF7D0` | `$ED:F7D0` | TRIALS_OF_MANA_PIECE | 189 | 450 |  |  |  |
| `0x2DF88D` | `$ED:F88D` | TRIALS_OF_MANA_PIECE | 212 | 674 |  |  | `0x0B2510` |
| `0x2DF961` | `$ED:F961` | TRIALS_OF_MANA_PIECE | 279 | 674 |  |  | `0x0B2514` |
| `0x2DFA78` | `$ED:FA78` | TRIALS_OF_MANA_PIECE | 114 | 450 |  |  | `0x0B2518` |
| `0x2DFAEA` | `$ED:FAEA` | TRIALS_OF_MANA_PIECE | 193 | 450 |  |  | `0x0B251C` |
| `0x2DFBAB` | `$ED:FBAB` | TRIALS_OF_MANA_PIECE | 5 | 14 |  |  |  |
| `0x2DFBB0` | `$ED:FBB0` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2DFBB8` | `$ED:FBB8` | TRIALS_OF_MANA_PIECE | 5 | 34 |  |  |  |
| `0x2DFBBD` | `$ED:FBBD` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2DFBCF` | `$ED:FBCF` | TRIALS_OF_MANA_PIECE | 5 | 18 |  |  |  |
| `0x2DFBD4` | `$ED:FBD4` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2DFBDC` | `$ED:FBDC` | TRIALS_OF_MANA_PIECE | 5 | 20 |  |  |  |
| `0x2DFBE1` | `$ED:FBE1` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2DFBEC` | `$ED:FBEC` | TRIALS_OF_MANA_PIECE | 26 | 90 |  |  |  |
| `0x2DFC06` | `$ED:FC06` | TRIALS_OF_MANA_PIECE | 46 | 90 |  |  |  |
| `0x2DFC34` | `$ED:FC34` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2DFC39` | `$ED:FC39` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2E007D` | `$EE:007D` | TRIALS_OF_MANA_PIECE | 389 | 2050 |  |  | `0x0B2584`, `0x0B3D36` |
| `0x2E0202` | `$EE:0202` | TRIALS_OF_MANA_PIECE | 329 | 1042 |  |  | `0x0B2588` |
| `0x2E034B` | `$EE:034B` | TRIALS_OF_MANA_PIECE | 419 | 1042 |  |  | `0x0B258C` |
| `0x2E04EE` | `$EE:04EE` | TRIALS_OF_MANA_PIECE | 394 | 1154 |  |  | `0x0B2590` |
| `0x2E0678` | `$EE:0678` | TRIALS_OF_MANA_PIECE | 301 | 1154 |  |  | `0x0B2594` |
| `0x2E07A5` | `$EE:07A5` | TRIALS_OF_MANA_PIECE | 153 | 450 |  |  | `0x0B2598` |
| `0x2E083E` | `$EE:083E` | TRIALS_OF_MANA_PIECE | 157 | 450 |  |  |  |
| `0x2E08DB` | `$EE:08DB` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2E08E5` | `$EE:08E5` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2E08EB` | `$EE:08EB` | TRIALS_OF_MANA_PIECE | 188 | 618 |  |  |  |
| `0x2E09A7` | `$EE:09A7` | TRIALS_OF_MANA_PIECE | 245 | 618 |  |  |  |
| `0x2E0A9C` | `$EE:0A9C` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2E0AA2` | `$EE:0AA2` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2E0AB3` | `$EE:0AB3` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2E0ABD` | `$EE:0ABD` | TRIALS_OF_MANA_PIECE | 37 | 72 |  |  |  |
| `0x2E0AE2` | `$EE:0AE2` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2E0AF4` | `$EE:0AF4` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2E0AFF` | `$EE:0AFF` | TRIALS_OF_MANA_PIECE | 248 | 770 |  |  |  |
| `0x2E0BF7` | `$EE:0BF7` | TRIALS_OF_MANA_PIECE | 270 | 770 |  |  |  |
| `0x2E0D05` | `$EE:0D05` | TRIALS_OF_MANA_PIECE | 202 | 650 |  |  |  |
| `0x2E0DCF` | `$EE:0DCF` | TRIALS_OF_MANA_PIECE | 235 | 650 |  |  | `0x0B25F2` |
| `0x2E0EBA` | `$EE:0EBA` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2E0EC9` | `$EE:0EC9` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2E0EDD` | `$EE:0EDD` | TRIALS_OF_MANA_PIECE | 10 | 20 |  |  |  |
| `0x2E0EE7` | `$EE:0EE7` | TRIALS_OF_MANA_PIECE | 95 | 450 |  |  | `0x0B3DEC` |
| `0x2E0F46` | `$EE:0F46` | TRIALS_OF_MANA_PIECE | 198 | 450 |  |  | `0x0B3DFC` |
| `0x2E100C` | `$EE:100C` | TRIALS_OF_MANA_PIECE | 220 | 450 |  |  |  |
| `0x2E10E8` | `$EE:10E8` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2E10F2` | `$EE:10F2` | TRIALS_OF_MANA_PIECE | 159 | 562 |  |  | `0x0B2602` |
| `0x2E1191` | `$EE:1191` | TRIALS_OF_MANA_PIECE | 245 | 562 |  |  | `0x0B2606` |
| `0x2E1286` | `$EE:1286` | TRIALS_OF_MANA_PIECE | 101 | 450 |  |  | `0x0B260A` |
| `0x2E12EB` | `$EE:12EB` | TRIALS_OF_MANA_PIECE | 129 | 450 |  |  | `0x0B260E` |
| `0x2E136C` | `$EE:136C` | TRIALS_OF_MANA_PIECE | 132 | 642 |  |  | `0x0B2612` |
| `0x2E13F0` | `$EE:13F0` | TRIALS_OF_MANA_PIECE | 189 | 642 |  |  | `0x0B2616` |
| `0x2E14AD` | `$EE:14AD` | TRIALS_OF_MANA_PIECE | 153 | 562 |  |  | `0x0B261A` |
| `0x2E1546` | `$EE:1546` | TRIALS_OF_MANA_PIECE | 210 | 562 |  |  | `0x0B261E` |
| `0x2E1618` | `$EE:1618` | TRIALS_OF_MANA_PIECE | 124 | 562 |  |  | `0x0B2622` |
| `0x2E1694` | `$EE:1694` | TRIALS_OF_MANA_PIECE | 194 | 562 |  |  | `0x0B2626` |
| `0x2E1756` | `$EE:1756` | TRIALS_OF_MANA_PIECE | 361 | 898 |  |  | `0x0B2632` |
| `0x2E18BF` | `$EE:18BF` | TRIALS_OF_MANA_PIECE | 345 | 898 |  |  | `0x0B2636` |
| `0x2E1A18` | `$EE:1A18` | TRIALS_OF_MANA_PIECE | 339 | 898 |  |  | `0x0B263A` |
| `0x2E1B6B` | `$EE:1B6B` | TRIALS_OF_MANA_PIECE | 374 | 898 |  |  | `0x0B2660` |
| `0x2E1CE1` | `$EE:1CE1` | TRIALS_OF_MANA_PIECE | 176 | 450 |  |  |  |
| `0x2E1D91` | `$EE:1D91` | TRIALS_OF_MANA_PIECE | 169 | 450 |  |  |  |
| `0x2E1E3A` | `$EE:1E3A` | TRIALS_OF_MANA_PIECE | 324 | 898 |  |  | `0x0B2670` |
| `0x2E1F7E` | `$EE:1F7E` | TRIALS_OF_MANA_PIECE | 375 | 898 |  |  | `0x0B2674` |
| `0x2E20F5` | `$EE:20F5` | TRIALS_OF_MANA_PIECE | 554 | 1410 |  |  | `0x0B262A` |
| `0x2E231F` | `$EE:231F` | TRIALS_OF_MANA_PIECE | 510 | 1410 |  |  | `0x0B262E` |
| `0x2E251D` | `$EE:251D` | TRIALS_OF_MANA_PIECE | 351 | 1026 |  |  | `0x0B2678` |
| `0x2E267C` | `$EE:267C` | TRIALS_OF_MANA_PIECE | 437 | 1026 |  |  | `0x0B267C` |
| `0x2E2831` | `$EE:2831` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2E283F` | `$EE:283F` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2E284D` | `$EE:284D` | TRIALS_OF_MANA_PIECE | 7 | 14 |  |  |  |
| `0x2E2854` | `$EE:2854` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2E2858` | `$EE:2858` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2E285D` | `$EE:285D` | TRIALS_OF_MANA_PIECE | 346 | 898 |  |  | `0x0B2680` |
| `0x2E29B7` | `$EE:29B7` | TRIALS_OF_MANA_PIECE | 17 | 52 |  |  |  |
| `0x2E29C8` | `$EE:29C8` | TRIALS_OF_MANA_PIECE | 318 | 898 |  |  |  |
| `0x2E2B06` | `$EE:2B06` | TRIALS_OF_MANA_PIECE | 29 | 52 |  |  |  |
| `0x2E2B23` | `$EE:2B23` | TRIALS_OF_MANA_PIECE | 127 | 450 |  |  | `0x0B2694` |
| `0x2E2BA2` | `$EE:2BA2` | TRIALS_OF_MANA_PIECE | 227 | 450 |  |  | `0x0B2698` |
| `0x2E2C85` | `$EE:2C85` | TRIALS_OF_MANA_PIECE | 243 | 674 |  |  | `0x0B269C` |
| `0x2E2D78` | `$EE:2D78` | TRIALS_OF_MANA_PIECE | 360 | 674 |  |  | `0x0B26A0` |
| `0x2E2EE0` | `$EE:2EE0` | TRIALS_OF_MANA_PIECE | 333 | 898 |  |  | `0x0B26A4` |
| `0x2E302D` | `$EE:302D` | TRIALS_OF_MANA_PIECE | 422 | 898 |  |  | `0x0B26A8` |
| `0x2E31D3` | `$EE:31D3` | TRIALS_OF_MANA_PIECE | 304 | 674 |  |  | `0x0B26AC` |
| `0x2E3303` | `$EE:3303` | TRIALS_OF_MANA_PIECE | 321 | 674 |  |  | `0x0B26B0` |
| `0x2E3444` | `$EE:3444` | TRIALS_OF_MANA_PIECE | 202 | 450 |  |  | `0x0B26B4` |
| `0x2E350E` | `$EE:350E` | TRIALS_OF_MANA_PIECE | 212 | 450 |  |  | `0x0B26B8` |
| `0x2E35E2` | `$EE:35E2` | TRIALS_OF_MANA_PIECE | 421 | 898 |  |  | `0x0B26BC` |
| `0x2E3787` | `$EE:3787` | TRIALS_OF_MANA_PIECE | 429 | 898 |  |  |  |
| `0x2E3934` | `$EE:3934` | TRIALS_OF_MANA_PIECE | 159 | 450 |  |  | `0x0B26D0` |
| `0x2E39D3` | `$EE:39D3` | TRIALS_OF_MANA_PIECE | 182 | 450 |  |  | `0x0B26D4` |
| `0x2E3A89` | `$EE:3A89` | TRIALS_OF_MANA_PIECE | 250 | 450 |  |  | `0x0B26D8` |
| `0x2E3B83` | `$EE:3B83` | TRIALS_OF_MANA_PIECE | 245 | 450 |  |  | `0x0B26DC` |
| `0x2E3C78` | `$EE:3C78` | TRIALS_OF_MANA_PIECE | 251 | 450 |  |  | `0x0B26E0` |
| `0x2E3D73` | `$EE:3D73` | TRIALS_OF_MANA_PIECE | 249 | 450 |  |  | `0x0B26E4` |
| `0x2E3E6C` | `$EE:3E6C` | TRIALS_OF_MANA_PIECE | 484 | 898 |  |  | `0x0B26E8` |
| `0x2E4050` | `$EE:4050` | TRIALS_OF_MANA_PIECE | 510 | 898 |  |  | `0x0B26EC` |
| `0x2E424E` | `$EE:424E` | TRIALS_OF_MANA_PIECE | 307 | 578 |  |  | `0x0B26F0` |
| `0x2E4381` | `$EE:4381` | TRIALS_OF_MANA_PIECE | 307 | 578 |  |  | `0x0B26F4` |
| `0x2E44B4` | `$EE:44B4` | TRIALS_OF_MANA_PIECE | 219 | 450 |  |  | `0x0B26F8` |
| `0x2E458F` | `$EE:458F` | TRIALS_OF_MANA_PIECE | 218 | 450 |  |  | `0x0B26FC` |
| `0x2E4669` | `$EE:4669` | TRIALS_OF_MANA_PIECE | 22 | 34 |  |  |  |
| `0x2E467F` | `$EE:467F` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2E468E` | `$EE:468E` | TRIALS_OF_MANA_PIECE | 212 | 450 |  |  | `0x0B2700`, `0x0B2714` +2 |
| `0x2E4762` | `$EE:4762` | TRIALS_OF_MANA_PIECE | 256 | 450 |  |  | `0x0B2704`, `0x0B2718` +2 |
| `0x2E4862` | `$EE:4862` | TRIALS_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x2E486C` | `$EE:486C` | TRIALS_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x2E4876` | `$EE:4876` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2E487C` | `$EE:487C` | TRIALS_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x2E4886` | `$EE:4886` | TRIALS_OF_MANA_PIECE | 432 | 1026 |  |  | `0x0B2750` |
| `0x2E4A36` | `$EE:4A36` | TRIALS_OF_MANA_PIECE | 187 | 1026 |  |  | `0x0B275A` |
| `0x2E4AF1` | `$EE:4AF1` | TRIALS_OF_MANA_PIECE | 132 | 514 |  |  | `0x0B275E` |
| `0x2E4B75` | `$EE:4B75` | TRIALS_OF_MANA_PIECE | 259 | 514 |  |  | `0x0B2762` |
| `0x2E4C78` | `$EE:4C78` | TRIALS_OF_MANA_PIECE | 944 | 1982 |  |  | `0x0B2772` |
| `0x2E5028` | `$EE:5028` | TRIALS_OF_MANA_PIECE | 1030 | 1982 |  |  | `0x0B2776` |
| `0x2E542E` | `$EE:542E` | TRIALS_OF_MANA_PIECE | 201 | 1026 |  |  | `0x0B277A` |
| `0x2E54F7` | `$EE:54F7` | TRIALS_OF_MANA_PIECE | 496 | 1026 |  |  |  |
| `0x2E56E7` | `$EE:56E7` | TRIALS_OF_MANA_PIECE | 266 | 1026 |  |  | `0x0B27B6` |
| `0x2E57F1` | `$EE:57F1` | TRIALS_OF_MANA_PIECE | 478 | 1026 |  |  | `0x0B27BA` |
| `0x2E59CF` | `$EE:59CF` | TRIALS_OF_MANA_PIECE | 29 | 52 |  |  |  |
| `0x2E59EC` | `$EE:59EC` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2E59F6` | `$EE:59F6` | TRIALS_OF_MANA_PIECE | 21 | 38 |  |  |  |
| `0x2E5A0B` | `$EE:5A0B` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2E5A19` | `$EE:5A19` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2E5A2A` | `$EE:5A2A` | TRIALS_OF_MANA_PIECE | 815 | 2306 |  |  | `0x0B27BE` |
| `0x2E5D59` | `$EE:5D59` | TRIALS_OF_MANA_PIECE | 1050 | 2306 |  |  | `0x0B27C2` |
| `0x2E6173` | `$EE:6173` | TRIALS_OF_MANA_PIECE | 209 | 562 |  |  | `0x0B27C6` |
| `0x2E6244` | `$EE:6244` | TRIALS_OF_MANA_PIECE | 210 | 562 |  |  | `0x0B27CA` |
| `0x2E6316` | `$EE:6316` | TRIALS_OF_MANA_PIECE | 1238 | 3394 |  |  | `0x0B27CE` |
| `0x2E67EC` | `$EE:67EC` | TRIALS_OF_MANA_PIECE | 1466 | 3394 |  |  | `0x0B27D2` |
| `0x2E6DA6` | `$EE:6DA6` | TRIALS_OF_MANA_PIECE | 247 | 450 |  |  | `0x0B2848` |
| `0x2E6E9D` | `$EE:6E9D` | TRIALS_OF_MANA_PIECE | 241 | 450 |  |  | `0x0B2820` |
| `0x2E6F8E` | `$EE:6F8E` | TRIALS_OF_MANA_PIECE | 473 | 898 |  |  | `0x0B2850` |
| `0x2E7167` | `$EE:7167` | TRIALS_OF_MANA_PIECE | 440 | 898 |  |  | `0x0B27D6`, `0x0B2880` |
| `0x2E731F` | `$EE:731F` | TRIALS_OF_MANA_PIECE | 469 | 898 |  |  |  |
| `0x2E74F4` | `$EE:74F4` | TRIALS_OF_MANA_PIECE | 528 | 1010 |  |  | `0x0B2828` |
| `0x2E7704` | `$EE:7704` | TRIALS_OF_MANA_PIECE | 45 | 74 |  |  |  |
| `0x2E7731` | `$EE:7731` | TRIALS_OF_MANA_PIECE | 22 | 52 |  |  |  |
| `0x2E7747` | `$EE:7747` | TRIALS_OF_MANA_PIECE | 27 | 52 |  |  |  |
| `0x2E7762` | `$EE:7762` | TRIALS_OF_MANA_PIECE | 25 | 52 |  |  |  |
| `0x2E777B` | `$EE:777B` | TRIALS_OF_MANA_PIECE | 19 | 32 |  |  |  |
| `0x2E778E` | `$EE:778E` | TRIALS_OF_MANA_PIECE | 80 | 156 |  |  |  |
| `0x2E77DE` | `$EE:77DE` | TRIALS_OF_MANA_PIECE | 45 | 86 |  |  |  |
| `0x2E780B` | `$EE:780B` | TRIALS_OF_MANA_PIECE | 21 | 32 |  |  |  |
| `0x2E7820` | `$EE:7820` | TRIALS_OF_MANA_PIECE | 10 | 14 |  |  |  |
| `0x2E782A` | `$EE:782A` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2E7832` | `$EE:7832` | TRIALS_OF_MANA_PIECE | 12 | 18 |  |  |  |
| `0x2E783E` | `$EE:783E` | TRIALS_OF_MANA_PIECE | 47 | 86 |  |  |  |
| `0x2E786D` | `$EE:786D` | TRIALS_OF_MANA_PIECE | 30 | 52 |  |  |  |
| `0x2E788B` | `$EE:788B` | TRIALS_OF_MANA_PIECE | 25 | 42 |  |  |  |
| `0x2E78A4` | `$EE:78A4` | TRIALS_OF_MANA_PIECE | 12 | 20 |  |  |  |
| `0x2E78B0` | `$EE:78B0` | TRIALS_OF_MANA_PIECE | 16 | 32 |  |  |  |
| `0x2E78C0` | `$EE:78C0` | TRIALS_OF_MANA_PIECE | 30 | 58 |  |  |  |
| `0x2E78DE` | `$EE:78DE` | TRIALS_OF_MANA_PIECE | 53 | 92 |  |  |  |
| `0x2E7913` | `$EE:7913` | TRIALS_OF_MANA_PIECE | 11 | 18 |  |  |  |
| `0x2E791E` | `$EE:791E` | TRIALS_OF_MANA_PIECE | 12 | 20 |  |  |  |
| `0x2E792A` | `$EE:792A` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2E793B` | `$EE:793B` | TRIALS_OF_MANA_PIECE | 48 | 450 |  |  | `0x0B296E` |
| `0x2E796B` | `$EE:796B` | TRIALS_OF_MANA_PIECE | 84 | 450 |  |  | `0x0B2972` |
| `0x2E79BF` | `$EE:79BF` | TRIALS_OF_MANA_PIECE | 429 | 2050 |  |  | `0x0B2976`, `0x0B298A` |
| `0x2E7B6C` | `$EE:7B6C` | TRIALS_OF_MANA_PIECE | 411 | 2050 |  |  | `0x0B2986` |
| `0x2E7D07` | `$EE:7D07` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2E7D0B` | `$EE:7D0B` | TRIALS_OF_MANA_PIECE | 71 | 1090 |  |  | `0x0B2AC6`, `0x0B2B7E` |
| `0x2E7D52` | `$EE:7D52` | TRIALS_OF_MANA_PIECE | 71 | 1090 |  |  | `0x0B2BA6` |
| `0x2E7D99` | `$EE:7D99` | TRIALS_OF_MANA_PIECE | 115 | 546 |  |  |  |
| `0x2E7E0C` | `$EE:7E0C` | TRIALS_OF_MANA_PIECE | 198 | 546 |  |  |  |
| `0x2E7ED2` | `$EE:7ED2` | TRIALS_OF_MANA_PIECE | 80 | 546 |  |  |  |
| `0x2E7F22` | `$EE:7F22` | TRIALS_OF_MANA_PIECE | 165 | 546 |  |  |  |
| `0x2E7FC7` | `$EE:7FC7` | TRIALS_OF_MANA_PIECE | 137 | 610 |  |  | `0x0B2D36`, `0x0B2BCE` +1 |
| `0x2E8050` | `$EE:8050` | TRIALS_OF_MANA_PIECE | 174 | 610 |  |  | `0x0B2BD8`, `0x0B2BEC` |
| `0x2E80FE` | `$EE:80FE` | TRIALS_OF_MANA_PIECE | 276 | 1218 |  |  | `0x0B2ABE` |
| `0x2E8212` | `$EE:8212` | TRIALS_OF_MANA_PIECE | 270 | 1218 |  |  | `0x0B2AC2` |
| `0x2E8320` | `$EE:8320` | TRIALS_OF_MANA_PIECE | 83 | 546 |  |  |  |
| `0x2E8373` | `$EE:8373` | TRIALS_OF_MANA_PIECE | 182 | 546 |  |  | `0x0B2B74` |
| `0x2E8429` | `$EE:8429` | TRIALS_OF_MANA_PIECE | 97 | 546 |  |  |  |
| `0x2E848A` | `$EE:848A` | TRIALS_OF_MANA_PIECE | 103 | 546 |  |  |  |
| `0x2E84F1` | `$EE:84F1` | TRIALS_OF_MANA_PIECE | 37 | 58 |  |  |  |
| `0x2E8516` | `$EE:8516` | TRIALS_OF_MANA_PIECE | 225 | 1058 |  |  | `0x0B2BF6` |
| `0x2E85F7` | `$EE:85F7` | TRIALS_OF_MANA_PIECE | 325 | 1058 |  |  |  |
| `0x2E873C` | `$EE:873C` | TRIALS_OF_MANA_PIECE | 310 | 1090 |  |  |  |
| `0x2E8872` | `$EE:8872` | TRIALS_OF_MANA_PIECE | 323 | 1090 |  |  |  |
| `0x2E89B5` | `$EE:89B5` | TRIALS_OF_MANA_PIECE | 6 | 22 |  |  |  |
| `0x2E89BB` | `$EE:89BB` | TRIALS_OF_MANA_PIECE | 5 | 22 |  |  |  |
| `0x2E89C0` | `$EE:89C0` | TRIALS_OF_MANA_PIECE | 169 | 546 |  |  |  |
| `0x2E8A69` | `$EE:8A69` | TRIALS_OF_MANA_PIECE | 231 | 546 |  |  |  |
| `0x2E8B50` | `$EE:8B50` | TRIALS_OF_MANA_PIECE | 337 | 1402 |  |  |  |
| `0x2E8CA1` | `$EE:8CA1` | TRIALS_OF_MANA_PIECE | 400 | 1402 |  |  |  |
| `0x2E8E31` | `$EE:8E31` | TRIALS_OF_MANA_PIECE | 100 | 706 |  |  |  |
| `0x2E8E95` | `$EE:8E95` | TRIALS_OF_MANA_PIECE | 189 | 706 |  |  | `0x0B2ABA` |
| `0x2E8F52` | `$EE:8F52` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2E8F5A` | `$EE:8F5A` | TRIALS_OF_MANA_PIECE | 40 | 62 |  |  |  |
| `0x2E8F82` | `$EE:8F82` | TRIALS_OF_MANA_PIECE | 11 | 26 |  |  |  |
| `0x2E8F8D` | `$EE:8F8D` | TRIALS_OF_MANA_PIECE | 27 | 58 |  |  |  |
| `0x2E8FA8` | `$EE:8FA8` | TRIALS_OF_MANA_PIECE | 19 | 50 |  |  |  |
| `0x2E8FBB` | `$EE:8FBB` | TRIALS_OF_MANA_PIECE | 5 | 30 |  |  |  |
| `0x2E8FC0` | `$EE:8FC0` | TRIALS_OF_MANA_PIECE | 8 | 30 |  |  |  |
| `0x2E8FC8` | `$EE:8FC8` | TRIALS_OF_MANA_PIECE | 10 | 20 |  |  |  |
| `0x2E8FD2` | `$EE:8FD2` | TRIALS_OF_MANA_PIECE | 5 | 20 |  |  |  |
| `0x2E8FD7` | `$EE:8FD7` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2E8FDD` | `$EE:8FDD` | TRIALS_OF_MANA_PIECE | 5 | 12 |  |  |  |
| `0x2E8FEC` | `$EE:8FEC` | TRIALS_OF_MANA_PIECE | 169 | 610 |  |  | `0x0B2D26` |
| `0x2E9095` | `$EE:9095` | TRIALS_OF_MANA_PIECE | 190 | 610 |  |  | `0x0B2D2A` |
| `0x2E9153` | `$EE:9153` | TRIALS_OF_MANA_PIECE | 297 | 990 |  |  | `0x0B2D2E` |
| `0x2E927C` | `$EE:927C` | TRIALS_OF_MANA_PIECE | 412 | 990 |  |  | `0x0B2D32` |
| `0x2E9418` | `$EE:9418` | TRIALS_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x2E9421` | `$EE:9421` | TRIALS_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x2E9433` | `$EE:9433` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2E9437` | `$EE:9437` | TRIALS_OF_MANA_PIECE | 328 | 898 |  |  |  |
| `0x2E957F` | `$EE:957F` | TRIALS_OF_MANA_PIECE | 229 | 1026 |  |  |  |
| `0x2E9664` | `$EE:9664` | TRIALS_OF_MANA_PIECE | 148 | 1026 |  |  |  |
| `0x2E96F8` | `$EE:96F8` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2E9706` | `$EE:9706` | TRIALS_OF_MANA_PIECE | 298 | 1026 |  |  |  |
| `0x2E9830` | `$EE:9830` | TRIALS_OF_MANA_PIECE | 237 | 1026 |  |  |  |
| `0x2E991D` | `$EE:991D` | TRIALS_OF_MANA_PIECE | 127 | 514 |  |  |  |
| `0x2E999C` | `$EE:999C` | TRIALS_OF_MANA_PIECE | 118 | 514 |  |  |  |
| `0x2E9A12` | `$EE:9A12` | TRIALS_OF_MANA_PIECE | 120 | 514 |  |  |  |
| `0x2E9A8A` | `$EE:9A8A` | TRIALS_OF_MANA_PIECE | 131 | 514 |  |  |  |
| `0x2E9B0D` | `$EE:9B0D` | TRIALS_OF_MANA_PIECE | 196 | 514 |  |  | `0x0B2E76` |
| `0x2E9BD1` | `$EE:9BD1` | TRIALS_OF_MANA_PIECE | 125 | 514 |  |  | `0x0B2E7A` |
| `0x2E9C4E` | `$EE:9C4E` | TRIALS_OF_MANA_PIECE | 153 | 514 |  |  | `0x0B2E6E` |
| `0x2E9CE7` | `$EE:9CE7` | TRIALS_OF_MANA_PIECE | 150 | 514 |  |  | `0x0B2E72` |
| `0x2E9D7D` | `$EE:9D7D` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2E9D81` | `$EE:9D81` | TRIALS_OF_MANA_PIECE | 16 | 26 |  |  |  |
| `0x2E9D91` | `$EE:9D91` | TRIALS_OF_MANA_PIECE | 21 | 38 |  |  |  |
| `0x2E9DA6` | `$EE:9DA6` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2E9DBA` | `$EE:9DBA` | TRIALS_OF_MANA_PIECE | 89 | 182 |  |  |  |
| `0x2E9E13` | `$EE:9E13` | TRIALS_OF_MANA_PIECE | 44 | 128 |  |  |  |
| `0x2E9E3F` | `$EE:9E3F` | TRIALS_OF_MANA_PIECE | 85 | 182 |  |  |  |
| `0x2E9E94` | `$EE:9E94` | TRIALS_OF_MANA_PIECE | 46 | 128 |  |  |  |
| `0x2E9EC2` | `$EE:9EC2` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2E9ED3` | `$EE:9ED3` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2E9EDF` | `$EE:9EDF` | TRIALS_OF_MANA_PIECE | 72 | 170 |  |  |  |
| `0x2E9F3D` | `$EE:9F3D` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2E9F49` | `$EE:9F49` | TRIALS_OF_MANA_PIECE | 9 | 16 |  |  |  |
| `0x2E9F52` | `$EE:9F52` | TRIALS_OF_MANA_PIECE | 72 | 170 |  |  |  |
| `0x2E9F9A` | `$EE:9F9A` | TRIALS_OF_MANA_PIECE | 11 | 18 |  |  |  |
| `0x2E9FA5` | `$EE:9FA5` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2E9FA9` | `$EE:9FA9` | TRIALS_OF_MANA_PIECE | 17 | 82 |  |  |  |
| `0x2E9FBA` | `$EE:9FBA` | TRIALS_OF_MANA_PIECE | 131 | 2050 |  |  | `0x0B2C14` |
| `0x2EA03D` | `$EE:A03D` | TRIALS_OF_MANA_PIECE | 19 | 32 |  |  |  |
| `0x2EA050` | `$EE:A050` | TRIALS_OF_MANA_PIECE | 159 | 514 |  |  |  |
| `0x2EA0EF` | `$EE:A0EF` | TRIALS_OF_MANA_PIECE | 124 | 272 |  |  |  |
| `0x2EA16B` | `$EE:A16B` | TRIALS_OF_MANA_PIECE | 7 | 14 |  |  |  |
| `0x2EA172` | `$EE:A172` | TRIALS_OF_MANA_PIECE | 67 | 1026 |  |  |  |
| `0x2EA1B5` | `$EE:A1B5` | TRIALS_OF_MANA_PIECE | 25 | 42 |  |  |  |
| `0x2EA1CE` | `$EE:A1CE` | TRIALS_OF_MANA_PIECE | 13 | 18 |  |  |  |
| `0x2EA1DB` | `$EE:A1DB` | TRIALS_OF_MANA_PIECE | 14 | 18 |  |  |  |
| `0x2EA1E9` | `$EE:A1E9` | TRIALS_OF_MANA_PIECE | 47 | 110 |  |  |  |
| `0x2EA218` | `$EE:A218` | TRIALS_OF_MANA_PIECE | 8 | 50 |  |  |  |
| `0x2EA220` | `$EE:A220` | TRIALS_OF_MANA_PIECE | 53 | 170 |  |  |  |
| `0x2EA255` | `$EE:A255` | TRIALS_OF_MANA_PIECE | 25 | 50 |  |  |  |
| `0x2EA26E` | `$EE:A26E` | TRIALS_OF_MANA_PIECE | 66 | 226 |  |  |  |
| `0x2EA2B0` | `$EE:A2B0` | TRIALS_OF_MANA_PIECE | 49 | 86 |  |  |  |
| `0x2EA2E1` | `$EE:A2E1` | TRIALS_OF_MANA_PIECE | 65 | 184 |  |  |  |
| `0x2EA322` | `$EE:A322` | TRIALS_OF_MANA_PIECE | 84 | 162 |  |  |  |
| `0x2EA376` | `$EE:A376` | TRIALS_OF_MANA_PIECE | 10 | 22 |  |  |  |
| `0x2EA380` | `$EE:A380` | TRIALS_OF_MANA_PIECE | 6 | 20 |  |  |  |
| `0x2EA386` | `$EE:A386` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EA38A` | `$EE:A38A` | TRIALS_OF_MANA_PIECE | 59 | 142 |  |  |  |
| `0x2EA3C5` | `$EE:A3C5` | TRIALS_OF_MANA_PIECE | 5 | 26 |  |  |  |
| `0x2EA3CA` | `$EE:A3CA` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2EA3CF` | `$EE:A3CF` | TRIALS_OF_MANA_PIECE | 61 | 226 |  |  |  |
| `0x2EA40C` | `$EE:A40C` | TRIALS_OF_MANA_PIECE | 32 | 86 |  |  |  |
| `0x2EA42C` | `$EE:A42C` | TRIALS_OF_MANA_PIECE | 14 | 20 |  |  |  |
| `0x2EA43A` | `$EE:A43A` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2EA445` | `$EE:A445` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2EA4C9` | `$EE:A4C9` | TRIALS_OF_MANA_PIECE | 22 | 50 |  |  |  |
| `0x2EA4DF` | `$EE:A4DF` | TRIALS_OF_MANA_PIECE | 28 | 66 |  |  |  |
| `0x2EA4FB` | `$EE:A4FB` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EA503` | `$EE:A503` | TRIALS_OF_MANA_PIECE | 181 | 562 |  |  |  |
| `0x2EA5B8` | `$EE:A5B8` | TRIALS_OF_MANA_PIECE | 41 | 82 |  |  |  |
| `0x2EA5E1` | `$EE:A5E1` | TRIALS_OF_MANA_PIECE | 55 | 162 |  |  |  |
| `0x2EA618` | `$EE:A618` | TRIALS_OF_MANA_PIECE | 84 | 1218 |  |  |  |
| `0x2EA66C` | `$EE:A66C` | TRIALS_OF_MANA_PIECE | 934 | 2242 |  |  |  |
| `0x2EAA12` | `$EE:AA12` | TRIALS_OF_MANA_PIECE | 538 | 8194 |  |  |  |
| `0x2EAC2C` | `$EE:AC2C` | TRIALS_OF_MANA_PIECE | 516 | 8194 |  |  | `0x0B2E94`, `0x0B2EA8` |
| `0x2EAE30` | `$EE:AE30` | TRIALS_OF_MANA_PIECE | 136 | 1794 |  |  |  |
| `0x2EAEB8` | `$EE:AEB8` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2EAEC3` | `$EE:AEC3` | TRIALS_OF_MANA_PIECE | 17 | 26 |  |  |  |
| `0x2EAEED` | `$EE:AEED` | TRIALS_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x2EAEFF` | `$EE:AEFF` | TRIALS_OF_MANA_PIECE | 306 | 1162 |  |  |  |
| `0x2EB031` | `$EE:B031` | TRIALS_OF_MANA_PIECE | 298 | 1162 |  |  |  |
| `0x2EB15B` | `$EE:B15B` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2EB163` | `$EE:B163` | TRIALS_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x2EB169` | `$EE:B169` | TRIALS_OF_MANA_PIECE | 532 | 2690 |  |  | `0x0B48E4` |
| `0x2EB37D` | `$EE:B37D` | TRIALS_OF_MANA_PIECE | 1247 | 2690 |  |  | `0x0B48E8` |
| `0x2EB85C` | `$EE:B85C` | TRIALS_OF_MANA_PIECE | 198 | 674 |  |  | `0x0B4924` |
| `0x2EB922` | `$EE:B922` | TRIALS_OF_MANA_PIECE | 329 | 674 |  |  | `0x0B4928` |
| `0x2EBA6B` | `$EE:BA6B` | TRIALS_OF_MANA_PIECE | 370 | 1010 |  |  | `0x0B492C` |
| `0x2EBBDD` | `$EE:BBDD` | TRIALS_OF_MANA_PIECE | 517 | 1010 |  |  | `0x0B4930` |
| `0x2EBDE2` | `$EE:BDE2` | TRIALS_OF_MANA_PIECE | 485 | 1010 |  |  | `0x0B4934` |
| `0x2EBFC7` | `$EE:BFC7` | TRIALS_OF_MANA_PIECE | 504 | 1010 |  |  | `0x0B4938` |
| `0x2EC1BF` | `$EE:C1BF` | TRIALS_OF_MANA_PIECE | 245 | 898 |  |  | `0x0B493C` |
| `0x2EC2B4` | `$EE:C2B4` | TRIALS_OF_MANA_PIECE | 190 | 898 |  |  |  |
| `0x2EC372` | `$EE:C372` | TRIALS_OF_MANA_PIECE | 298 | 610 |  |  |  |
| `0x2EC49C` | `$EE:C49C` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2EC4A2` | `$EE:C4A2` | TRIALS_OF_MANA_PIECE | 5 | 14 |  |  |  |
| `0x2EC4A7` | `$EE:C4A7` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2EC4B2` | `$EE:C4B2` | TRIALS_OF_MANA_PIECE | 9 | 18 |  |  |  |
| `0x2EC4BB` | `$EE:C4BB` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EC4BF` | `$EE:C4BF` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2EC4CB` | `$EE:C4CB` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2EC4D1` | `$EE:C4D1` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2EC4D7` | `$EE:C4D7` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2EC4DC` | `$EE:C4DC` | TRIALS_OF_MANA_PIECE | 12 | 32 |  |  |  |
| `0x2EC4E8` | `$EE:C4E8` | TRIALS_OF_MANA_PIECE | 24 | 44 |  |  |  |
| `0x2EC500` | `$EE:C500` | TRIALS_OF_MANA_PIECE | 157 | 674 |  |  |  |
| `0x2EC59D` | `$EE:C59D` | TRIALS_OF_MANA_PIECE | 298 | 674 |  |  |  |
| `0x2EC6C7` | `$EE:C6C7` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EC6CF` | `$EE:C6CF` | TRIALS_OF_MANA_PIECE | 7 | 42 |  |  |  |
| `0x2EC6D6` | `$EE:C6D6` | TRIALS_OF_MANA_PIECE | 42 | 86 |  |  |  |
| `0x2EC700` | `$EE:C700` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EC703` | `$EE:C703` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EC706` | `$EE:C706` | TRIALS_OF_MANA_PIECE | 10 | 20 |  |  |  |
| `0x2EC710` | `$EE:C710` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EC718` | `$EE:C718` | TRIALS_OF_MANA_PIECE | 10 | 26 |  |  |  |
| `0x2EC722` | `$EE:C722` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EC72A` | `$EE:C72A` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2EC730` | `$EE:C730` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EC734` | `$EE:C734` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EC737` | `$EE:C737` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EC73A` | `$EE:C73A` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EC73E` | `$EE:C73E` | TRIALS_OF_MANA_PIECE | 8 | 18 |  |  |  |
| `0x2EC746` | `$EE:C746` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EC74A` | `$EE:C74A` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2EC74F` | `$EE:C74F` | TRIALS_OF_MANA_PIECE | 185 | 2178 |  |  | `0x0B30A4` |
| `0x2EC808` | `$EE:C808` | TRIALS_OF_MANA_PIECE | 188 | 2178 |  |  | `0x0B30AE` |
| `0x2EC8C4` | `$EE:C8C4` | TRIALS_OF_MANA_PIECE | 20 | 42 |  |  |  |
| `0x2EC8D8` | `$EE:C8D8` | TRIALS_OF_MANA_PIECE | 21 | 34 |  |  |  |
| `0x2EC8ED` | `$EE:C8ED` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2EC905` | `$EE:C905` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2EC910` | `$EE:C910` | TRIALS_OF_MANA_PIECE | 97 | 258 |  |  |  |
| `0x2EC971` | `$EE:C971` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2EC98B` | `$EE:C98B` | TRIALS_OF_MANA_PIECE | 246 | 450 |  |  |  |
| `0x2ECA81` | `$EE:CA81` | TRIALS_OF_MANA_PIECE | 31 | 450 |  |  | `0x0B48EC` |
| `0x2ECAA0` | `$EE:CAA0` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2ECAA5` | `$EE:CAA5` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2ECAAD` | `$EE:CAAD` | TRIALS_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x2ECABF` | `$EE:CABF` | TRIALS_OF_MANA_PIECE | 30 | 50 |  |  |  |
| `0x2ECADD` | `$EE:CADD` | TRIALS_OF_MANA_PIECE | 40 | 82 |  |  |  |
| `0x2ECB05` | `$EE:CB05` | TRIALS_OF_MANA_PIECE | 51 | 98 |  |  |  |
| `0x2ECB38` | `$EE:CB38` | TRIALS_OF_MANA_PIECE | 62 | 114 |  |  |  |
| `0x2ECB7A` | `$EE:CB7A` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2ECB95` | `$EE:CB95` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2ECBA3` | `$EE:CBA3` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2ECBB2` | `$EE:CBB2` | TRIALS_OF_MANA_PIECE | 16 | 26 |  |  |  |
| `0x2ECBC2` | `$EE:CBC2` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2ECBCF` | `$EE:CBCF` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2ECBDD` | `$EE:CBDD` | TRIALS_OF_MANA_PIECE | 150 | 642 |  |  |  |
| `0x2ECC73` | `$EE:CC73` | TRIALS_OF_MANA_PIECE | 268 | 1218 |  |  | `0x0B1BA2` |
| `0x2ECD7F` | `$EE:CD7F` | TRIALS_OF_MANA_PIECE | 376 | 2434 |  |  |  |
| `0x2ECEF7` | `$EE:CEF7` | TRIALS_OF_MANA_PIECE | 16 | 152 |  |  |  |
| `0x2ECF07` | `$EE:CF07` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2ECF14` | `$EE:CF14` | TRIALS_OF_MANA_PIECE | 102 | 450 |  |  | `0x0B3164` |
| `0x2ECF7A` | `$EE:CF7A` | TRIALS_OF_MANA_PIECE | 192 | 450 |  |  |  |
| `0x2ED03A` | `$EE:D03A` | TRIALS_OF_MANA_PIECE | 133 | 450 |  |  | `0x0B3178` |
| `0x2ED0BF` | `$EE:D0BF` | TRIALS_OF_MANA_PIECE | 217 | 450 |  |  | `0x0B317C` |
| `0x2ED198` | `$EE:D198` | TRIALS_OF_MANA_PIECE | 20 | 32 |  |  |  |
| `0x2ED1AC` | `$EE:D1AC` | TRIALS_OF_MANA_PIECE | 18 | 32 |  |  |  |
| `0x2ED1E6` | `$EE:D1E6` | TRIALS_OF_MANA_PIECE | 19 | 32 |  |  |  |
| `0x2ED1F9` | `$EE:D1F9` | TRIALS_OF_MANA_PIECE | 18 | 32 |  |  |  |
| `0x2ED20B` | `$EE:D20B` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2ED225` | `$EE:D225` | TRIALS_OF_MANA_PIECE | 59 | 200 |  |  |  |
| `0x2ED260` | `$EE:D260` | TRIALS_OF_MANA_PIECE | 31 | 58 |  |  |  |
| `0x2ED27F` | `$EE:D27F` | TRIALS_OF_MANA_PIECE | 29 | 66 |  |  |  |
| `0x2ED29C` | `$EE:D29C` | TRIALS_OF_MANA_PIECE | 28 | 72 |  |  |  |
| `0x2ED2B8` | `$EE:D2B8` | TRIALS_OF_MANA_PIECE | 50 | 86 |  |  |  |
| `0x2ED2EA` | `$EE:D2EA` | TRIALS_OF_MANA_PIECE | 31 | 82 |  |  |  |
| `0x2ED309` | `$EE:D309` | TRIALS_OF_MANA_PIECE | 42 | 82 |  |  |  |
| `0x2ED333` | `$EE:D333` | TRIALS_OF_MANA_PIECE | 98 | 218 |  |  |  |
| `0x2ED395` | `$EE:D395` | TRIALS_OF_MANA_PIECE | 92 | 218 |  |  |  |
| `0x2ED3F1` | `$EE:D3F1` | TRIALS_OF_MANA_PIECE | 33 | 86 |  |  |  |
| `0x2ED412` | `$EE:D412` | TRIALS_OF_MANA_PIECE | 56 | 114 |  |  |  |
| `0x2ED44A` | `$EE:D44A` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2ED44E` | `$EE:D44E` | TRIALS_OF_MANA_PIECE | 7 | 62 |  |  |  |
| `0x2ED455` | `$EE:D455` | TRIALS_OF_MANA_PIECE | 34 | 62 |  |  |  |
| `0x2ED477` | `$EE:D477` | TRIALS_OF_MANA_PIECE | 11 | 18 |  |  |  |
| `0x2ED482` | `$EE:D482` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2ED48C` | `$EE:D48C` | TRIALS_OF_MANA_PIECE | 11 | 18 |  |  |  |
| `0x2ED497` | `$EE:D497` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2ED4A5` | `$EE:D4A5` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2ED4B4` | `$EE:D4B4` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2ED4C2` | `$EE:D4C2` | TRIALS_OF_MANA_PIECE | 93 | 200 |  |  |  |
| `0x2ED51F` | `$EE:D51F` | TRIALS_OF_MANA_PIECE | 73 | 200 |  |  |  |
| `0x2ED568` | `$EE:D568` | TRIALS_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x2ED57A` | `$EE:D57A` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2ED58E` | `$EE:D58E` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2ED5A2` | `$EE:D5A2` | TRIALS_OF_MANA_PIECE | 47 | 68 |  |  |  |
| `0x2ED5D1` | `$EE:D5D1` | TRIALS_OF_MANA_PIECE | 38 | 68 |  |  |  |
| `0x2ED5F7` | `$EE:D5F7` | TRIALS_OF_MANA_PIECE | 22 | 34 |  |  |  |
| `0x2ED60D` | `$EE:D60D` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2ED61F` | `$EE:D61F` | TRIALS_OF_MANA_PIECE | 158 | 344 |  |  |  |
| `0x2ED6BD` | `$EE:D6BD` | TRIALS_OF_MANA_PIECE | 8 | 18 |  |  |  |
| `0x2ED6C5` | `$EE:D6C5` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2ED6CF` | `$EE:D6CF` | TRIALS_OF_MANA_PIECE | 90 | 178 |  |  |  |
| `0x2ED729` | `$EE:D729` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2ED737` | `$EE:D737` | TRIALS_OF_MANA_PIECE | 63 | 130 |  |  |  |
| `0x2ED776` | `$EE:D776` | TRIALS_OF_MANA_PIECE | 34 | 62 |  |  |  |
| `0x2ED798` | `$EE:D798` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2ED7A7` | `$EE:D7A7` | TRIALS_OF_MANA_PIECE | 279 | 562 |  |  |  |
| `0x2ED8BE` | `$EE:D8BE` | TRIALS_OF_MANA_PIECE | 154 | 562 |  |  | `0x0B351C` |
| `0x2ED958` | `$EE:D958` | TRIALS_OF_MANA_PIECE | 228 | 562 |  |  | `0x0B3520` |
| `0x2EDA3C` | `$EE:DA3C` | TRIALS_OF_MANA_PIECE | 163 | 674 |  |  | `0x0B3524` |
| `0x2EDADF` | `$EE:DADF` | TRIALS_OF_MANA_PIECE | 237 | 674 |  |  | `0x0B3528` |
| `0x2EDBCC` | `$EE:DBCC` | TRIALS_OF_MANA_PIECE | 119 | 450 |  |  | `0x0B352C`, `0x0B3594` |
| `0x2EDC43` | `$EE:DC43` | TRIALS_OF_MANA_PIECE | 146 | 450 |  |  | `0x0B3530` |
| `0x2EDCD5` | `$EE:DCD5` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EDCDD` | `$EE:DCDD` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EDCE5` | `$EE:DCE5` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EDCE8` | `$EE:DCE8` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EDCEC` | `$EE:DCEC` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EDCF0` | `$EE:DCF0` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2EDCFD` | `$EE:DCFD` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2EDD0B` | `$EE:DD0B` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2EDD11` | `$EE:DD11` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EDD15` | `$EE:DD15` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2EDD23` | `$EE:DD23` | TRIALS_OF_MANA_PIECE | 27 | 52 |  |  |  |
| `0x2EDD3E` | `$EE:DD3E` | TRIALS_OF_MANA_PIECE | 27 | 58 |  |  |  |
| `0x2EDD59` | `$EE:DD59` | TRIALS_OF_MANA_PIECE | 37 | 72 |  |  |  |
| `0x2EDD7E` | `$EE:DD7E` | TRIALS_OF_MANA_PIECE | 27 | 52 |  |  |  |
| `0x2EDD99` | `$EE:DD99` | TRIALS_OF_MANA_PIECE | 8 | 32 |  |  |  |
| `0x2EDDA1` | `$EE:DDA1` | TRIALS_OF_MANA_PIECE | 27 | 52 |  |  |  |
| `0x2EDDBC` | `$EE:DDBC` | TRIALS_OF_MANA_PIECE | 40 | 86 |  |  |  |
| `0x2EDDE4` | `$EE:DDE4` | TRIALS_OF_MANA_PIECE | 188 | 674 |  |  | `0x0B368A` |
| `0x2EDEA0` | `$EE:DEA0` | TRIALS_OF_MANA_PIECE | 243 | 674 |  |  | `0x0B3694` |
| `0x2EDF93` | `$EE:DF93` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2EDF9F` | `$EE:DF9F` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EDFA3` | `$EE:DFA3` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EDFAB` | `$EE:DFAB` | TRIALS_OF_MANA_PIECE | 251 | 770 |  |  |  |
| `0x2EE0A6` | `$EE:E0A6` | TRIALS_OF_MANA_PIECE | 261 | 770 |  |  |  |
| `0x2EE1AB` | `$EE:E1AB` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2EE1B5` | `$EE:E1B5` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2EE1BA` | `$EE:E1BA` | TRIALS_OF_MANA_PIECE | 22 | 42 |  |  |  |
| `0x2EE1D0` | `$EE:E1D0` | TRIALS_OF_MANA_PIECE | 5 | 14 |  |  |  |
| `0x2EE1D5` | `$EE:E1D5` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2EE1E0` | `$EE:E1E0` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EE1E8` | `$EE:E1E8` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2EE1ED` | `$EE:E1ED` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EE1F1` | `$EE:E1F1` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EE1F5` | `$EE:E1F5` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EE1F8` | `$EE:E1F8` | TRIALS_OF_MANA_PIECE | 5 | 26 |  |  |  |
| `0x2EE1FD` | `$EE:E1FD` | TRIALS_OF_MANA_PIECE | 8 | 26 |  |  |  |
| `0x2EE205` | `$EE:E205` | TRIALS_OF_MANA_PIECE | 344 | 1154 |  |  |  |
| `0x2EE35D` | `$EE:E35D` | TRIALS_OF_MANA_PIECE | 270 | 1154 |  |  |  |
| `0x2EE46B` | `$EE:E46B` | TRIALS_OF_MANA_PIECE | 277 | 954 |  |  |  |
| `0x2EE580` | `$EE:E580` | TRIALS_OF_MANA_PIECE | 105 | 282 |  |  |  |
| `0x2EE5E9` | `$EE:E5E9` | TRIALS_OF_MANA_PIECE | 261 | 954 |  |  |  |
| `0x2EE6EE` | `$EE:E6EE` | TRIALS_OF_MANA_PIECE | 74 | 282 |  |  |  |
| `0x2EE738` | `$EE:E738` | TRIALS_OF_MANA_PIECE | 409 | 1154 |  |  |  |
| `0x2EE8D1` | `$EE:E8D1` | TRIALS_OF_MANA_PIECE | 366 | 1154 |  |  |  |
| `0x2EEA3F` | `$EE:EA3F` | TRIALS_OF_MANA_PIECE | 432 | 1154 |  |  |  |
| `0x2EEBEF` | `$EE:EBEF` | TRIALS_OF_MANA_PIECE | 329 | 1154 |  |  |  |
| `0x2EED38` | `$EE:ED38` | TRIALS_OF_MANA_PIECE | 300 | 954 |  |  |  |
| `0x2EEE64` | `$EE:EE64` | TRIALS_OF_MANA_PIECE | 253 | 954 |  |  |  |
| `0x2EEF61` | `$EE:EF61` | TRIALS_OF_MANA_PIECE | 436 | 1154 |  |  |  |
| `0x2EF115` | `$EE:F115` | TRIALS_OF_MANA_PIECE | 343 | 1154 |  |  |  |
| `0x2EF26C` | `$EE:F26C` | TRIALS_OF_MANA_PIECE | 6 | 18 |  |  |  |
| `0x2EF272` | `$EE:F272` | TRIALS_OF_MANA_PIECE | 5 | 18 |  |  |  |
| `0x2EF277` | `$EE:F277` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2EF27C` | `$EE:F27C` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EF280` | `$EE:F280` | TRIALS_OF_MANA_PIECE | 14 | 18 |  |  |  |
| `0x2EF28E` | `$EE:F28E` | TRIALS_OF_MANA_PIECE | 8 | 18 |  |  |  |
| `0x2EF296` | `$EE:F296` | TRIALS_OF_MANA_PIECE | 9 | 18 |  |  |  |
| `0x2EF29F` | `$EE:F29F` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EF2A3` | `$EE:F2A3` | TRIALS_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x2EF2AE` | `$EE:F2AE` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EF2B7` | `$EE:F2B7` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EF2BA` | `$EE:F2BA` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EF2BE` | `$EE:F2BE` | TRIALS_OF_MANA_PIECE | 12 | 18 |  |  |  |
| `0x2EF2CA` | `$EE:F2CA` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2EF2CE` | `$EE:F2CE` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2EF2D1` | `$EE:F2D1` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2EF2E0` | `$EE:F2E0` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2EF2EE` | `$EE:F2EE` | TRIALS_OF_MANA_PIECE | 11 | 22 |  |  |  |
| `0x2EF2F9` | `$EE:F2F9` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2EF305` | `$EE:F305` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2EF311` | `$EE:F311` | TRIALS_OF_MANA_PIECE | 30 | 58 |  |  |  |
| `0x2EF32F` | `$EE:F32F` | TRIALS_OF_MANA_PIECE | 30 | 58 |  |  |  |
| `0x2EF34D` | `$EE:F34D` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2EF35A` | `$EE:F35A` | TRIALS_OF_MANA_PIECE | 13 | 26 |  |  |  |
| `0x2EF367` | `$EE:F367` | TRIALS_OF_MANA_PIECE | 32 | 58 |  |  |  |
| `0x2EF387` | `$EE:F387` | TRIALS_OF_MANA_PIECE | 30 | 58 |  |  |  |
| `0x2EF3A5` | `$EE:F3A5` | TRIALS_OF_MANA_PIECE | 20 | 32 |  |  |  |
| `0x2EF3B9` | `$EE:F3B9` | TRIALS_OF_MANA_PIECE | 16 | 32 |  |  |  |
| `0x2EF3C9` | `$EE:F3C9` | TRIALS_OF_MANA_PIECE | 21 | 42 |  |  |  |
| `0x2EF3DE` | `$EE:F3DE` | TRIALS_OF_MANA_PIECE | 23 | 42 |  |  |  |
| `0x2EF3F5` | `$EE:F3F5` | TRIALS_OF_MANA_PIECE | 249 | 450 |  |  | `0x0B38E4` |
| `0x2EF4EE` | `$EE:F4EE` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2EF4F9` | `$EE:F4F9` | TRIALS_OF_MANA_PIECE | 75 | 222 |  |  |  |
| `0x2EF544` | `$EE:F544` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2EF54C` | `$EE:F54C` | TRIALS_OF_MANA_PIECE | 80 | 162 |  |  |  |
| `0x2EF59C` | `$EE:F59C` | TRIALS_OF_MANA_PIECE | 49 | 82 |  |  |  |
| `0x2EF5CD` | `$EE:F5CD` | TRIALS_OF_MANA_PIECE | 58 | 112 |  |  |  |
| `0x2EF607` | `$EE:F607` | TRIALS_OF_MANA_PIECE | 85 | 222 |  |  |  |
| `0x2EF65C` | `$EE:F65C` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2EF670` | `$EE:F670` | TRIALS_OF_MANA_PIECE | 68 | 130 |  |  |  |
| `0x2EF6B4` | `$EE:F6B4` | TRIALS_OF_MANA_PIECE | 73 | 146 |  |  |  |
| `0x2EF6FD` | `$EE:F6FD` | TRIALS_OF_MANA_PIECE | 60 | 122 |  |  |  |
| `0x2EF739` | `$EE:F739` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2EF747` | `$EE:F747` | TRIALS_OF_MANA_PIECE | 74 | 146 |  |  |  |
| `0x2EF791` | `$EE:F791` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2EF7A2` | `$EE:F7A2` | TRIALS_OF_MANA_PIECE | 204 | 450 |  |  |  |
| `0x2EF86E` | `$EE:F86E` | TRIALS_OF_MANA_PIECE | 15 | 34 |  |  |  |
| `0x2EF87D` | `$EE:F87D` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2EF885` | `$EE:F885` | TRIALS_OF_MANA_PIECE | 123 | 1922 |  |  |  |
| `0x2EF900` | `$EE:F900` | TRIALS_OF_MANA_PIECE | 123 | 1922 |  |  |  |
| `0x2EF97B` | `$EE:F97B` | TRIALS_OF_MANA_PIECE | 353 | 1666 |  |  |  |
| `0x2EFADC` | `$EE:FADC` | TRIALS_OF_MANA_PIECE | 543 | 1666 |  |  |  |
| `0x2EFCFB` | `$EE:FCFB` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2EFD00` | `$EE:FD00` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2EFD05` | `$EE:FD05` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2EFD0A` | `$EE:FD0A` | TRIALS_OF_MANA_PIECE | 73 | 514 |  |  | `0x0B40D2` |
| `0x2EFD53` | `$EE:FD53` | TRIALS_OF_MANA_PIECE | 185 | 514 |  |  | `0x0B40D6` |
| `0x2EFE26` | `$EE:FE26` | TRIALS_OF_MANA_PIECE | 430 | 1026 |  |  |  |
| `0x2EFFD4` | `$EE:FFD4` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2EFFDA` | `$EE:FFDA` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2EFFE0` | `$EE:FFE0` | TRIALS_OF_MANA_PIECE | 101 | 450 |  |  | `0x0B392E` |
| `0x2F004D` | `$EF:004D` | TRIALS_OF_MANA_PIECE | 199 | 1154 |  |  |  |
| `0x2F0114` | `$EF:0114` | TRIALS_OF_MANA_PIECE | 302 | 1154 |  |  |  |
| `0x2F0242` | `$EF:0242` | TRIALS_OF_MANA_PIECE | 195 | 1154 |  |  | `0x0B40DA` |
| `0x2F0305` | `$EF:0305` | TRIALS_OF_MANA_PIECE | 264 | 1154 |  |  | `0x0B40DE` |
| `0x2F040D` | `$EF:040D` | TRIALS_OF_MANA_PIECE | 221 | 450 |  |  | `0x0B3932` |
| `0x2F04EA` | `$EF:04EA` | TRIALS_OF_MANA_PIECE | 174 | 450 |  |  | `0x0B3936` |
| `0x2F0598` | `$EF:0598` | TRIALS_OF_MANA_PIECE | 27 | 42 |  |  |  |
| `0x2F0856` | `$EF:0856` | TRIALS_OF_MANA_PIECE | 79 | 450 |  |  | `0x0B1642` |
| `0x2F08A5` | `$EF:08A5` | TRIALS_OF_MANA_PIECE | 123 | 450 |  |  | `0x0B164C` |
| `0x2F0920` | `$EF:0920` | TRIALS_OF_MANA_PIECE | 328 | 674 |  |  | `0x0B3956` |
| `0x2F0A68` | `$EF:0A68` | TRIALS_OF_MANA_PIECE | 155 | 674 |  |  | `0x0B395A` |
| `0x2F0B03` | `$EF:0B03` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2F0B09` | `$EF:0B09` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2F0B13` | `$EF:0B13` | TRIALS_OF_MANA_PIECE | 348 | 674 |  |  | `0x0B395E` |
| `0x2F0C6F` | `$EF:0C6F` | TRIALS_OF_MANA_PIECE | 196 | 674 |  |  | `0x0B3962` |
| `0x2F0D33` | `$EF:0D33` | TRIALS_OF_MANA_PIECE | 231 | 1154 |  |  | `0x0B357C` |
| `0x2F0E1A` | `$EF:0E1A` | TRIALS_OF_MANA_PIECE | 229 | 1154 |  |  | `0x0B3580` |
| `0x2F0EFF` | `$EF:0EFF` | TRIALS_OF_MANA_PIECE | 1797 | 6402 |  |  | `0x0B3584` |
| `0x2F1604` | `$EF:1604` | TRIALS_OF_MANA_PIECE | 1516 | 6402 |  |  | `0x0B3588` |
| `0x2F1BF0` | `$EF:1BF0` | TRIALS_OF_MANA_PIECE | 496 | 1538 |  |  | `0x0B358C` |
| `0x2F1DE0` | `$EF:1DE0` | TRIALS_OF_MANA_PIECE | 522 | 1538 |  |  | `0x0B3590` |
| `0x2F1FEA` | `$EF:1FEA` | TRIALS_OF_MANA_PIECE | 73 | 222 |  |  |  |
| `0x2F2033` | `$EF:2033` | TRIALS_OF_MANA_PIECE | 174 | 506 |  |  |  |
| `0x2F20E1` | `$EF:20E1` | TRIALS_OF_MANA_PIECE | 279 | 506 |  |  |  |
| `0x2F21F8` | `$EF:21F8` | TRIALS_OF_MANA_PIECE | 110 | 506 |  |  |  |
| `0x2F2375` | `$EF:2375` | TRIALS_OF_MANA_PIECE | 119 | 450 |  |  |  |
| `0x2F23EC` | `$EF:23EC` | TRIALS_OF_MANA_PIECE | 192 | 450 |  |  | `0x0B46D8` |
| `0x2F24AC` | `$EF:24AC` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2F24C7` | `$EF:24C7` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2F24D8` | `$EF:24D8` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2F24F6` | `$EF:24F6` | TRIALS_OF_MANA_PIECE | 7 | 12 |  |  |  |
| `0x2F2507` | `$EF:2507` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2F2526` | `$EF:2526` | TRIALS_OF_MANA_PIECE | 9 | 12 |  |  |  |
| `0x2F252F` | `$EF:252F` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2F2539` | `$EF:2539` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2F2543` | `$EF:2543` | TRIALS_OF_MANA_PIECE | 12 | 18 |  |  |  |
| `0x2F2561` | `$EF:2561` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2F2565` | `$EF:2565` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2F256A` | `$EF:256A` | TRIALS_OF_MANA_PIECE | 184 | 898 |  |  | `0x0B3966` |
| `0x2F2622` | `$EF:2622` | TRIALS_OF_MANA_PIECE | 398 | 898 |  |  | `0x0B396A` |
| `0x2F27B0` | `$EF:27B0` | TRIALS_OF_MANA_PIECE | 338 | 1346 |  |  | `0x0B396E` |
| `0x2F2902` | `$EF:2902` | TRIALS_OF_MANA_PIECE | 579 | 1346 |  |  | `0x0B3972` |
| `0x2F2B45` | `$EF:2B45` | TRIALS_OF_MANA_PIECE | 291 | 1010 |  |  | `0x0B3976` |
| `0x2F2C68` | `$EF:2C68` | TRIALS_OF_MANA_PIECE | 466 | 1010 |  |  | `0x0B397A` |
| `0x2F2E3A` | `$EF:2E3A` | TRIALS_OF_MANA_PIECE | 130 | 450 |  |  | `0x0B397E` |
| `0x2F2EBC` | `$EF:2EBC` | TRIALS_OF_MANA_PIECE | 208 | 450 |  |  | `0x0B3982` |
| `0x2F2F8C` | `$EF:2F8C` | TRIALS_OF_MANA_PIECE | 168 | 1122 |  |  | `0x0B3986` |
| `0x2F3034` | `$EF:3034` | TRIALS_OF_MANA_PIECE | 550 | 1122 |  |  | `0x0B398A` |
| `0x2F325A` | `$EF:325A` | TRIALS_OF_MANA_PIECE | 432 | 1794 |  |  | `0x0B398E` |
| `0x2F340A` | `$EF:340A` | TRIALS_OF_MANA_PIECE | 763 | 1794 |  |  | `0x0B3992` |
| `0x2F3705` | `$EF:3705` | TRIALS_OF_MANA_PIECE | 107 | 1026 |  |  | `0x0B3996` |
| `0x2F3770` | `$EF:3770` | TRIALS_OF_MANA_PIECE | 140 | 1026 |  |  |  |
| `0x2F37FC` | `$EF:37FC` | TRIALS_OF_MANA_PIECE | 82 | 218 |  |  |  |
| `0x2F384E` | `$EF:384E` | TRIALS_OF_MANA_PIECE | 97 | 218 |  |  |  |
| `0x2F38AF` | `$EF:38AF` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2F38B3` | `$EF:38B3` | TRIALS_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x2F38BC` | `$EF:38BC` | TRIALS_OF_MANA_PIECE | 44 | 450 |  |  |  |
| `0x2F38E8` | `$EF:38E8` | TRIALS_OF_MANA_PIECE | 183 | 450 |  |  |  |
| `0x2F399F` | `$EF:399F` | TRIALS_OF_MANA_PIECE | 43 | 170 |  |  |  |
| `0x2F39CA` | `$EF:39CA` | TRIALS_OF_MANA_PIECE | 87 | 170 |  |  |  |
| `0x2F3A21` | `$EF:3A21` | TRIALS_OF_MANA_PIECE | 25 | 50 |  |  |  |
| `0x2F3A3A` | `$EF:3A3A` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2F3A54` | `$EF:3A54` | TRIALS_OF_MANA_PIECE | 58 | 156 |  |  |  |
| `0x2F3A8E` | `$EF:3A8E` | TRIALS_OF_MANA_PIECE | 65 | 142 |  |  |  |
| `0x2F3ACF` | `$EF:3ACF` | TRIALS_OF_MANA_PIECE | 83 | 898 |  |  | `0x0B3BEC` |
| `0x2F3B22` | `$EF:3B22` | TRIALS_OF_MANA_PIECE | 437 | 898 |  |  | `0x0B3BFC` |
| `0x2F3CD7` | `$EF:3CD7` | TRIALS_OF_MANA_PIECE | 19 | 58 |  |  |  |
| `0x2F3CEA` | `$EF:3CEA` | TRIALS_OF_MANA_PIECE | 31 | 58 |  |  |  |
| `0x2F3D09` | `$EF:3D09` | TRIALS_OF_MANA_PIECE | 134 | 1010 |  |  | `0x0B3A44` |
| `0x2F3D8F` | `$EF:3D8F` | TRIALS_OF_MANA_PIECE | 532 | 1010 |  |  | `0x0B3A48` |
| `0x2F3FA3` | `$EF:3FA3` | TRIALS_OF_MANA_PIECE | 31 | 450 |  |  | `0x0B3A4C` |
| `0x2F3FC2` | `$EF:3FC2` | TRIALS_OF_MANA_PIECE | 157 | 322 |  |  |  |
| `0x2F405F` | `$EF:405F` | TRIALS_OF_MANA_PIECE | 61 | 898 |  |  |  |
| `0x2F409C` | `$EF:409C` | TRIALS_OF_MANA_PIECE | 273 | 898 |  |  |  |
| `0x2F41AD` | `$EF:41AD` | TRIALS_OF_MANA_PIECE | 49 | 450 |  |  | `0x0B3BD8` |
| `0x2F41DE` | `$EF:41DE` | TRIALS_OF_MANA_PIECE | 244 | 450 |  |  | `0x0B3BE2` |
| `0x2F42D2` | `$EF:42D2` | TRIALS_OF_MANA_PIECE | 82 | 130 |  |  |  |
| `0x2F4324` | `$EF:4324` | TRIALS_OF_MANA_PIECE | 70 | 770 |  |  |  |
| `0x2F436A` | `$EF:436A` | TRIALS_OF_MANA_PIECE | 206 | 770 |  |  |  |
| `0x2F4438` | `$EF:4438` | TRIALS_OF_MANA_PIECE | 20 | 34 |  |  |  |
| `0x2F444C` | `$EF:444C` | TRIALS_OF_MANA_PIECE | 40 | 450 |  |  |  |
| `0x2F4474` | `$EF:4474` | TRIALS_OF_MANA_PIECE | 230 | 450 |  |  |  |
| `0x2F455A` | `$EF:455A` | TRIALS_OF_MANA_PIECE | 18 | 102 |  |  |  |
| `0x2F456C` | `$EF:456C` | TRIALS_OF_MANA_PIECE | 49 | 102 |  |  |  |
| `0x2F459D` | `$EF:459D` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2F45B1` | `$EF:45B1` | TRIALS_OF_MANA_PIECE | 73 | 898 |  |  |  |
| `0x2F45FA` | `$EF:45FA` | TRIALS_OF_MANA_PIECE | 288 | 898 |  |  |  |
| `0x2F471A` | `$EF:471A` | TRIALS_OF_MANA_PIECE | 50 | 450 |  |  |  |
| `0x2F474C` | `$EF:474C` | TRIALS_OF_MANA_PIECE | 247 | 450 |  |  |  |
| `0x2F4843` | `$EF:4843` | TRIALS_OF_MANA_PIECE | 97 | 182 |  |  |  |
| `0x2F48A4` | `$EF:48A4` | TRIALS_OF_MANA_PIECE | 60 | 98 |  |  |  |
| `0x2F48E0` | `$EF:48E0` | TRIALS_OF_MANA_PIECE | 24 | 258 |  |  |  |
| `0x2F48F8` | `$EF:48F8` | TRIALS_OF_MANA_PIECE | 136 | 258 |  |  |  |
| `0x2F4980` | `$EF:4980` | TRIALS_OF_MANA_PIECE | 54 | 450 |  |  | `0x0B3B7E` |
| `0x2F49B6` | `$EF:49B6` | TRIALS_OF_MANA_PIECE | 227 | 450 |  |  |  |
| `0x2F4A99` | `$EF:4A99` | TRIALS_OF_MANA_PIECE | 65 | 128 |  |  |  |
| `0x2F4ADA` | `$EF:4ADA` | TRIALS_OF_MANA_PIECE | 130 | 222 |  |  |  |
| `0x2F4B5C` | `$EF:4B5C` | TRIALS_OF_MANA_PIECE | 34 | 58 |  |  |  |
| `0x2F4B7E` | `$EF:4B7E` | TRIALS_OF_MANA_PIECE | 5 | 14 |  |  |  |
| `0x2F4B83` | `$EF:4B83` | TRIALS_OF_MANA_PIECE | 52 | 92 |  |  |  |
| `0x2F4BB7` | `$EF:4BB7` | TRIALS_OF_MANA_PIECE | 106 | 198 |  |  |  |
| `0x2F4C21` | `$EF:4C21` | TRIALS_OF_MANA_PIECE | 137 | 282 |  |  |  |
| `0x2F4CAA` | `$EF:4CAA` | TRIALS_OF_MANA_PIECE | 5 | 32 |  |  |  |
| `0x2F4CAF` | `$EF:4CAF` | TRIALS_OF_MANA_PIECE | 11 | 18 |  |  |  |
| `0x2F4CBA` | `$EF:4CBA` | TRIALS_OF_MANA_PIECE | 45 | 450 |  |  |  |
| `0x2F4CE7` | `$EF:4CE7` | TRIALS_OF_MANA_PIECE | 247 | 450 |  |  |  |
| `0x2F4DDE` | `$EF:4DDE` | TRIALS_OF_MANA_PIECE | 45 | 450 |  |  | `0x0B3BC4` |
| `0x2F4E0B` | `$EF:4E0B` | TRIALS_OF_MANA_PIECE | 251 | 450 |  |  | `0x0B3A50`, `0x0B3BCE` |
| `0x2F4F06` | `$EF:4F06` | TRIALS_OF_MANA_PIECE | 26 | 42 |  |  |  |
| `0x2F4F20` | `$EF:4F20` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2F4F24` | `$EF:4F24` | TRIALS_OF_MANA_PIECE | 32 | 56 |  |  |  |
| `0x2F4F44` | `$EF:4F44` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2F4F49` | `$EF:4F49` | TRIALS_OF_MANA_PIECE | 27 | 50 |  |  |  |
| `0x2F4F64` | `$EF:4F64` | TRIALS_OF_MANA_PIECE | 11 | 34 |  |  |  |
| `0x2F4F6F` | `$EF:4F6F` | TRIALS_OF_MANA_PIECE | 20 | 34 |  |  |  |
| `0x2F4F83` | `$EF:4F83` | TRIALS_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x2F4F95` | `$EF:4F95` | TRIALS_OF_MANA_PIECE | 349 | 770 |  |  | `0x0B3CEC` |
| `0x2F50F2` | `$EF:50F2` | TRIALS_OF_MANA_PIECE | 13 | 18 |  |  |  |
| `0x2F50FF` | `$EF:50FF` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2F5119` | `$EF:5119` | TRIALS_OF_MANA_PIECE | 36 | 86 |  |  |  |
| `0x2F513D` | `$EF:513D` | TRIALS_OF_MANA_PIECE | 30 | 42 |  |  |  |
| `0x2F515B` | `$EF:515B` | TRIALS_OF_MANA_PIECE | 45 | 74 |  |  |  |
| `0x2F5188` | `$EF:5188` | TRIALS_OF_MANA_PIECE | 43 | 50 |  |  |  |
| `0x2F51B3` | `$EF:51B3` | TRIALS_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x2F51BC` | `$EF:51BC` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2F51C4` | `$EF:51C4` | TRIALS_OF_MANA_PIECE | 9 | 74 |  |  |  |
| `0x2F51CD` | `$EF:51CD` | TRIALS_OF_MANA_PIECE | 52 | 74 |  |  |  |
| `0x2F5216` | `$EF:5216` | TRIALS_OF_MANA_PIECE | 100 | 178 |  |  |  |
| `0x2F527A` | `$EF:527A` | TRIALS_OF_MANA_PIECE | 351 | 1862 |  |  | `0x0B15C0` |
| `0x2F53D9` | `$EF:53D9` | TRIALS_OF_MANA_PIECE | 427 | 1862 |  |  | `0x0B15D0` |
| `0x2F5584` | `$EF:5584` | TRIALS_OF_MANA_PIECE | 162 | 770 |  |  |  |
| `0x2F5626` | `$EF:5626` | TRIALS_OF_MANA_PIECE | 203 | 770 |  |  |  |
| `0x2F56F1` | `$EF:56F1` | TRIALS_OF_MANA_PIECE | 403 | 2048 |  |  | `0x0B15EE` |
| `0x2F5884` | `$EF:5884` | TRIALS_OF_MANA_PIECE | 375 | 2048 |  |  | `0x0B15F8` |
| `0x2F59FB` | `$EF:59FB` | TRIALS_OF_MANA_PIECE | 1060 | 3458 |  |  |  |
| `0x2F5E1F` | `$EF:5E1F` | TRIALS_OF_MANA_PIECE | 109 | 450 |  |  |  |
| `0x2F5E8C` | `$EF:5E8C` | TRIALS_OF_MANA_PIECE | 72 | 834 |  |  |  |
| `0x2F5ED4` | `$EF:5ED4` | TRIALS_OF_MANA_PIECE | 397 | 834 |  |  |  |
| `0x2F6061` | `$EF:6061` | TRIALS_OF_MANA_PIECE | 337 | 898 |  |  | `0x0B36E0` |
| `0x2F61B2` | `$EF:61B2` | TRIALS_OF_MANA_PIECE | 338 | 898 |  |  | `0x0B36E4` |
| `0x2F6304` | `$EF:6304` | TRIALS_OF_MANA_PIECE | 306 | 898 |  |  | `0x0B36E8` |
| `0x2F6436` | `$EF:6436` | TRIALS_OF_MANA_PIECE | 382 | 898 |  |  | `0x0B36EC` |
| `0x2F65B4` | `$EF:65B4` | TRIALS_OF_MANA_PIECE | 270 | 842 |  |  | `0x0B36F0` |
| `0x2F66C2` | `$EF:66C2` | TRIALS_OF_MANA_PIECE | 397 | 842 |  |  | `0x0B36F4` |
| `0x2F684F` | `$EF:684F` | TRIALS_OF_MANA_PIECE | 97 | 450 |  |  | `0x0B36F8` |
| `0x2F68B0` | `$EF:68B0` | TRIALS_OF_MANA_PIECE | 215 | 450 |  |  | `0x0B36FC` |
| `0x2F6987` | `$EF:6987` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2F6992` | `$EF:6992` | TRIALS_OF_MANA_PIECE | 136 | 450 |  |  | `0x0B3706` |
| `0x2F6A1A` | `$EF:6A1A` | TRIALS_OF_MANA_PIECE | 226 | 450 |  |  | `0x0B370A` |
| `0x2F6AFC` | `$EF:6AFC` | TRIALS_OF_MANA_PIECE | 179 | 642 |  |  | `0x0B370E` |
| `0x2F6BAF` | `$EF:6BAF` | TRIALS_OF_MANA_PIECE | 275 | 642 |  |  | `0x0B3712` |
| `0x2F6CC2` | `$EF:6CC2` | TRIALS_OF_MANA_PIECE | 160 | 450 |  |  | `0x0B3716` |
| `0x2F6D62` | `$EF:6D62` | TRIALS_OF_MANA_PIECE | 213 | 450 |  |  | `0x0B371A` |
| `0x2F6E37` | `$EF:6E37` | TRIALS_OF_MANA_PIECE | 314 | 962 |  |  | `0x0B371E` |
| `0x2F6F71` | `$EF:6F71` | TRIALS_OF_MANA_PIECE | 414 | 962 |  |  | `0x0B3722` |
| `0x2F710F` | `$EF:710F` | TRIALS_OF_MANA_PIECE | 246 | 898 |  |  | `0x0B3726` |
| `0x2F7205` | `$EF:7205` | TRIALS_OF_MANA_PIECE | 384 | 898 |  |  | `0x0B372A` |
| `0x2F7385` | `$EF:7385` | TRIALS_OF_MANA_PIECE | 7 | 34 |  |  |  |
| `0x2F738C` | `$EF:738C` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2F7396` | `$EF:7396` | TRIALS_OF_MANA_PIECE | 704 | 2722 |  |  | `0x0B3742` |
| `0x2F7656` | `$EF:7656` | TRIALS_OF_MANA_PIECE | 798 | 2722 |  |  | `0x0B3746` |
| `0x2F7974` | `$EF:7974` | TRIALS_OF_MANA_PIECE | 310 | 770 |  |  | `0x0B373A` |
| `0x2F7AAA` | `$EF:7AAA` | TRIALS_OF_MANA_PIECE | 299 | 770 |  |  | `0x0B373E` |
| `0x2F7BD5` | `$EF:7BD5` | TRIALS_OF_MANA_PIECE | 129 | 450 |  |  |  |
| `0x2F7C56` | `$EF:7C56` | TRIALS_OF_MANA_PIECE | 109 | 450 |  |  |  |
| `0x2F7CC3` | `$EF:7CC3` | TRIALS_OF_MANA_PIECE | 13 | 18 |  |  |  |
| `0x2F7CD0` | `$EF:7CD0` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2F7CD4` | `$EF:7CD4` | TRIALS_OF_MANA_PIECE | 79 | 450 |  |  | `0x0B3D0C` |
| `0x2F7D23` | `$EF:7D23` | TRIALS_OF_MANA_PIECE | 72 | 450 |  |  | `0x0B3D10` |
| `0x2F7D6B` | `$EF:7D6B` | TRIALS_OF_MANA_PIECE | 320 | 898 |  |  | `0x0B3D42` |
| `0x2F7EAB` | `$EF:7EAB` | TRIALS_OF_MANA_PIECE | 365 | 898 |  |  | `0x0B3D46` |
| `0x2F8018` | `$EF:8018` | TRIALS_OF_MANA_PIECE | 140 | 450 |  |  | `0x0B3D18` |
| `0x2F80A4` | `$EF:80A4` | TRIALS_OF_MANA_PIECE | 100 | 450 |  |  | `0x0B3D20` |
| `0x2F8108` | `$EF:8108` | TRIALS_OF_MANA_PIECE | 135 | 450 |  |  | `0x0B3D28` |
| `0x2F818F` | `$EF:818F` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2F8194` | `$EF:8194` | TRIALS_OF_MANA_PIECE | 70 | 450 |  |  | `0x0B3D32` |
| `0x2F81DA` | `$EF:81DA` | TRIALS_OF_MANA_PIECE | 86 | 450 |  |  | `0x0B3D3A` |
| `0x2F8230` | `$EF:8230` | TRIALS_OF_MANA_PIECE | 1195 | 2562 |  |  | `0x0B3D3E` |
| `0x2F86DB` | `$EF:86DB` | TRIALS_OF_MANA_PIECE | 184 | 870 |  |  | `0x0B3D4A` |
| `0x2F8793` | `$EF:8793` | TRIALS_OF_MANA_PIECE | 218 | 870 |  |  | `0x0B3D4E` |
| `0x2F886D` | `$EF:886D` | TRIALS_OF_MANA_PIECE | 285 | 2352 |  |  | `0x0B3D52` |
| `0x2F898A` | `$EF:898A` | TRIALS_OF_MANA_PIECE | 323 | 2352 |  |  |  |
| `0x2F8ACD` | `$EF:8ACD` | TRIALS_OF_MANA_PIECE | 48 | 290 |  |  |  |
| `0x2F8AFD` | `$EF:8AFD` | TRIALS_OF_MANA_PIECE | 89 | 290 |  |  |  |
| `0x2F8B56` | `$EF:8B56` | TRIALS_OF_MANA_PIECE | 63 | 222 |  |  |  |
| `0x2F8B95` | `$EF:8B95` | TRIALS_OF_MANA_PIECE | 78 | 162 |  |  |  |
| `0x2F8BE3` | `$EF:8BE3` | TRIALS_OF_MANA_PIECE | 87 | 482 |  |  | `0x0B3D7A` |
| `0x2F8C3A` | `$EF:8C3A` | TRIALS_OF_MANA_PIECE | 105 | 482 |  |  | `0x0B3D7E` |
| `0x2F8CA3` | `$EF:8CA3` | TRIALS_OF_MANA_PIECE | 99 | 482 |  |  | `0x0B3D82` |
| `0x2F8D06` | `$EF:8D06` | TRIALS_OF_MANA_PIECE | 109 | 482 |  |  | `0x0B3D86` |
| `0x2F8D73` | `$EF:8D73` | TRIALS_OF_MANA_PIECE | 200 | 1622 |  |  | `0x0B3D8A` |
| `0x2F8E3B` | `$EF:8E3B` | TRIALS_OF_MANA_PIECE | 220 | 1622 |  |  |  |
| `0x2F8F17` | `$EF:8F17` | TRIALS_OF_MANA_PIECE | 106 | 602 |  |  |  |
| `0x2F8F81` | `$EF:8F81` | TRIALS_OF_MANA_PIECE | 180 | 602 |  |  | `0x0B3DA8` |
| `0x2F9035` | `$EF:9035` | TRIALS_OF_MANA_PIECE | 9 | 34 |  |  |  |
| `0x2F903E` | `$EF:903E` | TRIALS_OF_MANA_PIECE | 7 | 14 |  |  |  |
| `0x2F9045` | `$EF:9045` | TRIALS_OF_MANA_PIECE | 241 | 1622 |  |  | `0x0B3DB8` |
| `0x2F9136` | `$EF:9136` | TRIALS_OF_MANA_PIECE | 304 | 1622 |  |  | `0x0B3DBC` |
| `0x2F9266` | `$EF:9266` | TRIALS_OF_MANA_PIECE | 107 | 482 |  |  | `0x0B3DC0` |
| `0x2F92D1` | `$EF:92D1` | TRIALS_OF_MANA_PIECE | 107 | 482 |  |  | `0x0B3DC4` |
| `0x2F933C` | `$EF:933C` | TRIALS_OF_MANA_PIECE | 355 | 2756 |  |  | `0x0B3DC8` |
| `0x2F949F` | `$EF:949F` | TRIALS_OF_MANA_PIECE | 380 | 2756 |  |  |  |
| `0x2F961B` | `$EF:961B` | TRIALS_OF_MANA_PIECE | 87 | 482 |  |  | `0x0B3DDC` |
| `0x2F9672` | `$EF:9672` | TRIALS_OF_MANA_PIECE | 100 | 482 |  |  | `0x0B3DE0` |
| `0x2F96D6` | `$EF:96D6` | TRIALS_OF_MANA_PIECE | 101 | 482 |  |  | `0x0B3DE4` |
| `0x2F973B` | `$EF:973B` | TRIALS_OF_MANA_PIECE | 117 | 482 |  |  | `0x0B3DE8` |
| `0x2F97B0` | `$EF:97B0` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2F97B4` | `$EF:97B4` | TRIALS_OF_MANA_PIECE | 11 | 42 |  |  |  |
| `0x2F97BF` | `$EF:97BF` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2F97D1` | `$EF:97D1` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2F97DC` | `$EF:97DC` | TRIALS_OF_MANA_PIECE | 5 | 10 |  |  |  |
| `0x2F97E1` | `$EF:97E1` | TRIALS_OF_MANA_PIECE | 225 | 674 |  |  | `0x0B3E9E` |
| `0x2F98C2` | `$EF:98C2` | TRIALS_OF_MANA_PIECE | 297 | 674 |  |  |  |
| `0x2F99EB` | `$EF:99EB` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2F99F3` | `$EF:99F3` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2F9A02` | `$EF:9A02` | TRIALS_OF_MANA_PIECE | 23 | 50 |  |  |  |
| `0x2F9A19` | `$EF:9A19` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2F9A33` | `$EF:9A33` | TRIALS_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x2F9A3C` | `$EF:9A3C` | TRIALS_OF_MANA_PIECE | 7 | 14 |  |  |  |
| `0x2F9A43` | `$EF:9A43` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2F9A4D` | `$EF:9A4D` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2F9A58` | `$EF:9A58` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2F9A5E` | `$EF:9A5E` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2F9A66` | `$EF:9A66` | TRIALS_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x2F9A6E` | `$EF:9A6E` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2F9A74` | `$EF:9A74` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2F9A82` | `$EF:9A82` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2F9A8E` | `$EF:9A8E` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2F9A96` | `$EF:9A96` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2F9A9E` | `$EF:9A9E` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2F9AA4` | `$EF:9AA4` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2F9AA8` | `$EF:9AA8` | TRIALS_OF_MANA_PIECE | 11 | 50 |  |  |  |
| `0x2F9AB3` | `$EF:9AB3` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2F9AC1` | `$EF:9AC1` | TRIALS_OF_MANA_PIECE | 24 | 46 |  |  |  |
| `0x2F9AD9` | `$EF:9AD9` | TRIALS_OF_MANA_PIECE | 15 | 46 |  |  |  |
| `0x2F9AE8` | `$EF:9AE8` | TRIALS_OF_MANA_PIECE | 9 | 32 |  |  |  |
| `0x2F9AF1` | `$EF:9AF1` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2F9AFF` | `$EF:9AFF` | TRIALS_OF_MANA_PIECE | 471 | 1250 |  |  |  |
| `0x2F9CD6` | `$EF:9CD6` | TRIALS_OF_MANA_PIECE | 599 | 1250 |  |  |  |
| `0x2F9F2D` | `$EF:9F2D` | TRIALS_OF_MANA_PIECE | 81 | 170 |  |  |  |
| `0x2F9F7E` | `$EF:9F7E` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2F9F89` | `$EF:9F89` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2F9F8E` | `$EF:9F8E` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2F9F94` | `$EF:9F94` | TRIALS_OF_MANA_PIECE | 16 | 32 |  |  |  |
| `0x2F9FA4` | `$EF:9FA4` | TRIALS_OF_MANA_PIECE | 160 | 450 |  |  | `0x0B3FBC` |
| `0x2FA044` | `$EF:A044` | TRIALS_OF_MANA_PIECE | 188 | 450 |  |  | `0x0B3FC0` |
| `0x2FA100` | `$EF:A100` | TRIALS_OF_MANA_PIECE | 201 | 674 |  |  | `0x0B3FC4` |
| `0x2FA1C9` | `$EF:A1C9` | TRIALS_OF_MANA_PIECE | 241 | 674 |  |  | `0x0B3FC8` |
| `0x2FA2BA` | `$EF:A2BA` | TRIALS_OF_MANA_PIECE | 157 | 450 |  |  | `0x0B3FCC` |
| `0x2FA357` | `$EF:A357` | TRIALS_OF_MANA_PIECE | 177 | 450 |  |  | `0x0B3FDC` |
| `0x2FA408` | `$EF:A408` | TRIALS_OF_MANA_PIECE | 10 | 32 |  |  |  |
| `0x2FA412` | `$EF:A412` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FA418` | `$EF:A418` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2FA424` | `$EF:A424` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2FA429` | `$EF:A429` | TRIALS_OF_MANA_PIECE | 252 | 674 |  |  | `0x0B3FEC` |
| `0x2FA525` | `$EF:A525` | TRIALS_OF_MANA_PIECE | 276 | 674 |  |  | `0x0B3FF0` |
| `0x2FA639` | `$EF:A639` | TRIALS_OF_MANA_PIECE | 184 | 450 |  |  | `0x0B3FF4` |
| `0x2FA6F1` | `$EF:A6F1` | TRIALS_OF_MANA_PIECE | 198 | 450 |  |  | `0x0B3FF8` |
| `0x2FA7B7` | `$EF:A7B7` | TRIALS_OF_MANA_PIECE | 373 | 898 |  |  | `0x0B3FFC` |
| `0x2FA92C` | `$EF:A92C` | TRIALS_OF_MANA_PIECE | 416 | 898 |  |  |  |
| `0x2FAACC` | `$EF:AACC` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FAAD2` | `$EF:AAD2` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FAAD8` | `$EF:AAD8` | TRIALS_OF_MANA_PIECE | 359 | 1026 |  |  |  |
| `0x2FAC3F` | `$EF:AC3F` | TRIALS_OF_MANA_PIECE | 447 | 1026 |  |  |  |
| `0x2FADFE` | `$EF:ADFE` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FAE0C` | `$EF:AE0C` | TRIALS_OF_MANA_PIECE | 23 | 50 |  |  |  |
| `0x2FAE23` | `$EF:AE23` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FAE29` | `$EF:AE29` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2FAE3A` | `$EF:AE3A` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FAE48` | `$EF:AE48` | TRIALS_OF_MANA_PIECE | 153 | 450 |  |  |  |
| `0x2FAEE1` | `$EF:AEE1` | TRIALS_OF_MANA_PIECE | 178 | 450 |  |  |  |
| `0x2FAF93` | `$EF:AF93` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2FAF9D` | `$EF:AF9D` | TRIALS_OF_MANA_PIECE | 15 | 32 |  |  |  |
| `0x2FAFAC` | `$EF:AFAC` | TRIALS_OF_MANA_PIECE | 142 | 450 |  |  |  |
| `0x2FB03A` | `$EF:B03A` | TRIALS_OF_MANA_PIECE | 178 | 450 |  |  |  |
| `0x2FB0EC` | `$EF:B0EC` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FB0FA` | `$EF:B0FA` | TRIALS_OF_MANA_PIECE | 11 | 20 |  |  |  |
| `0x2FB105` | `$EF:B105` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FB113` | `$EF:B113` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FB121` | `$EF:B121` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FB12F` | `$EF:B12F` | TRIALS_OF_MANA_PIECE | 19 | 32 |  |  |  |
| `0x2FB142` | `$EF:B142` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2FB15C` | `$EF:B15C` | TRIALS_OF_MANA_PIECE | 5 | 18 |  |  |  |
| `0x2FB161` | `$EF:B161` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2FB169` | `$EF:B169` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FB177` | `$EF:B177` | TRIALS_OF_MANA_PIECE | 15 | 26 |  |  |  |
| `0x2FB186` | `$EF:B186` | TRIALS_OF_MANA_PIECE | 35 | 74 |  |  |  |
| `0x2FB1A9` | `$EF:B1A9` | TRIALS_OF_MANA_PIECE | 53 | 114 |  |  |  |
| `0x2FB1DE` | `$EF:B1DE` | TRIALS_OF_MANA_PIECE | 11 | 72 |  |  |  |
| `0x2FB1E9` | `$EF:B1E9` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2FB1F3` | `$EF:B1F3` | TRIALS_OF_MANA_PIECE | 360 | 898 |  |  | `0x0B40CA` |
| `0x2FB35B` | `$EF:B35B` | TRIALS_OF_MANA_PIECE | 348 | 898 |  |  | `0x0B40CE` |
| `0x2FB4B7` | `$EF:B4B7` | TRIALS_OF_MANA_PIECE | 515 | 8194 |  |  | `0x0B1E2E`, `0x0B1E3E` +11 |
| `0x2FB6BA` | `$EF:B6BA` | TRIALS_OF_MANA_PIECE | 21 | 50 |  |  |  |
| `0x2FB6CF` | `$EF:B6CF` | TRIALS_OF_MANA_PIECE | 26 | 50 |  |  |  |
| `0x2FB6E9` | `$EF:B6E9` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2FB6F1` | `$EF:B6F1` | TRIALS_OF_MANA_PIECE | 11 | 26 |  |  |  |
| `0x2FB6FC` | `$EF:B6FC` | TRIALS_OF_MANA_PIECE | 16 | 30 |  |  |  |
| `0x2FB70C` | `$EF:B70C` | TRIALS_OF_MANA_PIECE | 17 | 34 |  |  |  |
| `0x2FB71D` | `$EF:B71D` | TRIALS_OF_MANA_PIECE | 47 | 128 |  |  |  |
| `0x2FB74C` | `$EF:B74C` | TRIALS_OF_MANA_PIECE | 60 | 128 |  |  |  |
| `0x2FB788` | `$EF:B788` | TRIALS_OF_MANA_PIECE | 20 | 38 |  |  |  |
| `0x2FB79C` | `$EF:B79C` | TRIALS_OF_MANA_PIECE | 297 | 898 |  |  | `0x0B3E3A` |
| `0x2FB8C5` | `$EF:B8C5` | TRIALS_OF_MANA_PIECE | 410 | 898 |  |  | `0x0B3E3E` |
| `0x2FBA5F` | `$EF:BA5F` | TRIALS_OF_MANA_PIECE | 5 | 30 |  |  |  |
| `0x2FBA64` | `$EF:BA64` | TRIALS_OF_MANA_PIECE | 16 | 30 |  |  |  |
| `0x2FBA74` | `$EF:BA74` | TRIALS_OF_MANA_PIECE | 42 | 242 |  |  |  |
| `0x2FBA9E` | `$EF:BA9E` | TRIALS_OF_MANA_PIECE | 60 | 242 |  |  |  |
| `0x2FBADA` | `$EF:BADA` | TRIALS_OF_MANA_PIECE | 10 | 22 |  |  |  |
| `0x2FBAE4` | `$EF:BAE4` | TRIALS_OF_MANA_PIECE | 14 | 22 |  |  |  |
| `0x2FBAF2` | `$EF:BAF2` | TRIALS_OF_MANA_PIECE | 9 | 34 |  |  |  |
| `0x2FBAFB` | `$EF:BAFB` | TRIALS_OF_MANA_PIECE | 11 | 62 |  |  |  |
| `0x2FBB06` | `$EF:BB06` | TRIALS_OF_MANA_PIECE | 25 | 122 |  |  |  |
| `0x2FBB1F` | `$EF:BB1F` | TRIALS_OF_MANA_PIECE | 10 | 42 |  |  |  |
| `0x2FBB29` | `$EF:BB29` | TRIALS_OF_MANA_PIECE | 101 | 502 |  |  |  |
| `0x2FBB8E` | `$EF:BB8E` | TRIALS_OF_MANA_PIECE | 241 | 842 |  |  |  |
| `0x2FBC8B` | `$EF:BC8B` | TRIALS_OF_MANA_PIECE | 7 | 10 |  |  |  |
| `0x2FBC92` | `$EF:BC92` | TRIALS_OF_MANA_PIECE | 9 | 10 |  |  |  |
| `0x2FBC9B` | `$EF:BC9B` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FBCA1` | `$EF:BCA1` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FBCA7` | `$EF:BCA7` | TRIALS_OF_MANA_PIECE | 78 | 170 |  |  |  |
| `0x2FBCF5` | `$EF:BCF5` | TRIALS_OF_MANA_PIECE | 100 | 362 |  |  |  |
| `0x2FBD59` | `$EF:BD59` | TRIALS_OF_MANA_PIECE | 50 | 182 |  |  |  |
| `0x2FBD8B` | `$EF:BD8B` | TRIALS_OF_MANA_PIECE | 55 | 200 |  |  |  |
| `0x2FBDC2` | `$EF:BDC2` | TRIALS_OF_MANA_PIECE | 118 | 244 |  |  |  |
| `0x2FBE38` | `$EF:BE38` | TRIALS_OF_MANA_PIECE | 7 | 30 |  |  |  |
| `0x2FBE3F` | `$EF:BE3F` | TRIALS_OF_MANA_PIECE | 19 | 34 |  |  |  |
| `0x2FBE52` | `$EF:BE52` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FBE60` | `$EF:BE60` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FBE6E` | `$EF:BE6E` | TRIALS_OF_MANA_PIECE | 25 | 26 |  |  |  |
| `0x2FBE87` | `$EF:BE87` | TRIALS_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x2FBE95` | `$EF:BE95` | TRIALS_OF_MANA_PIECE | 7 | 30 |  |  |  |
| `0x2FBE9C` | `$EF:BE9C` | TRIALS_OF_MANA_PIECE | 18 | 34 |  |  |  |
| `0x2FBEAE` | `$EF:BEAE` | TRIALS_OF_MANA_PIECE | 3 | 4 |  |  |  |
| `0x2FBEB1` | `$EF:BEB1` | TRIALS_OF_MANA_PIECE | 22 | 42 |  |  |  |
| `0x2FBEC7` | `$EF:BEC7` | TRIALS_OF_MANA_PIECE | 13 | 22 |  |  |  |
| `0x2FBED4` | `$EF:BED4` | TRIALS_OF_MANA_PIECE | 30 | 62 |  |  |  |
| `0x2FBEF2` | `$EF:BEF2` | TRIALS_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x2FBEFE` | `$EF:BEFE` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2FBF08` | `$EF:BF08` | TRIALS_OF_MANA_PIECE | 43 | 642 |  |  |  |
| `0x2FBF33` | `$EF:BF33` | TRIALS_OF_MANA_PIECE | 11 | 18 |  |  |  |
| `0x2FBF3E` | `$EF:BF3E` | TRIALS_OF_MANA_PIECE | 62 | 134 |  |  |  |
| `0x2FBF7C` | `$EF:BF7C` | TRIALS_OF_MANA_PIECE | 35 | 134 |  |  |  |
| `0x2FBF9F` | `$EF:BF9F` | TRIALS_OF_MANA_PIECE | 89 | 170 |  |  |  |
| `0x2FBFF8` | `$EF:BFF8` | TRIALS_OF_MANA_PIECE | 71 | 170 |  |  |  |
| `0x2FC03F` | `$EF:C03F` | TRIALS_OF_MANA_PIECE | 51 | 146 |  |  |  |
| `0x2FC072` | `$EF:C072` | TRIALS_OF_MANA_PIECE | 15 | 32 |  |  |  |
| `0x2FC081` | `$EF:C081` | TRIALS_OF_MANA_PIECE | 94 | 142 |  |  |  |
| `0x2FC0DF` | `$EF:C0DF` | TRIALS_OF_MANA_PIECE | 44 | 92 |  |  |  |
| `0x2FC10B` | `$EF:C10B` | TRIALS_OF_MANA_PIECE | 5 | 32 |  |  |  |
| `0x2FC110` | `$EF:C110` | TRIALS_OF_MANA_PIECE | 128 | 258 |  |  |  |
| `0x2FC190` | `$EF:C190` | TRIALS_OF_MANA_PIECE | 43 | 170 |  |  |  |
| `0x2FC1BB` | `$EF:C1BB` | TRIALS_OF_MANA_PIECE | 94 | 182 |  |  |  |
| `0x2FC219` | `$EF:C219` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2FC221` | `$EF:C221` | TRIALS_OF_MANA_PIECE | 50 | 86 |  |  |  |
| `0x2FC253` | `$EF:C253` | TRIALS_OF_MANA_PIECE | 12 | 52 |  |  |  |
| `0x2FC25F` | `$EF:C25F` | TRIALS_OF_MANA_PIECE | 13 | 18 |  |  |  |
| `0x2FC26C` | `$EF:C26C` | TRIALS_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x2FC271` | `$EF:C271` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2FC27B` | `$EF:C27B` | TRIALS_OF_MANA_PIECE | 1149 | 2690 |  |  |  |
| `0x2FC6F8` | `$EF:C6F8` | TRIALS_OF_MANA_PIECE | 492 | 1346 |  |  |  |
| `0x2FC8E4` | `$EF:C8E4` | TRIALS_OF_MANA_PIECE | 208 | 1010 |  |  | `0x0B48A0` |
| `0x2FC9B4` | `$EF:C9B4` | TRIALS_OF_MANA_PIECE | 380 | 1010 |  |  | `0x0B48A4` |
| `0x2FCB30` | `$EF:CB30` | TRIALS_OF_MANA_PIECE | 186 | 898 |  |  | `0x0B48A8` |
| `0x2FCBEA` | `$EF:CBEA` | TRIALS_OF_MANA_PIECE | 339 | 898 |  |  | `0x0B48AC` |
| `0x2FCD3D` | `$EF:CD3D` | TRIALS_OF_MANA_PIECE | 592 | 1346 |  |  | `0x0B48B0` |
| `0x2FCF8D` | `$EF:CF8D` | TRIALS_OF_MANA_PIECE | 680 | 1346 |  |  | `0x0B48B4` |
| `0x2FD235` | `$EF:D235` | TRIALS_OF_MANA_PIECE | 262 | 898 |  |  | `0x0B48B8` |
| `0x2FD33B` | `$EF:D33B` | TRIALS_OF_MANA_PIECE | 356 | 898 |  |  | `0x0B48BC` |
| `0x2FD49F` | `$EF:D49F` | TRIALS_OF_MANA_PIECE | 380 | 898 |  |  | `0x0B48C0` |
| `0x2FD61B` | `$EF:D61B` | TRIALS_OF_MANA_PIECE | 218 | 450 |  |  | `0x0B48CC` |
| `0x2FD6F5` | `$EF:D6F5` | TRIALS_OF_MANA_PIECE | 789 | 1794 |  |  |  |
| `0x2FDA0A` | `$EF:DA0A` | TRIALS_OF_MANA_PIECE | 350 | 3586 |  |  | `0x0B471A`, `0x0B4732` +6 |
| `0x2FDB68` | `$EF:DB68` | TRIALS_OF_MANA_PIECE | 29 | 418 |  |  |  |
| `0x2FDB85` | `$EF:DB85` | TRIALS_OF_MANA_PIECE | 22 | 122 |  |  |  |
| `0x2FDB9B` | `$EF:DB9B` | TRIALS_OF_MANA_PIECE | 37 | 546 |  |  |  |
| `0x2FDBC0` | `$EF:DBC0` | TRIALS_OF_MANA_PIECE | 51 | 122 |  |  |  |
| `0x2FDBF3` | `$EF:DBF3` | TRIALS_OF_MANA_PIECE | 21 | 290 |  |  |  |
| `0x2FDC08` | `$EF:DC08` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2FDC12` | `$EF:DC12` | TRIALS_OF_MANA_PIECE | 8 | 14 |  |  |  |
| `0x2FDC1A` | `$EF:DC1A` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2FDC24` | `$EF:DC24` | TRIALS_OF_MANA_PIECE | 25 | 338 |  |  |  |
| `0x2FDC3D` | `$EF:DC3D` | TRIALS_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x2FDC42` | `$EF:DC42` | TRIALS_OF_MANA_PIECE | 27 | 52 |  |  |  |
| `0x2FDC5D` | `$EF:DC5D` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2FDC61` | `$EF:DC61` | TRIALS_OF_MANA_PIECE | 27 | 52 |  |  |  |
| `0x2FDC7C` | `$EF:DC7C` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2FDC80` | `$EF:DC80` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2FDC84` | `$EF:DC84` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2FDC88` | `$EF:DC88` | TRIALS_OF_MANA_PIECE | 112 | 802 |  |  |  |
| `0x2FDCF8` | `$EF:DCF8` | TRIALS_OF_MANA_PIECE | 5 | 14 |  |  |  |
| `0x2FDCFD` | `$EF:DCFD` | TRIALS_OF_MANA_PIECE | 259 | 802 |  |  |  |
| `0x2FDE00` | `$EF:DE00` | TRIALS_OF_MANA_PIECE | 7 | 30 |  |  |  |
| `0x2FDE07` | `$EF:DE07` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FDE0D` | `$EF:DE0D` | TRIALS_OF_MANA_PIECE | 109 | 802 |  |  |  |
| `0x2FDE7A` | `$EF:DE7A` | TRIALS_OF_MANA_PIECE | 263 | 802 |  |  |  |
| `0x2FDF89` | `$EF:DF89` | TRIALS_OF_MANA_PIECE | 202 | 706 |  |  |  |
| `0x2FE053` | `$EF:E053` | TRIALS_OF_MANA_PIECE | 244 | 706 |  |  |  |
| `0x2FE147` | `$EF:E147` | TRIALS_OF_MANA_PIECE | 129 | 610 |  |  | `0x0B44EC` |
| `0x2FE1C8` | `$EF:E1C8` | TRIALS_OF_MANA_PIECE | 140 | 610 |  |  | `0x0B44F0` |
| `0x2FE254` | `$EF:E254` | TRIALS_OF_MANA_PIECE | 147 | 514 |  |  | `0x0B44F4` |
| `0x2FE2E7` | `$EF:E2E7` | TRIALS_OF_MANA_PIECE | 128 | 514 |  |  | `0x0B44F8` |
| `0x2FE367` | `$EF:E367` | TRIALS_OF_MANA_PIECE | 157 | 914 |  |  | `0x0B44FC` |
| `0x2FE404` | `$EF:E404` | TRIALS_OF_MANA_PIECE | 271 | 914 |  |  | `0x0B4500` |
| `0x2FE513` | `$EF:E513` | TRIALS_OF_MANA_PIECE | 156 | 578 |  |  | `0x0B4504` |
| `0x2FE5AF` | `$EF:E5AF` | TRIALS_OF_MANA_PIECE | 222 | 578 |  |  | `0x0B4508` |
| `0x2FE68D` | `$EF:E68D` | TRIALS_OF_MANA_PIECE | 418 | 1346 |  |  | `0x0B353C` |
| `0x2FE82F` | `$EF:E82F` | TRIALS_OF_MANA_PIECE | 96 | 674 |  |  | `0x0B3540` |
| `0x2FE88F` | `$EF:E88F` | TRIALS_OF_MANA_PIECE | 100 | 450 |  |  | `0x0B485E` |
| `0x2FE8F3` | `$EF:E8F3` | TRIALS_OF_MANA_PIECE | 108 | 450 |  |  | `0x0B4862` |
| `0x2FE95F` | `$EF:E95F` | TRIALS_OF_MANA_PIECE | 321 | 1346 |  |  | `0x0B4866` |
| `0x2FEAA0` | `$EF:EAA0` | TRIALS_OF_MANA_PIECE | 536 | 1346 |  |  | `0x0B486A` |
| `0x2FECB8` | `$EF:ECB8` | TRIALS_OF_MANA_PIECE | 507 | 1346 |  |  | `0x0B486E` |
| `0x2FEEB3` | `$EF:EEB3` | TRIALS_OF_MANA_PIECE | 606 | 1346 |  |  | `0x0B4872` |
| `0x2FF111` | `$EF:F111` | TRIALS_OF_MANA_PIECE | 387 | 1010 |  |  | `0x0B4876` |
| `0x2FF294` | `$EF:F294` | TRIALS_OF_MANA_PIECE | 527 | 1010 |  |  |  |
| `0x2FF4A3` | `$EF:F4A3` | TRIALS_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x2FF4A7` | `$EF:F4A7` | TRIALS_OF_MANA_PIECE | 6 | 10 |  |  |  |
| `0x2FF4AD` | `$EF:F4AD` | TRIALS_OF_MANA_PIECE | 10 | 18 |  |  |  |
| `0x2FF4B7` | `$EF:F4B7` | TRIALS_OF_MANA_PIECE | 9 | 18 |  |  |  |
| `0x2FF4C0` | `$EF:F4C0` | TRIALS_OF_MANA_PIECE | 17 | 32 |  |  |  |
| `0x2FF4D1` | `$EF:F4D1` | TRIALS_OF_MANA_PIECE | 20 | 32 |  |  |  |
| `0x2FF4E5` | `$EF:F4E5` | TRIALS_OF_MANA_PIECE | 21 | 44 |  |  |  |
| `0x2FF4FA` | `$EF:F4FA` | TRIALS_OF_MANA_PIECE | 7 | 10 |  |  |  |
| `0x2FF501` | `$EF:F501` | TRIALS_OF_MANA_PIECE | 7 | 28 |  |  |  |
| `0x2FF508` | `$EF:F508` | TRIALS_OF_MANA_PIECE | 115 | 578 |  |  | `0x0B498C` |
| `0x2FF57B` | `$EF:F57B` | TRIALS_OF_MANA_PIECE | 138 | 578 |  |  | `0x0B4990` |
| `0x2FF605` | `$EF:F605` | TRIALS_OF_MANA_PIECE | 208 | 1058 |  |  | `0x0B4994` |
| `0x2FF6D5` | `$EF:F6D5` | TRIALS_OF_MANA_PIECE | 319 | 1058 |  |  | `0x0B499E` |
| `0x2FF814` | `$EF:F814` | TRIALS_OF_MANA_PIECE | 5 | 18 |  |  |  |
| `0x2FF819` | `$EF:F819` | TRIALS_OF_MANA_PIECE | 17 | 26 |  |  |  |
| `0x2FF82A` | `$EF:F82A` | TRIALS_OF_MANA_PIECE | 8 | 20 |  |  |  |
| `0x2FF832` | `$EF:F832` | TRIALS_OF_MANA_PIECE | 15 | 38 |  |  |  |
| `0x2FF841` | `$EF:F841` | TRIALS_OF_MANA_PIECE | 15 | 38 |  |  |  |
| `0x2FF850` | `$EF:F850` | TRIALS_OF_MANA_PIECE | 15 | 38 |  |  |  |
| `0x2FF85F` | `$EF:F85F` | TRIALS_OF_MANA_PIECE | 15 | 38 |  |  |  |
| `0x2FF86E` | `$EF:F86E` | TRIALS_OF_MANA_PIECE | 13 | 38 |  |  |  |
| `0x2FF87B` | `$EF:F87B` | TRIALS_OF_MANA_PIECE | 11 | 38 |  |  |  |
| `0x2FF886` | `$EF:F886` | TRIALS_OF_MANA_PIECE | 11 | 38 |  |  |  |
| `0x2FF891` | `$EF:F891` | TRIALS_OF_MANA_PIECE | 11 | 38 |  |  |  |
| `0x2FF89C` | `$EF:F89C` | TRIALS_OF_MANA_PIECE | 22 | 42 |  |  |  |
| `0x2FF8B2` | `$EF:F8B2` | TRIALS_OF_MANA_PIECE | 18 | 42 |  |  |  |
| `0x2FF8C4` | `$EF:F8C4` | TRIALS_OF_MANA_PIECE | 303 | 506 |  |  |  |
| `0x2FF9F3` | `$EF:F9F3` | TRIALS_OF_MANA_PIECE | 170 | 562 |  |  |  |
| `0x2FFA9D` | `$EF:FA9D` | TRIALS_OF_MANA_PIECE | 117 | 562 |  |  |  |
| `0x2FFB12` | `$EF:FB12` | TRIALS_OF_MANA_PIECE | 319 | 954 |  |  | `0x0B444C` |
| `0x2FFC51` | `$EF:FC51` | TRIALS_OF_MANA_PIECE | 257 | 954 |  |  | `0x0B445C` |
| `0x2FFD52` | `$EF:FD52` | TRIALS_OF_MANA_PIECE | 31 | 450 |  |  |  |
| `0x2FFD71` | `$EF:FD71` | TRIALS_OF_MANA_PIECE | 39 | 450 |  |  |  |
| `0x2FFD98` | `$EF:FD98` | TRIALS_OF_MANA_PIECE | 183 | 450 |  |  | `0x0B3F06` |
| `0x300000` | `$F0:0000` | TRIALS_OF_MANA_SPRITES | 3810 | 4096 |  | 4bpp | `0x0D02D0` |
| `0x300EE2` | `$F0:0EE2` | TRIALS_OF_MANA_SPRITES | 2949 | 4096 |  | 4bpp | `0x0D02D3` |
| `0x301A67` | `$F0:1A67` | TRIALS_OF_MANA_SPRITES | 563 | 1024 |  | 4bpp | `0x0D02D6` |
| `0x301C9A` | `$F0:1C9A` | TRIALS_OF_MANA_SPRITES | 3839 | 4096 |  | 4bpp | `0x0D02D9` |
| `0x302B99` | `$F0:2B99` | TRIALS_OF_MANA_SPRITES | 1409 | 1536 |  | 4bpp | `0x0D02DC` |
| `0x30311A` | `$F0:311A` | TRIALS_OF_MANA_SPRITES | 931 | 1024 |  | 4bpp | `0x0D02DF` |
| `0x3034BD` | `$F0:34BD` | TRIALS_OF_MANA_SPRITES | 2834 | 3072 |  | 4bpp | `0x0D02E2` |
| `0x303FCF` | `$F0:3FCF` | TRIALS_OF_MANA_SPRITES | 890 | 1024 |  | 4bpp | `0x0D02E5` |
| `0x304349` | `$F0:4349` | TRIALS_OF_MANA_SPRITES | 447 | 512 |  | 4bpp | `0x0D02E8` |
| `0x304508` | `$F0:4508` | TRIALS_OF_MANA_SPRITES | 351 | 512 |  | 4bpp | `0x0D02EB` |
| `0x304667` | `$F0:4667` | TRIALS_OF_MANA_SPRITES | 375 | 512 |  | 4bpp | `0x0D02EE` |
| `0x3047DE` | `$F0:47DE` | TRIALS_OF_MANA_SPRITES | 353 | 512 |  | 4bpp | `0x0D02F1` |
| `0x30493F` | `$F0:493F` | TRIALS_OF_MANA_SPRITES | 3765 | 4096 |  | 4bpp | `0x0D02F4` |
| `0x3057F4` | `$F0:57F4` | TRIALS_OF_MANA_SPRITES | 3950 | 4096 |  | 4bpp | `0x0D02F7` |
| `0x306762` | `$F0:6762` | TRIALS_OF_MANA_SPRITES | 3342 | 4096 |  | 4bpp | `0x0D02FA` |
| `0x307470` | `$F0:7470` | TRIALS_OF_MANA_SPRITES | 2599 | 3072 |  | 4bpp | `0x0D02FD` |
| `0x307E97` | `$F0:7E97` | TRIALS_OF_MANA_SPRITES | 765 | 1024 |  | 4bpp | `0x0D0300` |
| `0x308194` | `$F0:8194` | TRIALS_OF_MANA_SPRITES | 809 | 1024 |  | 4bpp | `0x0D0303` |
| `0x3084BD` | `$F0:84BD` | TRIALS_OF_MANA_SPRITES | 426 | 512 |  | 4bpp | `0x0D0306` |
| `0x308667` | `$F0:8667` | TRIALS_OF_MANA_SPRITES | 397 | 512 |  | 4bpp | `0x0D0309` |
| `0x3087F4` | `$F0:87F4` | TRIALS_OF_MANA_SPRITES | 511 | 1024 |  | 4bpp | `0x0D030C` |
| `0x3089F3` | `$F0:89F3` | TRIALS_OF_MANA_SPRITES | 1237 | 1536 |  | 4bpp | `0x0D030F` |
| `0x308EC8` | `$F0:8EC8` | TRIALS_OF_MANA_SPRITES | 1307 | 1536 |  | 4bpp | `0x0D0312` |
| `0x3093E3` | `$F0:93E3` | TRIALS_OF_MANA_SPRITES | 292 | 512 |  | 4bpp | `0x0D0315` |
| `0x309507` | `$F0:9507` | TRIALS_OF_MANA_SPRITES | 37 | 512 |  | 4bpp | `0x0D0318` |
| `0x30952C` | `$F0:952C` | TRIALS_OF_MANA_SPRITES | 1036 | 1536 |  | 4bpp | `0x0D031B` |
| `0x309938` | `$F0:9938` | TRIALS_OF_MANA_SPRITES | 752 | 1024 |  | 4bpp | `0x0D031E` |
| `0x309C28` | `$F0:9C28` | TRIALS_OF_MANA_SPRITES | 1140 | 1536 |  | 4bpp | `0x0D0321` |
| `0x30A09C` | `$F0:A09C` | TRIALS_OF_MANA_SPRITES | 274 | 512 |  | 4bpp | `0x0D0324` |
| `0x30A1AE` | `$F0:A1AE` | TRIALS_OF_MANA_SPRITES | 288 | 512 |  | 4bpp | `0x0D0327` |
| `0x30A2CE` | `$F0:A2CE` | TRIALS_OF_MANA_SPRITES | 364 | 512 |  | 4bpp | `0x0D032A` |
| `0x30A43A` | `$F0:A43A` | TRIALS_OF_MANA_SPRITES | 414 | 512 |  | 4bpp | `0x0D032D` |
| `0x30A5D8` | `$F0:A5D8` | TRIALS_OF_MANA_SPRITES | 746 | 1024 |  | 4bpp | `0x0D0330` |
| `0x30A8C2` | `$F0:A8C2` | TRIALS_OF_MANA_SPRITES | 1325 | 1536 |  | 4bpp | `0x0D0333` |
| `0x30ADEF` | `$F0:ADEF` | TRIALS_OF_MANA_SPRITES | 451 | 512 |  | 4bpp | `0x0D0336` |
| `0x30AFB2` | `$F0:AFB2` | TRIALS_OF_MANA_SPRITES | 970 | 1024 |  | 4bpp | `0x0D0339` |
| `0x30B37C` | `$F0:B37C` | TRIALS_OF_MANA_SPRITES | 438 | 512 |  | 4bpp | `0x0D033C` |
| `0x30B532` | `$F0:B532` | TRIALS_OF_MANA_SPRITES | 474 | 512 |  | 4bpp | `0x0D033F` |
| `0x30B70C` | `$F0:B70C` | TRIALS_OF_MANA_SPRITES | 889 | 1024 |  | 4bpp | `0x0D0342` |
| `0x30BA85` | `$F0:BA85` | TRIALS_OF_MANA_SPRITES | 710 | 1024 |  | 4bpp | `0x0D0345` |
| `0x30BD4B` | `$F0:BD4B` | TRIALS_OF_MANA_SPRITES | 925 | 1024 |  | 4bpp | `0x0D0348` |
| `0x30C0E8` | `$F0:C0E8` | TRIALS_OF_MANA_SPRITES | 866 | 1024 |  | 4bpp | `0x0D034B` |
| `0x30C44A` | `$F0:C44A` | TRIALS_OF_MANA_SPRITES | 432 | 512 |  | 4bpp | `0x0D034E` |
| `0x30C5FA` | `$F0:C5FA` | TRIALS_OF_MANA_SPRITES | 378 | 512 |  | 4bpp | `0x0D0351` |
| `0x30C774` | `$F0:C774` | TRIALS_OF_MANA_SPRITES | 317 | 512 |  | 4bpp | `0x0D0354` |
| `0x30C8B1` | `$F0:C8B1` | TRIALS_OF_MANA_SPRITES | 494 | 512 |  | 4bpp | `0x0D0357` |
| `0x30CA9F` | `$F0:CA9F` | TRIALS_OF_MANA_SPRITES | 909 | 1024 |  | 4bpp | `0x0D035A` |
| `0x30CE2C` | `$F0:CE2C` | TRIALS_OF_MANA_SPRITES | 845 | 1024 |  | 4bpp | `0x0D035D` |
| `0x30D179` | `$F0:D179` | TRIALS_OF_MANA_SPRITES | 778 | 1024 |  | 4bpp | `0x0D0360` |
| `0x30D483` | `$F0:D483` | TRIALS_OF_MANA_SPRITES | 384 | 512 |  | 4bpp | `0x0D0363` |
| `0x30D603` | `$F0:D603` | TRIALS_OF_MANA_SPRITES | 392 | 512 |  | 4bpp | `0x0D0366` |
| `0x30D78B` | `$F0:D78B` | TRIALS_OF_MANA_SPRITES | 1653 | 2048 |  | 4bpp | `0x0D0369` |
| `0x30DE00` | `$F0:DE00` | TRIALS_OF_MANA_SPRITES | 1304 | 1536 |  | 4bpp | `0x0D036C` |
| `0x30E318` | `$F0:E318` | TRIALS_OF_MANA_SPRITES | 392 | 512 |  | 4bpp | `0x0D036F` |
| `0x30E4A0` | `$F0:E4A0` | TRIALS_OF_MANA_SPRITES | 676 | 1024 |  | 4bpp | `0x0D0372` |
| `0x30E744` | `$F0:E744` | TRIALS_OF_MANA_SPRITES | 442 | 512 |  | 4bpp | `0x0D0375` |
| `0x30E8FE` | `$F0:E8FE` | TRIALS_OF_MANA_SPRITES | 414 | 512 |  | 4bpp | `0x0D0378` |
| `0x30EA9C` | `$F0:EA9C` | TRIALS_OF_MANA_SPRITES | 2522 | 3072 |  | 4bpp | `0x0D037B` |
| `0x30F476` | `$F0:F476` | TRIALS_OF_MANA_SPRITES | 547 | 512 |  | 4bpp | `0x0D037E` |
| `0x30F699` | `$F0:F699` | TRIALS_OF_MANA_SPRITES | 527 | 512 |  | 4bpp | `0x0D0381` |
| `0x30F8A8` | `$F0:F8A8` | TRIALS_OF_MANA_SPRITES | 502 | 512 |  | 4bpp | `0x0D0384` |
| `0x30FA9E` | `$F0:FA9E` | TRIALS_OF_MANA_SPRITES | 321 | 512 |  | 4bpp | `0x0D0387` |
| `0x30FBDF` | `$F0:FBDF` | TRIALS_OF_MANA_SPRITES | 448 | 512 |  | 4bpp | `0x0D038A` |
| `0x30FD9F` | `$F0:FD9F` | TRIALS_OF_MANA_SPRITES | 486 | 512 |  | 4bpp | `0x0D038D` |
| `0x30FF85` | `$F0:FF85` | TRIALS_OF_MANA_SPRITES | 2145 | 2560 |  | 4bpp | `0x0D0390` |
| `0x3107E6` | `$F1:07E6` | TRIALS_OF_MANA_SPRITES | 462 | 512 |  | 4bpp | `0x0D0393` |
| `0x3109B4` | `$F1:09B4` | TRIALS_OF_MANA_SPRITES | 428 | 512 |  | 4bpp | `0x0D0396` |
| `0x310B60` | `$F1:0B60` | TRIALS_OF_MANA_SPRITES | 919 | 1024 |  | 4bpp | `0x0D0399` |
| `0x310EF7` | `$F1:0EF7` | TRIALS_OF_MANA_SPRITES | 1012 | 2048 |  | 4bpp | `0x0D039C` |
| `0x3112EB` | `$F1:12EB` | TRIALS_OF_MANA_SPRITES | 776 | 1024 |  | 4bpp | `0x0D039F` |
| `0x3115F3` | `$F1:15F3` | TRIALS_OF_MANA_SPRITES | 2573 | 4096 |  | 4bpp | `0x0D03A2` |
| `0x312000` | `$F1:2000` | TRIALS_OF_MANA_SPRITES | 2084 | 3072 |  | 4bpp | `0x0D03A5` |
| `0x312824` | `$F1:2824` | TRIALS_OF_MANA_SPRITES | 34 | 512 |  | 4bpp | `0x0D03A8` |
| `0x312846` | `$F1:2846` | TRIALS_OF_MANA_SPRITES | 702 | 1024 |  | 4bpp | `0x0D03AB` |
| `0x312B04` | `$F1:2B04` | TRIALS_OF_MANA_SPRITES | 897 | 1024 |  | 4bpp | `0x0D03AE` |
| `0x312E85` | `$F1:2E85` | TRIALS_OF_MANA_SPRITES | 3814 | 4096 |  | 4bpp | `0x0D03B1` |
| `0x313D6B` | `$F1:3D6B` | TRIALS_OF_MANA_SPRITES | 483 | 512 |  | 4bpp | `0x0D03B4` |
| `0x313F4E` | `$F1:3F4E` | TRIALS_OF_MANA_SPRITES | 419 | 512 |  | 4bpp | `0x0D03B7` |
| `0x3140F1` | `$F1:40F1` | TRIALS_OF_MANA_SPRITES | 522 | 512 |  | 4bpp | `0x0D03BA` |
| `0x3142FB` | `$F1:42FB` | TRIALS_OF_MANA_SPRITES | 2588 | 3072 |  | 4bpp | `0x0D03BD` |
| `0x314D17` | `$F1:4D17` | TRIALS_OF_MANA_SPRITES | 426 | 512 |  | 4bpp | `0x0D03C0` |
| `0x314EC1` | `$F1:4EC1` | TRIALS_OF_MANA_SPRITES | 420 | 512 |  | 4bpp | `0x0D03C3` |
| `0x315065` | `$F1:5065` | TRIALS_OF_MANA_SPRITES | 975 | 1024 |  | 4bpp | `0x0D03C6` |
| `0x315434` | `$F1:5434` | TRIALS_OF_MANA_SPRITES | 1795 | 2048 |  | 4bpp | `0x0D03C9` |
| `0x315B37` | `$F1:5B37` | TRIALS_OF_MANA_SPRITES | 1767 | 2048 |  | 4bpp | `0x0D03CC` |
| `0x31621E` | `$F1:621E` | TRIALS_OF_MANA_SPRITES | 441 | 512 |  | 4bpp | `0x0D03CF` |
| `0x3163D7` | `$F1:63D7` | TRIALS_OF_MANA_SPRITES | 3377 | 4096 |  | 4bpp | `0x0D03D2` |
| `0x317108` | `$F1:7108` | TRIALS_OF_MANA_SPRITES | 1335 | 2560 |  | 4bpp | `0x0D03D5` |
| `0x31763F` | `$F1:763F` | TRIALS_OF_MANA_SPRITES | 281 | 512 |  | 4bpp | `0x0D03D8` |
| `0x317758` | `$F1:7758` | TRIALS_OF_MANA_SPRITES | 1521 | 2048 |  | 4bpp | `0x0D03DB` |
| `0x317D49` | `$F1:7D49` | TRIALS_OF_MANA_SPRITES | 818 | 1024 |  | 4bpp | `0x0D03DE` |
| `0x31807B` | `$F1:807B` | TRIALS_OF_MANA_SPRITES | 1241 | 1536 |  | 4bpp | `0x0D03E1` |
| `0x318554` | `$F1:8554` | TRIALS_OF_MANA_SPRITES | 388 | 512 |  | 4bpp | `0x0D03E4` |
| `0x3186D8` | `$F1:86D8` | TRIALS_OF_MANA_SPRITES | 324 | 512 |  | 4bpp | `0x0D03E7` |
| `0x31881C` | `$F1:881C` | TRIALS_OF_MANA_SPRITES | 359 | 512 |  | 4bpp | `0x0D03EA` |
| `0x318983` | `$F1:8983` | TRIALS_OF_MANA_SPRITES | 666 | 1024 |  | 4bpp | `0x0D03ED` |
| `0x318C1D` | `$F1:8C1D` | TRIALS_OF_MANA_SPRITES | 867 | 1024 |  | 4bpp | `0x0D03F0` |
| `0x318F80` | `$F1:8F80` | TRIALS_OF_MANA_SPRITES | 301 | 512 |  | 4bpp | `0x0D03F3` |
| `0x3190AD` | `$F1:90AD` | TRIALS_OF_MANA_SPRITES | 336 | 512 |  | 4bpp | `0x0D03F6` |
| `0x3191FD` | `$F1:91FD` | TRIALS_OF_MANA_SPRITES | 478 | 512 |  | 4bpp | `0x0D03F9` |
| `0x3193DB` | `$F1:93DB` | TRIALS_OF_MANA_SPRITES | 375 | 512 |  | 4bpp | `0x0D03FC` |
| `0x319552` | `$F1:9552` | TRIALS_OF_MANA_SPRITES | 451 | 512 |  | 4bpp | `0x0D03FF` |
| `0x319715` | `$F1:9715` | TRIALS_OF_MANA_SPRITES | 841 | 1536 |  | 4bpp | `0x0D0402` |
| `0x319A5E` | `$F1:9A5E` | TRIALS_OF_MANA_SPRITES | 816 | 1024 |  | 4bpp | `0x0D0405` |
| `0x319D8E` | `$F1:9D8E` | TRIALS_OF_MANA_SPRITES | 325 | 512 |  | 4bpp | `0x0D0408` |
| `0x319ED3` | `$F1:9ED3` | TRIALS_OF_MANA_SPRITES | 1619 | 2048 |  | 4bpp | `0x0D040B` |
| `0x31A526` | `$F1:A526` | TRIALS_OF_MANA_SPRITES | 780 | 1024 |  | 4bpp | `0x0D040E` |
| `0x31A832` | `$F1:A832` | TRIALS_OF_MANA_SPRITES | 234 | 512 |  | 4bpp | `0x0D0411` |
| `0x31A91C` | `$F1:A91C` | TRIALS_OF_MANA_SPRITES | 160 | 512 |  | 4bpp | `0x0D0414` |
| `0x31A9BC` | `$F1:A9BC` | TRIALS_OF_MANA_SPRITES | 3104 | 4096 |  | 4bpp | `0x0D0417` |
| `0x31B5DC` | `$F1:B5DC` | TRIALS_OF_MANA_SPRITES | 1239 | 1536 |  | 4bpp | `0x0D041A` |
| `0x31BAB3` | `$F1:BAB3` | TRIALS_OF_MANA_SPRITES | 1219 | 1536 |  | 4bpp | `0x0D041D` |
| `0x31BF76` | `$F1:BF76` | TRIALS_OF_MANA_SPRITES | 414 | 512 |  | 4bpp | `0x0D0420` |
| `0x31C114` | `$F1:C114` | TRIALS_OF_MANA_SPRITES | 428 | 512 |  | 4bpp | `0x0D0423` |
| `0x31C2C0` | `$F1:C2C0` | TRIALS_OF_MANA_SPRITES | 427 | 512 |  | 4bpp | `0x0D0426` |
| `0x31C46B` | `$F1:C46B` | TRIALS_OF_MANA_SPRITES | 346 | 512 |  | 4bpp | `0x0D0429` |
| `0x31C5C5` | `$F1:C5C5` | TRIALS_OF_MANA_SPRITES | 410 | 512 |  | 4bpp | `0x0D042C` |
| `0x31C75F` | `$F1:C75F` | TRIALS_OF_MANA_SPRITES | 435 | 512 |  | 4bpp | `0x0D042F` |
| `0x31C912` | `$F1:C912` | TRIALS_OF_MANA_SPRITES | 915 | 1024 |  | 4bpp | `0x0D0432` |
| `0x31CCA5` | `$F1:CCA5` | TRIALS_OF_MANA_SPRITES | 854 | 1024 |  | 4bpp | `0x0D0435` |
| `0x31CFFB` | `$F1:CFFB` | TRIALS_OF_MANA_SPRITES | 914 | 1024 |  | 4bpp | `0x0D0438` |
| `0x31D38D` | `$F1:D38D` | TRIALS_OF_MANA_SPRITES | 2144 | 2560 |  | 4bpp | `0x0D043B` |
| `0x31DBED` | `$F1:DBED` | TRIALS_OF_MANA_SPRITES | 923 | 1024 |  | 4bpp | `0x0D043E` |
| `0x31DF88` | `$F1:DF88` | TRIALS_OF_MANA_SPRITES | 337 | 512 |  | 4bpp | `0x0D0441` |
| `0x31E0D9` | `$F1:E0D9` | TRIALS_OF_MANA_SPRITES | 396 | 512 |  | 4bpp | `0x0D0444` |
| `0x31E265` | `$F1:E265` | TRIALS_OF_MANA_SPRITES | 835 | 1024 |  | 4bpp | `0x0D0447` |
| `0x31E5A8` | `$F1:E5A8` | TRIALS_OF_MANA_SPRITES | 908 | 1024 |  | 4bpp | `0x0D044A` |
| `0x31E934` | `$F1:E934` | TRIALS_OF_MANA_SPRITES | 2414 | 3072 |  | 4bpp | `0x0D044D` |
| `0x31F2A2` | `$F1:F2A2` | TRIALS_OF_MANA_SPRITES | 357 | 512 |  | 4bpp | `0x0D0450` |
| `0x31F407` | `$F1:F407` | TRIALS_OF_MANA_SPRITES | 385 | 512 |  | 4bpp | `0x0D0453` |
| `0x31F588` | `$F1:F588` | TRIALS_OF_MANA_SPRITES | 405 | 512 |  | 4bpp | `0x0D0456` |
| `0x31F71D` | `$F1:F71D` | TRIALS_OF_MANA_SPRITES | 418 | 512 |  | 4bpp | `0x0D0459` |
| `0x31F8BF` | `$F1:F8BF` | TRIALS_OF_MANA_SPRITES | 938 | 1024 |  | 4bpp | `0x0D045C` |
| `0x31FC69` | `$F1:FC69` | TRIALS_OF_MANA_SPRITES | 301 | 512 |  | 4bpp | `0x0D045F` |
| `0x31FD96` | `$F1:FD96` | TRIALS_OF_MANA_SPRITES | 1768 | 2048 |  | 4bpp | `0x0D0462` |
| `0x32047E` | `$F2:047E` | TRIALS_OF_MANA_SPRITES | 1568 | 2048 |  | 4bpp | `0x0D0465` |
| `0x320A9E` | `$F2:0A9E` | TRIALS_OF_MANA_SPRITES | 318 | 512 |  | 4bpp | `0x0D0468` |
| `0x320BDC` | `$F2:0BDC` | TRIALS_OF_MANA_SPRITES | 3360 | 4096 |  | 4bpp | `0x0D046B` |
| `0x3218FC` | `$F2:18FC` | TRIALS_OF_MANA_SPRITES | 401 | 512 |  | 4bpp | `0x0D046E` |
| `0x321A8D` | `$F2:1A8D` | TRIALS_OF_MANA_SPRITES | 1718 | 2048 |  | 4bpp | `0x0D0471` |
| `0x322143` | `$F2:2143` | TRIALS_OF_MANA_SPRITES | 447 | 512 |  | 4bpp | `0x0D0474` |
| `0x322302` | `$F2:2302` | TRIALS_OF_MANA_SPRITES | 349 | 512 |  | 4bpp | `0x0D0477` |
| `0x32245F` | `$F2:245F` | TRIALS_OF_MANA_SPRITES | 811 | 1024 |  | 4bpp | `0x0D047A` |
| `0x32278A` | `$F2:278A` | TRIALS_OF_MANA_SPRITES | 801 | 1024 |  | 4bpp | `0x0D047D` |
| `0x322AAB` | `$F2:2AAB` | TRIALS_OF_MANA_SPRITES | 2100 | 2560 |  | 4bpp | `0x0D0480` |
| `0x3232DF` | `$F2:32DF` | TRIALS_OF_MANA_SPRITES | 461 | 512 |  | 4bpp | `0x0D0483` |
| `0x3234AC` | `$F2:34AC` | TRIALS_OF_MANA_SPRITES | 826 | 1024 |  | 4bpp | `0x0D0486` |
| `0x3237E6` | `$F2:37E6` | TRIALS_OF_MANA_SPRITES | 737 | 1024 |  | 4bpp | `0x0D0489` |
| `0x323AC7` | `$F2:3AC7` | TRIALS_OF_MANA_SPRITES | 357 | 512 |  | 4bpp | `0x0D048C` |
| `0x323C2C` | `$F2:3C2C` | TRIALS_OF_MANA_SPRITES | 1305 | 1536 |  | 4bpp | `0x0D048F` |
| `0x324145` | `$F2:4145` | TRIALS_OF_MANA_SPRITES | 410 | 512 |  | 4bpp | `0x0D0492` |
| `0x3242DF` | `$F2:42DF` | TRIALS_OF_MANA_SPRITES | 414 | 512 |  | 4bpp | `0x0D0495` |
| `0x32447D` | `$F2:447D` | TRIALS_OF_MANA_SPRITES | 488 | 512 |  | 4bpp | `0x0D0498` |
| `0x324665` | `$F2:4665` | TRIALS_OF_MANA_SPRITES | 1572 | 2048 |  | 4bpp | `0x0D049B` |
| `0x324C89` | `$F2:4C89` | TRIALS_OF_MANA_SPRITES | 787 | 1024 |  | 4bpp | `0x0D049E` |
| `0x324F9C` | `$F2:4F9C` | TRIALS_OF_MANA_SPRITES | 1752 | 2048 |  | 4bpp | `0x0D04A1` |
| `0x325674` | `$F2:5674` | TRIALS_OF_MANA_SPRITES | 819 | 1024 |  | 4bpp | `0x0D04A4` |
| `0x3259A7` | `$F2:59A7` | TRIALS_OF_MANA_SPRITES | 769 | 1024 |  | 4bpp | `0x0D04A7` |
| `0x325CA8` | `$F2:5CA8` | TRIALS_OF_MANA_SPRITES | 3265 | 4096 |  | 4bpp | `0x0D04AA` |
| `0x326969` | `$F2:6969` | TRIALS_OF_MANA_SPRITES | 3303 | 4096 |  | 4bpp | `0x0D04AD` |
| `0x327650` | `$F2:7650` | TRIALS_OF_MANA_SPRITES | 3849 | 4096 |  | 4bpp | `0x0D04B0` |
| `0x328559` | `$F2:8559` | TRIALS_OF_MANA_SPRITES | 3490 | 4096 |  | 4bpp | `0x0D04B3` |
| `0x3292FB` | `$F2:92FB` | TRIALS_OF_MANA_SPRITES | 425 | 512 |  | 4bpp | `0x0D04B6` |
| `0x3294A4` | `$F2:94A4` | TRIALS_OF_MANA_SPRITES | 3111 | 3584 |  | 4bpp | `0x0D04B9` |
| `0x32A0CB` | `$F2:A0CB` | TRIALS_OF_MANA_SPRITES | 455 | 512 |  | 4bpp | `0x0D04BC` |
| `0x32A292` | `$F2:A292` | TRIALS_OF_MANA_SPRITES | 113 | 512 |  | 4bpp | `0x0D04BF` |
| `0x32A303` | `$F2:A303` | TRIALS_OF_MANA_SPRITES | 3113 | 4096 |  | 4bpp | `0x0D04C2` |
| `0x32AF2C` | `$F2:AF2C` | TRIALS_OF_MANA_SPRITES | 3708 | 4096 |  | 4bpp | `0x0D04C5` |
| `0x32BDA8` | `$F2:BDA8` | TRIALS_OF_MANA_SPRITES | 838 | 1024 |  | 4bpp | `0x0D04C8` |
| `0x32C0EE` | `$F2:C0EE` | TRIALS_OF_MANA_SPRITES | 725 | 1024 |  | 4bpp | `0x0D04CB` |
| `0x32C3C3` | `$F2:C3C3` | TRIALS_OF_MANA_SPRITES | 462 | 512 |  | 4bpp | `0x0D04CE` |
| `0x32C591` | `$F2:C591` | TRIALS_OF_MANA_SPRITES | 2961 | 4096 |  | 4bpp | `0x0D04D1` |
| `0x32D122` | `$F2:D122` | TRIALS_OF_MANA_SPRITES | 2951 | 4096 |  | 4bpp | `0x0D04D4` |
| `0x32DCA9` | `$F2:DCA9` | TRIALS_OF_MANA_SPRITES | 1163 | 1536 |  | 4bpp | `0x0D04D7` |
| `0x32E134` | `$F2:E134` | TRIALS_OF_MANA_SPRITES | 1909 | 2560 |  | 4bpp | `0x0D04DA` |
| `0x32E8A9` | `$F2:E8A9` | TRIALS_OF_MANA_SPRITES | 2445 | 3072 |  | 4bpp | `0x0D04DD` |
| `0x32F236` | `$F2:F236` | TRIALS_OF_MANA_SPRITES | 527 | 512 |  | 4bpp | `0x0D04E0` |
| `0x32F445` | `$F2:F445` | TRIALS_OF_MANA_SPRITES | 1781 | 2048 |  | 4bpp | `0x0D04E3` |
| `0x32FB3A` | `$F2:FB3A` | TRIALS_OF_MANA_SPRITES | 337 | 512 |  | 4bpp | `0x0D04E6` |
| `0x32FC8B` | `$F2:FC8B` | TRIALS_OF_MANA_SPRITES | 439 | 512 |  | 4bpp | `0x0D04E9` |
| `0x32FE42` | `$F2:FE42` | TRIALS_OF_MANA_SPRITES | 420 | 512 |  | 4bpp | `0x0D04EC` |
| `0x32FFE6` | `$F2:FFE6` | TRIALS_OF_MANA_SPRITES | 826 | 1024 |  | 4bpp | `0x0D04EF` |
| `0x330320` | `$F3:0320` | TRIALS_OF_MANA_SPRITES | 415 | 512 |  | 4bpp | `0x0D04F2` |
| `0x3304BF` | `$F3:04BF` | TRIALS_OF_MANA_SPRITES | 2824 | 3584 |  | 4bpp | `0x0D04F5` |
| `0x330FC7` | `$F3:0FC7` | TRIALS_OF_MANA_SPRITES | 555 | 1024 |  | 4bpp | `0x0D04F8` |
| `0x3311F2` | `$F3:11F2` | TRIALS_OF_MANA_SPRITES | 316 | 512 |  | 4bpp | `0x0D04FB` |
| `0x33132E` | `$F3:132E` | TRIALS_OF_MANA_SPRITES | 1606 | 2048 |  | 4bpp | `0x0D04FE` |
| `0x331974` | `$F3:1974` | TRIALS_OF_MANA_SPRITES | 291 | 512 |  | 4bpp | `0x0D0501` |
| `0x331A97` | `$F3:1A97` | TRIALS_OF_MANA_SPRITES | 955 | 1024 |  | 4bpp | `0x0D0504` |
| `0x331E52` | `$F3:1E52` | TRIALS_OF_MANA_SPRITES | 2044 | 2560 |  | 4bpp | `0x0D0507` |
| `0x33264E` | `$F3:264E` | TRIALS_OF_MANA_SPRITES | 909 | 1024 |  | 4bpp | `0x0D050A` |
| `0x3329DB` | `$F3:29DB` | TRIALS_OF_MANA_SPRITES | 703 | 1024 |  | 4bpp | `0x0D050D` |
| `0x332C9A` | `$F3:2C9A` | TRIALS_OF_MANA_SPRITES | 465 | 512 |  | 4bpp | `0x0D0510` |
| `0x332E6B` | `$F3:2E6B` | TRIALS_OF_MANA_SPRITES | 3305 | 4096 |  | 4bpp | `0x0D0513` |
| `0x333B54` | `$F3:3B54` | TRIALS_OF_MANA_SPRITES | 3586 | 4096 |  | 4bpp | `0x0D0516` |
| `0x334956` | `$F3:4956` | TRIALS_OF_MANA_SPRITES | 2827 | 4096 |  | 4bpp | `0x0D0519` |
| `0x335461` | `$F3:5461` | TRIALS_OF_MANA_SPRITES | 305 | 512 |  | 4bpp | `0x0D051C` |
| `0x335592` | `$F3:5592` | TRIALS_OF_MANA_SPRITES | 1675 | 2048 |  | 4bpp | `0x0D051F` |
| `0x335C1D` | `$F3:5C1D` | TRIALS_OF_MANA_SPRITES | 2913 | 3072 |  | 4bpp | `0x0D0522` |
| `0x33677E` | `$F3:677E` | TRIALS_OF_MANA_SPRITES | 458 | 512 |  | 4bpp | `0x0D0525` |
| `0x336948` | `$F3:6948` | TRIALS_OF_MANA_SPRITES | 456 | 512 |  | 4bpp | `0x0D0528` |
| `0x336B10` | `$F3:6B10` | TRIALS_OF_MANA_SPRITES | 3421 | 4096 |  | 4bpp | `0x0D052B` |
| `0x33786D` | `$F3:786D` | TRIALS_OF_MANA_SPRITES | 2505 | 3072 |  | 4bpp | `0x0D052E` |
| `0x338236` | `$F3:8236` | TRIALS_OF_MANA_SPRITES | 891 | 1024 |  | 4bpp | `0x0D0531` |
| `0x3385B1` | `$F3:85B1` | TRIALS_OF_MANA_SPRITES | 859 | 1024 |  | 4bpp | `0x0D0534` |
| `0x33890C` | `$F3:890C` | TRIALS_OF_MANA_SPRITES | 1962 | 2560 |  | 4bpp | `0x0D0537` |
| `0x3390B6` | `$F3:90B6` | TRIALS_OF_MANA_SPRITES | 523 | 512 |  | 4bpp | `0x0D053A` |
| `0x3392C1` | `$F3:92C1` | TRIALS_OF_MANA_SPRITES | 460 | 512 |  | 4bpp | `0x0D053D` |
| `0x33948D` | `$F3:948D` | TRIALS_OF_MANA_SPRITES | 1419 | 1536 |  | 4bpp | `0x0D0540` |
| `0x339A18` | `$F3:9A18` | TRIALS_OF_MANA_SPRITES | 792 | 1536 |  | 4bpp | `0x0D0543` |
| `0x339D30` | `$F3:9D30` | TRIALS_OF_MANA_SPRITES | 1105 | 1536 |  | 4bpp | `0x0D0546` |
| `0x33A181` | `$F3:A181` | TRIALS_OF_MANA_SPRITES | 880 | 1024 |  | 4bpp | `0x0D0549` |
| `0x33A4F1` | `$F3:A4F1` | TRIALS_OF_MANA_SPRITES | 427 | 512 |  | 4bpp | `0x0D054C` |
| `0x33A69C` | `$F3:A69C` | TRIALS_OF_MANA_SPRITES | 1166 | 1536 |  | 4bpp | `0x0D054F` |
| `0x33AB2A` | `$F3:AB2A` | TRIALS_OF_MANA_SPRITES | 1783 | 2048 |  | 4bpp | `0x0D0552` |
| `0x33B221` | `$F3:B221` | TRIALS_OF_MANA_SPRITES | 1293 | 1536 |  | 4bpp | `0x0D0555` |
| `0x33B72E` | `$F3:B72E` | TRIALS_OF_MANA_SPRITES | 931 | 1024 |  | 4bpp | `0x0D0558` |
| `0x33BAD1` | `$F3:BAD1` | TRIALS_OF_MANA_SPRITES | 716 | 1024 |  | 4bpp | `0x0D055B` |
| `0x33BD9D` | `$F3:BD9D` | TRIALS_OF_MANA_SPRITES | 1008 | 1024 |  | 4bpp | `0x0D055E` |
| `0x33C18D` | `$F3:C18D` | TRIALS_OF_MANA_SPRITES | 887 | 1024 |  | 4bpp | `0x0D0561` |
| `0x33C504` | `$F3:C504` | TRIALS_OF_MANA_SPRITES | 419 | 512 |  | 4bpp | `0x0D0564` |
| `0x33C6A7` | `$F3:C6A7` | TRIALS_OF_MANA_SPRITES | 441 | 512 |  | 4bpp | `0x0D0567` |
| `0x33C860` | `$F3:C860` | TRIALS_OF_MANA_SPRITES | 3348 | 4096 |  | 4bpp | `0x0D056A` |
| `0x33D574` | `$F3:D574` | TRIALS_OF_MANA_SPRITES | 3516 | 4096 |  | 4bpp | `0x0D056D` |
| `0x33E330` | `$F3:E330` | TRIALS_OF_MANA_SPRITES | 3415 | 4096 |  | 4bpp | `0x0D0570` |
| `0x33F087` | `$F3:F087` | TRIALS_OF_MANA_SPRITES | 2562 | 3072 |  | 4bpp | `0x0D0573` |
| `0x33FA89` | `$F3:FA89` | TRIALS_OF_MANA_SPRITES | 435 | 512 |  | 4bpp | `0x0D0576` |
| `0x33FC3C` | `$F3:FC3C` | TRIALS_OF_MANA_SPRITES | 409 | 512 |  | 4bpp | `0x0D0579` |
| `0x33FDD5` | `$F3:FDD5` | TRIALS_OF_MANA_SPRITES | 497 | 512 |  | 4bpp | `0x0D057C` |
| `0x33FFC6` | `$F3:FFC6` | TRIALS_OF_MANA_SPRITES | 1304 | 1536 |  | 4bpp | `0x0D057F` |
| `0x3404DE` | `$F4:04DE` | TRIALS_OF_MANA_SPRITES | 469 | 512 |  | 4bpp | `0x0D0582` |
| `0x3406B3` | `$F4:06B3` | TRIALS_OF_MANA_SPRITES | 3677 | 4096 |  | 4bpp | `0x0D0585` |
| `0x341510` | `$F4:1510` | TRIALS_OF_MANA_SPRITES | 707 | 1536 |  | 4bpp | `0x0D0588` |
| `0x3417D3` | `$F4:17D3` | TRIALS_OF_MANA_SPRITES | 414 | 512 |  | 4bpp | `0x0D058B` |
| `0x341971` | `$F4:1971` | TRIALS_OF_MANA_SPRITES | 857 | 1024 |  | 4bpp | `0x0D058E` |
| `0x341CCA` | `$F4:1CCA` | TRIALS_OF_MANA_SPRITES | 893 | 1024 |  | 4bpp | `0x0D0591` |
| `0x342047` | `$F4:2047` | TRIALS_OF_MANA_SPRITES | 834 | 1024 |  | 4bpp | `0x0D0594` |
| `0x342389` | `$F4:2389` | TRIALS_OF_MANA_SPRITES | 2266 | 2560 |  | 4bpp | `0x0D0597` |
| `0x342C63` | `$F4:2C63` | TRIALS_OF_MANA_SPRITES | 3916 | 4096 |  | 4bpp | `0x0D059A` |
| `0x343BAF` | `$F4:3BAF` | TRIALS_OF_MANA_SPRITES | 1089 | 1536 |  | 4bpp | `0x0D059D` |
| `0x343FF0` | `$F4:3FF0` | TRIALS_OF_MANA_SPRITES | 3181 | 4096 |  | 4bpp | `0x0D05A0` |
| `0x344C5D` | `$F4:4C5D` | TRIALS_OF_MANA_SPRITES | 376 | 512 |  | 4bpp | `0x0D05A3` |
| `0x344DD5` | `$F4:4DD5` | TRIALS_OF_MANA_SPRITES | 437 | 512 |  | 4bpp | `0x0D05A6` |
| `0x344F8A` | `$F4:4F8A` | TRIALS_OF_MANA_SPRITES | 356 | 512 |  | 4bpp | `0x0D05A9` |
| `0x3450EE` | `$F4:50EE` | TRIALS_OF_MANA_SPRITES | 2335 | 2560 |  | 4bpp | `0x0D05AC` |
| `0x345A0D` | `$F4:5A0D` | TRIALS_OF_MANA_SPRITES | 408 | 512 |  | 4bpp | `0x0D05AF` |
| `0x345BA5` | `$F4:5BA5` | TRIALS_OF_MANA_SPRITES | 2066 | 3072 |  | 4bpp | `0x0D05B2` |
| `0x3463B7` | `$F4:63B7` | TRIALS_OF_MANA_SPRITES | 719 | 1024 |  | 4bpp | `0x0D05B5` |
| `0x346686` | `$F4:6686` | TRIALS_OF_MANA_SPRITES | 3110 | 4096 |  | 4bpp | `0x0D05B8` |
| `0x3472AC` | `$F4:72AC` | TRIALS_OF_MANA_SPRITES | 3301 | 4096 |  | 4bpp | `0x0D05BB` |
| `0x347F91` | `$F4:7F91` | TRIALS_OF_MANA_SPRITES | 394 | 512 |  | 4bpp | `0x0D05BE` |
| `0x34811B` | `$F4:811B` | TRIALS_OF_MANA_SPRITES | 314 | 512 |  | 4bpp | `0x0D05C1` |
| `0x348255` | `$F4:8255` | TRIALS_OF_MANA_SPRITES | 1153 | 1536 |  | 4bpp | `0x0D05C4` |
| `0x3486D6` | `$F4:86D6` | TRIALS_OF_MANA_SPRITES | 446 | 1024 |  | 4bpp | `0x0D05C7` |
| `0x348894` | `$F4:8894` | TRIALS_OF_MANA_SPRITES | 1824 | 3072 |  | 4bpp | `0x0D05CA` |
| `0x348FB4` | `$F4:8FB4` | TRIALS_OF_MANA_SPRITES | 873 | 1536 |  | 4bpp | `0x0D05CD` |
| `0x34931D` | `$F4:931D` | TRIALS_OF_MANA_SPRITES | 3422 | 4096 |  | 4bpp | `0x0D05D0` |
| `0x34A07B` | `$F4:A07B` | TRIALS_OF_MANA_SPRITES | 738 | 1024 |  | 4bpp | `0x0D05D3` |
| `0x34A35D` | `$F4:A35D` | TRIALS_OF_MANA_SPRITES | 822 | 1024 |  | 4bpp | `0x0D05D6` |
| `0x34A693` | `$F4:A693` | TRIALS_OF_MANA_SPRITES | 3551 | 4096 |  | 4bpp | `0x0D05D9` |
| `0x34B472` | `$F4:B472` | TRIALS_OF_MANA_SPRITES | 347 | 512 |  | 4bpp | `0x0D05DC` |
| `0x34B5CD` | `$F4:B5CD` | TRIALS_OF_MANA_SPRITES | 3469 | 4096 |  | 4bpp | `0x0D05DF` |
| `0x34C35A` | `$F4:C35A` | TRIALS_OF_MANA_SPRITES | 830 | 1024 |  | 4bpp | `0x0D05E2` |
| `0x34C698` | `$F4:C698` | TRIALS_OF_MANA_SPRITES | 984 | 1024 |  | 4bpp | `0x0D05E5` |
| `0x34CA70` | `$F4:CA70` | TRIALS_OF_MANA_SPRITES | 830 | 1024 |  | 4bpp | `0x0D05E8` |
| `0x34CDAE` | `$F4:CDAE` | TRIALS_OF_MANA_SPRITES | 750 | 1024 |  | 4bpp | `0x0D05EB` |
| `0x34D09C` | `$F4:D09C` | TRIALS_OF_MANA_SPRITES | 430 | 512 |  | 4bpp | `0x0D05EE` |
| `0x34D24A` | `$F4:D24A` | TRIALS_OF_MANA_SPRITES | 437 | 512 |  | 4bpp | `0x0D05F1` |
| `0x34D3FF` | `$F4:D3FF` | TRIALS_OF_MANA_SPRITES | 1813 | 2560 |  | 4bpp | `0x0D05F4` |
| `0x34DB14` | `$F4:DB14` | TRIALS_OF_MANA_SPRITES | 414 | 512 |  | 4bpp | `0x0D05F7` |
| `0x34DCB2` | `$F4:DCB2` | TRIALS_OF_MANA_SPRITES | 3116 | 4096 |  | 4bpp | `0x0D05FA` |
| `0x34E8DE` | `$F4:E8DE` | TRIALS_OF_MANA_SPRITES | 2188 | 3072 |  | 4bpp | `0x0D05FD` |
| `0x34F16A` | `$F4:F16A` | TRIALS_OF_MANA_SPRITES | 598 | 1024 |  | 4bpp | `0x0D0600` |
| `0x34F3C0` | `$F4:F3C0` | TRIALS_OF_MANA_SPRITES | 918 | 1024 |  | 4bpp | `0x0D0603` |
| `0x34F756` | `$F4:F756` | TRIALS_OF_MANA_SPRITES | 2022 | 2560 |  | 4bpp | `0x0D0606` |
| `0x34FF3C` | `$F4:FF3C` | TRIALS_OF_MANA_SPRITES | 808 | 1024 |  | 4bpp | `0x0D0609` |
| `0x350264` | `$F5:0264` | TRIALS_OF_MANA_SPRITES | 2661 | 3072 |  | 4bpp | `0x0D060C` |
| `0x350CC9` | `$F5:0CC9` | TRIALS_OF_MANA_SPRITES | 758 | 1024 |  | 4bpp | `0x0D060F` |
| `0x350FBF` | `$F5:0FBF` | TRIALS_OF_MANA_SPRITES | 1559 | 2048 |  | 4bpp | `0x0D0612` |
| `0x3515D6` | `$F5:15D6` | TRIALS_OF_MANA_SPRITES | 1541 | 2048 |  | 4bpp | `0x0D0615` |
| `0x351BDB` | `$F5:1BDB` | TRIALS_OF_MANA_SPRITES | 1483 | 2048 |  | 4bpp | `0x0D0618` |
| `0x3521A6` | `$F5:21A6` | TRIALS_OF_MANA_SPRITES | 1579 | 2048 |  | 4bpp | `0x0D061B` |
| `0x3527D1` | `$F5:27D1` | TRIALS_OF_MANA_SPRITES | 436 | 512 |  | 4bpp | `0x0D061E` |
| `0x352985` | `$F5:2985` | TRIALS_OF_MANA_SPRITES | 1583 | 2048 |  | 4bpp | `0x0D0621` |
| `0x352FB4` | `$F5:2FB4` | TRIALS_OF_MANA_SPRITES | 846 | 1024 |  | 4bpp | `0x0D0624` |
| `0x353302` | `$F5:3302` | TRIALS_OF_MANA_SPRITES | 1666 | 2048 |  | 4bpp | `0x0D0627` |
| `0x353984` | `$F5:3984` | TRIALS_OF_MANA_SPRITES | 427 | 512 |  | 4bpp | `0x0D062A` |
| `0x353B2F` | `$F5:3B2F` | TRIALS_OF_MANA_SPRITES | 420 | 512 |  | 4bpp | `0x0D062D` |
| `0x353CD3` | `$F5:3CD3` | TRIALS_OF_MANA_SPRITES | 1287 | 1536 |  | 4bpp | `0x0D0630` |
| `0x3541DA` | `$F5:41DA` | TRIALS_OF_MANA_SPRITES | 2301 | 2560 |  | 4bpp | `0x0D0633` |
| `0x354AD7` | `$F5:4AD7` | TRIALS_OF_MANA_SPRITES | 3131 | 4096 |  | 4bpp | `0x0D0636` |
| `0x355712` | `$F5:5712` | TRIALS_OF_MANA_SPRITES | 3054 | 4096 |  | 4bpp | `0x0D0639` |
| `0x356300` | `$F5:6300` | TRIALS_OF_MANA_SPRITES | 343 | 512 |  | 4bpp | `0x0D063C` |
| `0x356457` | `$F5:6457` | TRIALS_OF_MANA_SPRITES | 700 | 1024 |  | 4bpp | `0x0D063F` |
| `0x356713` | `$F5:6713` | TRIALS_OF_MANA_SPRITES | 360 | 512 |  | 4bpp | `0x0D0642` |
| `0x35687B` | `$F5:687B` | TRIALS_OF_MANA_SPRITES | 402 | 512 |  | 4bpp | `0x0D0645` |
| `0x356A0D` | `$F5:6A0D` | TRIALS_OF_MANA_SPRITES | 2297 | 3072 |  | 4bpp | `0x0D0648` |
| `0x357306` | `$F5:7306` | TRIALS_OF_MANA_SPRITES | 461 | 512 |  | 4bpp | `0x0D064B` |
| `0x3574D3` | `$F5:74D3` | TRIALS_OF_MANA_SPRITES | 455 | 512 |  | 4bpp | `0x0D064E` |
| `0x35769A` | `$F5:769A` | TRIALS_OF_MANA_SPRITES | 895 | 1024 |  | 4bpp | `0x0D0651` |
| `0x357A19` | `$F5:7A19` | TRIALS_OF_MANA_SPRITES | 1050 | 1024 |  | 4bpp | `0x0D0654` |
| `0x357E33` | `$F5:7E33` | TRIALS_OF_MANA_SPRITES | 1016 | 1024 |  | 4bpp | `0x0D0657` |
| `0x35822B` | `$F5:822B` | TRIALS_OF_MANA_SPRITES | 882 | 1024 |  | 4bpp | `0x0D065A` |
| `0x35859D` | `$F5:859D` | TRIALS_OF_MANA_SPRITES | 459 | 512 |  | 4bpp | `0x0D065D` |
| `0x358768` | `$F5:8768` | TRIALS_OF_MANA_SPRITES | 2763 | 3072 |  | 4bpp | `0x0D0660` |
| `0x359233` | `$F5:9233` | TRIALS_OF_MANA_SPRITES | 2372 | 3072 |  | 4bpp | `0x0D0663` |
| `0x359B77` | `$F5:9B77` | TRIALS_OF_MANA_SPRITES | 809 | 1024 |  | 4bpp | `0x0D0666` |
| `0x359EA0` | `$F5:9EA0` | TRIALS_OF_MANA_SPRITES | 863 | 1024 |  | 4bpp | `0x0D0669` |
| `0x35A1FF` | `$F5:A1FF` | TRIALS_OF_MANA_SPRITES | 838 | 1024 |  | 4bpp | `0x0D066C` |
| `0x35A545` | `$F5:A545` | TRIALS_OF_MANA_SPRITES | 426 | 512 |  | 4bpp | `0x0D066F` |
| `0x35A6EF` | `$F5:A6EF` | TRIALS_OF_MANA_SPRITES | 817 | 1024 |  | 4bpp | `0x0D0672` |
| `0x35AA20` | `$F5:AA20` | TRIALS_OF_MANA_SPRITES | 496 | 512 |  | 4bpp | `0x0D0675` |
| `0x35AC10` | `$F5:AC10` | TRIALS_OF_MANA_SPRITES | 1394 | 1536 |  | 4bpp | `0x0D0678` |
| `0x35B182` | `$F5:B182` | TRIALS_OF_MANA_SPRITES | 414 | 512 |  | 4bpp | `0x0D067B` |
| `0x35B320` | `$F5:B320` | TRIALS_OF_MANA_SPRITES | 447 | 512 |  | 4bpp | `0x0D067E` |
| `0x35B4DF` | `$F5:B4DF` | TRIALS_OF_MANA_SPRITES | 676 | 1024 |  | 4bpp | `0x0D0681` |
| `0x35B783` | `$F5:B783` | TRIALS_OF_MANA_SPRITES | 1006 | 1024 |  | 4bpp | `0x0D0684` |
| `0x35BB71` | `$F5:BB71` | TRIALS_OF_MANA_SPRITES | 3707 | 4096 |  | 4bpp | `0x0D0687` |
| `0x35C9EC` | `$F5:C9EC` | TRIALS_OF_MANA_SPRITES | 3638 | 4096 |  | 4bpp | `0x0D068A` |
| `0x35D822` | `$F5:D822` | TRIALS_OF_MANA_SPRITES | 582 | 1024 |  | 4bpp | `0x0D068D` |
| `0x35DA68` | `$F5:DA68` | TRIALS_OF_MANA_SPRITES | 315 | 512 |  | 4bpp | `0x0D0690` |
| `0x35DBA3` | `$F5:DBA3` | TRIALS_OF_MANA_SPRITES | 271 | 512 |  | 4bpp | `0x0D0693` |
| `0x35DCB2` | `$F5:DCB2` | TRIALS_OF_MANA_SPRITES | 706 | 1024 |  | 4bpp | `0x0D0696` |
| `0x35DF74` | `$F5:DF74` | TRIALS_OF_MANA_SPRITES | 3336 | 4096 |  | 4bpp | `0x0D0699` |
| `0x35EC7C` | `$F5:EC7C` | TRIALS_OF_MANA_SPRITES | 3427 | 4096 |  | 4bpp | `0x0D069C` |
| `0x35F9DF` | `$F5:F9DF` | TRIALS_OF_MANA_SPRITES | 2877 | 3072 |  | 4bpp | `0x0D069F` |
| `0x36051C` | `$F6:051C` | TRIALS_OF_MANA_SPRITES | 3975 | 4096 |  | 4bpp | `0x0D06A2` |
| `0x3614A3` | `$F6:14A3` | TRIALS_OF_MANA_SPRITES | 3379 | 4096 |  | 4bpp | `0x0D06A5` |
| `0x3621D6` | `$F6:21D6` | TRIALS_OF_MANA_SPRITES | 3050 | 4096 |  | 4bpp | `0x0D06A8` |
| `0x362DC0` | `$F6:2DC0` | TRIALS_OF_MANA_SPRITES | 2134 | 2560 |  | 4bpp | `0x0D06AB` |
| `0x363616` | `$F6:3616` | TRIALS_OF_MANA_SPRITES | 214 | 512 |  | 4bpp | `0x0D06AE` |
| `0x3636EC` | `$F6:36EC` | TRIALS_OF_MANA_SPRITES | 912 | 1024 |  | 4bpp | `0x0D06B1` |
| `0x363A7C` | `$F6:3A7C` | TRIALS_OF_MANA_SPRITES | 2590 | 3584 |  | 4bpp | `0x0D06B4` |
| `0x36449A` | `$F6:449A` | TRIALS_OF_MANA_SPRITES | 3381 | 4096 |  | 4bpp | `0x0D06B7` |
| `0x3651CF` | `$F6:51CF` | TRIALS_OF_MANA_SPRITES | 3130 | 4096 |  | 4bpp | `0x0D06BA` |
| `0x365E09` | `$F6:5E09` | TRIALS_OF_MANA_SPRITES | 2940 | 4096 |  | 4bpp | `0x0D06BD` |
| `0x366985` | `$F6:6985` | TRIALS_OF_MANA_SPRITES | 3157 | 4096 |  | 4bpp | `0x0D06C0` |
| `0x3675DA` | `$F6:75DA` | TRIALS_OF_MANA_SPRITES | 848 | 1024 |  | 4bpp | `0x0D06C3` |
| `0x36792A` | `$F6:792A` | TRIALS_OF_MANA_SPRITES | 1410 | 1536 |  | 4bpp | `0x0D06C6` |
| `0x367EAC` | `$F6:7EAC` | TRIALS_OF_MANA_SPRITES | 953 | 1536 |  | 4bpp | `0x0D06C9` |
| `0x368265` | `$F6:8265` | TRIALS_OF_MANA_SPRITES | 918 | 1536 |  | 4bpp | `0x0D06CC` |
| `0x3685FB` | `$F6:85FB` | TRIALS_OF_MANA_SPRITES | 279 | 512 |  | 4bpp | `0x0D06CF` |
| `0x368712` | `$F6:8712` | TRIALS_OF_MANA_SPRITES | 835 | 1024 |  | 4bpp | `0x0D06D2` |
| `0x368A55` | `$F6:8A55` | TRIALS_OF_MANA_SPRITES | 1648 | 2048 |  | 4bpp | `0x0D06D5` |
| `0x3690C5` | `$F6:90C5` | TRIALS_OF_MANA_SPRITES | 1203 | 1536 |  | 4bpp | `0x0D06D8` |
| `0x378066` | `$F7:8066` | TRIALS_OF_MANA_CHAIN | 3779 | 5024 |  | 4bpp |  |
| `0x378F29` | `$F7:8F29` | TRIALS_OF_MANA_CHAIN | 1316 | 1616 |  |  |  |
| `0x37944D` | `$F7:944D` | TRIALS_OF_MANA_CHAIN | 1237 | 2048 |  |  |  |
| `0x379922` | `$F7:9922` | TRIALS_OF_MANA_CHAIN | 123 | 192 |  |  |  |
| `0x37999D` | `$F7:999D` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x3799C0` | `$F7:99C0` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x3799E3` | `$F7:99E3` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x379A06` | `$F7:9A06` | TRIALS_OF_MANA_CHAIN | 1071 | 1472 |  |  |  |
| `0x379E35` | `$F7:9E35` | TRIALS_OF_MANA_CHAIN | 626 | 1120 |  |  |  |
| `0x37A0A7` | `$F7:A0A7` | TRIALS_OF_MANA_CHAIN | 153 | 336 |  |  |  |
| `0x37A140` | `$F7:A140` | TRIALS_OF_MANA_CHAIN | 1199 | 1456 |  |  |  |
| `0x37A5EF` | `$F7:A5EF` | TRIALS_OF_MANA_CHAIN | 416 | 672 |  |  |  |
| `0x37A78F` | `$F7:A78F` | TRIALS_OF_MANA_CHAIN | 135 | 160 |  |  |  |
| `0x37A816` | `$F7:A816` | TRIALS_OF_MANA_CHAIN | 208 | 256 |  |  |  |
| `0x37A8E6` | `$F7:A8E6` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x37A909` | `$F7:A909` | TRIALS_OF_MANA_CHAIN | 441 | 752 |  |  |  |
| `0x37AAC2` | `$F7:AAC2` | TRIALS_OF_MANA_CHAIN | 518 | 752 |  |  |  |
| `0x37ACC8` | `$F7:ACC8` | TRIALS_OF_MANA_CHAIN | 365 | 816 |  |  |  |
| `0x37AE35` | `$F7:AE35` | TRIALS_OF_MANA_CHAIN | 195 | 304 |  |  |  |
| `0x37AEF8` | `$F7:AEF8` | TRIALS_OF_MANA_CHAIN | 704 | 1232 |  | 4bpp |  |
| `0x37B1B8` | `$F7:B1B8` | TRIALS_OF_MANA_CHAIN | 647 | 800 |  |  |  |
| `0x37B43F` | `$F7:B43F` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x37B462` | `$F7:B462` | TRIALS_OF_MANA_CHAIN | 112 | 128 |  |  |  |
| `0x37B4D2` | `$F7:B4D2` | TRIALS_OF_MANA_CHAIN | 1778 | 2048 |  |  |  |
| `0x37BBC4` | `$F7:BBC4` | TRIALS_OF_MANA_CHAIN | 331 | 400 |  |  |  |
| `0x37BD0F` | `$F7:BD0F` | TRIALS_OF_MANA_CHAIN | 414 | 480 |  |  |  |
| `0x37BEAD` | `$F7:BEAD` | TRIALS_OF_MANA_CHAIN | 351 | 704 |  |  |  |
| `0x37C00C` | `$F7:C00C` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x37C02F` | `$F7:C02F` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x37C052` | `$F7:C052` | TRIALS_OF_MANA_CHAIN | 35 | 64 |  |  |  |
| `0x37C075` | `$F7:C075` | TRIALS_OF_MANA_CHAIN | 1726 | 1904 |  |  |  |
| `0x37C733` | `$F7:C733` | TRIALS_OF_MANA_CHAIN | 301 | 288 |  |  |  |
| `0x37C860` | `$F7:C860` | TRIALS_OF_MANA_CHAIN | 25 | 32 |  |  |  |
| `0x37C879` | `$F7:C879` | TRIALS_OF_MANA_CHAIN | 2014 | 2256 |  |  |  |
| `0x37D100` | `$F7:D100` | TRIALS_OF_MANA_CHAIN | 291 | 256 |  |  |  |
| `0x37D2CC` | `$F7:D2CC` | TRIALS_OF_MANA_CHAIN | 516 | 2048 |  |  |  |
| `0x37D4D0` | `$F7:D4D0` | TRIALS_OF_MANA_CHAIN | 252 | 2048 |  |  |  |
| `0x37D5CC` | `$F7:D5CC` | TRIALS_OF_MANA_CHAIN | 678 | 2048 |  |  |  |
| `0x37D872` | `$F7:D872` | TRIALS_OF_MANA_CHAIN | 404 | 2048 |  |  |  |
| `0x37DA06` | `$F7:DA06` | TRIALS_OF_MANA_CHAIN | 581 | 2048 |  |  |  |
| `0x37DC4B` | `$F7:DC4B` | TRIALS_OF_MANA_CHAIN | 407 | 2048 |  |  |  |
| `0x37DDE2` | `$F7:DDE2` | TRIALS_OF_MANA_CHAIN | 366 | 2048 |  |  |  |
| `0x37DF50` | `$F7:DF50` | TRIALS_OF_MANA_CHAIN | 344 | 2048 |  |  |  |
| `0x37E0A8` | `$F7:E0A8` | TRIALS_OF_MANA_CHAIN | 353 | 2048 |  |  |  |
| `0x37E209` | `$F7:E209` | TRIALS_OF_MANA_CHAIN | 145 | 2048 |  |  |  |
| `0x37E49C` | `$F7:E49C` | TRIALS_OF_MANA_CHAIN | 627 | 2048 |  |  |  |
| `0x37E70F` | `$F7:E70F` | TRIALS_OF_MANA_CHAIN | 347 | 2048 |  |  |  |
| `0x37FC90` | `$F7:FC90` | TRIALS_OF_MANA_PIECE | 349 | 866 |  |  | `0x0B446C` |
| `0x37FDED` | `$F7:FDED` | TRIALS_OF_MANA_PIECE | 195 | 866 |  |  | `0x0B447C` |
| `0x37FEB0` | `$F7:FEB0` | TRIALS_OF_MANA_PIECE | 195 | 506 |  |  |  |
| `0x37FF73` | `$F7:FF73` | TRIALS_OF_MANA_PIECE | 136 | 506 |  |  |  |
| `0x3C0000` | `$FC:0000` | TRIALS_OF_MANA_PIECE | 168 | 674 |  |  | `0x0B3154` |
| `0x3C00A8` | `$FC:00A8` | TRIALS_OF_MANA_PIECE | 291 | 674 |  |  | `0x0B3158` |
| `0x3C01CB` | `$FC:01CB` | TRIALS_OF_MANA_PIECE | 214 | 674 |  |  | `0x0B315C` |
| `0x3C02A1` | `$FC:02A1` | TRIALS_OF_MANA_PIECE | 264 | 674 |  |  | `0x0B3160` |
| `0x3C04A5` | `$FC:04A5` | TRIALS_OF_MANA_PIECE | 114 | 674 |  |  | `0x0B3180` |
| `0x3C0517` | `$FC:0517` | TRIALS_OF_MANA_PIECE | 303 | 674 |  |  | `0x0B3184` |
| `0x3C0646` | `$FC:0646` | TRIALS_OF_MANA_PIECE | 174 | 674 |  |  | `0x0B3188` |
| `0x3C06F4` | `$FC:06F4` | TRIALS_OF_MANA_PIECE | 280 | 674 |  |  |  |
| `0x3C080C` | `$FC:080C` | TRIALS_OF_MANA_PIECE | 194 | 674 |  |  |  |
| `0x3C08CE` | `$FC:08CE` | TRIALS_OF_MANA_PIECE | 296 | 674 |  |  |  |
| `0x3C09F6` | `$FC:09F6` | TRIALS_OF_MANA_PIECE | 313 | 674 |  |  |  |
| `0x3C0B2F` | `$FC:0B2F` | TRIALS_OF_MANA_PIECE | 139 | 450 |  |  | `0x0B3200` |
| `0x3C0BBA` | `$FC:0BBA` | TRIALS_OF_MANA_PIECE | 172 | 450 |  |  | `0x0B3204` |
| `0x3C0C66` | `$FC:0C66` | TRIALS_OF_MANA_PIECE | 170 | 1014 |  |  | `0x0B3208` |
| `0x3C0D10` | `$FC:0D10` | TRIALS_OF_MANA_PIECE | 455 | 1014 |  |  | `0x0B320C` |
| `0x3C0FE9` | `$FC:0FE9` | TRIALS_OF_MANA_PIECE | 59 | 898 |  |  | `0x0B3B9C` |
| `0x3C1024` | `$FC:1024` | TRIALS_OF_MANA_PIECE | 354 | 770 |  |  |  |
| `0x3C1186` | `$FC:1186` | TRIALS_OF_MANA_PIECE | 79 | 450 |  |  |  |
| `0x3C11D5` | `$FC:11D5` | TRIALS_OF_MANA_PIECE | 172 | 610 |  |  |  |
| `0x3C1281` | `$FC:1281` | TRIALS_OF_MANA_PIECE | 242 | 610 |  |  |  |
| `0x3C1373` | `$FC:1373` | TRIALS_OF_MANA_PIECE | 171 | 674 |  |  |  |
| `0x3C141E` | `$FC:141E` | TRIALS_OF_MANA_PIECE | 329 | 674 |  |  |  |
| `0x3C1567` | `$FC:1567` | TRIALS_OF_MANA_PIECE | 232 | 1026 |  |  |  |
| `0x3C164F` | `$FC:164F` | TRIALS_OF_MANA_PIECE | 436 | 1026 |  |  |  |
| `0x3C1803` | `$FC:1803` | TRIALS_OF_MANA_PIECE | 423 | 1010 |  |  |  |
| `0x3C19AA` | `$FC:19AA` | TRIALS_OF_MANA_PIECE | 66 | 674 |  |  |  |
| `0x3C19EC` | `$FC:19EC` | TRIALS_OF_MANA_PIECE | 245 | 674 |  |  |  |
| `0x3C1AE1` | `$FC:1AE1` | TRIALS_OF_MANA_PIECE | 262 | 674 |  |  |  |
| `0x3C1BE7` | `$FC:1BE7` | TRIALS_OF_MANA_PIECE | 130 | 514 |  |  | `0x0B3534` |
| `0x3C1C69` | `$FC:1C69` | TRIALS_OF_MANA_PIECE | 141 | 514 |  |  | `0x0B3538` |
| `0x3C1CF6` | `$FC:1CF6` | TRIALS_OF_MANA_PIECE | 586 | 2582 |  |  | `0x0B2E7E` |
| `0x3C1F40` | `$FC:1F40` | TRIALS_OF_MANA_PIECE | 474 | 2032 |  |  | `0x0B2E9E` |
| `0x3C211A` | `$FC:211A` | TRIALS_OF_MANA_PIECE | 540 | 4098 |  |  | `0x0B2EE4` |
| `0x3C2336` | `$FC:2336` | TRIALS_OF_MANA_PIECE | 186 | 2050 |  |  |  |
| `0x3C23F0` | `$FC:23F0` | TRIALS_OF_MANA_PIECE | 338 | 2082 |  |  | `0x0B2EB2` |
| `0x3C2542` | `$FC:2542` | TRIALS_OF_MANA_PIECE | 194 | 2082 |  |  | `0x0B2EBC` |
| `0x3C2604` | `$FC:2604` | TRIALS_OF_MANA_PIECE | 266 | 770 |  |  |  |
| `0x3C270E` | `$FC:270E` | TRIALS_OF_MANA_PIECE | 291 | 770 |  |  |  |
| `0x3C2831` | `$FC:2831` | TRIALS_OF_MANA_PIECE | 263 | 770 |  |  | `0x0B3C58`, `0x0B3CE4` |
| `0x3C2938` | `$FC:2938` | TRIALS_OF_MANA_PIECE | 111 | 450 |  |  | `0x0B3C0C` |
| `0x3C29A7` | `$FC:29A7` | TRIALS_OF_MANA_PIECE | 147 | 450 |  |  | `0x0B3C10` |
| `0x3C2A3A` | `$FC:2A3A` | TRIALS_OF_MANA_PIECE | 517 | 1346 |  |  | `0x0B3C14` |
| `0x3C2C3F` | `$FC:2C3F` | TRIALS_OF_MANA_PIECE | 415 | 1026 |  |  | `0x0B3C18`, `0x0B3CA6` |
| `0x3C2DDE` | `$FC:2DDE` | TRIALS_OF_MANA_PIECE | 205 | 514 |  |  | `0x0B3C1C`, `0x0B3CC4` +1 |
| `0x3C2EAB` | `$FC:2EAB` | TRIALS_OF_MANA_PIECE | 238 | 514 |  |  | `0x0B3C20`, `0x0B3C28` +2 |
| `0x3C2F99` | `$FC:2F99` | TRIALS_OF_MANA_PIECE | 99 | 514 |  |  | `0x0B3C24` |
| `0x3C2FFC` | `$FC:2FFC` | TRIALS_OF_MANA_PIECE | 221 | 770 |  |  | `0x0B3C38` |
| `0x3C30D9` | `$FC:30D9` | TRIALS_OF_MANA_PIECE | 252 | 770 |  |  | `0x0B3C3C` |
| `0x3C31D5` | `$FC:31D5` | TRIALS_OF_MANA_PIECE | 172 | 514 |  |  | `0x0B3C40` |
| `0x3C3281` | `$FC:3281` | TRIALS_OF_MANA_PIECE | 235 | 770 |  |  | `0x0B3C54` |
| `0x3C336C` | `$FC:336C` | TRIALS_OF_MANA_PIECE | 436 | 1026 |  |  | `0x0B3CE0` |
| `0x3C3520` | `$FC:3520` | TRIALS_OF_MANA_PIECE | 261 | 802 |  |  | `0x0B3C8E` |
| `0x3C3625` | `$FC:3625` | TRIALS_OF_MANA_PIECE | 233 | 642 |  |  | `0x0B3C66`, `0x0B3C6E` |
| `0x3C370E` | `$FC:370E` | TRIALS_OF_MANA_PIECE | 238 | 962 |  |  | `0x0B3CE8`, `0x0B3C86` |
| `0x3C37FC` | `$FC:37FC` | TRIALS_OF_MANA_PIECE | 165 | 514 |  |  | `0x0B3CD8` |
| `0x3C38A1` | `$FC:38A1` | TRIALS_OF_MANA_PIECE | 173 | 514 |  |  | `0x0B3CDC` |
| `0x3C394E` | `$FC:394E` | TRIALS_OF_MANA_PIECE | 258 | 514 |  |  | `0x0B3D02` |
| `0x3C3A50` | `$FC:3A50` | TRIALS_OF_MANA_PIECE | 750 | 2050 |  |  | `0x0B3CF6` |
| `0x3C3D3E` | `$FC:3D3E` | TRIALS_OF_MANA_PIECE | 661 | 1538 |  |  | `0x0B3CFA` |
| `0x3C3FD3` | `$FC:3FD3` | TRIALS_OF_MANA_PIECE | 348 | 1154 |  |  |  |
| `0x3C412F` | `$FC:412F` | TRIALS_OF_MANA_PIECE | 312 | 1154 |  |  |  |
| `0x3C4267` | `$FC:4267` | TRIALS_OF_MANA_PIECE | 545 | 1666 |  |  |  |
| `0x3C4488` | `$FC:4488` | TRIALS_OF_MANA_PIECE | 637 | 1666 |  |  |  |
| `0x3C4705` | `$FC:4705` | TRIALS_OF_MANA_PIECE | 337 | 1042 |  |  |  |
| `0x3C4856` | `$FC:4856` | TRIALS_OF_MANA_PIECE | 344 | 1042 |  |  |  |
| `0x3C49AE` | `$FC:49AE` | TRIALS_OF_MANA_PIECE | 139 | 450 |  |  | `0x0B38A0` |
| `0x3C4A39` | `$FC:4A39` | TRIALS_OF_MANA_PIECE | 108 | 450 |  |  | `0x0B38B0` |
| `0x3C4AA5` | `$FC:4AA5` | TRIALS_OF_MANA_PIECE | 454 | 1382 |  |  | `0x0B38D8` |
| `0x3C4C6B` | `$FC:4C6B` | TRIALS_OF_MANA_PIECE | 359 | 1382 |  |  | `0x0B38DC` |
| `0x3C4DD2` | `$FC:4DD2` | TRIALS_OF_MANA_PIECE | 255 | 706 |  |  | `0x0B38C8` |
| `0x3C4ED1` | `$FC:4ED1` | TRIALS_OF_MANA_PIECE | 230 | 706 |  |  | `0x0B38CC` |
| `0x3C4FB7` | `$FC:4FB7` | TRIALS_OF_MANA_PIECE | 226 | 642 |  |  | `0x0B38D0` |
| `0x3C5099` | `$FC:5099` | TRIALS_OF_MANA_PIECE | 193 | 642 |  |  | `0x0B38D4` |
| `0x3C515A` | `$FC:515A` | TRIALS_OF_MANA_PIECE | 97 | 450 |  |  | `0x0B38C0` |
| `0x3C51BB` | `$FC:51BB` | TRIALS_OF_MANA_PIECE | 118 | 450 |  |  | `0x0B38C4` |
| `0x3C5231` | `$FC:5231` | TRIALS_OF_MANA_PIECE | 470 | 1122 |  |  | `0x0B35BC` |
| `0x3C5407` | `$FC:5407` | TRIALS_OF_MANA_PIECE | 452 | 1122 |  |  | `0x0B35C0` |
| `0x3C55CB` | `$FC:55CB` | TRIALS_OF_MANA_PIECE | 289 | 674 |  |  | `0x0B35C4` |
| `0x3C56EC` | `$FC:56EC` | TRIALS_OF_MANA_PIECE | 253 | 674 |  |  | `0x0B35C8` |
| `0x3C57E9` | `$FC:57E9` | TRIALS_OF_MANA_PIECE | 292 | 642 |  |  | `0x0B35CC` |
| `0x3C590D` | `$FC:590D` | TRIALS_OF_MANA_PIECE | 283 | 642 |  |  | `0x0B35D0` |
| `0x3C5A28` | `$FC:5A28` | TRIALS_OF_MANA_PIECE | 190 | 450 |  |  | `0x0B35D4` |
| `0x3C5AE6` | `$FC:5AE6` | TRIALS_OF_MANA_PIECE | 181 | 450 |  |  | `0x0B35D8` |
| `0x3C5B9B` | `$FC:5B9B` | TRIALS_OF_MANA_PIECE | 337 | 786 |  |  | `0x0B35DC` |
| `0x3C5CEC` | `$FC:5CEC` | TRIALS_OF_MANA_PIECE | 342 | 786 |  |  | `0x0B35E6` |
| `0x3C5E42` | `$FC:5E42` | TRIALS_OF_MANA_PIECE | 411 | 962 |  |  | `0x0B35F0` |
| `0x3C5FDD` | `$FC:5FDD` | TRIALS_OF_MANA_PIECE | 380 | 962 |  |  |  |
| `0x3C6159` | `$FC:6159` | TRIALS_OF_MANA_PIECE | 278 | 898 |  |  |  |
| `0x3C626F` | `$FC:626F` | TRIALS_OF_MANA_PIECE | 424 | 898 |  |  |  |
| `0x3C6417` | `$FC:6417` | TRIALS_OF_MANA_PIECE | 463 | 962 |  |  | `0x0B3618` |
| `0x3C65E6` | `$FC:65E6` | TRIALS_OF_MANA_PIECE | 365 | 962 |  |  | `0x0B3622` |
| `0x3C6753` | `$FC:6753` | TRIALS_OF_MANA_PIECE | 149 | 450 |  |  | `0x0B362C`, `0x0B3640` +3 |
| `0x3C67E8` | `$FC:67E8` | TRIALS_OF_MANA_PIECE | 145 | 450 |  |  | `0x0B3636`, `0x0B364A` +3 |
| `0x3C6879` | `$FC:6879` | TRIALS_OF_MANA_PIECE | 265 | 674 |  |  | `0x0B3E32` |
| `0x3C6982` | `$FC:6982` | TRIALS_OF_MANA_PIECE | 243 | 674 |  |  | `0x0B3E36` |
| `0x3C6A75` | `$FC:6A75` | TRIALS_OF_MANA_PIECE | 173 | 450 |  |  | `0x0B3E42` |
| `0x3C6B22` | `$FC:6B22` | TRIALS_OF_MANA_PIECE | 179 | 450 |  |  | `0x0B3E46` |
| `0x3C6BD5` | `$FC:6BD5` | TRIALS_OF_MANA_PIECE | 108 | 450 |  |  | `0x0B3E4A` |
| `0x3C6C41` | `$FC:6C41` | TRIALS_OF_MANA_PIECE | 195 | 450 |  |  | `0x0B3E4E` |
| `0x3C6D04` | `$FC:6D04` | TRIALS_OF_MANA_PIECE | 201 | 674 |  |  | `0x0B3E52` |
| `0x3C6DCD` | `$FC:6DCD` | TRIALS_OF_MANA_PIECE | 254 | 674 |  |  | `0x0B3E56` |
| `0x3C6ECB` | `$FC:6ECB` | TRIALS_OF_MANA_PIECE | 133 | 450 |  |  | `0x0B3E5A` |
| `0x3C6F50` | `$FC:6F50` | TRIALS_OF_MANA_PIECE | 244 | 450 |  |  | `0x0B3E5E` |
| `0x3C7044` | `$FC:7044` | TRIALS_OF_MANA_PIECE | 103 | 450 |  |  | `0x0B3E62` |
| `0x3C70AB` | `$FC:70AB` | TRIALS_OF_MANA_PIECE | 192 | 450 |  |  | `0x0B3E66` |
| `0x3C716B` | `$FC:716B` | TRIALS_OF_MANA_PIECE | 123 | 450 |  |  | `0x0B3E6A` |
| `0x3C71E6` | `$FC:71E6` | TRIALS_OF_MANA_PIECE | 196 | 450 |  |  | `0x0B3E6E` |
| `0x3C72AA` | `$FC:72AA` | TRIALS_OF_MANA_PIECE | 218 | 674 |  |  | `0x0B3E72` |
| `0x3C7384` | `$FC:7384` | TRIALS_OF_MANA_PIECE | 280 | 674 |  |  | `0x0B3E76` |
| `0x3C749C` | `$FC:749C` | TRIALS_OF_MANA_PIECE | 321 | 706 |  |  | `0x0B3E8E` |
| `0x3C75DD` | `$FC:75DD` | TRIALS_OF_MANA_PIECE | 47 | 706 |  |  | `0x0B3E92` |
| `0x3C760C` | `$FC:760C` | TRIALS_OF_MANA_PIECE | 906 | 4610 |  |  | `0x0B296A`, `0x0B3926` +5 |
| `0x3C7996` | `$FC:7996` | TRIALS_OF_MANA_PIECE | 1020 | 2594 |  |  | `0x0B3544` |
| `0x3C7D92` | `$FC:7D92` | TRIALS_OF_MANA_PIECE | 1093 | 2594 |  |  |  |
| `0x3C81D7` | `$FC:81D7` | TRIALS_OF_MANA_PIECE | 309 | 642 |  |  |  |
| `0x3C830C` | `$FC:830C` | TRIALS_OF_MANA_PIECE | 417 | 1346 |  |  | `0x0B4974` |
| `0x3C84AD` | `$FC:84AD` | TRIALS_OF_MANA_PIECE | 1009 | 2690 |  |  | `0x0B497C` |
| `0x3C889E` | `$FC:889E` | TRIALS_OF_MANA_PIECE | 206 | 674 |  |  | `0x0B4984` |
| `0x3C896C` | `$FC:896C` | TRIALS_OF_MANA_PIECE | 278 | 674 |  |  | `0x0B4988` |
| `0x3C8A82` | `$FC:8A82` | TRIALS_OF_MANA_PIECE | 266 | 1010 |  |  | `0x0B49A8` |
| `0x3C8B8C` | `$FC:8B8C` | TRIALS_OF_MANA_PIECE | 209 | 1010 |  |  | `0x0B49B2` |
| `0x3C8C5D` | `$FC:8C5D` | TRIALS_OF_MANA_PIECE | 300 | 1094 |  |  | `0x0B4666` |
| `0x3C8D89` | `$FC:8D89` | TRIALS_OF_MANA_PIECE | 309 | 1094 |  |  | `0x0B466A` |
| `0x3C8EBE` | `$FC:8EBE` | TRIALS_OF_MANA_PIECE | 357 | 1152 |  |  | `0x0B466E` |
| `0x3C9023` | `$FC:9023` | TRIALS_OF_MANA_PIECE | 271 | 1010 |  |  | `0x0B46E8` |
| `0x3C9132` | `$FC:9132` | TRIALS_OF_MANA_PIECE | 432 | 1010 |  |  | `0x0B46F8` |
| `0x3C92E2` | `$FC:92E2` | TRIALS_OF_MANA_PIECE | 1093 | 3266 |  |  | `0x0B4708` |
| `0x3C9727` | `$FC:9727` | TRIALS_OF_MANA_PIECE | 1549 | 3266 |  |  | `0x0B470C` |
| `0x3C9D34` | `$FC:9D34` | TRIALS_OF_MANA_PIECE | 217 | 674 |  |  | `0x0B4710` |
| `0x3C9E0D` | `$FC:9E0D` | TRIALS_OF_MANA_PIECE | 223 | 898 |  |  | `0x0B471E` |
| `0x3C9EEC` | `$FC:9EEC` | TRIALS_OF_MANA_PIECE | 386 | 898 |  |  | `0x0B4722` |
| `0x3CA06E` | `$FC:A06E` | TRIALS_OF_MANA_PIECE | 165 | 450 |  |  | `0x0B4726` |
| `0x3CA113` | `$FC:A113` | TRIALS_OF_MANA_PIECE | 217 | 450 |  |  | `0x0B472A` |
| `0x3CA1EC` | `$FC:A1EC` | TRIALS_OF_MANA_PIECE | 461 | 1346 |  |  | `0x0B472E` |
| `0x3CA3B9` | `$FC:A3B9` | TRIALS_OF_MANA_PIECE | 631 | 1794 |  |  | `0x0B4736` |
| `0x3CA630` | `$FC:A630` | TRIALS_OF_MANA_PIECE | 836 | 1794 |  |  | `0x0B473A` |
| `0x3CA974` | `$FC:A974` | TRIALS_OF_MANA_PIECE | 221 | 674 |  |  | `0x0B473E` |
| `0x3CAA51` | `$FC:AA51` | TRIALS_OF_MANA_PIECE | 311 | 674 |  |  | `0x0B4742` |
| `0x3CAB88` | `$FC:AB88` | TRIALS_OF_MANA_PIECE | 140 | 506 |  |  |  |
| `0x3CAC14` | `$FC:AC14` | TRIALS_OF_MANA_PIECE | 174 | 450 |  |  |  |
| `0x3CACC2` | `$FC:ACC2` | TRIALS_OF_MANA_PIECE | 90 | 450 |  |  |  |
| `0x3CAD1C` | `$FC:AD1C` | TRIALS_OF_MANA_PIECE | 169 | 450 |  |  | `0x0B3EB2` |
| `0x3CADC5` | `$FC:ADC5` | TRIALS_OF_MANA_PIECE | 195 | 450 |  |  | `0x0B3EB6` |
| `0x3CAE88` | `$FC:AE88` | TRIALS_OF_MANA_PIECE | 178 | 450 |  |  |  |
| `0x3E006A` | `$FE:006A` | TRIALS_OF_MANA_CHAIN | 167 | 2048 |  |  |  |
| `0x3E0111` | `$FE:0111` | TRIALS_OF_MANA_CHAIN | 269 | 2048 |  |  |  |
| `0x3E021E` | `$FE:021E` | TRIALS_OF_MANA_CHAIN | 399 | 2048 |  |  |  |
| `0x3E03AD` | `$FE:03AD` | TRIALS_OF_MANA_CHAIN | 570 | 2048 |  |  |  |
| `0x3E05E7` | `$FE:05E7` | TRIALS_OF_MANA_CHAIN | 608 | 2048 |  |  |  |
| `0x3E0847` | `$FE:0847` | TRIALS_OF_MANA_CHAIN | 591 | 2048 |  |  |  |
| `0x3E0A96` | `$FE:0A96` | TRIALS_OF_MANA_CHAIN | 590 | 2048 |  |  |  |
| `0x3E0CE4` | `$FE:0CE4` | TRIALS_OF_MANA_CHAIN | 526 | 2048 |  |  |  |
| `0x3E0EF2` | `$FE:0EF2` | TRIALS_OF_MANA_CHAIN | 369 | 2048 |  |  |  |
| `0x3E1063` | `$FE:1063` | TRIALS_OF_MANA_CHAIN | 179 | 2048 |  |  |  |
| `0x3E1119` | `$FE:1119` | TRIALS_OF_MANA_CHAIN | 1778 | 2048 |  |  |  |
| `0x3E180F` | `$FE:180F` | TRIALS_OF_MANA_CHAIN | 367 | 2048 |  |  |  |
| `0x3E1981` | `$FE:1981` | TRIALS_OF_MANA_CHAIN | 2137 | 2720 |  |  |  |
| `0x3E21EE` | `$FE:21EE` | TRIALS_OF_MANA_CHAIN | 145 | 2048 |  |  |  |
| `0x3E227F` | `$FE:227F` | TRIALS_OF_MANA_CHAIN | 788 | 2048 |  |  |  |
| `0x3E2593` | `$FE:2593` | TRIALS_OF_MANA_CHAIN | 791 | 2048 |  |  |  |
| `0x3E28AA` | `$FE:28AA` | TRIALS_OF_MANA_CHAIN | 616 | 2048 |  |  |  |
| `0x3E2B12` | `$FE:2B12` | TRIALS_OF_MANA_CHAIN | 602 | 2048 |  |  |  |
| `0x3E934D` | `$FE:934D` | TRIALS_OF_MANA_LZSS | 2323 | 3328 | 2323 |  |  |
| `0x3E9C60` | `$FE:9C60` | TRIALS_OF_MANA_LZSS | 859 | 1984 | 859 |  |  |
| `0x3E9FBB` | `$FE:9FBB` | TRIALS_OF_MANA_LZSS | 78 | 216 | 78 |  |  |
| `0x3EA009` | `$FE:A009` | TRIALS_OF_MANA_LZSS | 1771 | 3888 | 1771 |  |  |
| `0x3EA6F4` | `$FE:A6F4` | TRIALS_OF_MANA_LZSS | 4840 | 8192 | 4840 | 4bpp |  |
| `0x3EB9DC` | `$FE:B9DC` | TRIALS_OF_MANA_LZSS | 1213 | 3840 | 1213 | 4bpp |  |
| `0x3EBE99` | `$FE:BE99` | TRIALS_OF_MANA_LZSS | 49 | 80 | 49 |  |  |
| `0x3EBECA` | `$FE:BECA` | TRIALS_OF_MANA_LZSS | 271 | 2048 | 271 |  |  |
| `0x3EBFD9` | `$FE:BFD9` | TRIALS_OF_MANA_LZSS | 2617 | 8192 | 2617 |  |  |
| `0x3ECA12` | `$FE:CA12` | TRIALS_OF_MANA_LZSS | 6339 | 6982 | 6339 | 4bpp |  |
| `0x3EE2D5` | `$FE:E2D5` | TRIALS_OF_MANA_LZSS | 832 | 4097 | 832 |  |  |
| `0x3EE615` | `$FE:E615` | TRIALS_OF_MANA_LZSS | 2115 | 2720 | 2115 |  |  |
| `0x3EEE58` | `$FE:EE58` | TRIALS_OF_MANA_LZSS | 3083 | 8192 | 3083 |  |  |
| `0x3EFA63` | `$FE:FA63` | TRIALS_OF_MANA_LZSS | 4026 | 4096 | 4026 | 4bpp |  |
| `0x3F0A1D` | `$FF:0A1D` | TRIALS_OF_MANA_LZSS | 504 | 2048 | 504 |  |  |
| `0x3F0C15` | `$FF:0C15` | TRIALS_OF_MANA_LZSS | 655 | 1792 | 655 | 4bpp |  |
| `0x3F0EA4` | `$FF:0EA4` | TRIALS_OF_MANA_LZSS | 672 | 2048 | 672 | 4bpp |  |
| `0x3F1144` | `$FF:1144` | TRIALS_OF_MANA_LZSS | 776 | 1024 | 776 | 4bpp |  |
| `0x3F144C` | `$FF:144C` | TRIALS_OF_MANA_LZSS | 746 | 4096 | 746 |  |  |
| `0x3F1736` | `$FF:1736` | TRIALS_OF_MANA_LZSS | 8610 | 10752 | 8610 | 4bpp |  |
| `0x3F38D8` | `$FF:38D8` | TRIALS_OF_MANA_LZSS | 920 | 1280 | 920 |  |  |
| `0x3F3C70` | `$FF:3C70` | TRIALS_OF_MANA_LZSS | 3221 | 3744 | 3221 | 4bpp |  |
| `0x3F4905` | `$FF:4905` | TRIALS_OF_MANA_LZSS | 1240 | 3328 | 1240 |  |  |
| `0x3F4DDD` | `$FF:4DDD` | TRIALS_OF_MANA_LZSS | 6486 | 7616 | 6486 | 4bpp |  |
| `0x3F6733` | `$FF:6733` | TRIALS_OF_MANA_LZSS | 1336 | 4096 | 1336 |  |  |
| `0x3F6C6B` | `$FF:6C6B` | TRIALS_OF_MANA_LZSS | 700 | 4096 | 700 |  |  |
| `0x3F6F27` | `$FF:6F27` | TRIALS_OF_MANA_LZSS | 3269 | 3872 | 3269 | 4bpp |  |
| `0x3F7BEC` | `$FF:7BEC` | TRIALS_OF_MANA_LZSS | 724 | 4097 | 724 |  |  |
| `0x3F7EC0` | `$FF:7EC0` | TRIALS_OF_MANA_LZSS | 5381 | 7904 | 5381 | 4bpp |  |
| `0x3F93C5` | `$FF:93C5` | TRIALS_OF_MANA_LZSS | 2744 | 8192 | 2744 |  |  |
| `0x3F9E7D` | `$FF:9E7D` | TRIALS_OF_MANA_LZSS | 6912 | 8448 | 6912 | 4bpp |  |
| `0x3FB97D` | `$FF:B97D` | TRIALS_OF_MANA_LZSS | 1867 | 6144 | 1867 |  |  |
| `0x3FC0C8` | `$FF:C0C8` | TRIALS_OF_MANA_LZSS | 346 | 384 | 346 |  |  |
| `0x3FC222` | `$FF:C222` | TRIALS_OF_MANA_LZSS | 695 | 4096 | 695 |  |  |
| `0x3FC4D9` | `$FF:C4D9` | TRIALS_OF_MANA_LZSS | 923 | 2048 | 923 |  |  |
| `0x3FC874` | `$FF:C874` | TRIALS_OF_MANA_LZSS | 246 | 2048 | 246 |  |  |
| `0x3FC96A` | `$FF:C96A` | TRIALS_OF_MANA_LZSS | 924 | 2048 | 924 |  |  |
| `0x3FCD06` | `$FF:CD06` | TRIALS_OF_MANA_LZSS | 1495 | 1920 | 1495 | 4bpp |  |
| `0x3FD2DD` | `$FF:D2DD` | TRIALS_OF_MANA_LZSS | 405 | 2048 | 405 |  |  |
| `0x3FD472` | `$FF:D472` | TRIALS_OF_MANA_LZSS | 536 | 832 | 536 | 4bpp |  |
| `0x3FD68A` | `$FF:D68A` | TRIALS_OF_MANA_LZSS | 1586 | 8192 | 1586 |  |  |
| `0x3FDCBC` | `$FF:DCBC` | TRIALS_OF_MANA_LZSS | 1268 | 7168 | 1268 |  |  |
| `0x3FE1B0` | `$FF:E1B0` | TRIALS_OF_MANA_LZSS | 392 | 1728 | 392 |  |  |
| `0x3FE338` | `$FF:E338` | TRIALS_OF_MANA_LZSS | 4202 | 12032 | 4202 | 4bpp |  |
| `0x3FF3A2` | `$FF:F3A2` | TRIALS_OF_MANA_LZSS | 3164 | 8064 | 3164 | 4bpp |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
073AB3  3375 12000   0747E4  8433 29984   0768D7  3150 11200   078021  5067 18016
0793EE  1098  3904   07983A  1197  4256   079CE9  3834 13632   07ABE5  8253 29344
07CC24  2241  7968   07D4E7  2151  7648   07DD50  6570 23360   07F6FC  3681 13088
08055F  2529  8992   080F42  3933 13984   081EA1   756  2688   082A63  4446 15808
083BC3  3420 12160   084921  8199 29152   08692A  5778 20544   087FBE  8163 29024
089FA3  3375 12000   08ACD4  3375 12000   08BA05  2466  8768   08C3A9  2250  8000
08CC75  1683  5984   08D30A  6993 24864   08EE5D  8235 29280   090E8A 10071 35808
0935E3  3762 13376   096296  1296  4608   0967A8 16182 57536   09A6E0  6570 23360
221D80   297  1056   26ACF5   306  1088   3DE814   306  1088
```
