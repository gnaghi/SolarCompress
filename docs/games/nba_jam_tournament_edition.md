# NBA Jam - Tournament Edition (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 3145728 bytes (0x300000), no copier header |
| CRC-32 | `D48C8041` |
| SHA-1 | `e22186ce64ae3c20152744157fdfc8b65a483e70` |
| Mapping | LoROM |
| Listed in "Blocks" below | 21 blocks, 291595 bytes (9 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_NBA_JAM` | 187 | `$A9:8000` | 21 | 291595 | 542874 | pictures |
| `SC_SNES_BRR` | 114 | sound chip | 85 | 329841 | 1172768 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Some blocks were found by a search of the parts of the ROM that no known table explained. They follow one another exactly, and the routine of the game reproduced each of them, but some may never be used by the game.

## Not covered

- Some tiles are not compressed, for instance near `0x2A0800`.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | Tiles? |
|---|---|---|---:|---:|---|
| `0x018020` | `$83:8020` | NBA_JAM | 20477 | 30976 | 4bpp |
| `0x01D01D` | `$83:D01D` | NBA_JAM | 5654 | 10260 | 4bpp |
| `0x0581C9` | `$8B:81C9` | NBA_JAM | 22102 | 45508 | 4bpp |
| `0x06009F` | `$8C:809F` | NBA_JAM | 18879 | 36424 | 4bpp |
| `0x064A5E` | `$8C:CA5E` | NBA_JAM | 10412 | 32768 | 4bpp |
| `0x070F99` | `$8E:8F99` | NBA_JAM | 8666 | 17504 | 4bpp |
| `0x074C24` | `$8E:CC24` | NBA_JAM | 11206 | 27016 | 4bpp |
| `0x088000` | `$91:8000` | NBA_JAM | 30965 | 54064 | 4bpp |
| `0x093E6D` | `$92:BE6D` | NBA_JAM | 12451 | 19364 | 4bpp |
| `0x098000` | `$93:8000` | NBA_JAM | 11524 | 16352 | 4bpp |
| `0x0A0000` | `$94:8000` | NBA_JAM | 3589 | 17152 | 4bpp |
| `0x0A8000` | `$95:8000` | NBA_JAM | 14941 | 31584 | 4bpp |
| `0x0AD29F` | `$95:D29F` | NBA_JAM | 4941 | 7456 | 4bpp |
| `0x0B21DF` | `$96:A1DF` | NBA_JAM | 4587 | 14912 | 4bpp |
| `0x1623D0` | `$AC:A3D0` | NBA_JAM | 2051 | 3696 | 4bpp |
| `0x178000` | `$AF:8000` | NBA_JAM | 5430 | 6342 |  |
| `0x18B025` | `$B1:B025` | NBA_JAM | 18244 | 44740 | 4bpp |
| `0x1D8470` | `$BB:8470` | NBA_JAM | 24999 | 40388 | 4bpp |
| `0x210000` | `$C2:8000` | NBA_JAM | 31937 | 40512 | 4bpp |
| `0x260000` | `$CC:8000` | NBA_JAM | 9928 | 19424 | 4bpp |
| `0x278000` | `$CF:8000` | NBA_JAM | 18612 | 26432 | 4bpp |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
0CF270  2646  9408   0D6CB3  3213 11424   126A3F  4815 17120   15D6E1  3348 11904
15E419  3483 12384   15F1D7  3501 12448   162CA6  3681 13088   163B2A  3528 12544
164916  3528 12544   165702  3465 12320   1664AE  3510 12480   167288  3420 12160
17011F  5175 18400   171579  3276 11648   172269  4995 17760   17360F  4293 15264
1746F7  4176 14848   17576B  3987 14176   176721  3447 12256   1774BB  2196  7808
17A272  3474 12352   17B028  3006 10688   17BC0A  3456 12288   17C9AE  3438 12224
17D740  3510 12480   17E51A  3474 12352   17F2D0  3087 10976   1B0027 31275 111200
1B7A6D  3519 12512   1B896B  3213 11424   1B961B  4617 16416   1BA847  4230 15040
1BB8F1  4905 17440   1BCC3D  3960 14080   1BDBD9  3969 14112   1BEB7D  4113 14624
1C00CF   522  1856   1C02F4   450  1600   1C04D1   810  2880   1C0816   918  3264
1C0BC7  1395  4960   1C1155   639  2272   1C178E   945  3360   1C1B5A   981  3488
1C1F4A   891  3168   1C22E0   792  2816   1C3840  1827  6496   1C3F7E  3168 11264
1C4BF9  4077 14496   1C5C01  3366 11968   1C6942  3177 11296   1C75C6  2772  9856
1CD65F  3339 11872   1CE38D  3204 11392   1CF035  3456 12288   1E804B  3330 11840
1E8D68  2007  7136   1E955A  3105 11040   1EA196  5238 18624   1EB627 17136 60928
1F08A1  2583  9184   1F12D3  6309 22432   1F2B93  4797 17056   1F3E6B   522  1856
1F417F  7866 27968   1F6054  7866 27968   1FD46D  3483 12384   2670B9  3321 11808
2CEFFD  3438 12224   2D810D  2664  9472   2D8B99  4185 14880   2D9C15  3681 13088
2DAA99  3780 13440   2DB981  4140 14720   2DC9D1  4041 14368   2DD9BD  2682  9536
2DE45B  4149 14752   2E8023  3609 12832   2E8E5F  5013 17824   2EA217  4185 14880
2EB293  3609 12832   2EC0CF  3357 11936   2ECE0F  4347 15456   2EDF2D  3825 13600
2EEE41  3915 13920
```
