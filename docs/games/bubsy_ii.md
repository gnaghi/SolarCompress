# Bubsy II (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 2097152 bytes (0x200000), no copier header |
| CRC-32 | `E278E9B4` |
| SHA-1 | `e92da82234c8ec4da25179c99709462b4e19837b` |
| Mapping | HiROM |
| Listed in "Blocks" below | 13 blocks, 61686 bytes (3 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_BUBSY_2` | 241 | `$C1:A985` | 13 | 61686 | 84352 | graphics |
| `SC_SNES_BRR` | 114 | sound chip | 89 | 282024 | 1002752 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- The word before each block is the number of 32-byte tiles; `Format2` below is that number times 32.

## Not covered

- Most tiles are not compressed, for instance near `0x140000` and `0x181000`.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? |
|---|---|---|---:|---:|---|---|
| `0x128406` | `$D2:8406` | BUBSY_2 | 6876 | 8160 | 8160 | 4bpp |
| `0x12A2D2` | `$D2:A2D2` | BUBSY_2 | 6320 | 8160 | 8160 | 4bpp |
| `0x12C894` | `$D2:C894` | BUBSY_2 | 6014 | 8160 | 8160 | 4bpp |
| `0x12E25A` | `$D2:E25A` | BUBSY_2 | 6223 | 7904 | 7904 | 4bpp |
| `0x1305CC` | `$D3:05CC` | BUBSY_2 | 4889 | 5600 | 5600 | 4bpp |
| `0x131A80` | `$D3:1A80` | BUBSY_2 | 574 | 704 | 704 | 4bpp |
| `0x13232C` | `$D3:232C` | BUBSY_2 | 1223 | 5888 | 5888 | 4bpp |
| `0x133290` | `$D3:3290` | BUBSY_2 | 4023 | 7552 | 7552 | 4bpp |
| `0x1346AE` | `$D3:46AE` | BUBSY_2 | 4925 | 5024 | 5024 | 4bpp |
| `0x135B42` | `$D3:5B42` | BUBSY_2 | 5697 | 8064 | 8064 | 4bpp |
| `0x137D56` | `$D3:7D56` | BUBSY_2 | 3608 | 5536 | 5536 | 4bpp |
| `0x13953E` | `$D3:953E` | BUBSY_2 | 5657 | 6816 | 6816 | 4bpp |
| `0x13B68E` | `$D3:B68E` | BUBSY_2 | 5657 | 6784 | 6784 | 4bpp |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
0B8800   855  3040   0B8B57   351  1248   0B8CB6  2430  8640   0B9634  1593  5664
0B9C6D   783  2784   0B9F7C  1296  4608   0BA48C  1125  4000   0BA8F1  3150 11200
0BB53F   774  2752   0BB845   936  3328   0BC157  1548  5504   0BC856  1431  5088
0BCDED   567  2016   0BD024   729  2592   0BD37B  2286  8128   0BDC69  1431  5088
0BE200   333  1184   0BE34D  1566  5568   0BE96B  2277  8096   0BF745  1539  5472
0BFD48  1530  5440   0C0342  2340  8320   0C0C66   819  2912   0C0F99  1575  5600
0C15C0  1557  5536   0C1BD5  1962  6976   0C237F  1710  6080   0C2A2D  1566  5568
0C304B   936  3328   0C33F3  8703 30944   0C55F2   729  2592   0C58CB   918  3264
0C5C61  1773  6304   0C634E  2097  7456   0C74B5  1701  6048   0C8085  2601  9248
0C8AAE  2052  7296   0C92B2  4158 14784   0CB472   333  1184   0CBF22  2052  7296
0CC726  1152  4096   0CCBA6  3744 13312   0CDA46  2016  7168   0CE226  1386  4928
0CE790   603  2144   0CE9EB  3591 12768   0CF7F2  2583  9184   0D0209   477  1696
0D03E6  1089  3872   0D1061   522  1856   0D126B   972  3456   0D1637  3879 13792
0D255E  2061  7328   0D3029   540  1920   0D3245  1899  6752   0D39B0  4896 17408
0D4CD0  1593  5664   0D5309  3591 12768   0D70E2  1062  3776   0D7508  1125  4000
0D796D  4725 16800   0D8BE2 12114 43072   0DBB34  7290 25920   0DD7AE  4338 15424
0DE8A0  4680 16640   0DFAE8  4662 16576   0E0D1E 10503 37344   0E3D00  5751 20448
0E5377  5733 20384   0E69DC  5004 17792   0E7D68  6957 24736   0E9ADE  3042 10816
0EA6C0  5301 18848   0EDDC5  8163 29024   0EFDA8  7353 26144   0F1A61  9819 34912
0F40BC  6723 23904   0F5AFF  4023 14304   0F6AB6  5337 18976   0F8D45  6093 21664
0FA512  6219 22112   0FBD5D  8226 29248   0FDD7F  2169  7712   0FE5F8  7911 28128
1004DF  3303 11744   1011C6  6732 23936   102C12  4545 16160   103DD3  5103 18144
1051C2  3312 11776
```
