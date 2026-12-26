# Tactics Ogre - Let Us Cling Together (Japan)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 3145728 bytes (0x300000), no copier header |
| CRC-32 | `DAF285A5` |
| SHA-1 | `233131719da09fca94e4f7b8981b8e41570406f3` |
| Mapping | LoROM |
| Listed in "Blocks" below | 134 blocks, 195041 bytes (6 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_TACTICS_OGRE_1` | 228 | `$81:F9E5` | 133 | 191454 | 382848 | graphics, data |
| `SC_TACTICS_OGRE_2` | 229 | `$81:FAC9` | 1 | 3587 | 6706 | graphics |
| `SC_TACTICS_OGRE_3` | 115 | `$81:F7CC` | 15127 | 1233814 | 2006888 | tiles, tilemaps, sprites: [separate list](tactics_ogre_dictionary_blocks.md) |
| `SC_SNES_BRR` | 114 | sound chip | 60 | 184671 | 656608 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Some blocks were found by a search of the parts of the ROM that no known table explained. They follow one another exactly, and the routine of the game reproduced each of them, but some may never be used by the game.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x0D9C6D` | `$9B:9C6D` | 4 | 11 | 6 |
| `0x0E1B5A` | `$9C:9B5A` | 4 | 21 | 11 |
| `0x0E1BD8` | `$9C:9BD8` | 8 | 4 | 4 |
| `0x0F5D66` | `$9E:DD66` | 3 | 22 | 11 |

## Not covered

- The list is certainly incomplete: only blocks whose address was found in the code or in tables are given.
- Tiles near `0x1A0000`-`0x1B7000` are not compressed.
- The texts shown in windows by the code near `$99:D400` are the blocks of group 16 in the separate list. The meaning of their control codes was not studied.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x0EB929` | `$9D:B929` | TACTICS_OGRE_1 | 24 | 256 |  |  |
| `0x0ED834` | `$9D:D834` | TACTICS_OGRE_1 | 164 | 2304 |  |  |
| `0x0F623B` | `$9E:E23B` | TACTICS_OGRE_1 | 453 | 1312 | 4bpp |  |
| `0x128E1C` | `$A5:8E1C` | TACTICS_OGRE_2 | 3587 | 6706 |  |  |
| `0x198000` | `$B3:8000` | TACTICS_OGRE_1 | 663 | 1024 |  |  |
| `0x198297` | `$B3:8297` | TACTICS_OGRE_1 | 665 | 1024 |  |  |
| `0x198530` | `$B3:8530` | TACTICS_OGRE_1 | 460 | 1024 |  |  |
| `0x2D01D0` | `$DA:81D0` | TACTICS_OGRE_1 | 1685 | 3072 | 4bpp | `0x0D9C7D` |
| `0x2D0865` | `$DA:8865` | TACTICS_OGRE_1 | 3508 | 5632 |  | `0x0D9C6D` |
| `0x2D1619` | `$DA:9619` | TACTICS_OGRE_1 | 176 | 256 |  |  |
| `0x2D16C9` | `$DA:96C9` | TACTICS_OGRE_1 | 143 | 224 |  |  |
| `0x2D1758` | `$DA:9758` | TACTICS_OGRE_1 | 844 | 1280 |  | `0x0D9C75` |
| `0x2D1AA4` | `$DA:9AA4` | TACTICS_OGRE_1 | 1965 | 4096 |  |  |
| `0x2D2251` | `$DA:A251` | TACTICS_OGRE_1 | 558 | 784 |  |  |
| `0x2D247F` | `$DA:A47F` | TACTICS_OGRE_1 | 1084 | 2048 | 4bpp |  |
| `0x2D28BB` | `$DA:A8BB` | TACTICS_OGRE_1 | 3459 | 4992 |  |  |
| `0x2D363E` | `$DA:B63E` | TACTICS_OGRE_1 | 24554 | 23552 | 4bpp |  |
| `0x2D9628` | `$DB:9628` | TACTICS_OGRE_1 | 10265 | 13024 | 4bpp |  |
| `0x2DBE41` | `$DB:BE41` | TACTICS_OGRE_1 | 3178 | 4096 | 4bpp | `0x0D9C85` |
| `0x2DCAAB` | `$DB:CAAB` | TACTICS_OGRE_1 | 2515 | 3072 | 4bpp | `0x0D9C8D` |
| `0x2DD47E` | `$DB:D47E` | TACTICS_OGRE_1 | 1848 | 2048 | 4bpp |  |
| `0x2DDBB6` | `$DB:DBB6` | TACTICS_OGRE_1 | 2643 | 6144 |  |  |
| `0x2DE609` | `$DB:E609` | TACTICS_OGRE_1 | 1056 | 2048 |  |  |
| `0x2DEA29` | `$DB:EA29` | TACTICS_OGRE_1 | 660 | 2048 |  |  |
| `0x2DECBD` | `$DB:ECBD` | TACTICS_OGRE_1 | 1249 | 2048 |  |  |
| `0x2DF19E` | `$DB:F19E` | TACTICS_OGRE_1 | 784 | 1872 |  | `0x0D9C95` |
| `0x2DF4AE` | `$DB:F4AE` | TACTICS_OGRE_1 | 720 | 1408 | 4bpp |  |
| `0x2DF77E` | `$DB:F77E` | TACTICS_OGRE_1 | 337 | 512 | 4bpp |  |
| `0x2DF8CF` | `$DB:F8CF` | TACTICS_OGRE_1 | 355 | 448 |  |  |
| `0x2DFA32` | `$DB:FA32` | TACTICS_OGRE_1 | 101 | 256 |  |  |
| `0x2DFA97` | `$DB:FA97` | TACTICS_OGRE_1 | 987 | 2560 |  |  |
| `0x2DFE72` | `$DB:FE72` | TACTICS_OGRE_1 | 1411 | 2304 | 4bpp |  |
| `0x2E03F5` | `$DC:83F5` | TACTICS_OGRE_1 | 1452 | 2304 | 4bpp |  |
| `0x2E09A1` | `$DC:89A1` | TACTICS_OGRE_1 | 1575 | 4096 | 4bpp |  |
| `0x2E0FC8` | `$DC:8FC8` | TACTICS_OGRE_1 | 249 | 512 |  |  |
| `0x2E10C1` | `$DC:90C1` | TACTICS_OGRE_1 | 246 | 512 |  |  |
| `0x2E11B7` | `$DC:91B7` | TACTICS_OGRE_1 | 343 | 1024 |  |  |
| `0x2E130E` | `$DC:930E` | TACTICS_OGRE_1 | 623 | 960 | 4bpp |  |
| `0x2E157D` | `$DC:957D` | TACTICS_OGRE_1 | 412 | 608 | 4bpp |  |
| `0x2E1719` | `$DC:9719` | TACTICS_OGRE_1 | 388 | 2304 |  |  |
| `0x2E189D` | `$DC:989D` | TACTICS_OGRE_1 | 546 | 3840 |  |  |
| `0x2E1ABF` | `$DC:9ABF` | TACTICS_OGRE_1 | 168 | 640 |  |  |
| `0x2E1B67` | `$DC:9B67` | TACTICS_OGRE_1 | 108 | 1024 |  |  |
| `0x2E1BD3` | `$DC:9BD3` | TACTICS_OGRE_1 | 984 | 1728 | 4bpp |  |
| `0x2E1FAB` | `$DC:9FAB` | TACTICS_OGRE_1 | 700 | 2560 |  |  |
| `0x2E2267` | `$DC:A267` | TACTICS_OGRE_1 | 941 | 4096 | 4bpp |  |
| `0x2E2614` | `$DC:A614` | TACTICS_OGRE_1 | 176 | 288 |  |  |
| `0x2E26C4` | `$DC:A6C4` | TACTICS_OGRE_1 | 658 | 2048 |  |  |
| `0x2E2956` | `$DC:A956` | TACTICS_OGRE_1 | 693 | 2048 |  |  |
| `0x2E2C0B` | `$DC:AC0B` | TACTICS_OGRE_1 | 182 | 512 |  |  |
| `0x2E2CC1` | `$DC:ACC1` | TACTICS_OGRE_1 | 580 | 2048 | 4bpp |  |
| `0x2E2F05` | `$DC:AF05` | TACTICS_OGRE_1 | 14234 | 16384 | 4bpp |  |
| `0x2E669F` | `$DC:E69F` | TACTICS_OGRE_1 | 1092 | 2048 |  |  |
| `0x2E6AE3` | `$DC:EAE3` | TACTICS_OGRE_1 | 661 | 4096 |  |  |
| `0x2E6D78` | `$DC:ED78` | TACTICS_OGRE_1 | 1809 | 4096 |  | `0x0F5D66` |
| `0x2E7489` | `$DC:F489` | TACTICS_OGRE_1 | 1548 | 4096 | 4bpp | `0x0F5D69` |
| `0x2E7A95` | `$DC:FA95` | TACTICS_OGRE_1 | 763 | 4096 | 4bpp | `0x0F5D6C` |
| `0x2E7D90` | `$DC:FD90` | TACTICS_OGRE_1 | 1221 | 4096 |  | `0x0F5D6F` |
| `0x2E8255` | `$DD:8255` | TACTICS_OGRE_1 | 938 | 4096 |  | `0x0F5D72` |
| `0x2E85FF` | `$DD:85FF` | TACTICS_OGRE_1 | 664 | 4096 |  | `0x0F5D78` |
| `0x2E8897` | `$DD:8897` | TACTICS_OGRE_1 | 1700 | 4096 |  | `0x0F5D7B`, `0x0F5D7E` |
| `0x2E8F3B` | `$DD:8F3B` | TACTICS_OGRE_1 | 1687 | 4096 |  | `0x0F5D81`, `0x0F5D84` |
| `0x2E95D2` | `$DD:95D2` | TACTICS_OGRE_1 | 1807 | 4096 |  | `0x0F5D87`, `0x0F5D8A` +1 |
| `0x2E9CE1` | `$DD:9CE1` | TACTICS_OGRE_1 | 1925 | 4096 |  | `0x0F5D90`, `0x0F5D93` +1 |
| `0x2EA466` | `$DD:A466` | TACTICS_OGRE_1 | 1607 | 4096 | 4bpp | `0x0F5DA2`, `0x0F5DA5` |
| `0x2EAAAD` | `$DD:AAAD` | TACTICS_OGRE_1 | 3111 | 13824 |  |  |
| `0x2EB6D4` | `$DD:B6D4` | TACTICS_OGRE_1 | 2090 | 13824 |  |  |
| `0x2EBEFE` | `$DD:BEFE` | TACTICS_OGRE_1 | 4527 | 7168 | 4bpp |  |
| `0x2ED0AD` | `$DD:D0AD` | TACTICS_OGRE_1 | 865 | 2048 | 4bpp |  |
| `0x2ED40E` | `$DD:D40E` | TACTICS_OGRE_1 | 3771 | 6144 | 4bpp |  |
| `0x2EE2C9` | `$DD:E2C9` | TACTICS_OGRE_1 | 1642 | 8192 |  |  |
| `0x2EE933` | `$DD:E933` | TACTICS_OGRE_1 | 40 | 128 |  |  |
| `0x2EE95B` | `$DD:E95B` | TACTICS_OGRE_1 | 371 | 2048 |  |  |
| `0x2EEACE` | `$DD:EACE` | TACTICS_OGRE_1 | 1536 | 4096 | 4bpp |  |
| `0x2EF0CE` | `$DD:F0CE` | TACTICS_OGRE_1 | 980 | 1536 |  |  |
| `0x2EF4A2` | `$DD:F4A2` | TACTICS_OGRE_1 | 1013 | 1536 |  |  |
| `0x2EF897` | `$DD:F897` | TACTICS_OGRE_1 | 1012 | 1536 |  |  |
| `0x2EFC8B` | `$DD:FC8B` | TACTICS_OGRE_1 | 1008 | 1536 |  |  |
| `0x2F007B` | `$DE:807B` | TACTICS_OGRE_1 | 609 | 2048 |  |  |
| `0x2F02DC` | `$DE:82DC` | TACTICS_OGRE_1 | 1887 | 4096 | 4bpp |  |
| `0x2F0A3B` | `$DE:8A3B` | TACTICS_OGRE_1 | 2337 | 3072 | 4bpp |  |
| `0x2F135C` | `$DE:935C` | TACTICS_OGRE_1 | 316 | 1024 | 4bpp |  |
| `0x2F1498` | `$DE:9498` | TACTICS_OGRE_1 | 1159 | 2048 | 4bpp |  |
| `0x2F191F` | `$DE:991F` | TACTICS_OGRE_1 | 1239 | 2048 | 4bpp |  |
| `0x2F1DF6` | `$DE:9DF6` | TACTICS_OGRE_1 | 553 | 1024 | 4bpp |  |
| `0x2F201F` | `$DE:A01F` | TACTICS_OGRE_1 | 102 | 256 |  |  |
| `0x2F2085` | `$DE:A085` | TACTICS_OGRE_1 | 375 | 2048 |  |  |
| `0x2F21FC` | `$DE:A1FC` | TACTICS_OGRE_1 | 427 | 2048 | 4bpp |  |
| `0x2F23A7` | `$DE:A3A7` | TACTICS_OGRE_1 | 1398 | 2048 | 4bpp |  |
| `0x2F291D` | `$DE:A91D` | TACTICS_OGRE_1 | 350 | 512 | 4bpp |  |
| `0x2F2A7B` | `$DE:AA7B` | TACTICS_OGRE_1 | 1528 | 3072 | 4bpp |  |
| `0x2F3073` | `$DE:B073` | TACTICS_OGRE_1 | 269 | 512 |  |  |
| `0x2F3180` | `$DE:B180` | TACTICS_OGRE_1 | 332 | 2048 |  |  |
| `0x2F32CC` | `$DE:B2CC` | TACTICS_OGRE_1 | 1800 | 3072 | 4bpp |  |
| `0x2F39D4` | `$DE:B9D4` | TACTICS_OGRE_1 | 997 | 2048 | 4bpp |  |
| `0x2F3DB9` | `$DE:BDB9` | TACTICS_OGRE_1 | 953 | 2048 | 4bpp |  |
| `0x2F4172` | `$DE:C172` | TACTICS_OGRE_1 | 450 | 2048 |  |  |
| `0x2F4334` | `$DE:C334` | TACTICS_OGRE_1 | 30 | 192 |  |  |
| `0x2F4352` | `$DE:C352` | TACTICS_OGRE_1 | 61 | 512 |  |  |
| `0x2F438F` | `$DE:C38F` | TACTICS_OGRE_1 | 156 | 256 |  |  |
| `0x2F442B` | `$DE:C42B` | TACTICS_OGRE_1 | 199 | 256 |  |  |
| `0x2F44F2` | `$DE:C4F2` | TACTICS_OGRE_1 | 580 | 1024 | 4bpp |  |
| `0x2F4736` | `$DE:C736` | TACTICS_OGRE_1 | 426 | 1024 | 3bpp |  |
| `0x2F48E0` | `$DE:C8E0` | TACTICS_OGRE_1 | 28 | 128 |  |  |
| `0x2F48FC` | `$DE:C8FC` | TACTICS_OGRE_1 | 502 | 2048 |  |  |
| `0x2F4AF2` | `$DE:CAF2` | TACTICS_OGRE_1 | 552 | 2048 |  |  |
| `0x2F4D1A` | `$DE:CD1A` | TACTICS_OGRE_1 | 553 | 2048 |  |  |
| `0x2F4F43` | `$DE:CF43` | TACTICS_OGRE_1 | 784 | 1024 |  |  |
| `0x2F5253` | `$DE:D253` | TACTICS_OGRE_1 | 836 | 1024 |  |  |
| `0x2F5597` | `$DE:D597` | TACTICS_OGRE_1 | 849 | 1024 |  |  |
| `0x2F58E8` | `$DE:D8E8` | TACTICS_OGRE_1 | 831 | 1024 |  |  |
| `0x2F5C27` | `$DE:DC27` | TACTICS_OGRE_1 | 924 | 2048 | 4bpp |  |
| `0x2F5FC3` | `$DE:DFC3` | TACTICS_OGRE_1 | 246 | 1024 |  |  |
| `0x2F60B9` | `$DE:E0B9` | TACTICS_OGRE_1 | 233 | 2048 |  |  |
| `0x2F61A2` | `$DE:E1A2` | TACTICS_OGRE_1 | 170 | 192 |  |  |
| `0x2F624C` | `$DE:E24C` | TACTICS_OGRE_1 | 323 | 1024 | 4bpp |  |
| `0x2F638F` | `$DE:E38F` | TACTICS_OGRE_1 | 529 | 1280 | 3bpp |  |
| `0x2F65A0` | `$DE:E5A0` | TACTICS_OGRE_1 | 871 | 2048 | 4bpp |  |
| `0x2F6907` | `$DE:E907` | TACTICS_OGRE_1 | 5172 | 8192 | 4bpp | `0x0E1B9A` |
| `0x2F7D3B` | `$DE:FD3B` | TACTICS_OGRE_1 | 3760 | 8192 | 4bpp | `0x0E1BA2` |
| `0x2F8BEB` | `$DF:8BEB` | TACTICS_OGRE_1 | 5013 | 8192 | 4bpp | `0x0E1B7A` |
| `0x2F9F80` | `$DF:9F80` | TACTICS_OGRE_1 | 4835 | 8192 | 4bpp | `0x0E1B72` |
| `0x2FB263` | `$DF:B263` | TACTICS_OGRE_1 | 2544 | 4256 | 4bpp | `0x0E1B6A` |
| `0x2FBC53` | `$DF:BC53` | TACTICS_OGRE_1 | 872 | 1792 | 4bpp | `0x0E1B62` |
| `0x2FBFBB` | `$DF:BFBB` | TACTICS_OGRE_1 | 1418 | 1792 |  | `0x0E1B5A` |
| `0x2FC545` | `$DF:C545` | TACTICS_OGRE_1 | 151 | 1792 |  | `0x0E1B82` |
| `0x2FC5DC` | `$DF:C5DC` | TACTICS_OGRE_1 | 146 | 1792 |  | `0x0E1B8A` |
| `0x2FC66E` | `$DF:C66E` | TACTICS_OGRE_1 | 202 | 2048 |  | `0x0E1B92` |
| `0x2FC738` | `$DF:C738` | TACTICS_OGRE_1 | 1512 | 2560 |  |  |
| `0x2FCD20` | `$DF:CD20` | TACTICS_OGRE_1 | 446 | 1024 | 4bpp | `0x0E1BAA` |
| `0x2FCEDE` | `$DF:CEDE` | TACTICS_OGRE_1 | 369 | 1792 | 4bpp | `0x0E1BD8` |
| `0x2FD04F` | `$DF:D04F` | TACTICS_OGRE_1 | 1452 | 4096 | 4bpp | `0x0E1BE8` |
| `0x2FD5FB` | `$DF:D5FB` | TACTICS_OGRE_1 | 629 | 1792 |  | `0x0E1BF0` |
| `0x2FD870` | `$DF:D870` | TACTICS_OGRE_1 | 3009 | 3808 |  | `0x0E1BE0` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
07A3F6  1224  4352   07A8BE  2025  7200   07B0A7   981  3488   07B47C   675  2400
07B7D3   981  3488   07CD77   693  2464   090000  1701  6048   0906A6  4653 16544
0918D4  1575  5600   091EFC  2070  7360   092712  3195 11360   09338E  1089  3872
0937D0  3708 13184   09464C  3456 12288   0953CC  7524 26752   097130  3564 12672
098000  6921 24608   099B0A  3672 13056   09A962  2133  7584   09B1B8  2412  8576
09BB24  4041 14368   09CAEE  9981 35488   09F1EC  3474 12352   0A0000  1980  7040
0A07BC  3798 13504   0A1692  7974 28352   0A35B8  7974 28352   0A54DE  1062  3776
0A6094  1908  6784   0A775E  2025  7200   0A8000  1701  6048   0A86A6  1098  3904
0A8AF0  1485  5280   0A90BE  2817 10016   0AA310  3600 12800   0AB120  5787 20576
0AC7BC  6264 22272   0AE034  6039 21472   0AF7D6  2025  7200   0B137E  5985 21280
0B2AE0   279   992   0B2BF8   936  3328   0B2FA0   342  1216   0B30F6   378  1344
0B3270   675  2400   0B3514  7083 25184   0B50C0  5832 20736   0B6788  1899  6752
0B6EFE  2034  7232   0B76FA  2025  7200   0B8048  4977 17696   0B9693  1620  5760
0BA964   810  2880   0BBC80  2025  7200   0C07EA  2025  7200   0C109A  5481 19488
0C2604  2025  7200   0C3142  4077 14496   0C511E  2034  7232   0C591A  2844 10112
```
