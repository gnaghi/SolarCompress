# Super Mario All-Stars and Super Mario World (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 2621440 bytes (0x280000), no copier header |
| CRC-32 | `303205D8` |
| SHA-1 | `be560f0a8de05e432b34be768198ef3defb13cb6` |
| Mapping | LoROM |
| Listed in "Blocks" below | 52 blocks, 130459 bytes (5 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_LZ1` | 0 | `$30:B8CE` | 52 | 130459 | 177408 | tiles, mostly 3bpp |
| `SC_SNES_BRR` | 114 | sound chip | 30 | 75735 | 269280 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Some blocks were found by a search of the parts of the ROM that no known table explained. They follow one another exactly, and the routine of the game reproduced each of them, but some may never be used by the game.

- The other addresses, of data that is not compressed or that this list does not have, are in
  [the game file](../../games/super_mario_all_stars_and_world_europe.toml): tiles of the four older games, palettes, world maps, and the `SC_RLE1`
  and `SC_RLE2` blocks of Super Mario World.

## Not covered

- Only the blocks read by this routine are listed. Level data of the four older games is not covered.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | Tiles? |
|---|---|---|---:|---:|---|
| `0x250000` | `$CA:8000` | LZ1 | 16320 | 23808 | 4bpp |
| `0x253FC0` | `$CA:BFC0` | LZ1 | 6716 | 9216 | 3bpp |
| `0x2559FC` | `$CA:D9FC` | LZ1 | 2104 | 3072 | 3bpp |
| `0x256234` | `$CA:E234` | LZ1 | 2699 | 3072 | 3bpp |
| `0x256CBF` | `$CA:ECBF` | LZ1 | 2202 | 3072 | 3bpp |
| `0x257559` | `$CA:F559` | LZ1 | 2612 | 3072 | 3bpp |
| `0x257F8D` | `$CA:FF8D` | LZ1 | 2537 | 3072 | 3bpp |
| `0x258976` | `$CB:8976` | LZ1 | 2576 | 3072 | 3bpp |
| `0x259386` | `$CB:9386` | LZ1 | 2466 | 3072 | 3bpp |
| `0x259D28` | `$CB:9D28` | LZ1 | 2378 | 3072 | 3bpp |
| `0x25A672` | `$CB:A672` | LZ1 | 2381 | 3072 | 3bpp |
| `0x25AFBF` | `$CB:AFBF` | LZ1 | 2676 | 3072 | 3bpp |
| `0x25BA33` | `$CB:BA33` | LZ1 | 2438 | 3072 | 3bpp |
| `0x25C3B9` | `$CB:C3B9` | LZ1 | 2503 | 3072 | 3bpp |
| `0x25CD80` | `$CB:CD80` | LZ1 | 2161 | 3072 | 3bpp |
| `0x25D5F1` | `$CB:D5F1` | LZ1 | 2040 | 3072 | 3bpp |
| `0x25DDE9` | `$CB:DDE9` | LZ1 | 2332 | 3072 | 3bpp |
| `0x25E705` | `$CB:E705` | LZ1 | 2113 | 3072 | 3bpp |
| `0x25EF46` | `$CB:EF46` | LZ1 | 2193 | 3072 | 3bpp |
| `0x25F7D7` | `$CB:F7D7` | LZ1 | 2062 | 3072 | 3bpp |
| `0x25FFE5` | `$CB:FFE5` | LZ1 | 2388 | 3072 | 3bpp |
| `0x260939` | `$CC:8939` | LZ1 | 2619 | 3072 | 3bpp |
| `0x261374` | `$CC:9374` | LZ1 | 1958 | 3072 | 3bpp |
| `0x261B1A` | `$CC:9B1A` | LZ1 | 2188 | 3072 | 3bpp |
| `0x2623A6` | `$CC:A3A6` | LZ1 | 1611 | 3072 | 3bpp |
| `0x2629F1` | `$CC:A9F1` | LZ1 | 2302 | 3072 | 3bpp |
| `0x2632EF` | `$CC:B2EF` | LZ1 | 2359 | 3072 | 3bpp |
| `0x263C26` | `$CC:BC26` | LZ1 | 1960 | 3072 | 3bpp |
| `0x2643CE` | `$CC:C3CE` | LZ1 | 2278 | 3072 | 3bpp |
| `0x264CB4` | `$CC:CCB4` | LZ1 | 2072 | 3072 | 3bpp |
| `0x2654CC` | `$CC:D4CC` | LZ1 | 2058 | 3072 | 3bpp |
| `0x265CD6` | `$CC:DCD6` | LZ1 | 2550 | 3072 | 3bpp |
| `0x2666CC` | `$CC:E6CC` | LZ1 | 1988 | 3072 | 3bpp |
| `0x266E90` | `$CC:EE90` | LZ1 | 2154 | 3072 | 3bpp |
| `0x2676FA` | `$CC:F6FA` | LZ1 | 2250 | 3072 | 3bpp |
| `0x267FC4` | `$CC:FFC4` | LZ1 | 2410 | 3072 | 3bpp |
| `0x26892E` | `$CD:892E` | LZ1 | 2302 | 3072 | 3bpp |
| `0x26922C` | `$CD:922C` | LZ1 | 2333 | 3072 | 3bpp |
| `0x269B49` | `$CD:9B49` | LZ1 | 2256 | 3072 | 3bpp |
| `0x26A419` | `$CD:A419` | LZ1 | 2668 | 3072 | 3bpp |
| `0x26AE85` | `$CD:AE85` | LZ1 | 2342 | 3072 | 3bpp |
| `0x26B7AB` | `$CD:B7AB` | LZ1 | 2354 | 3072 |  |
| `0x26C0DD` | `$CD:C0DD` | LZ1 | 1591 | 2048 |  |
| `0x26C714` | `$CD:C714` | LZ1 | 1238 | 2048 |  |
| `0x26CBEA` | `$CD:CBEA` | LZ1 | 1412 | 2048 |  |
| `0x26D16E` | `$CD:D16E` | LZ1 | 1749 | 2048 |  |
| `0x26D843` | `$CD:D843` | LZ1 | 2129 | 3072 | 3bpp |
| `0x26E094` | `$CD:E094` | LZ1 | 2352 | 3072 | 3bpp |
| `0x26E9C4` | `$CD:E9C4` | LZ1 | 2127 | 3072 | 3bpp |
| `0x26F213` | `$CD:F213` | LZ1 | 566 | 1024 | 4bpp |
| `0x26F449` | `$CD:F449` | LZ1 | 1093 | 1536 | 3bpp |
| `0x26F88E` | `$CD:F88E` | LZ1 | 1293 | 1536 | 3bpp |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
0581E0   315  1120   058351   558  1984   0589E4  1629  5792   059077  3132 11136
059CB3  4725 16800   05AF28  1683  5984   05B603   720  2560   05B8D3  2691  9568
05C356   630  2240   05C5CC  2268  8064   05CEA8  1377  4896   05D409  2385  8480
05DD5A  4500 16000   05EEEE  2979 10592   05FA91   513  1824   1DA289 18585 66080
1DEC1E   315  1120   2781DB   324  1152   27835E   567  2016   278A03  1638  5824
2790A8  3141 11168   279CED  4734 16832   27AF6B  1692  6016   27B646   729  2592
27B91F  2700  9600   27C3AB   639  2272   27C62A  2277  8096   27CF0F  1386  4928
27D479  2394  8512   27DDD3  4509 16032
```
