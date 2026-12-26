# Formats and features at a glance

## Compression formats: 186

Every format can be decompressed **and** compressed.

| Family | Formats | Examples of games | Exact description |
|---|---:|---|---|
| Base formats: `SC_LZ1` to `SC_LZ21`, `SC_RLE1` to `SC_RLE4` | 25 | Super Mario World, Zelda, Super Metroid, Chrono Trigger, Secret of Mana | [solar](formats/solar.md) |
| Studied in the games: LZ, maps, texts (253 and 254 included) | 33 | Trials of Mana, Final Fantasy VI, Dragon Quest V, Breath of Fire, Tactics Ogre | [games](formats/games.md) |
| Chips: S-DD1, SPC7110, BRR sounds | 3 | Star Ocean, Tengai Makyou Zero, every game with samples | [games](formats/games.md) |
| LZSS, one flag per item | 34 | Final Fantasy V and VI, Romancing SaGa 3, Lemmings, The Lost Vikings | [lzss](formats/lzss.md) |
| Flags and varied commands | 15 | Tales of Phantasia, Star Ocean, Bahamut Lagoon, Terranigma (Tenchi Souzou), Super Robot Taisen | [flags](formats/flags.md) |
| Byte-aligned commands | 15 | Donkey Kong Country 1 to 3, Fire Emblem, Shin Megami Tensei II, Konami's games | [bytes](formats/bytes.md) |
| Fixed variable-length codes | 24 | Shadowrun, Jurassic Park, Der Langrisser, Koei's games | [codes](formats/codes.md) |
| Compressors from the PC: DIET, Rob Northen (method 2)... | 6 | Cool Spot, Earthworm Jim, Pac-In-Time, Prince of Persia 2 | [pack](formats/pack.md) |
| Huffman, Shannon-Fano: Rob Northen (method 1), LHA... | 12 | Royal Conquest, Slayers, Shaq Fu, Space Ace | [huffman](formats/huffman.md) |
| Read backwards | 6 | Doom, NBA Jam, Mortal Kombat II | [backwards](formats/backwards.md) |
| Several methods for tiles | 4 | Front Mission, Gun Hazard, Assault Suits Valken, Brandish | [tiles](formats/tiles.md) |
| RLE and simple formats | 9 | Ardy Lightfoot, Bubsy II, Skyblazer, Metal Marines | [simple](formats/simple.md) |

[FORMATS.md](FORMATS.md) gives the number, principle, limit and games of each one, and an index of 553 games.

## Features

| Feature | Functions | Not in the original DLL |
|---|---|:---:|
| Decompression, with the position of the next block | `SolarDecompress` | |
| Compression, identical to the DLL for its 25 formats | `SolarRecompress` | |
| Smallest possible block for these 25 formats | `SC_SMALLEST` | ✔ |
| Most likely formats of the data at one address | `SolarDetect` | ✔ |
| List of the compressed blocks of a ROM | `SolarScan` | ✔ |
| This list as text, JSON, C or CSV | `SolarSaveBlocks`, `SolarGetFormatName` | ✔ |
| Replacing a block, moved and its pointers corrected if needed | `SolarReplaceBlock`, `SolarFindPointers`, `SolarGetROMType` | ✔ |
| Files, or arrays used as files | `SolarOpenFile`, `SolarOpenRAMFile`, `SolarSaveRAMFile`, `SolarReadFile`, `SolarWriteFile`, `SolarGetFileSize`, `SolarCloseFile` | |
| Addresses: LoROM, HiROM, ExLoROM, ExHiROM, SuperFX | `SolarSNEStoPC`, `SolarPCtoSNES` | |
| Free space and ROM expansion, up to 64 Mbit | `SolarVerifyFreeSpace`, `SolarSetFreeBytes`, `SolarEraseArea`, `SolarExpandROM` | |
| Checksum | `SolarFixChecksum` | ✔ |
| Areas protected by RAT tags | `SolarWriteRatArea`, `SolarEraseRatArea`, `SolarGetRatAreaSize` | |
| IPS patches | `SolarIPSCreate`, `SolarIPSApply` | |
| BPS patches | `SolarBPSCreate`, `SolarBPSApply` | ✔ |
| Tiles: 1 to 8 bpp, GBA, mode 7 | `SolarCreatePixelMap`, `SolarCreateBppMap` | |
| Colors | `SolarSNEStoPCRGB`, `SolarPCtoSNESRGB` | |
| Drawing one tile, with priority, flips, translucency | `SolarRender8x8` | |
| Drawing a background | `SolarRenderTileMap` | ✔ |
| Drawing a mode 7 plane | `SolarRenderMode7` | ✔ |
| Edited picture back to tiles and map | `SolarUpdateTileMap` | ✔ |
| PNG pictures, with or without a palette | `SolarSavePNG`, `SolarLoadPNG`, `SolarSavePNG24`, `SolarLoadPNG24` | ✔ |
| Sheets of tiles in PNG, to edit and put back | `SolarSaveTiles`, `SolarLoadTiles` | ✔ |
| All the texts of Shadowrun with a new Huffman tree | `SolarPackShadowrunTexts` | ✔ |
| Save states of Mesen 2 and Snes9x: palettes, video memory, registers | `SolarLoadState`, `SolarGetStatePalette`, `SolarRenderLayer` | ✔ |

## The `solar` program

[GAME_FILES.md](GAME_FILES.md): from a file that describes a game, it extracts the graphics as PNG pictures with their palettes, and puts the
modified ones back in a new ROM, moving blocks and correcting pointers if needed. Whole maps are pictures too: once redrawn, they are cut
again into tiles and blocks. Files are provided for Final Fantasy VI (USA) and for Super Mario All-Stars + Super Mario World
(Europe).

## Known data

[games/](games/README.md) lists the addresses of the compressed blocks of 47 games: graphics, maps, texts and sounds.

## Not provided

- Recognizing texts, sounds, and the formats that need `Format2`: `SolarDetect` and `SolarScan` do not try them.
- Finding the palette of a picture in the ROM: each game has its own tables. A save state gives the colors that are on the screen.
- Sprites, transparency and effects made in the middle of the screen, when drawing a save state.
- Several open files, or decompressing from several threads at once.
- Blocks over 64 KB.
- Dictionaries of texts for other versions of the games than those studied, except where `Format2` allows it.
