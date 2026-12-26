# From TV Animation Slam Dunk - SD Heat Up!! (Japan)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1572864 bytes (0x180000), no copier header |
| CRC-32 | `D05114C0` |
| SHA-1 | `cadba14e8c79aff27c5ca948be708fd2d7588064` |
| Mapping | LoROM |
| Listed in "Blocks" below | 117 blocks, 167374 bytes (11 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_LZ14` | 13 | `$80:C09F` | 117 | 167374 | 327744 | graphics, tilemaps |
| `SC_SNES_BRR` | 114 | sound chip | 19 | 37449 | 133152 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Some blocks were found by a search of the parts of the ROM that no known table explained. They follow one another exactly, and the routine of the game reproduced each of them, but some may never be used by the game.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x039356` | `$87:9356` | 5 | 7 | 7 |
| `0x0393A6` | `$87:93A6` | 5 | 28 | 17 |
| `0x039446` | `$87:9446` | 5 | 4 | 4 |
| `0x0394E6` | `$87:94E6` | 5 | 27 | 27 |

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x090000` | `$92:8000` | LZ14 | 2329 | 5600 | 4bpp |  |
| `0x090919` | `$92:8919` | LZ14 | 1381 | 2528 | 4bpp |  |
| `0x090E7E` | `$92:8E7E` | LZ14 | 611 | 1312 | 4bpp |  |
| `0x0910E1` | `$92:90E1` | LZ14 | 328 | 768 | 4bpp |  |
| `0x091229` | `$92:9229` | LZ14 | 792 | 1024 | 4bpp |  |
| `0x091541` | `$92:9541` | LZ14 | 31 | 64 |  |  |
| `0x091560` | `$92:9560` | LZ14 | 33 | 64 |  |  |
| `0x091AE0` | `$92:9AE0` | LZ14 | 1525 | 6144 |  | `0x039356` |
| `0x0920D5` | `$92:A0D5` | LZ14 | 405 | 2048 |  | `0x03935B` |
| `0x09226A` | `$92:A26A` | LZ14 | 407 | 2048 |  | `0x039360` |
| `0x092401` | `$92:A401` | LZ14 | 326 | 2048 |  | `0x03936A` |
| `0x092547` | `$92:A547` | LZ14 | 133 | 384 |  | `0x039365` |
| `0x0925CC` | `$92:A5CC` | LZ14 | 264 | 2048 |  | `0x03936F` |
| `0x0926D4` | `$92:A6D4` | LZ14 | 411 | 2048 |  | `0x039374` |
| `0x093300` | `$92:B300` | LZ14 | 312 | 2048 |  | `0x03940F` |
| `0x093458` | `$92:B458` | LZ14 | 1099 | 8192 |  | `0x039419` |
| `0x0938FC` | `$92:B8FC` | LZ14 | 920 | 1152 |  |  |
| `0x093C94` | `$92:BC94` | LZ14 | 547 | 2048 |  | `0x039423` |
| `0x094000` | `$92:C000` | LZ14 | 7336 | 10240 | 4bpp |  |
| `0x095CA8` | `$92:DCA8` | LZ14 | 1138 | 1408 |  |  |
| `0x09611A` | `$92:E11A` | LZ14 | 2806 | 6144 | 4bpp |  |
| `0x096C10` | `$92:EC10` | LZ14 | 285 | 2048 |  | `0x0393F6` |
| `0x096D2D` | `$92:ED2D` | LZ14 | 572 | 2048 |  | `0x039405` |
| `0x096F69` | `$92:EF69` | LZ14 | 374 | 2048 |  | `0x03940A` |
| `0x098000` | `$93:8000` | LZ14 | 5406 | 7136 | 4bpp |  |
| `0x09951E` | `$93:951E` | LZ14 | 1089 | 1568 | 4bpp |  |
| `0x09995F` | `$93:995F` | LZ14 | 50 | 288 |  |  |
| `0x099991` | `$93:9991` | LZ14 | 300 | 1024 |  | `0x0393CE` |
| `0x099ABD` | `$93:9ABD` | LZ14 | 311 | 1024 |  | `0x0393D3` |
| `0x099BF4` | `$93:9BF4` | LZ14 | 300 | 1024 |  | `0x0393D8` |
| `0x099D20` | `$93:9D20` | LZ14 | 311 | 1024 |  | `0x0393DD` |
| `0x099E57` | `$93:9E57` | LZ14 | 390 | 2048 | 4bpp | `0x0393E2` |
| `0x09A457` | `$93:A457` | LZ14 | 7245 | 9216 | 4bpp |  |
| `0x09CAF1` | `$93:CAF1` | LZ14 | 790 | 2048 | 4bpp | `0x039428` |
| `0x09CE07` | `$93:CE07` | LZ14 | 627 | 2048 |  | `0x03942D` |
| `0x0A0000` | `$94:8000` | LZ14 | 1036 | 1856 | 4bpp |  |
| `0x0D8000` | `$9B:8000` | LZ14 | 3283 | 4704 | 4bpp |  |
| `0x0D8CD3` | `$9B:8CD3` | LZ14 | 5393 | 7200 | 4bpp |  |
| `0x0DA1E4` | `$9B:A1E4` | LZ14 | 5451 | 7584 | 4bpp |  |
| `0x0DB72F` | `$9B:B72F` | LZ14 | 5543 | 7872 | 4bpp |  |
| `0x0DCCD6` | `$9B:CCD6` | LZ14 | 5909 | 7616 | 4bpp |  |
| `0x0DE3EB` | `$9B:E3EB` | LZ14 | 35 | 192 |  |  |
| `0x0DE40E` | `$9B:E40E` | LZ14 | 201 | 704 | 4bpp |  |
| `0x0DE4D7` | `$9B:E4D7` | LZ14 | 6901 | 10528 |  |  |
| `0x0E0000` | `$9C:8000` | LZ14 | 4301 | 6272 | 4bpp |  |
| `0x0E10CD` | `$9C:90CD` | LZ14 | 3973 | 5216 | 4bpp |  |
| `0x0E2052` | `$9C:A052` | LZ14 | 2629 | 3424 | 4bpp |  |
| `0x0E2A97` | `$9C:AA97` | LZ14 | 4515 | 5856 | 4bpp |  |
| `0x0E3C3A` | `$9C:BC3A` | LZ14 | 2823 | 3776 | 4bpp |  |
| `0x0E4741` | `$9C:C741` | LZ14 | 2429 | 4032 | 4bpp |  |
| `0x0E50BE` | `$9C:D0BE` | LZ14 | 888 | 1792 | 4bpp |  |
| `0x0E5436` | `$9C:D436` | LZ14 | 106 | 608 | 4bpp |  |
| `0x0E54A0` | `$9C:D4A0` | LZ14 | 2359 | 3296 | 4bpp |  |
| `0x0E5DD7` | `$9C:DDD7` | LZ14 | 4316 | 6016 | 4bpp |  |
| `0x0E6EB3` | `$9C:EEB3` | LZ14 | 1665 | 3168 | 4bpp |  |
| `0x0E7534` | `$9C:F534` | LZ14 | 2699 | 4288 | 4bpp |  |
| `0x0E8000` | `$9D:8000` | LZ14 | 303 | 1088 | 4bpp |  |
| `0x0E812F` | `$9D:812F` | LZ14 | 882 | 1024 | 4bpp |  |
| `0x0E84A1` | `$9D:84A1` | LZ14 | 786 | 1024 |  |  |
| `0x0E87B3` | `$9D:87B3` | LZ14 | 879 | 1024 |  |  |
| `0x0E8B22` | `$9D:8B22` | LZ14 | 728 | 1024 |  |  |
| `0x0E8DFA` | `$9D:8DFA` | LZ14 | 760 | 1024 |  |  |
| `0x0E90F2` | `$9D:90F2` | LZ14 | 788 | 1024 |  |  |
| `0x0E9406` | `$9D:9406` | LZ14 | 724 | 1024 |  |  |
| `0x0E96DA` | `$9D:96DA` | LZ14 | 689 | 1024 |  |  |
| `0x0E998B` | `$9D:998B` | LZ14 | 6579 | 15264 |  |  |
| `0x0EB33E` | `$9D:B33E` | LZ14 | 887 | 1024 | 4bpp |  |
| `0x0EB6B5` | `$9D:B6B5` | LZ14 | 801 | 1024 |  |  |
| `0x0EB9D6` | `$9D:B9D6` | LZ14 | 873 | 1024 |  |  |
| `0x0EBD3F` | `$9D:BD3F` | LZ14 | 726 | 1024 |  |  |
| `0x0EC015` | `$9D:C015` | LZ14 | 756 | 1024 |  |  |
| `0x0EC309` | `$9D:C309` | LZ14 | 793 | 1024 | 4bpp |  |
| `0x0EC622` | `$9D:C622` | LZ14 | 729 | 1024 |  |  |
| `0x0EC8FB` | `$9D:C8FB` | LZ14 | 697 | 1024 |  |  |
| `0x0ECCD0` | `$9D:CCD0` | LZ14 | 3965 | 8192 | 4bpp |  |
| `0x0EDC4D` | `$9D:DC4D` | LZ14 | 2659 | 4960 | 4bpp |  |
| `0x0EE6B0` | `$9D:E6B0` | LZ14 | 3278 | 8192 | 4bpp |  |
| `0x0EF37E` | `$9D:F37E` | LZ14 | 659 | 2048 |  | `0x0393AB` |
| `0x0EF611` | `$9D:F611` | LZ14 | 928 | 2048 |  | `0x0393B5` |
| `0x0EF9B1` | `$9D:F9B1` | LZ14 | 928 | 2048 |  | `0x0393BA` |
| `0x0F0000` | `$9E:8000` | LZ14 | 568 | 2048 |  | `0x039509` |
| `0x0F0238` | `$9E:8238` | LZ14 | 660 | 2048 |  | `0x03950E` |
| `0x0F04CC` | `$9E:84CC` | LZ14 | 689 | 2048 |  | `0x039513` |
| `0x0F077D` | `$9E:877D` | LZ14 | 597 | 2048 |  | `0x039518` |
| `0x0F09D2` | `$9E:89D2` | LZ14 | 732 | 2048 |  | `0x03951D` |
| `0x0F0CAE` | `$9E:8CAE` | LZ14 | 469 | 2048 |  | `0x039522` |
| `0x0F0E83` | `$9E:8E83` | LZ14 | 718 | 2048 |  | `0x039527` |
| `0x0F1151` | `$9E:9151` | LZ14 | 593 | 2048 |  | `0x03952C` |
| `0x0F13A2` | `$9E:93A2` | LZ14 | 473 | 2048 |  | `0x039531` |
| `0x0F157B` | `$9E:957B` | LZ14 | 724 | 2048 | 3bpp | `0x039536` |
| `0x0F184F` | `$9E:984F` | LZ14 | 948 | 2048 |  | `0x03953B` |
| `0x0F1C03` | `$9E:9C03` | LZ14 | 814 | 2048 |  | `0x039540` |
| `0x0F1F31` | `$9E:9F31` | LZ14 | 732 | 2048 |  | `0x039545` |
| `0x0F220D` | `$9E:A20D` | LZ14 | 917 | 2048 |  | `0x03954A` |
| `0x0F25A2` | `$9E:A5A2` | LZ14 | 702 | 2048 |  | `0x03954F` |
| `0x0F2860` | `$9E:A860` | LZ14 | 1071 | 2048 |  | `0x039554` |
| `0x0F2C8F` | `$9E:AC8F` | LZ14 | 752 | 2048 |  | `0x039559` |
| `0x0F2F7F` | `$9E:AF7F` | LZ14 | 905 | 2048 |  | `0x03955E` |
| `0x0F3308` | `$9E:B308` | LZ14 | 995 | 2048 |  | `0x039563` |
| `0x0F36EB` | `$9E:B6EB` | LZ14 | 732 | 2048 |  | `0x039568` |
| `0x0F3E00` | `$9E:BE00` | LZ14 | 3148 | 4224 | 4bpp |  |
| `0x0F4A4C` | `$9E:CA4C` | LZ14 | 2308 | 3456 |  |  |
| `0x0F54AA` | `$9E:D4AA` | LZ14 | 582 | 2048 |  | `0x03944B` |
| `0x0F56F0` | `$9E:D6F0` | LZ14 | 570 | 2048 |  | `0x039446` |
| `0x0F6315` | `$9E:E315` | LZ14 | 308 | 2048 |  | `0x0394FF` |
| `0x0F6500` | `$9E:E500` | LZ14 | 293 | 2048 |  | `0x039504` |
| `0x0F6800` | `$9E:E800` | LZ14 | 1068 | 1920 | 4bpp |  |
| `0x0F6C2C` | `$9E:EC2C` | LZ14 | 977 | 1920 | 4bpp |  |
| `0x0F6FFD` | `$9E:EFFD` | LZ14 | 652 | 2048 | 4bpp | `0x0394FA` |
| `0x0FE900` | `$9F:E900` | LZ14 | 468 | 2048 |  | `0x0394E6` |
| `0x0FEAD4` | `$9F:EAD4` | LZ14 | 467 | 2048 |  | `0x0394EB` |
| `0x0FECA7` | `$9F:ECA7` | LZ14 | 684 | 2048 | 4bpp | `0x0394F0` |
| `0x0FF000` | `$9F:F000` | LZ14 | 317 | 2048 |  | `0x0394F5` |
| `0x0FF43E` | `$9F:F43E` | LZ14 | 292 | 2048 |  | `0x039450` |
| `0x0FF562` | `$9F:F562` | LZ14 | 309 | 2048 |  | `0x039455` |
| `0x0FF700` | `$9F:F700` | LZ14 | 374 | 512 |  |  |
| `0x138000` | `$A7:8000` | LZ14 | 330 | 2048 |  | `0x0393A6` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
10106E   702  2496   10132C  2115  7520   101B6F  2268  8064   10244B   297  1056
102574  3663 13024   1033C3  2520  8960   103D9B  3204 11392   104A1F  1665  5920
1051C9   747  2656   1054B4  2268  8064   105E44  2232  7936   1066FC  2079  7392
106F1B  1827  6496   1076A1  2340  8320   10A163   711  2528   10A7D2  3564 12672
10C266  2061  7328   10CA73   675  2400   10CD16  2511  8928
```
