# Tales of Phantasia (Japan)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 6291456 bytes (0x600000), no copier header |
| CRC-32 | `E9946B84` |
| SHA-1 | `fdecb234f416eb1cc1924e4f3d52c080c5bcd8d0` |
| Mapping | ExHiROM |
| Listed in "Blocks" below | 1149 blocks, 2643983 bytes (42 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_TALES_OF_PHANTASIA` | 230 | `$C7:F4CF` | 1149 | 2643983 | 4570071 | graphics, tilemaps, data |
| `SC_TALES_TILEMAP` | 108 | `$C9:D974` | 120 |  |  | tilemaps, inside the previous blocks |
| `SC_SNES_BRR` | 114 | sound chip | 536 | 469179 | 1668192 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Most map pointers are themselves compressed: the block at `0x2F3800` holds one 256-byte header for each of the 544 maps. Word 0 is the base, then one 16-bit offset per map.
- Useful fields of a map header (3-byte pointers): +26 and +29 tilesets, +32 map, +35 and +38 metatile tables (compressed twice, see the last column but one), +41 raw palette of 0x70 colours, loaded from colour 0x10.
- Five raw blocks (type 0x80) cross a bank limit; the game reads them with another routine, so they were not compared with it: `0x12C568`, `0x17F627`, `0x1CCDE4`, `0x1D74D9`, `0x4A9E6A`.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x002ABE` | `$C0:2ABE` | 5 | 80 | 80 |
| `0x01EB4A` | `$C1:EB4A` | 3 | 18 | 11 |
| `0x098CD4` | `$C9:8CD4` | 16 | 4 | 4 |
| `0x280000` | `$E8:0000` | 3 | 100 | 100 |
| `0x2F3D36` | `$EF:3D36` | 5 | 14 | 6 |
| `0x2F5E0F` | `$EF:5E0F` | 7 | 9 | 6 |

## Not covered

- Some maps are stored as rectangular pieces, expanded by `$C6:7836`. Animated tiles are loaded separately.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Inside (`SC_TALES_TILEMAP`) | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x09E000` | `$C9:E000` | TALES_OF_PHANTASIA | 6191 | 11238 |  |  |  |
| `0x0D4DC0` | `$CD:4DC0` | TALES_OF_PHANTASIA | 17709 | 32768 | 4bpp |  |  |
| `0x0DD7ED` | `$CD:D7ED` | TALES_OF_PHANTASIA | 10199 | 32768 | 4bpp |  |  |
| `0x0EBDE0` | `$CE:BDE0` | TALES_OF_PHANTASIA | 15026 | 32768 | 4bpp |  |  |
| `0x0F3A60` | `$CF:3A60` | TALES_OF_PHANTASIA | 14866 | 32768 | 4bpp |  |  |
| `0x0FAE52` | `$CF:AE52` | TALES_OF_PHANTASIA | 14749 | 32768 | 4bpp |  |  |
| `0x103980` | `$D0:3980` | TALES_OF_PHANTASIA | 14275 | 32768 | 4bpp |  |  |
| `0x107143` | `$D0:7143` | TALES_OF_PHANTASIA | 13803 | 32768 | 4bpp |  |  |
| `0x10FE8E` | `$D0:FE8E` | TALES_OF_PHANTASIA | 331 | 1024 | 4bpp |  |  |
| `0x110000` | `$D1:0000` | TALES_OF_PHANTASIA | 13512 | 16384 | 4bpp |  |  |
| `0x1134C8` | `$D1:34C8` | TALES_OF_PHANTASIA | 12805 | 16384 | 4bpp |  |  |
| `0x1198CD` | `$D1:98CD` | TALES_OF_PHANTASIA | 12611 | 32768 | 4bpp |  |  |
| `0x11FB50` | `$D1:FB50` | TALES_OF_PHANTASIA | 1162 | 2048 |  |  | `0x01EB7A` |
| `0x12C568` | `$D2:C568` | TALES_OF_PHANTASIA | 32777 | 32768 |  |  |  |
| `0x13E749` | `$D3:E749` | TALES_OF_PHANTASIA | 6313 | 12288 | 4bpp |  |  |
| `0x142A80` | `$D4:2A80` | TALES_OF_PHANTASIA | 10857 | 16384 | 4bpp |  |  |
| `0x1454E9` | `$D4:54E9` | TALES_OF_PHANTASIA | 10792 | 14336 | 4bpp |  |  |
| `0x147F11` | `$D4:7F11` | TALES_OF_PHANTASIA | 10693 | 24256 |  |  | `0x01EB74` |
| `0x152620` | `$D5:2620` | TALES_OF_PHANTASIA | 9572 | 16384 | 4bpp |  |  |
| `0x159644` | `$D5:9644` | TALES_OF_PHANTASIA | 9352 | 32768 | 4bpp |  |  |
| `0x15DF4C` | `$D5:DF4C` | TALES_OF_PHANTASIA | 8188 | 32768 | 4bpp |  |  |
| `0x15FF48` | `$D5:FF48` | TALES_OF_PHANTASIA | 164 | 1024 |  |  |  |
| `0x160000` | `$D6:0000` | TALES_OF_PHANTASIA | 9295 | 14336 | 4bpp |  |  |
| `0x16486F` | `$D6:486F` | TALES_OF_PHANTASIA | 9229 | 11264 | 4bpp |  |  |
| `0x166C7C` | `$D6:6C7C` | TALES_OF_PHANTASIA | 8687 | 14336 | 4bpp |  |  |
| `0x16B00B` | `$D6:B00B` | TALES_OF_PHANTASIA | 8592 | 14336 | 4bpp |  |  |
| `0x16D19B` | `$D6:D19B` | TALES_OF_PHANTASIA | 8151 | 16384 | 4bpp |  |  |
| `0x170000` | `$D7:0000` | TALES_OF_PHANTASIA | 8044 | 8192 | 4bpp |  |  |
| `0x171F6C` | `$D7:1F6C` | TALES_OF_PHANTASIA | 7865 | 12288 | 4bpp |  |  |
| `0x173E25` | `$D7:3E25` | TALES_OF_PHANTASIA | 7843 | 15360 | 4bpp |  |  |
| `0x179968` | `$D7:9968` | TALES_OF_PHANTASIA | 7685 | 16384 | 4bpp |  |  |
| `0x17B76D` | `$D7:B76D` | TALES_OF_PHANTASIA | 7677 | 16384 | 4bpp |  |  |
| `0x17E97E` | `$D7:E97E` | TALES_OF_PHANTASIA | 137 | 128 |  |  |  |
| `0x17F627` | `$D7:F627` | TALES_OF_PHANTASIA | 32777 | 32768 |  |  |  |
| `0x18AAD0` | `$D8:AAD0` | TALES_OF_PHANTASIA | 6999 | 8192 | 4bpp |  |  |
| `0x18C627` | `$D8:C627` | TALES_OF_PHANTASIA | 6947 | 16384 |  |  |  |
| `0x190000` | `$D9:0000` | TALES_OF_PHANTASIA | 6874 | 18432 |  |  | `0x01EB71` |
| `0x199D9A` | `$D9:9D9A` | TALES_OF_PHANTASIA | 6499 | 12288 | 4bpp |  |  |
| `0x19B6FD` | `$D9:B6FD` | TALES_OF_PHANTASIA | 6387 | 16384 | 4bpp |  |  |
| `0x19FFB0` | `$D9:FFB0` | TALES_OF_PHANTASIA | 76 | 1024 |  |  |  |
| `0x1A8FE8` | `$DA:8FE8` | TALES_OF_PHANTASIA | 5835 | 8192 | 4bpp |  |  |
| `0x1AE6B3` | `$DA:E6B3` | TALES_OF_PHANTASIA | 5312 | 16384 | 4bpp |  |  |
| `0x1BA0E0` | `$DB:A0E0` | TALES_OF_PHANTASIA | 4970 | 8192 | 4bpp |  |  |
| `0x1C0000` | `$DC:0000` | TALES_OF_PHANTASIA | 4592 | 12288 | 4bpp |  |  |
| `0x1C3590` | `$DC:3590` | TALES_OF_PHANTASIA | 4534 | 8192 |  |  | `0x01EB4A` |
| `0x1C7B66` | `$DC:7B66` | TALES_OF_PHANTASIA | 4217 | 8192 | 4bpp |  |  |
| `0x1CAC9F` | `$DC:AC9F` | TALES_OF_PHANTASIA | 4185 | 10240 | 4bpp |  |  |
| `0x1CBCF8` | `$DC:BCF8` | TALES_OF_PHANTASIA | 4179 | 11200 |  |  | `0x01EB6B` |
| `0x1CCDE4` | `$DC:CDE4` | TALES_OF_PHANTASIA | 32777 | 32768 | 4bpp |  |  |
| `0x1D5A22` | `$DD:5A22` | TALES_OF_PHANTASIA | 3600 | 16384 | 4bpp |  |  |
| `0x1D74D9` | `$DD:74D9` | TALES_OF_PHANTASIA | 49161 | 49152 |  |  |  |
| `0x1EAD77` | `$DE:AD77` | TALES_OF_PHANTASIA | 2661 | 5120 | 4bpp |  |  |
| `0x1EC23C` | `$DE:C23C` | TALES_OF_PHANTASIA | 2547 | 3072 |  |  |  |
| `0x1EDFCF` | `$DE:DFCF` | TALES_OF_PHANTASIA | 2494 | 8192 |  |  |  |
| `0x1EF32D` | `$DE:F32D` | TALES_OF_PHANTASIA | 2439 | 5520 |  |  | `0x01EB62` |
| `0x1F0000` | `$DF:0000` | TALES_OF_PHANTASIA | 2404 | 5120 |  |  |  |
| `0x1F12A4` | `$DF:12A4` | TALES_OF_PHANTASIA | 2343 | 8064 |  |  | `0x01EB56` |
| `0x1F2E0B` | `$DF:2E0B` | TALES_OF_PHANTASIA | 2318 | 3072 |  |  | `0x01EB77` |
| `0x1F4019` | `$DF:4019` | TALES_OF_PHANTASIA | 2274 | 5632 |  |  |  |
| `0x1F639B` | `$DF:639B` | TALES_OF_PHANTASIA | 2255 | 2816 |  |  | `0x01EB5F` |
| `0x1F752A` | `$DF:752A` | TALES_OF_PHANTASIA | 2218 | 4096 |  |  | `0x01EB7D` |
| `0x1F8654` | `$DF:8654` | TALES_OF_PHANTASIA | 2170 | 9280 |  |  |  |
| `0x1F972E` | `$DF:972E` | TALES_OF_PHANTASIA | 2133 | 8192 |  |  | `0x01EB53` |
| `0x1FB003` | `$DF:B003` | TALES_OF_PHANTASIA | 2106 | 10240 | 4bpp |  |  |
| `0x1FFF3D` | `$DF:FF3D` | TALES_OF_PHANTASIA | 142 | 1024 |  |  |  |
| `0x200780` | `$E0:0780` | TALES_OF_PHANTASIA | 1792 | 4096 | 4bpp |  |  |
| `0x203F83` | `$E0:3F83` | TALES_OF_PHANTASIA | 49225 | 49216 | 4bpp |  |  |
| `0x22FF9F` | `$E2:FF9F` | TALES_OF_PHANTASIA | 88 | 120 |  |  | `0x002ABE` |
| `0x28012C` | `$E8:012C` | TALES_OF_PHANTASIA | 8076 | 11574 |  |  | `0x2800C6` |
| `0x2820B8` | `$E8:20B8` | TALES_OF_PHANTASIA | 7038 | 9119 |  |  | `0x280099` |
| `0x283C36` | `$E8:3C36` | TALES_OF_PHANTASIA | 6700 | 9720 |  |  | `0x28004E` |
| `0x285662` | `$E8:5662` | TALES_OF_PHANTASIA | 6459 | 8928 |  |  | `0x2800EA` |
| `0x286F9D` | `$E8:6F9D` | TALES_OF_PHANTASIA | 6222 | 9141 |  |  | `0x2800DE` |
| `0x2887EB` | `$E8:87EB` | TALES_OF_PHANTASIA | 6083 | 7819 |  |  | `0x280081` |
| `0x289FAE` | `$E8:9FAE` | TALES_OF_PHANTASIA | 6037 | 8089 |  |  | `0x2800B7` |
| `0x28B743` | `$E8:B743` | TALES_OF_PHANTASIA | 5928 | 7965 |  |  | `0x28007E` |
| `0x28CE6B` | `$E8:CE6B` | TALES_OF_PHANTASIA | 5731 | 8241 |  |  | `0x2800F0` |
| `0x28E4CE` | `$E8:E4CE` | TALES_OF_PHANTASIA | 5674 | 7463 |  |  | `0x28006F` |
| `0x28FAF8` | `$E8:FAF8` | TALES_OF_PHANTASIA | 1283 | 1813 |  |  | `0x2800CF` |
| `0x290000` | `$E9:0000` | TALES_OF_PHANTASIA | 5643 | 7399 |  |  | `0x2800B1` |
| `0x29160B` | `$E9:160B` | TALES_OF_PHANTASIA | 5637 | 7868 |  |  | `0x2800B4` |
| `0x292C10` | `$E9:2C10` | TALES_OF_PHANTASIA | 5544 | 7124 |  |  | `0x280033` |
| `0x2941B8` | `$E9:41B8` | TALES_OF_PHANTASIA | 5394 | 7498 |  |  | `0x2800CC` |
| `0x2956CA` | `$E9:56CA` | TALES_OF_PHANTASIA | 5367 | 7749 |  |  | `0x280060` |
| `0x296BC1` | `$E9:6BC1` | TALES_OF_PHANTASIA | 5312 | 7001 |  |  | `0x280027` |
| `0x298081` | `$E9:8081` | TALES_OF_PHANTASIA | 5213 | 6918 |  |  | `0x2800C3` |
| `0x2994DE` | `$E9:94DE` | TALES_OF_PHANTASIA | 4767 | 6121 |  |  | `0x280030` |
| `0x29A77D` | `$E9:A77D` | TALES_OF_PHANTASIA | 4633 | 6818 |  |  | `0x280114` |
| `0x29B996` | `$E9:B996` | TALES_OF_PHANTASIA | 4627 | 5765 |  |  | `0x2800AB` |
| `0x29CBA9` | `$E9:CBA9` | TALES_OF_PHANTASIA | 4533 | 7389 |  |  | `0x280126` |
| `0x29DD5E` | `$E9:DD5E` | TALES_OF_PHANTASIA | 4472 | 6172 |  |  | `0x2800AE` |
| `0x29EED6` | `$E9:EED6` | TALES_OF_PHANTASIA | 4346 | 5560 |  |  | `0x28004B` |
| `0x2A0000` | `$EA:0000` | TALES_OF_PHANTASIA | 4314 | 5764 |  |  | `0x280063` |
| `0x2A10DA` | `$EA:10DA` | TALES_OF_PHANTASIA | 4132 | 5045 |  |  | `0x280105` |
| `0x2A20FE` | `$EA:20FE` | TALES_OF_PHANTASIA | 4114 | 5344 |  |  | `0x280093` |
| `0x2A3110` | `$EA:3110` | TALES_OF_PHANTASIA | 4109 | 5375 |  |  | `0x280096` |
| `0x2A411D` | `$EA:411D` | TALES_OF_PHANTASIA | 4107 | 5027 |  |  | `0x2800A5` |
| `0x2A5128` | `$EA:5128` | TALES_OF_PHANTASIA | 4104 | 5707 |  |  | `0x280024` |
| `0x2A6130` | `$EA:6130` | TALES_OF_PHANTASIA | 4096 | 5428 |  |  | `0x2800A8` |
| `0x2A7130` | `$EA:7130` | TALES_OF_PHANTASIA | 3992 | 4951 |  |  | `0x28006C` |
| `0x2A80C8` | `$EA:80C8` | TALES_OF_PHANTASIA | 3894 | 5633 |  |  | `0x280084` |
| `0x2A8FFE` | `$EA:8FFE` | TALES_OF_PHANTASIA | 3769 | 4818 |  |  | `0x28009C` |
| `0x2A9EB7` | `$EA:9EB7` | TALES_OF_PHANTASIA | 3742 | 5026 |  |  | `0x2800C0` |
| `0x2AAD55` | `$EA:AD55` | TALES_OF_PHANTASIA | 3712 | 5235 |  |  | `0x2800D2` |
| `0x2ABBD5` | `$EA:BBD5` | TALES_OF_PHANTASIA | 3678 | 5367 |  |  | `0x2800FC` |
| `0x2ACA33` | `$EA:CA33` | TALES_OF_PHANTASIA | 3599 | 4728 |  |  | `0x280102` |
| `0x2AD842` | `$EA:D842` | TALES_OF_PHANTASIA | 3565 | 4683 |  |  | `0x280057` |
| `0x2AE62F` | `$EA:E62F` | TALES_OF_PHANTASIA | 3556 | 4649 |  |  | `0x28005D` |
| `0x2AF413` | `$EA:F413` | TALES_OF_PHANTASIA | 3047 | 3951 |  |  | `0x28003F` |
| `0x2B0000` | `$EB:0000` | TALES_OF_PHANTASIA | 3477 | 4539 |  |  | `0x28008A` |
| `0x2B0D95` | `$EB:0D95` | TALES_OF_PHANTASIA | 3441 | 4665 |  |  | `0x280066` |
| `0x2B1B06` | `$EB:1B06` | TALES_OF_PHANTASIA | 3377 | 4228 |  |  | `0x2800D5` |
| `0x2B2837` | `$EB:2837` | TALES_OF_PHANTASIA | 3366 | 4095 |  |  | `0x2800A2` |
| `0x2B355D` | `$EB:355D` | TALES_OF_PHANTASIA | 3361 | 4572 |  |  | `0x2800F6` |
| `0x2B427E` | `$EB:427E` | TALES_OF_PHANTASIA | 3334 | 4082 |  |  | `0x28009F` |
| `0x2B4F84` | `$EB:4F84` | TALES_OF_PHANTASIA | 3323 | 4292 |  |  | `0x28002D` |
| `0x2B5C7F` | `$EB:5C7F` | TALES_OF_PHANTASIA | 3302 | 4452 |  |  | `0x28002A` |
| `0x2B6965` | `$EB:6965` | TALES_OF_PHANTASIA | 3289 | 5152 |  |  | `0x28005A` |
| `0x2B763E` | `$EB:763E` | TALES_OF_PHANTASIA | 3274 | 4151 |  |  | `0x280090` |
| `0x2B8308` | `$EB:8308` | TALES_OF_PHANTASIA | 3117 | 4205 |  |  | `0x2800DB` |
| `0x2B8F35` | `$EB:8F35` | TALES_OF_PHANTASIA | 3058 | 3726 |  |  | `0x2800BD` |
| `0x2B9B27` | `$EB:9B27` | TALES_OF_PHANTASIA | 2995 | 3872 |  |  | `0x280069` |
| `0x2BA6DA` | `$EB:A6DA` | TALES_OF_PHANTASIA | 2946 | 3848 |  |  | `0x28010E` |
| `0x2BB25C` | `$EB:B25C` | TALES_OF_PHANTASIA | 2914 | 3839 |  |  | `0x280087` |
| `0x2BBDBE` | `$EB:BDBE` | TALES_OF_PHANTASIA | 2877 | 3674 |  |  | `0x2800C9` |
| `0x2BC8FB` | `$EB:C8FB` | TALES_OF_PHANTASIA | 2828 | 3598 |  |  | `0x280051` |
| `0x2BD407` | `$EB:D407` | TALES_OF_PHANTASIA | 2643 | 3591 |  |  | `0x2800D8` |
| `0x2BDE5A` | `$EB:DE5A` | TALES_OF_PHANTASIA | 2495 | 3101 |  |  | `0x280054` |
| `0x2BE819` | `$EB:E819` | TALES_OF_PHANTASIA | 2481 | 3046 |  |  | `0x280048` |
| `0x2BF1CA` | `$EB:F1CA` | TALES_OF_PHANTASIA | 2468 | 3626 |  |  | `0x280108` |
| `0x2BFB6E` | `$EB:FB6E` | TALES_OF_PHANTASIA | 1153 | 1308 |  |  | `0x28007B` |
| `0x2C0000` | `$EC:0000` | TALES_OF_PHANTASIA | 2467 | 3254 |  |  | `0x28011A` |
| `0x2C09A3` | `$EC:09A3` | TALES_OF_PHANTASIA | 2368 | 3351 |  |  | `0x28003C` |
| `0x2C12E3` | `$EC:12E3` | TALES_OF_PHANTASIA | 2223 | 2684 |  |  | `0x2800BA` |
| `0x2C1B92` | `$EC:1B92` | TALES_OF_PHANTASIA | 2204 | 2827 |  |  | `0x28001E` |
| `0x2C242E` | `$EC:242E` | TALES_OF_PHANTASIA | 2194 | 2480 |  |  | `0x2800E7` |
| `0x2C2CC0` | `$EC:2CC0` | TALES_OF_PHANTASIA | 2092 | 2510 |  |  | `0x28000F` |
| `0x2C34EC` | `$EC:34EC` | TALES_OF_PHANTASIA | 1983 | 2331 |  |  | `0x28008D` |
| `0x2C3CAB` | `$EC:3CAB` | TALES_OF_PHANTASIA | 1972 | 2393 |  |  | `0x2800E4` |
| `0x2C445F` | `$EC:445F` | TALES_OF_PHANTASIA | 1949 | 2505 |  |  | `0x2800FF` |
| `0x2C4BFC` | `$EC:4BFC` | TALES_OF_PHANTASIA | 1795 | 2220 |  |  | `0x280012` |
| `0x2C52FF` | `$EC:52FF` | TALES_OF_PHANTASIA | 1530 | 1813 |  |  | `0x28011D` |
| `0x2C58F9` | `$EC:58F9` | TALES_OF_PHANTASIA | 1517 | 2063 |  |  | `0x2800ED` |
| `0x2C5EE6` | `$EC:5EE6` | TALES_OF_PHANTASIA | 1500 | 2032 |  |  | `0x280021` |
| `0x2C64C2` | `$EC:64C2` | TALES_OF_PHANTASIA | 1485 | 1710 |  |  | `0x28000C` |
| `0x2C6A8F` | `$EC:6A8F` | TALES_OF_PHANTASIA | 1436 | 1806 |  |  | `0x280045` |
| `0x2C702B` | `$EC:702B` | TALES_OF_PHANTASIA | 1418 | 1718 |  |  | `0x280006` |
| `0x2C75B5` | `$EC:75B5` | TALES_OF_PHANTASIA | 1400 | 1828 |  |  | `0x280117` |
| `0x2C7B2D` | `$EC:7B2D` | TALES_OF_PHANTASIA | 1357 | 1516 |  |  | `0x2800E1` |
| `0x2C807A` | `$EC:807A` | TALES_OF_PHANTASIA | 1318 | 1466 |  |  | `0x2800F9` |
| `0x2C85A0` | `$EC:85A0` | TALES_OF_PHANTASIA | 1289 | 1478 |  |  | `0x28010B` |
| `0x2C8AA9` | `$EC:8AA9` | TALES_OF_PHANTASIA | 1247 | 1422 |  |  | `0x280018` |
| `0x2C8F88` | `$EC:8F88` | TALES_OF_PHANTASIA | 1210 | 1402 |  |  | `0x280042` |
| `0x2C9442` | `$EC:9442` | TALES_OF_PHANTASIA | 1208 | 1376 |  |  | `0x2800F3` |
| `0x2C98FA` | `$EC:98FA` | TALES_OF_PHANTASIA | 1204 | 1504 |  |  | `0x280000` |
| `0x2C9DAE` | `$EC:9DAE` | TALES_OF_PHANTASIA | 1140 | 1452 |  |  | `0x280015` |
| `0x2CA222` | `$EC:A222` | TALES_OF_PHANTASIA | 1027 | 1313 |  |  | `0x280072` |
| `0x2CA625` | `$EC:A625` | TALES_OF_PHANTASIA | 1006 | 1094 |  |  | `0x280009` |
| `0x2CAA13` | `$EC:AA13` | TALES_OF_PHANTASIA | 927 | 1284 |  |  | `0x280036` |
| `0x2CADB2` | `$EC:ADB2` | TALES_OF_PHANTASIA | 836 | 973 |  |  | `0x280075` |
| `0x2CB0F6` | `$EC:B0F6` | TALES_OF_PHANTASIA | 697 | 738 |  |  | `0x280039` |
| `0x2CB3AF` | `$EC:B3AF` | TALES_OF_PHANTASIA | 661 | 688 |  |  | `0x280078` |
| `0x2CB644` | `$EC:B644` | TALES_OF_PHANTASIA | 573 | 628 |  |  | `0x28001B` |
| `0x2CB881` | `$EC:B881` | TALES_OF_PHANTASIA | 565 | 618 |  |  | `0x280111` |
| `0x2CBAB6` | `$EC:BAB6` | TALES_OF_PHANTASIA | 547 | 603 |  |  | `0x280120` |
| `0x2CBCD9` | `$EC:BCD9` | TALES_OF_PHANTASIA | 408 | 429 |  |  | `0x280003` |
| `0x2CBE71` | `$EC:BE71` | TALES_OF_PHANTASIA | 250 | 251 |  |  | `0x280123` |
| `0x2CBF6B` | `$EC:BF6B` | TALES_OF_PHANTASIA | 198 | 189 |  |  | `0x280129` |
| `0x2CD000` | `$EC:D000` | TALES_OF_PHANTASIA | 10832 | 33280 |  |  |  |
| `0x2CFA50` | `$EC:FA50` | TALES_OF_PHANTASIA | 1353 | 2048 | 4bpp |  |  |
| `0x2CFF99` | `$EC:FF99` | TALES_OF_PHANTASIA | 93 | 256 |  |  |  |
| `0x2DC006` | `$ED:C006` | TALES_OF_PHANTASIA | 10107 | 16384 | 4bpp |  |  |
| `0x2DFA68` | `$ED:FA68` | TALES_OF_PHANTASIA | 1152 | 3072 | 4bpp |  |  |
| `0x2DFEE8` | `$ED:FEE8` | TALES_OF_PHANTASIA | 279 | 1024 | 4bpp |  |  |
| `0x2E2123` | `$EE:2123` | TALES_OF_PHANTASIA | 7410 | 33280 | 4bpp |  |  |
| `0x2E5A15` | `$EE:5A15` | TALES_OF_PHANTASIA | 6697 | 10240 | 4bpp |  |  |
| `0x2E743E` | `$EE:743E` | TALES_OF_PHANTASIA | 4169 | 5120 | 4bpp |  |  |
| `0x2E8487` | `$EE:8487` | TALES_OF_PHANTASIA | 3901 | 6144 | 4bpp |  |  |
| `0x2E9FC4` | `$EE:9FC4` | TALES_OF_PHANTASIA | 2513 | 3072 |  |  |  |
| `0x2EA995` | `$EE:A995` | TALES_OF_PHANTASIA | 2484 | 8192 |  |  |  |
| `0x2EC349` | `$EE:C349` | TALES_OF_PHANTASIA | 1957 | 4096 | 4bpp |  |  |
| `0x2ECAEE` | `$EE:CAEE` | TALES_OF_PHANTASIA | 1650 | 4096 | 4bpp |  |  |
| `0x2ED160` | `$EE:D160` | TALES_OF_PHANTASIA | 1609 | 2048 | 4bpp |  |  |
| `0x2ED7A9` | `$EE:D7A9` | TALES_OF_PHANTASIA | 1537 | 3072 | 4bpp |  |  |
| `0x2EE3AA` | `$EE:E3AA` | TALES_OF_PHANTASIA | 1085 | 2048 | 4bpp |  |  |
| `0x2EE7E7` | `$EE:E7E7` | TALES_OF_PHANTASIA | 1065 | 2048 | 4bpp |  |  |
| `0x2EEC10` | `$EE:EC10` | TALES_OF_PHANTASIA | 1056 | 2048 |  |  |  |
| `0x2EFC30` | `$EE:FC30` | TALES_OF_PHANTASIA | 917 | 1024 | 4bpp |  |  |
| `0x2F1C00` | `$EF:1C00` | TALES_OF_PHANTASIA | 978 | 4096 |  |  |  |
| `0x2F1FD2` | `$EF:1FD2` | TALES_OF_PHANTASIA | 805 | 2048 | 4bpp |  |  |
| `0x2F22F7` | `$EF:22F7` | TALES_OF_PHANTASIA | 764 | 2048 |  |  |  |
| `0x2F25F3` | `$EF:25F3` | TALES_OF_PHANTASIA | 611 | 4096 |  |  |  |
| `0x2F2856` | `$EF:2856` | TALES_OF_PHANTASIA | 534 | 1024 | 4bpp |  |  |
| `0x2F2A6C` | `$EF:2A6C` | TALES_OF_PHANTASIA | 524 | 2048 |  |  |  |
| `0x2F3078` | `$EF:3078` | TALES_OF_PHANTASIA | 505 | 1024 | 4bpp |  |  |
| `0x2F33F1` | `$EF:33F1` | TALES_OF_PHANTASIA | 283 | 1024 |  |  |  |
| `0x2F370C` | `$EF:370C` | TALES_OF_PHANTASIA | 129 | 256 |  |  |  |
| `0x2F3800` | `$EF:3800` | TALES_OF_PHANTASIA | 12621 | 47104 |  |  |  |
| `0x33BA66` | `$F3:BA66` | TALES_OF_PHANTASIA | 10991 | 14551 |  |  |  |
| `0x36FF33` | `$F6:FF33` | TALES_OF_PHANTASIA | 138 | 174 |  |  | `0x002C44` |
| `0x3823DC` | `$F8:23DC` | TALES_OF_PHANTASIA | 4299 | 6400 |  |  | `0x002BA4` |
| `0x38EFAF` | `$F8:EFAF` | TALES_OF_PHANTASIA | 3734 | 7270 | 4bpp |  | `0x002AC3` |
| `0x391C95` | `$F9:1C95` | TALES_OF_PHANTASIA | 3623 | 7649 |  |  | `0x002B4A` |
| `0x396F77` | `$F9:6F77` | TALES_OF_PHANTASIA | 3372 | 6735 |  |  | `0x002C12` |
| `0x397CA3` | `$F9:7CA3` | TALES_OF_PHANTASIA | 3342 | 6373 | 4bpp |  | `0x002C1C` |
| `0x3989B1` | `$F9:89B1` | TALES_OF_PHANTASIA | 3332 | 7505 | 4bpp |  | `0x002B86` |
| `0x39A3B7` | `$F9:A3B7` | TALES_OF_PHANTASIA | 3325 | 7795 | 4bpp |  | `0x002C21` |
| `0x39B0B4` | `$F9:B0B4` | TALES_OF_PHANTASIA | 3306 | 6162 |  |  | `0x002B31` |
| `0x3A60E4` | `$FA:60E4` | TALES_OF_PHANTASIA | 3056 | 5033 |  |  | `0x002ACD` |
| `0x3A78B6` | `$FA:78B6` | TALES_OF_PHANTASIA | 3029 | 6057 |  |  | `0x002B36` |
| `0x3A905B` | `$FA:905B` | TALES_OF_PHANTASIA | 3011 | 6522 |  |  | `0x002B68` |
| `0x3ACAC5` | `$FA:CAC5` | TALES_OF_PHANTASIA | 2951 | 5747 |  |  | `0x002AE1` |
| `0x3AD64C` | `$FA:D64C` | TALES_OF_PHANTASIA | 2935 | 6703 | 4bpp |  | `0x002B81` |
| `0x3B0000` | `$FB:0000` | TALES_OF_PHANTASIA | 2889 | 5972 |  |  | `0x002B8B` |
| `0x3B0B49` | `$FB:0B49` | TALES_OF_PHANTASIA | 2887 | 6960 | 4bpp |  | `0x002BFE` |
| `0x3B1690` | `$FB:1690` | TALES_OF_PHANTASIA | 2882 | 6314 | 4bpp |  | `0x002AC8` |
| `0x3B3849` | `$FB:3849` | TALES_OF_PHANTASIA | 2861 | 4977 |  |  | `0x002C17` |
| `0x3B4376` | `$FB:4376` | TALES_OF_PHANTASIA | 2852 | 7115 | 4bpp |  | `0x002B1D` |
| `0x3B4E9A` | `$FB:4E9A` | TALES_OF_PHANTASIA | 2851 | 6454 | 4bpp |  | `0x002B72` |
| `0x3B59BD` | `$FB:59BD` | TALES_OF_PHANTASIA | 2830 | 4908 |  |  | `0x002AD2` |
| `0x3B85A1` | `$FB:85A1` | TALES_OF_PHANTASIA | 2730 | 6328 | 4bpp |  | `0x002B7C` |
| `0x3BAF68` | `$FB:AF68` | TALES_OF_PHANTASIA | 2635 | 6143 | 4bpp |  | `0x002B45` |
| `0x3BB9B3` | `$FB:B9B3` | TALES_OF_PHANTASIA | 2611 | 5650 | 4bpp |  | `0x002BD6` |
| `0x3BE23D` | `$FB:E23D` | TALES_OF_PHANTASIA | 2562 | 5003 | 4bpp |  | `0x002B4F` |
| `0x3C13D4` | `$FC:13D4` | TALES_OF_PHANTASIA | 2538 | 6744 | 4bpp |  | `0x002B77` |
| `0x3C3ADA` | `$FC:3ADA` | TALES_OF_PHANTASIA | 2438 | 4271 |  |  | `0x002ADC` |
| `0x3C68B1` | `$FC:68B1` | TALES_OF_PHANTASIA | 2275 | 3610 |  |  | `0x002B27` |
| `0x3C7A43` | `$FC:7A43` | TALES_OF_PHANTASIA | 2219 | 3847 |  |  | `0x002AD7` |
| `0x3C82EE` | `$FC:82EE` | TALES_OF_PHANTASIA | 2202 | 4184 |  |  | `0x002AF0` |
| `0x3C8B88` | `$FC:8B88` | TALES_OF_PHANTASIA | 2170 | 3464 |  |  | `0x002B63` |
| `0x3C9402` | `$FC:9402` | TALES_OF_PHANTASIA | 2167 | 2700 |  |  | `0x002B22` |
| `0x3CBE0C` | `$FC:BE0C` | TALES_OF_PHANTASIA | 2120 | 3768 | 4bpp |  | `0x002AEB` |
| `0x3CCE8E` | `$FC:CE8E` | TALES_OF_PHANTASIA | 2099 | 4045 | 4bpp |  | `0x002BDB` |
| `0x3CD6C1` | `$FC:D6C1` | TALES_OF_PHANTASIA | 2069 | 4129 | 4bpp |  | `0x002B90` |
| `0x3CDED6` | `$FC:DED6` | TALES_OF_PHANTASIA | 2023 | 3846 | 4bpp |  | `0x002B04` |
| `0x3CFE1E` | `$FC:FE1E` | TALES_OF_PHANTASIA | 481 | 843 |  |  | `0x002C03` |
| `0x3D07BC` | `$FD:07BC` | TALES_OF_PHANTASIA | 1937 | 3655 |  |  | `0x002AFA` |
| `0x3D16D3` | `$FD:16D3` | TALES_OF_PHANTASIA | 1898 | 4147 | 4bpp |  | `0x002B40` |
| `0x3D1E3D` | `$FD:1E3D` | TALES_OF_PHANTASIA | 1890 | 3373 |  |  | `0x002BF4` |
| `0x3D73E1` | `$FD:73E1` | TALES_OF_PHANTASIA | 1757 | 3536 | 4bpp |  | `0x002B0E` |
| `0x3D7ABE` | `$FD:7ABE` | TALES_OF_PHANTASIA | 1718 | 3642 |  |  | `0x002B09` |
| `0x3D8174` | `$FD:8174` | TALES_OF_PHANTASIA | 1681 | 3456 | 4bpp |  | `0x002BEA` |
| `0x3DA1D3` | `$FD:A1D3` | TALES_OF_PHANTASIA | 1632 | 2837 |  |  | `0x002AF5` |
| `0x3DAE7E` | `$FD:AE7E` | TALES_OF_PHANTASIA | 1586 | 3288 | 4bpp |  | `0x002B9F` |
| `0x3DB4B0` | `$FD:B4B0` | TALES_OF_PHANTASIA | 1585 | 2635 |  |  | `0x002B3B` |
| `0x3DC111` | `$FD:C111` | TALES_OF_PHANTASIA | 1565 | 3219 | 4bpp |  | `0x002AFF` |
| `0x3DD358` | `$FD:D358` | TALES_OF_PHANTASIA | 1554 | 1732 |  |  | `0x002B2C` |
| `0x3E1167` | `$FE:1167` | TALES_OF_PHANTASIA | 1465 | 2569 |  |  | `0x002AE6` |
| `0x3E1CD2` | `$FE:1CD2` | TALES_OF_PHANTASIA | 1449 | 2326 |  |  | `0x002C26` |
| `0x3E227B` | `$FE:227B` | TALES_OF_PHANTASIA | 1444 | 2223 | 4bpp |  | `0x002B5E` |
| `0x3E281F` | `$FE:281F` | TALES_OF_PHANTASIA | 1438 | 2436 |  |  | `0x002BA9` |
| `0x3E2DBD` | `$FE:2DBD` | TALES_OF_PHANTASIA | 1436 | 2884 |  |  | `0x002BF9` |
| `0x3E5E43` | `$FE:5E43` | TALES_OF_PHANTASIA | 1310 | 2548 |  |  | `0x002BCC` |
| `0x3E727F` | `$FE:727F` | TALES_OF_PHANTASIA | 1271 | 2711 | 4bpp |  | `0x002B54` |
| `0x3E8145` | `$FE:8145` | TALES_OF_PHANTASIA | 1234 | 2084 |  |  | `0x002BB8` |
| `0x3E8FA7` | `$FE:8FA7` | TALES_OF_PHANTASIA | 1221 | 2375 | 4bpp |  | `0x002B59` |
| `0x3E992B` | `$FE:992B` | TALES_OF_PHANTASIA | 1213 | 1959 | 4bpp |  | `0x002BE0` |
| `0x3E9DE8` | `$FE:9DE8` | TALES_OF_PHANTASIA | 1210 | 2095 | 4bpp |  | `0x002BAE` |
| `0x3EBDBD` | `$FE:BDBD` | TALES_OF_PHANTASIA | 1118 | 2410 |  |  | `0x002BE5` |
| `0x3EC677` | `$FE:C677` | TALES_OF_PHANTASIA | 1080 | 2151 | 4bpp |  | `0x002B18` |
| `0x3ECEDE` | `$FE:CEDE` | TALES_OF_PHANTASIA | 1067 | 1924 |  |  | `0x002BB3` |
| `0x3ED726` | `$FE:D726` | TALES_OF_PHANTASIA | 1013 | 1394 |  |  | `0x002BC7` |
| `0x3EE66D` | `$FE:E66D` | TALES_OF_PHANTASIA | 950 | 1923 | 4bpp |  | `0x002C3A` |
| `0x3EEA23` | `$FE:EA23` | TALES_OF_PHANTASIA | 943 | 1557 |  |  | `0x002BD1` |
| `0x3EF171` | `$FE:F171` | TALES_OF_PHANTASIA | 921 | 1758 |  |  | `0x002BBD` |
| `0x3F0000` | `$FF:0000` | TALES_OF_PHANTASIA | 899 | 1207 | 4bpp |  | `0x002B13`, `0x2F5E40` |
| `0x3F0383` | `$FF:0383` | TALES_OF_PHANTASIA | 890 | 1797 | 4bpp |  | `0x002C35` |
| `0x3F1411` | `$FF:1411` | TALES_OF_PHANTASIA | 815 | 1208 | 4bpp |  | `0x002B6D` |
| `0x3F1740` | `$FF:1740` | TALES_OF_PHANTASIA | 810 | 1380 |  |  | `0x002BC2` |
| `0x3F1D3A` | `$FF:1D3A` | TALES_OF_PHANTASIA | 683 | 989 |  |  | `0x002BEF` |
| `0x3F1FE5` | `$FF:1FE5` | TALES_OF_PHANTASIA | 670 | 1067 | 4bpp |  | `0x002C49` |
| `0x3F3513` | `$FF:3513` | TALES_OF_PHANTASIA | 404 | 544 |  |  | `0x002B9A` |
| `0x3F382A` | `$FF:382A` | TALES_OF_PHANTASIA | 334 | 531 |  |  | `0x002C0D` |
| `0x3F3AC5` | `$FF:3AC5` | TALES_OF_PHANTASIA | 309 | 439 |  |  | `0x002C2B` |
| `0x3F3BFA` | `$FF:3BFA` | TALES_OF_PHANTASIA | 283 | 345 |  |  | `0x002B95` |
| `0x3F3D15` | `$FF:3D15` | TALES_OF_PHANTASIA | 280 | 437 |  |  | `0x002C3F` |
| `0x3F3E2D` | `$FF:3E2D` | TALES_OF_PHANTASIA | 252 | 391 |  |  | `0x002C30` |
| `0x3F400A` | `$FF:400A` | TALES_OF_PHANTASIA | 223 | 285 |  |  | `0x002C08` |
| `0x3F4EA0` | `$FF:4EA0` | TALES_OF_PHANTASIA | 791 | 2304 |  |  |  |
| `0x3F51B7` | `$FF:51B7` | TALES_OF_PHANTASIA | 776 | 2048 | 4bpp |  |  |
| `0x3F54BF` | `$FF:54BF` | TALES_OF_PHANTASIA | 770 | 3072 | 4bpp |  |  |
| `0x3F71C1` | `$FF:71C1` | TALES_OF_PHANTASIA | 700 | 2816 | 4bpp |  |  |
| `0x3F82DD` | `$FF:82DD` | TALES_OF_PHANTASIA | 570 | 1536 |  |  |  |
| `0x3F8B17` | `$FF:8B17` | TALES_OF_PHANTASIA | 482 | 1440 |  |  |  |
| `0x3F9AF9` | `$FF:9AF9` | TALES_OF_PHANTASIA | 278 | 432 |  |  |  |
| `0x3F9EEF` | `$FF:9EEF` | TALES_OF_PHANTASIA | 204 | 800 | 4bpp |  |  |
| `0x3F9FBB` | `$FF:9FBB` | TALES_OF_PHANTASIA | 118 | 512 |  |  |  |
| `0x3FA091` | `$FF:A091` | TALES_OF_PHANTASIA | 90 | 1024 |  |  |  |
| `0x3FA0EB` | `$FF:A0EB` | TALES_OF_PHANTASIA | 76 | 512 |  |  |  |
| `0x3FE000` | `$FF:E000` | TALES_OF_PHANTASIA | 6328 | 10560 |  |  |  |
| `0x400000` | `$40:0000` | TALES_OF_PHANTASIA | 42743 | 57344 | 4bpp |  |  |
| `0x410000` | `$41:0000` | TALES_OF_PHANTASIA | 38916 | 57344 | 4bpp |  |  |
| `0x41FF04` | `$41:FF04` | TALES_OF_PHANTASIA | 219 | 320 |  |  |  |
| `0x4550EC` | `$45:50EC` | TALES_OF_PHANTASIA | 32777 | 32768 |  |  |  |
| `0x45E080` | `$45:E080` | TALES_OF_PHANTASIA | 3077 | 6400 | 4bpp |  |  |
| `0x45F885` | `$45:F885` | TALES_OF_PHANTASIA | 1906 | 2048 | 4bpp |  |  |
| `0x46A000` | `$46:A000` | TALES_OF_PHANTASIA | 2698 | 4096 |  |  |  |
| `0x46FB8A` | `$46:FB8A` | TALES_OF_PHANTASIA | 1090 | 2048 | 4bpp |  |  |
| `0x46FFCC` | `$46:FFCC` | TALES_OF_PHANTASIA | 51 | 96 |  |  |  |
| `0x47AA00` | `$47:AA00` | TALES_OF_PHANTASIA | 2478 | 3072 | 4bpp |  |  |
| `0x47B3AE` | `$47:B3AE` | TALES_OF_PHANTASIA | 2395 | 5120 | 4bpp |  |  |
| `0x495A00` | `$49:5A00` | TALES_OF_PHANTASIA | 2057 | 2048 | 4bpp |  |  |
| `0x496209` | `$49:6209` | TALES_OF_PHANTASIA | 2057 | 2048 | 4bpp |  |  |
| `0x49737B` | `$49:737B` | TALES_OF_PHANTASIA | 32905 | 32896 |  |  |  |
| `0x49FA0C` | `$49:FA0C` | TALES_OF_PHANTASIA | 1385 | 2048 | 4bpp |  |  |
| `0x4A0000` | `$4A:0000` | TALES_OF_PHANTASIA | 1596 | 2048 | 4bpp |  |  |
| `0x4A063C` | `$4A:063C` | TALES_OF_PHANTASIA | 1594 | 2048 | 4bpp |  |  |
| `0x4A0C76` | `$4A:0C76` | TALES_OF_PHANTASIA | 1593 | 2048 | 4bpp |  |  |
| `0x4A12AF` | `$4A:12AF` | TALES_OF_PHANTASIA | 1573 | 2048 | 4bpp |  |  |
| `0x4A93D4` | `$4A:93D4` | TALES_OF_PHANTASIA | 1197 | 2048 | 4bpp |  |  |
| `0x4A9E6A` | `$4A:9E6A` | TALES_OF_PHANTASIA | 32905 | 32896 |  |  |  |
| `0x4B3300` | `$4B:3300` | TALES_OF_PHANTASIA | 763 | 1024 | 4bpp |  |  |
| `0x4B35FB` | `$4B:35FB` | TALES_OF_PHANTASIA | 753 | 2048 | 4bpp |  |  |
| `0x4B38EC` | `$4B:38EC` | TALES_OF_PHANTASIA | 737 | 2048 | 4bpp |  |  |
| `0x4B3BCD` | `$4B:3BCD` | TALES_OF_PHANTASIA | 736 | 2048 | 4bpp |  |  |
| `0x4B3EAD` | `$4B:3EAD` | TALES_OF_PHANTASIA | 659 | 1024 | 4bpp |  |  |
| `0x4B4640` | `$4B:4640` | TALES_OF_PHANTASIA | 602 | 1024 | 4bpp |  |  |
| `0x4B7D9A` | `$4B:7D9A` | TALES_OF_PHANTASIA | 332 | 1024 | 4bpp |  |  |
| `0x4B7EE6` | `$4B:7EE6` | TALES_OF_PHANTASIA | 317 | 512 | 4bpp |  |  |
| `0x4B8023` | `$4B:8023` | TALES_OF_PHANTASIA | 305 | 2048 |  |  |  |
| `0x4B8154` | `$4B:8154` | TALES_OF_PHANTASIA | 299 | 2176 |  |  |  |
| `0x4B827F` | `$4B:827F` | TALES_OF_PHANTASIA | 298 | 2176 |  |  |  |
| `0x4B83A9` | `$4B:83A9` | TALES_OF_PHANTASIA | 296 | 2176 | 4bpp |  |  |
| `0x4B84D1` | `$4B:84D1` | TALES_OF_PHANTASIA | 296 | 2048 |  |  |  |
| `0x4B85F9` | `$4B:85F9` | TALES_OF_PHANTASIA | 295 | 2176 |  |  |  |
| `0x4B8720` | `$4B:8720` | TALES_OF_PHANTASIA | 284 | 1920 |  |  |  |
| `0x4B883C` | `$4B:883C` | TALES_OF_PHANTASIA | 282 | 816 |  |  |  |
| `0x4B8956` | `$4B:8956` | TALES_OF_PHANTASIA | 275 | 1920 |  |  |  |
| `0x4B8A69` | `$4B:8A69` | TALES_OF_PHANTASIA | 273 | 1920 | 4bpp |  |  |
| `0x4B8B7A` | `$4B:8B7A` | TALES_OF_PHANTASIA | 269 | 1024 | 4bpp |  |  |
| `0x4B8C87` | `$4B:8C87` | TALES_OF_PHANTASIA | 267 | 1920 |  |  |  |
| `0x4B9D92` | `$4B:9D92` | TALES_OF_PHANTASIA | 254 | 1792 |  |  |  |
| `0x4B9E90` | `$4B:9E90` | TALES_OF_PHANTASIA | 217 | 1536 |  |  |  |
| `0x4C0000` | `$4C:0000` | TALES_OF_PHANTASIA | 18371 | 20480 | 4bpp |  |  |
| `0x4C47C3` | `$4C:47C3` | TALES_OF_PHANTASIA | 14775 | 16384 | 4bpp |  |  |
| `0x4C817A` | `$4C:817A` | TALES_OF_PHANTASIA | 13837 | 16384 | 4bpp |  |  |
| `0x4CB787` | `$4C:B787` | TALES_OF_PHANTASIA | 13704 | 20480 | 4bpp |  |  |
| `0x4CED0F` | `$4C:ED0F` | TALES_OF_PHANTASIA | 4447 | 9240 |  |  |  |
| `0x4CFE6E` | `$4C:FE6E` | TALES_OF_PHANTASIA | 402 | 512 | 4bpp |  |  |
| `0x4D0000` | `$4D:0000` | TALES_OF_PHANTASIA | 13693 | 20480 | 4bpp |  |  |
| `0x4D357D` | `$4D:357D` | TALES_OF_PHANTASIA | 13671 | 20480 | 4bpp |  |  |
| `0x4D6AE4` | `$4D:6AE4` | TALES_OF_PHANTASIA | 13435 | 16384 | 4bpp |  | `0x2F3D36` |
| `0x4D9F5F` | `$4D:9F5F` | TALES_OF_PHANTASIA | 13151 | 16384 | 4bpp |  |  |
| `0x4DD2BE` | `$4D:D2BE` | TALES_OF_PHANTASIA | 11196 | 16384 | 4bpp |  |  |
| `0x4DFE7A` | `$4D:FE7A` | TALES_OF_PHANTASIA | 389 | 1552 |  |  |  |
| `0x4E0000` | `$4E:0000` | TALES_OF_PHANTASIA | 13105 | 16384 | 4bpp |  |  |
| `0x4E3331` | `$4E:3331` | TALES_OF_PHANTASIA | 13097 | 16384 | 4bpp |  |  |
| `0x4E665A` | `$4E:665A` | TALES_OF_PHANTASIA | 12986 | 16384 | 4bpp |  |  |
| `0x4E9914` | `$4E:9914` | TALES_OF_PHANTASIA | 12878 | 16384 | 4bpp |  | `0x2F5E2B` |
| `0x4ECB62` | `$4E:CB62` | TALES_OF_PHANTASIA | 12807 | 16384 | 4bpp |  |  |
| `0x4EFD69` | `$4E:FD69` | TALES_OF_PHANTASIA | 662 | 695 |  | tilemap, 1432 bytes |  |
| `0x4F0000` | `$4F:0000` | TALES_OF_PHANTASIA | 12795 | 16384 | 4bpp |  |  |
| `0x4F31FB` | `$4F:31FB` | TALES_OF_PHANTASIA | 12776 | 16384 | 4bpp |  |  |
| `0x4F63E3` | `$4F:63E3` | TALES_OF_PHANTASIA | 12623 | 16384 | 4bpp |  |  |
| `0x4F9532` | `$4F:9532` | TALES_OF_PHANTASIA | 12373 | 16384 | 4bpp |  |  |
| `0x4FC587` | `$4F:C587` | TALES_OF_PHANTASIA | 12215 | 16384 | 4bpp |  |  |
| `0x4FF53E` | `$4F:F53E` | TALES_OF_PHANTASIA | 2664 | 3072 | 4bpp |  |  |
| `0x4FFFA6` | `$4F:FFA6` | TALES_OF_PHANTASIA | 88 | 194 |  |  |  |
| `0x500000` | `$50:0000` | TALES_OF_PHANTASIA | 11975 | 16384 | 4bpp |  |  |
| `0x502EC7` | `$50:2EC7` | TALES_OF_PHANTASIA | 11972 | 16384 | 4bpp |  |  |
| `0x505D8B` | `$50:5D8B` | TALES_OF_PHANTASIA | 11734 | 16384 | 4bpp |  |  |
| `0x508B61` | `$50:8B61` | TALES_OF_PHANTASIA | 11690 | 16384 | 4bpp |  |  |
| `0x50B90B` | `$50:B90B` | TALES_OF_PHANTASIA | 11188 | 16384 | 4bpp |  |  |
| `0x50E4BF` | `$50:E4BF` | TALES_OF_PHANTASIA | 6568 | 16384 | 4bpp |  |  |
| `0x50FE67` | `$50:FE67` | TALES_OF_PHANTASIA | 409 | 832 |  |  |  |
| `0x510000` | `$51:0000` | TALES_OF_PHANTASIA | 11007 | 16384 | 4bpp |  |  |
| `0x512AFF` | `$51:2AFF` | TALES_OF_PHANTASIA | 10813 | 16384 | 4bpp |  | `0x2F3D6D` |
| `0x51553C` | `$51:553C` | TALES_OF_PHANTASIA | 10704 | 16384 | 4bpp |  |  |
| `0x517F0C` | `$51:7F0C` | TALES_OF_PHANTASIA | 10561 | 16384 | 4bpp |  |  |
| `0x51A84D` | `$51:A84D` | TALES_OF_PHANTASIA | 10190 | 16384 | 4bpp |  |  |
| `0x51D01B` | `$51:D01B` | TALES_OF_PHANTASIA | 10146 | 16384 | 4bpp |  |  |
| `0x51F7BD` | `$51:F7BD` | TALES_OF_PHANTASIA | 2088 | 6936 |  |  |  |
| `0x520000` | `$52:0000` | TALES_OF_PHANTASIA | 10035 | 16384 | 4bpp |  |  |
| `0x522733` | `$52:2733` | TALES_OF_PHANTASIA | 9915 | 16384 | 4bpp |  |  |
| `0x524DEE` | `$52:4DEE` | TALES_OF_PHANTASIA | 9756 | 16384 | 4bpp |  |  |
| `0x52740A` | `$52:740A` | TALES_OF_PHANTASIA | 9723 | 16384 | 4bpp |  |  |
| `0x529A05` | `$52:9A05` | TALES_OF_PHANTASIA | 9026 | 16384 | 4bpp |  |  |
| `0x52BD47` | `$52:BD47` | TALES_OF_PHANTASIA | 8077 | 16384 | 4bpp |  |  |
| `0x52DCD4` | `$52:DCD4` | TALES_OF_PHANTASIA | 7594 | 16384 | 4bpp |  |  |
| `0x52FA7E` | `$52:FA7E` | TALES_OF_PHANTASIA | 1408 | 4112 |  |  |  |
| `0x530000` | `$53:0000` | TALES_OF_PHANTASIA | 6566 | 16384 | 4bpp |  |  |
| `0x5319A6` | `$53:19A6` | TALES_OF_PHANTASIA | 6417 | 16384 | 4bpp |  |  |
| `0x5332B7` | `$53:32B7` | TALES_OF_PHANTASIA | 5033 | 12312 |  |  |  |
| `0x534660` | `$53:4660` | TALES_OF_PHANTASIA | 5013 | 12312 |  |  |  |
| `0x5359F5` | `$53:59F5` | TALES_OF_PHANTASIA | 4366 | 9240 |  |  |  |
| `0x536B03` | `$53:6B03` | TALES_OF_PHANTASIA | 4250 | 12216 |  |  |  |
| `0x537B9D` | `$53:7B9D` | TALES_OF_PHANTASIA | 3956 | 12312 |  |  |  |
| `0x538B11` | `$53:8B11` | TALES_OF_PHANTASIA | 3951 | 6936 |  |  |  |
| `0x539A80` | `$53:9A80` | TALES_OF_PHANTASIA | 3839 | 8192 |  |  |  |
| `0x53A97F` | `$53:A97F` | TALES_OF_PHANTASIA | 3373 | 6936 |  |  |  |
| `0x53B6AC` | `$53:B6AC` | TALES_OF_PHANTASIA | 3315 | 6936 |  |  |  |
| `0x53C39F` | `$53:C39F` | TALES_OF_PHANTASIA | 2890 | 7680 |  |  |  |
| `0x53CEE9` | `$53:CEE9` | TALES_OF_PHANTASIA | 2797 | 4624 |  |  |  |
| `0x53D9D6` | `$53:D9D6` | TALES_OF_PHANTASIA | 2579 | 8192 |  |  |  |
| `0x53E3E9` | `$53:E3E9` | TALES_OF_PHANTASIA | 2564 | 9240 |  |  |  |
| `0x53EDED` | `$53:EDED` | TALES_OF_PHANTASIA | 2401 | 4344 |  |  |  |
| `0x53F74E` | `$53:F74E` | TALES_OF_PHANTASIA | 2061 | 4096 |  |  |  |
| `0x53FF5B` | `$53:FF5B` | TALES_OF_PHANTASIA | 138 | 466 |  |  |  |
| `0x540000` | `$54:0000` | TALES_OF_PHANTASIA | 2395 | 4344 |  |  |  |
| `0x54095B` | `$54:095B` | TALES_OF_PHANTASIA | 2391 | 6936 |  |  |  |
| `0x5412B2` | `$54:12B2` | TALES_OF_PHANTASIA | 2038 | 2304 | 4bpp |  |  |
| `0x541AA8` | `$54:1AA8` | TALES_OF_PHANTASIA | 1910 | 2880 |  |  |  |
| `0x54221E` | `$54:221E` | TALES_OF_PHANTASIA | 1806 | 8192 |  |  |  |
| `0x54292C` | `$54:292C` | TALES_OF_PHANTASIA | 1796 | 3072 | 4bpp |  |  |
| `0x543030` | `$54:3030` | TALES_OF_PHANTASIA | 1780 | 4632 |  |  |  |
| `0x543724` | `$54:3724` | TALES_OF_PHANTASIA | 1708 | 3072 |  |  |  |
| `0x543DD0` | `$54:3DD0` | TALES_OF_PHANTASIA | 1674 | 4112 |  |  |  |
| `0x54445A` | `$54:445A` | TALES_OF_PHANTASIA | 1619 | 5208 |  |  |  |
| `0x544AAD` | `$54:4AAD` | TALES_OF_PHANTASIA | 1616 | 2560 |  |  |  |
| `0x5450FD` | `$54:50FD` | TALES_OF_PHANTASIA | 1572 | 4632 |  |  |  |
| `0x545721` | `$54:5721` | TALES_OF_PHANTASIA | 1530 | 2048 | 4bpp |  |  |
| `0x545D1B` | `$54:5D1B` | TALES_OF_PHANTASIA | 1458 | 4096 |  |  | `0x2F3D59` |
| `0x5462CD` | `$54:62CD` | TALES_OF_PHANTASIA | 1442 | 2814 |  |  |  |
| `0x54686F` | `$54:686F` | TALES_OF_PHANTASIA | 1419 | 3088 |  |  |  |
| `0x546DFA` | `$54:6DFA` | TALES_OF_PHANTASIA | 1416 | 5968 |  |  |  |
| `0x547382` | `$54:7382` | TALES_OF_PHANTASIA | 1405 | 2328 |  |  |  |
| `0x5478FF` | `$54:78FF` | TALES_OF_PHANTASIA | 1369 | 1596 |  | tilemap, 2048 bytes |  |
| `0x547E58` | `$54:7E58` | TALES_OF_PHANTASIA | 1366 | 1546 |  | tilemap, 2040 bytes |  |
| `0x5483AE` | `$54:83AE` | TALES_OF_PHANTASIA | 1354 | 3072 | 4bpp |  |  |
| `0x5488F8` | `$54:88F8` | TALES_OF_PHANTASIA | 1342 | 3096 |  |  |  |
| `0x548E36` | `$54:8E36` | TALES_OF_PHANTASIA | 1325 | 3072 | 4bpp |  |  |
| `0x549363` | `$54:9363` | TALES_OF_PHANTASIA | 1325 | 3072 | 4bpp |  |  |
| `0x549890` | `$54:9890` | TALES_OF_PHANTASIA | 1320 | 2816 |  |  |  |
| `0x549DB8` | `$54:9DB8` | TALES_OF_PHANTASIA | 1313 | 1523 |  | tilemap, 1944 bytes |  |
| `0x54A2D9` | `$54:A2D9` | TALES_OF_PHANTASIA | 1312 | 1506 |  | tilemap, 2048 bytes |  |
| `0x54A7F9` | `$54:A7F9` | TALES_OF_PHANTASIA | 1298 | 2400 |  |  |  |
| `0x54AD0B` | `$54:AD0B` | TALES_OF_PHANTASIA | 1297 | 2520 |  |  |  |
| `0x54B21C` | `$54:B21C` | TALES_OF_PHANTASIA | 1261 | 1373 |  | tilemap, 2048 bytes |  |
| `0x54B709` | `$54:B709` | TALES_OF_PHANTASIA | 1251 | 1458 |  | tilemap, 1808 bytes |  |
| `0x54BBEC` | `$54:BBEC` | TALES_OF_PHANTASIA | 1248 | 2048 | 4bpp |  |  |
| `0x54C0CC` | `$54:C0CC` | TALES_OF_PHANTASIA | 1238 | 2560 | 4bpp |  |  |
| `0x54C5A2` | `$54:C5A2` | TALES_OF_PHANTASIA | 1233 | 3096 |  |  |  |
| `0x54CA73` | `$54:CA73` | TALES_OF_PHANTASIA | 1224 | 2736 |  |  |  |
| `0x54CF3B` | `$54:CF3B` | TALES_OF_PHANTASIA | 1224 | 1415 |  | tilemap, 2016 bytes |  |
| `0x54D403` | `$54:D403` | TALES_OF_PHANTASIA | 1216 | 1298 |  | tilemap, 1528 bytes |  |
| `0x54D8C3` | `$54:D8C3` | TALES_OF_PHANTASIA | 1175 | 4112 |  |  |  |
| `0x54DD5A` | `$54:DD5A` | TALES_OF_PHANTASIA | 1171 | 1948 |  |  |  |
| `0x54E1ED` | `$54:E1ED` | TALES_OF_PHANTASIA | 1169 | 1231 |  | tilemap, 1784 bytes |  |
| `0x54E67E` | `$54:E67E` | TALES_OF_PHANTASIA | 1109 | 1309 |  | tilemap, 1664 bytes |  |
| `0x54EAD3` | `$54:EAD3` | TALES_OF_PHANTASIA | 1102 | 1247 |  | tilemap, 1592 bytes |  |
| `0x54EF21` | `$54:EF21` | TALES_OF_PHANTASIA | 1101 | 3000 |  |  |  |
| `0x54F36E` | `$54:F36E` | TALES_OF_PHANTASIA | 1093 | 2736 |  |  |  |
| `0x54F7B3` | `$54:F7B3` | TALES_OF_PHANTASIA | 1089 | 2418 | 4bpp |  |  |
| `0x54FBF4` | `$54:FBF4` | TALES_OF_PHANTASIA | 1033 | 2048 | 4bpp |  | `0x2F3D4F` |
| `0x550000` | `$55:0000` | TALES_OF_PHANTASIA | 1089 | 1536 |  |  |  |
| `0x550441` | `$55:0441` | TALES_OF_PHANTASIA | 1085 | 1145 |  | tilemap, 1936 bytes |  |
| `0x55087E` | `$55:087E` | TALES_OF_PHANTASIA | 1073 | 1213 |  | tilemap, 2048 bytes |  |
| `0x550CAF` | `$55:0CAF` | TALES_OF_PHANTASIA | 1072 | 3216 |  |  |  |
| `0x5510DF` | `$55:10DF` | TALES_OF_PHANTASIA | 1063 | 1196 |  | tilemap, 2048 bytes |  |
| `0x551506` | `$55:1506` | TALES_OF_PHANTASIA | 1062 | 2208 |  |  |  |
| `0x55192C` | `$55:192C` | TALES_OF_PHANTASIA | 1052 | 1135 |  | tilemap, 1968 bytes |  |
| `0x551D48` | `$55:1D48` | TALES_OF_PHANTASIA | 1052 | 1189 |  | tilemap, 1552 bytes |  |
| `0x552164` | `$55:2164` | TALES_OF_PHANTASIA | 1042 | 2560 |  |  |  |
| `0x552576` | `$55:2576` | TALES_OF_PHANTASIA | 1038 | 1536 | 4bpp |  |  |
| `0x552984` | `$55:2984` | TALES_OF_PHANTASIA | 1033 | 1158 |  | tilemap, 1544 bytes |  |
| `0x552D8D` | `$55:2D8D` | TALES_OF_PHANTASIA | 1027 | 4112 |  |  |  |
| `0x553190` | `$55:3190` | TALES_OF_PHANTASIA | 1021 | 1664 | 4bpp |  |  |
| `0x55358D` | `$55:358D` | TALES_OF_PHANTASIA | 1018 | 2048 | 4bpp |  |  |
| `0x553987` | `$55:3987` | TALES_OF_PHANTASIA | 1016 | 2048 |  |  |  |
| `0x553D7F` | `$55:3D7F` | TALES_OF_PHANTASIA | 1012 | 1464 | 4bpp |  |  |
| `0x554173` | `$55:4173` | TALES_OF_PHANTASIA | 1012 | 2048 | 4bpp |  |  |
| `0x554567` | `$55:4567` | TALES_OF_PHANTASIA | 1011 | 2208 |  |  |  |
| `0x55495A` | `$55:495A` | TALES_OF_PHANTASIA | 1004 | 1075 |  | tilemap, 1584 bytes |  |
| `0x554D46` | `$55:4D46` | TALES_OF_PHANTASIA | 1004 | 2048 | 4bpp |  |  |
| `0x555132` | `$55:5132` | TALES_OF_PHANTASIA | 999 | 1229 |  | tilemap, 1760 bytes | `0x2F5E16` |
| `0x555519` | `$55:5519` | TALES_OF_PHANTASIA | 998 | 1189 |  | tilemap, 1280 bytes |  |
| `0x5558FF` | `$55:58FF` | TALES_OF_PHANTASIA | 992 | 1137 |  | tilemap, 1808 bytes |  |
| `0x555CDF` | `$55:5CDF` | TALES_OF_PHANTASIA | 989 | 2048 |  |  |  |
| `0x5560BC` | `$55:60BC` | TALES_OF_PHANTASIA | 988 | 1094 |  | tilemap, 2024 bytes |  |
| `0x556498` | `$55:6498` | TALES_OF_PHANTASIA | 988 | 16384 | 4bpp |  |  |
| `0x556874` | `$55:6874` | TALES_OF_PHANTASIA | 987 | 1120 |  | tilemap, 1424 bytes |  |
| `0x556C4F` | `$55:6C4F` | TALES_OF_PHANTASIA | 981 | 2736 |  |  |  |
| `0x557024` | `$55:7024` | TALES_OF_PHANTASIA | 965 | 1147 |  | tilemap, 1240 bytes |  |
| `0x5573E9` | `$55:73E9` | TALES_OF_PHANTASIA | 962 | 1017 |  | tilemap, 1752 bytes |  |
| `0x5577AB` | `$55:77AB` | TALES_OF_PHANTASIA | 952 | 2048 | 4bpp |  | `0x2F5E47` |
| `0x557B63` | `$55:7B63` | TALES_OF_PHANTASIA | 948 | 2364 |  |  |  |
| `0x557F17` | `$55:7F17` | TALES_OF_PHANTASIA | 940 | 1029 |  | tilemap, 1280 bytes |  |
| `0x5582C3` | `$55:82C3` | TALES_OF_PHANTASIA | 928 | 1792 |  |  |  |
| `0x558663` | `$55:8663` | TALES_OF_PHANTASIA | 923 | 3856 |  |  |  |
| `0x5589FE` | `$55:89FE` | TALES_OF_PHANTASIA | 911 | 2312 |  |  |  |
| `0x558D8D` | `$55:8D8D` | TALES_OF_PHANTASIA | 909 | 2312 |  |  |  |
| `0x55911A` | `$55:911A` | TALES_OF_PHANTASIA | 908 | 2048 | 4bpp |  |  |
| `0x5594A6` | `$55:94A6` | TALES_OF_PHANTASIA | 908 | 3216 |  |  |  |
| `0x559832` | `$55:9832` | TALES_OF_PHANTASIA | 907 | 1959 |  |  |  |
| `0x559BBD` | `$55:9BBD` | TALES_OF_PHANTASIA | 888 | 949 |  | tilemap, 1512 bytes |  |
| `0x559F35` | `$55:9F35` | TALES_OF_PHANTASIA | 881 | 943 |  | tilemap, 1248 bytes |  |
| `0x55A2A6` | `$55:A2A6` | TALES_OF_PHANTASIA | 879 | 923 |  | tilemap, 1704 bytes |  |
| `0x55A615` | `$55:A615` | TALES_OF_PHANTASIA | 872 | 997 |  | tilemap, 1152 bytes |  |
| `0x55A97D` | `$55:A97D` | TALES_OF_PHANTASIA | 870 | 984 |  | tilemap, 1968 bytes | `0x2F3D77` |
| `0x55ACE3` | `$55:ACE3` | TALES_OF_PHANTASIA | 864 | 1536 | 4bpp |  |  |
| `0x55B043` | `$55:B043` | TALES_OF_PHANTASIA | 861 | 1350 |  |  |  |
| `0x55B3A0` | `$55:B3A0` | TALES_OF_PHANTASIA | 856 | 1536 | 4bpp |  |  |
| `0x55B6F8` | `$55:B6F8` | TALES_OF_PHANTASIA | 847 | 1023 |  | tilemap, 1192 bytes |  |
| `0x55BA47` | `$55:BA47` | TALES_OF_PHANTASIA | 847 | 1690 |  |  |  |
| `0x55BD96` | `$55:BD96` | TALES_OF_PHANTASIA | 846 | 2056 |  |  |  |
| `0x55C0E4` | `$55:C0E4` | TALES_OF_PHANTASIA | 836 | 2496 |  |  |  |
| `0x55C428` | `$55:C428` | TALES_OF_PHANTASIA | 832 | 1088 |  |  |  |
| `0x55C768` | `$55:C768` | TALES_OF_PHANTASIA | 831 | 862 |  | tilemap, 1312 bytes |  |
| `0x55CAA7` | `$55:CAA7` | TALES_OF_PHANTASIA | 828 | 915 |  | tilemap, 1696 bytes |  |
| `0x55CDE3` | `$55:CDE3` | TALES_OF_PHANTASIA | 825 | 865 |  | tilemap, 1496 bytes |  |
| `0x55D11C` | `$55:D11C` | TALES_OF_PHANTASIA | 820 | 936 |  | tilemap, 1824 bytes | `0x2F5E32` |
| `0x55D450` | `$55:D450` | TALES_OF_PHANTASIA | 815 | 922 | 4bpp | tilemap, 1832 bytes |  |
| `0x55D77F` | `$55:D77F` | TALES_OF_PHANTASIA | 811 | 2312 |  |  |  |
| `0x55DAAA` | `$55:DAAA` | TALES_OF_PHANTASIA | 795 | 1536 |  |  |  |
| `0x55DDC5` | `$55:DDC5` | TALES_OF_PHANTASIA | 794 | 874 |  | tilemap, 1096 bytes |  |
| `0x55E0DF` | `$55:E0DF` | TALES_OF_PHANTASIA | 783 | 1306 |  |  |  |
| `0x55E3EE` | `$55:E3EE` | TALES_OF_PHANTASIA | 778 | 2904 |  |  |  |
| `0x55E6F8` | `$55:E6F8` | TALES_OF_PHANTASIA | 748 | 1024 | 4bpp |  |  |
| `0x55E9E4` | `$55:E9E4` | TALES_OF_PHANTASIA | 747 | 1536 |  |  |  |
| `0x55ECCF` | `$55:ECCF` | TALES_OF_PHANTASIA | 741 | 811 | 4bpp | tilemap, 1856 bytes |  |
| `0x55EFB4` | `$55:EFB4` | TALES_OF_PHANTASIA | 736 | 1024 | 4bpp |  |  |
| `0x55F294` | `$55:F294` | TALES_OF_PHANTASIA | 731 | 1536 |  |  |  |
| `0x55F56F` | `$55:F56F` | TALES_OF_PHANTASIA | 724 | 751 |  | tilemap, 1032 bytes |  |
| `0x55F843` | `$55:F843` | TALES_OF_PHANTASIA | 724 | 1696 |  |  |  |
| `0x55FB17` | `$55:FB17` | TALES_OF_PHANTASIA | 719 | 2904 |  |  |  |
| `0x55FDE6` | `$55:FDE6` | TALES_OF_PHANTASIA | 537 | 1040 |  |  |  |
| `0x560000` | `$56:0000` | TALES_OF_PHANTASIA | 712 | 721 |  | tilemap, 1488 bytes |  |
| `0x5602C8` | `$56:02C8` | TALES_OF_PHANTASIA | 710 | 713 | 4bpp | tilemap, 1704 bytes |  |
| `0x56058E` | `$56:058E` | TALES_OF_PHANTASIA | 706 | 1516 |  |  |  |
| `0x560850` | `$56:0850` | TALES_OF_PHANTASIA | 698 | 1528 |  |  |  |
| `0x560B0A` | `$56:0B0A` | TALES_OF_PHANTASIA | 697 | 1560 |  |  |  |
| `0x560DC3` | `$56:0DC3` | TALES_OF_PHANTASIA | 695 | 1040 |  |  |  |
| `0x56107A` | `$56:107A` | TALES_OF_PHANTASIA | 692 | 1808 |  |  |  |
| `0x56132E` | `$56:132E` | TALES_OF_PHANTASIA | 677 | 1680 |  |  |  |
| `0x5615D3` | `$56:15D3` | TALES_OF_PHANTASIA | 672 | 1304 |  |  |  |
| `0x561873` | `$56:1873` | TALES_OF_PHANTASIA | 672 | 737 |  | tilemap, 872 bytes |  |
| `0x561B13` | `$56:1B13` | TALES_OF_PHANTASIA | 670 | 1428 |  |  |  |
| `0x561DB1` | `$56:1DB1` | TALES_OF_PHANTASIA | 665 | 2400 |  |  |  |
| `0x56204A` | `$56:204A` | TALES_OF_PHANTASIA | 656 | 674 |  | tilemap, 1248 bytes |  |
| `0x5622DA` | `$56:22DA` | TALES_OF_PHANTASIA | 655 | 1419 |  |  |  |
| `0x562569` | `$56:2569` | TALES_OF_PHANTASIA | 647 | 638 | 4bpp | tilemap, 1600 bytes |  |
| `0x5627F0` | `$56:27F0` | TALES_OF_PHANTASIA | 643 | 2176 |  |  |  |
| `0x562A73` | `$56:2A73` | TALES_OF_PHANTASIA | 636 | 896 | 4bpp |  |  |
| `0x562CEF` | `$56:2CEF` | TALES_OF_PHANTASIA | 633 | 1266 |  |  |  |
| `0x562F68` | `$56:2F68` | TALES_OF_PHANTASIA | 631 | 1024 | 4bpp |  |  |
| `0x5631DF` | `$56:31DF` | TALES_OF_PHANTASIA | 630 | 4096 |  |  |  |
| `0x563455` | `$56:3455` | TALES_OF_PHANTASIA | 630 | 1554 | 4bpp |  |  |
| `0x5636CB` | `$56:36CB` | TALES_OF_PHANTASIA | 627 | 4112 |  |  |  |
| `0x56393E` | `$56:393E` | TALES_OF_PHANTASIA | 622 | 655 |  | tilemap, 1144 bytes |  |
| `0x563BAC` | `$56:3BAC` | TALES_OF_PHANTASIA | 621 | 1266 |  |  |  |
| `0x563E19` | `$56:3E19` | TALES_OF_PHANTASIA | 621 | 1166 |  |  |  |
| `0x564086` | `$56:4086` | TALES_OF_PHANTASIA | 600 | 1212 |  |  |  |
| `0x5642DE` | `$56:42DE` | TALES_OF_PHANTASIA | 596 | 1536 |  |  |  |
| `0x564532` | `$56:4532` | TALES_OF_PHANTASIA | 593 | 1232 |  |  |  |
| `0x564783` | `$56:4783` | TALES_OF_PHANTASIA | 592 | 1150 |  |  |  |
| `0x5649D3` | `$56:49D3` | TALES_OF_PHANTASIA | 581 | 946 |  |  |  |
| `0x564C18` | `$56:4C18` | TALES_OF_PHANTASIA | 577 | 602 |  | tilemap, 1600 bytes |  |
| `0x564E59` | `$56:4E59` | TALES_OF_PHANTASIA | 571 | 1120 |  |  |  |
| `0x565094` | `$56:5094` | TALES_OF_PHANTASIA | 566 | 591 |  | tilemap, 1504 bytes |  |
| `0x5652CA` | `$56:52CA` | TALES_OF_PHANTASIA | 554 | 1440 |  |  |  |
| `0x5654F4` | `$56:54F4` | TALES_OF_PHANTASIA | 550 | 1176 |  |  |  |
| `0x56571A` | `$56:571A` | TALES_OF_PHANTASIA | 546 | 1256 |  |  |  |
| `0x56593C` | `$56:593C` | TALES_OF_PHANTASIA | 542 | 1006 | 4bpp |  |  |
| `0x565B5A` | `$56:5B5A` | TALES_OF_PHANTASIA | 536 | 976 |  |  |  |
| `0x565D72` | `$56:5D72` | TALES_OF_PHANTASIA | 534 | 568 | 4bpp | tilemap, 1512 bytes |  |
| `0x565F88` | `$56:5F88` | TALES_OF_PHANTASIA | 534 | 1680 |  |  |  |
| `0x56619E` | `$56:619E` | TALES_OF_PHANTASIA | 530 | 1312 |  |  |  |
| `0x5663B0` | `$56:63B0` | TALES_OF_PHANTASIA | 530 | 2112 |  |  |  |
| `0x5665C2` | `$56:65C2` | TALES_OF_PHANTASIA | 523 | 1304 |  |  |  |
| `0x5667CD` | `$56:67CD` | TALES_OF_PHANTASIA | 522 | 538 | 4bpp | tilemap, 1456 bytes | `0x2F3D40` |
| `0x5669D7` | `$56:69D7` | TALES_OF_PHANTASIA | 520 | 1024 | 4bpp |  |  |
| `0x566BDF` | `$56:6BDF` | TALES_OF_PHANTASIA | 512 | 976 | 4bpp |  |  |
| `0x566DDF` | `$56:6DDF` | TALES_OF_PHANTASIA | 509 | 1168 |  |  |  |
| `0x566FDC` | `$56:6FDC` | TALES_OF_PHANTASIA | 503 | 699 | 4bpp |  |  |
| `0x5671D3` | `$56:71D3` | TALES_OF_PHANTASIA | 500 | 511 |  | tilemap, 1152 bytes |  |
| `0x5673C7` | `$56:73C7` | TALES_OF_PHANTASIA | 500 | 1016 |  |  |  |
| `0x5675BB` | `$56:75BB` | TALES_OF_PHANTASIA | 500 | 1552 |  |  |  |
| `0x5677AF` | `$56:77AF` | TALES_OF_PHANTASIA | 498 | 1024 |  |  |  |
| `0x5679A1` | `$56:79A1` | TALES_OF_PHANTASIA | 493 | 622 | 4bpp | tilemap, 768 bytes |  |
| `0x567B8E` | `$56:7B8E` | TALES_OF_PHANTASIA | 491 | 1074 |  |  |  |
| `0x567D79` | `$56:7D79` | TALES_OF_PHANTASIA | 490 | 1024 |  |  |  |
| `0x567F63` | `$56:7F63` | TALES_OF_PHANTASIA | 485 | 2400 |  |  |  |
| `0x568148` | `$56:8148` | TALES_OF_PHANTASIA | 483 | 880 | 4bpp |  |  |
| `0x56832B` | `$56:832B` | TALES_OF_PHANTASIA | 480 | 497 |  | tilemap, 576 bytes |  |
| `0x56850B` | `$56:850B` | TALES_OF_PHANTASIA | 473 | 976 |  |  |  |
| `0x5686E4` | `$56:86E4` | TALES_OF_PHANTASIA | 473 | 960 |  |  |  |
| `0x5688BD` | `$56:88BD` | TALES_OF_PHANTASIA | 473 | 952 |  |  |  |
| `0x568A96` | `$56:8A96` | TALES_OF_PHANTASIA | 470 | 784 |  |  |  |
| `0x568C6C` | `$56:8C6C` | TALES_OF_PHANTASIA | 469 | 1168 |  |  |  |
| `0x568E41` | `$56:8E41` | TALES_OF_PHANTASIA | 462 | 890 | 4bpp |  |  |
| `0x56900F` | `$56:900F` | TALES_OF_PHANTASIA | 462 | 1552 |  |  |  |
| `0x5691DD` | `$56:91DD` | TALES_OF_PHANTASIA | 459 | 944 |  |  |  |
| `0x5693A8` | `$56:93A8` | TALES_OF_PHANTASIA | 456 | 736 |  |  |  |
| `0x569570` | `$56:9570` | TALES_OF_PHANTASIA | 455 | 484 |  | tilemap, 1272 bytes |  |
| `0x569737` | `$56:9737` | TALES_OF_PHANTASIA | 438 | 896 |  |  |  |
| `0x5698ED` | `$56:98ED` | TALES_OF_PHANTASIA | 434 | 946 | 4bpp |  |  |
| `0x569A9F` | `$56:9A9F` | TALES_OF_PHANTASIA | 430 | 522 |  | tilemap, 800 bytes |  |
| `0x569C4D` | `$56:9C4D` | TALES_OF_PHANTASIA | 428 | 463 |  | tilemap, 728 bytes |  |
| `0x569DF9` | `$56:9DF9` | TALES_OF_PHANTASIA | 426 | 1221 |  |  |  |
| `0x569FA3` | `$56:9FA3` | TALES_OF_PHANTASIA | 425 | 976 |  |  |  |
| `0x56A14C` | `$56:A14C` | TALES_OF_PHANTASIA | 421 | 1004 | 4bpp |  |  |
| `0x56A2F1` | `$56:A2F1` | TALES_OF_PHANTASIA | 417 | 984 |  |  |  |
| `0x56A492` | `$56:A492` | TALES_OF_PHANTASIA | 417 | 880 | 4bpp |  |  |
| `0x56A633` | `$56:A633` | TALES_OF_PHANTASIA | 412 | 960 |  |  |  |
| `0x56A7CF` | `$56:A7CF` | TALES_OF_PHANTASIA | 412 | 1280 |  |  |  |
| `0x56A96B` | `$56:A96B` | TALES_OF_PHANTASIA | 408 | 936 | 4bpp |  |  |
| `0x56AB03` | `$56:AB03` | TALES_OF_PHANTASIA | 399 | 699 | 4bpp |  |  |
| `0x56AC92` | `$56:AC92` | TALES_OF_PHANTASIA | 395 | 768 | 4bpp |  |  |
| `0x56AE1D` | `$56:AE1D` | TALES_OF_PHANTASIA | 384 | 1040 | 4bpp |  |  |
| `0x56AF9D` | `$56:AF9D` | TALES_OF_PHANTASIA | 381 | 816 |  |  |  |
| `0x56B11A` | `$56:B11A` | TALES_OF_PHANTASIA | 378 | 784 |  |  |  |
| `0x56B294` | `$56:B294` | TALES_OF_PHANTASIA | 378 | 706 |  |  |  |
| `0x56B40E` | `$56:B40E` | TALES_OF_PHANTASIA | 363 | 369 |  | tilemap, 832 bytes |  |
| `0x56B579` | `$56:B579` | TALES_OF_PHANTASIA | 360 | 1072 | 4bpp |  |  |
| `0x56B6E1` | `$56:B6E1` | TALES_OF_PHANTASIA | 354 | 378 |  | tilemap, 1088 bytes |  |
| `0x56B843` | `$56:B843` | TALES_OF_PHANTASIA | 350 | 664 | 4bpp |  |  |
| `0x56B9A1` | `$56:B9A1` | TALES_OF_PHANTASIA | 344 | 784 | 4bpp |  |  |
| `0x56BAF9` | `$56:BAF9` | TALES_OF_PHANTASIA | 344 | 350 |  | tilemap, 496 bytes |  |
| `0x56BC51` | `$56:BC51` | TALES_OF_PHANTASIA | 341 | 354 |  | tilemap, 840 bytes |  |
| `0x56BDA6` | `$56:BDA6` | TALES_OF_PHANTASIA | 335 | 1040 | 4bpp |  |  |
| `0x56BEF5` | `$56:BEF5` | TALES_OF_PHANTASIA | 332 | 466 |  |  |  |
| `0x56C041` | `$56:C041` | TALES_OF_PHANTASIA | 329 | 388 |  | tilemap, 472 bytes |  |
| `0x56C18A` | `$56:C18A` | TALES_OF_PHANTASIA | 326 | 466 |  |  |  |
| `0x56C2D0` | `$56:C2D0` | TALES_OF_PHANTASIA | 326 | 512 |  |  |  |
| `0x56C416` | `$56:C416` | TALES_OF_PHANTASIA | 326 | 699 | 4bpp |  |  |
| `0x56C55C` | `$56:C55C` | TALES_OF_PHANTASIA | 324 | 334 |  | tilemap, 568 bytes |  |
| `0x56C6A0` | `$56:C6A0` | TALES_OF_PHANTASIA | 321 | 466 |  |  |  |
| `0x56C7E1` | `$56:C7E1` | TALES_OF_PHANTASIA | 319 | 466 |  |  |  |
| `0x56C920` | `$56:C920` | TALES_OF_PHANTASIA | 311 | 466 |  |  |  |
| `0x56CA57` | `$56:CA57` | TALES_OF_PHANTASIA | 310 | 736 | 4bpp |  |  |
| `0x56CB8D` | `$56:CB8D` | TALES_OF_PHANTASIA | 310 | 436 |  |  |  |
| `0x56CCC3` | `$56:CCC3` | TALES_OF_PHANTASIA | 309 | 528 | 4bpp |  |  |
| `0x56CDF8` | `$56:CDF8` | TALES_OF_PHANTASIA | 306 | 699 | 4bpp |  |  |
| `0x56CF2A` | `$56:CF2A` | TALES_OF_PHANTASIA | 302 | 1493 |  |  |  |
| `0x56D058` | `$56:D058` | TALES_OF_PHANTASIA | 297 | 352 |  | tilemap, 1464 bytes |  |
| `0x56D181` | `$56:D181` | TALES_OF_PHANTASIA | 296 | 466 |  |  |  |
| `0x56D2A9` | `$56:D2A9` | TALES_OF_PHANTASIA | 285 | 466 |  |  |  |
| `0x56D3C6` | `$56:D3C6` | TALES_OF_PHANTASIA | 280 | 466 |  |  |  |
| `0x56D4DE` | `$56:D4DE` | TALES_OF_PHANTASIA | 278 | 466 |  |  |  |
| `0x56D5F4` | `$56:D5F4` | TALES_OF_PHANTASIA | 273 | 1024 | 4bpp |  |  |
| `0x56D705` | `$56:D705` | TALES_OF_PHANTASIA | 266 | 384 |  |  |  |
| `0x56D80F` | `$56:D80F` | TALES_OF_PHANTASIA | 265 | 526 | 4bpp |  |  |
| `0x56D918` | `$56:D918` | TALES_OF_PHANTASIA | 264 | 466 |  |  |  |
| `0x56DA20` | `$56:DA20` | TALES_OF_PHANTASIA | 263 | 466 |  |  |  |
| `0x56DB27` | `$56:DB27` | TALES_OF_PHANTASIA | 261 | 252 |  | tilemap, 536 bytes |  |
| `0x56DC2C` | `$56:DC2C` | TALES_OF_PHANTASIA | 246 | 466 |  |  |  |
| `0x56DD22` | `$56:DD22` | TALES_OF_PHANTASIA | 239 | 466 |  |  |  |
| `0x56DE11` | `$56:DE11` | TALES_OF_PHANTASIA | 236 | 466 |  |  |  |
| `0x56DEFD` | `$56:DEFD` | TALES_OF_PHANTASIA | 235 | 309 |  | tilemap, 1408 bytes |  |
| `0x56DFE8` | `$56:DFE8` | TALES_OF_PHANTASIA | 233 | 292 |  | tilemap, 1256 bytes |  |
| `0x56E0D1` | `$56:E0D1` | TALES_OF_PHANTASIA | 232 | 466 |  |  |  |
| `0x56E1B9` | `$56:E1B9` | TALES_OF_PHANTASIA | 231 | 246 |  | tilemap, 448 bytes |  |
| `0x56E2A0` | `$56:E2A0` | TALES_OF_PHANTASIA | 231 | 466 |  |  |  |
| `0x56E387` | `$56:E387` | TALES_OF_PHANTASIA | 223 | 294 |  | tilemap, 1256 bytes |  |
| `0x56E466` | `$56:E466` | TALES_OF_PHANTASIA | 215 | 466 |  |  |  |
| `0x56E53D` | `$56:E53D` | TALES_OF_PHANTASIA | 211 | 662 | 4bpp |  |  |
| `0x56E610` | `$56:E610` | TALES_OF_PHANTASIA | 209 | 239 |  | tilemap, 328 bytes |  |
| `0x56E6E1` | `$56:E6E1` | TALES_OF_PHANTASIA | 207 | 466 |  |  |  |
| `0x56E7B0` | `$56:E7B0` | TALES_OF_PHANTASIA | 207 | 264 |  |  | `0x2F5E0F` |
| `0x56E87F` | `$56:E87F` | TALES_OF_PHANTASIA | 200 | 1280 | 4bpp |  |  |
| `0x56E947` | `$56:E947` | TALES_OF_PHANTASIA | 195 | 503 |  |  |  |
| `0x56EA0A` | `$56:EA0A` | TALES_OF_PHANTASIA | 193 | 184 |  | tilemap, 432 bytes |  |
| `0x56EACB` | `$56:EACB` | TALES_OF_PHANTASIA | 188 | 556 | 4bpp |  |  |
| `0x56EB87` | `$56:EB87` | TALES_OF_PHANTASIA | 136 | 253 |  |  |  |
| `0x56EC0F` | `$56:EC0F` | TALES_OF_PHANTASIA | 135 | 136 |  | tilemap, 408 bytes |  |
| `0x56EC96` | `$56:EC96` | TALES_OF_PHANTASIA | 129 | 120 |  | tilemap, 312 bytes |  |
| `0x56ED17` | `$56:ED17` | TALES_OF_PHANTASIA | 123 | 256 |  |  |  |
| `0x56ED92` | `$56:ED92` | TALES_OF_PHANTASIA | 123 | 246 |  |  |  |
| `0x56EE0D` | `$56:EE0D` | TALES_OF_PHANTASIA | 117 | 255 |  |  |  |
| `0x56EE82` | `$56:EE82` | TALES_OF_PHANTASIA | 113 | 256 |  |  |  |
| `0x56EEF3` | `$56:EEF3` | TALES_OF_PHANTASIA | 107 | 242 |  |  |  |
| `0x56EF5E` | `$56:EF5E` | TALES_OF_PHANTASIA | 107 | 193 |  |  |  |
| `0x56EFC9` | `$56:EFC9` | TALES_OF_PHANTASIA | 104 | 213 |  |  |  |
| `0x56F031` | `$56:F031` | TALES_OF_PHANTASIA | 104 | 187 |  |  |  |
| `0x56F099` | `$56:F099` | TALES_OF_PHANTASIA | 103 | 254 |  |  |  |
| `0x56F100` | `$56:F100` | TALES_OF_PHANTASIA | 102 | 189 |  |  |  |
| `0x56F166` | `$56:F166` | TALES_OF_PHANTASIA | 96 | 226 |  |  |  |
| `0x56F1C6` | `$56:F1C6` | TALES_OF_PHANTASIA | 94 | 252 |  |  |  |
| `0x56F224` | `$56:F224` | TALES_OF_PHANTASIA | 92 | 212 |  |  |  |
| `0x56F280` | `$56:F280` | TALES_OF_PHANTASIA | 84 | 143 |  |  |  |
| `0x56F2D4` | `$56:F2D4` | TALES_OF_PHANTASIA | 82 | 198 |  |  |  |
| `0x56F326` | `$56:F326` | TALES_OF_PHANTASIA | 80 | 159 |  |  |  |
| `0x56F376` | `$56:F376` | TALES_OF_PHANTASIA | 75 | 189 |  |  |  |
| `0x56F3C1` | `$56:F3C1` | TALES_OF_PHANTASIA | 73 | 188 |  |  |  |
| `0x56F40A` | `$56:F40A` | TALES_OF_PHANTASIA | 70 | 232 |  |  |  |
| `0x56F450` | `$56:F450` | TALES_OF_PHANTASIA | 69 | 246 |  |  |  |
| `0x56F495` | `$56:F495` | TALES_OF_PHANTASIA | 66 | 105 |  |  |  |
| `0x56F4D7` | `$56:F4D7` | TALES_OF_PHANTASIA | 64 | 156 |  |  |  |
| `0x56F517` | `$56:F517` | TALES_OF_PHANTASIA | 64 | 104 |  |  |  |
| `0x56F557` | `$56:F557` | TALES_OF_PHANTASIA | 52 | 264 |  |  |  |
| `0x56F58B` | `$56:F58B` | TALES_OF_PHANTASIA | 51 | 192 |  |  |  |
| `0x56F5BE` | `$56:F5BE` | TALES_OF_PHANTASIA | 51 | 62 |  |  |  |
| `0x56F5F1` | `$56:F5F1` | TALES_OF_PHANTASIA | 47 | 157 |  |  |  |
| `0x56F620` | `$56:F620` | TALES_OF_PHANTASIA | 47 | 157 |  |  |  |
| `0x56F64F` | `$56:F64F` | TALES_OF_PHANTASIA | 39 | 30 |  | tilemap, 88 bytes |  |
| `0x56FEEA` | `$56:FEEA` | TALES_OF_PHANTASIA | 277 | 295 |  |  |  |
| `0x570000` | `$57:0000` | TALES_OF_PHANTASIA | 14849 | 20480 | 4bpp |  |  |
| `0x573A01` | `$57:3A01` | TALES_OF_PHANTASIA | 14702 | 16384 | 4bpp |  |  |
| `0x57736F` | `$57:736F` | TALES_OF_PHANTASIA | 13571 | 16384 | 4bpp |  |  |
| `0x57A872` | `$57:A872` | TALES_OF_PHANTASIA | 13391 | 16384 | 4bpp |  |  |
| `0x57DCC1` | `$57:DCC1` | TALES_OF_PHANTASIA | 8725 | 16384 | 4bpp |  |  |
| `0x57FED6` | `$57:FED6` | TALES_OF_PHANTASIA | 296 | 287 |  | tilemap, 608 bytes |  |
| `0x580000` | `$58:0000` | TALES_OF_PHANTASIA | 13150 | 16384 | 4bpp |  |  |
| `0x58335E` | `$58:335E` | TALES_OF_PHANTASIA | 12977 | 16384 | 4bpp |  |  |
| `0x58660F` | `$58:660F` | TALES_OF_PHANTASIA | 12916 | 16384 | 4bpp |  |  |
| `0x589883` | `$58:9883` | TALES_OF_PHANTASIA | 12293 | 16384 | 4bpp |  |  |
| `0x58C888` | `$58:C888` | TALES_OF_PHANTASIA | 12270 | 16384 | 4bpp |  |  |
| `0x58F876` | `$58:F876` | TALES_OF_PHANTASIA | 1878 | 3096 |  |  |  |
| `0x58FFCC` | `$58:FFCC` | TALES_OF_PHANTASIA | 52 | 158 |  |  |  |
| `0x590000` | `$59:0000` | TALES_OF_PHANTASIA | 11169 | 16384 | 4bpp |  |  |
| `0x592BA1` | `$59:2BA1` | TALES_OF_PHANTASIA | 6242 | 16384 | 4bpp |  |  |
| `0x594403` | `$59:4403` | TALES_OF_PHANTASIA | 3962 | 9240 |  |  |  |
| `0x59537D` | `$59:537D` | TALES_OF_PHANTASIA | 3762 | 9240 |  |  |  |
| `0x59622F` | `$59:622F` | TALES_OF_PHANTASIA | 3651 | 6744 |  |  |  |
| `0x597072` | `$59:7072` | TALES_OF_PHANTASIA | 3491 | 6936 |  |  |  |
| `0x597E15` | `$59:7E15` | TALES_OF_PHANTASIA | 2939 | 6936 |  |  |  |
| `0x598990` | `$59:8990` | TALES_OF_PHANTASIA | 2924 | 7168 |  |  |  |
| `0x5994FC` | `$59:94FC` | TALES_OF_PHANTASIA | 2837 | 6936 |  |  |  |
| `0x59A011` | `$59:A011` | TALES_OF_PHANTASIA | 2818 | 6936 |  |  |  |
| `0x59AB13` | `$59:AB13` | TALES_OF_PHANTASIA | 2243 | 5208 |  |  |  |
| `0x59B3D6` | `$59:B3D6` | TALES_OF_PHANTASIA | 2059 | 6936 |  |  |  |
| `0x59BBE1` | `$59:BBE1` | TALES_OF_PHANTASIA | 1865 | 4096 |  |  |  |
| `0x59C32A` | `$59:C32A` | TALES_OF_PHANTASIA | 1802 | 3856 |  |  |  |
| `0x59CA34` | `$59:CA34` | TALES_OF_PHANTASIA | 1748 | 3096 |  |  |  |
| `0x59D108` | `$59:D108` | TALES_OF_PHANTASIA | 1612 | 3096 |  |  |  |
| `0x59D754` | `$59:D754` | TALES_OF_PHANTASIA | 1482 | 3096 |  |  |  |
| `0x59DD1E` | `$59:DD1E` | TALES_OF_PHANTASIA | 1403 | 1644 |  | tilemap, 2048 bytes |  |
| `0x59E299` | `$59:E299` | TALES_OF_PHANTASIA | 1344 | 1468 |  | tilemap, 1744 bytes |  |
| `0x59E7D9` | `$59:E7D9` | TALES_OF_PHANTASIA | 1318 | 1520 |  | tilemap, 2048 bytes |  |
| `0x59ECFF` | `$59:ECFF` | TALES_OF_PHANTASIA | 1254 | 3480 |  |  |  |
| `0x59F1E5` | `$59:F1E5` | TALES_OF_PHANTASIA | 1202 | 1425 |  | tilemap, 2024 bytes |  |
| `0x59F697` | `$59:F697` | TALES_OF_PHANTASIA | 1187 | 1956 |  |  |  |
| `0x59FB3A` | `$59:FB3A` | TALES_OF_PHANTASIA | 1147 | 3432 |  |  |  |
| `0x59FFB5` | `$59:FFB5` | TALES_OF_PHANTASIA | 74 | 76 |  | tilemap, 80 bytes |  |
| `0x5A0000` | `$5A:0000` | TALES_OF_PHANTASIA | 1134 | 1345 |  | tilemap, 1952 bytes | `0x098CD4` |
| `0x5A046E` | `$5A:046E` | TALES_OF_PHANTASIA | 1107 | 2064 |  |  |  |
| `0x5A08C1` | `$5A:08C1` | TALES_OF_PHANTASIA | 1095 | 1944 |  |  |  |
| `0x5A0D08` | `$5A:0D08` | TALES_OF_PHANTASIA | 1086 | 1920 | 4bpp |  |  |
| `0x5A1146` | `$5A:1146` | TALES_OF_PHANTASIA | 1077 | 3084 |  |  |  |
| `0x5A157B` | `$5A:157B` | TALES_OF_PHANTASIA | 1061 | 1283 |  | tilemap, 1536 bytes |  |
| `0x5A19A0` | `$5A:19A0` | TALES_OF_PHANTASIA | 1042 | 1176 |  | tilemap, 2016 bytes |  |
| `0x5A1DB2` | `$5A:1DB2` | TALES_OF_PHANTASIA | 1015 | 3132 |  |  |  |
| `0x5A21A9` | `$5A:21A9` | TALES_OF_PHANTASIA | 1005 | 2896 |  |  |  |
| `0x5A2596` | `$5A:2596` | TALES_OF_PHANTASIA | 988 | 2292 |  |  |  |
| `0x5A2972` | `$5A:2972` | TALES_OF_PHANTASIA | 979 | 1152 |  | tilemap, 1960 bytes |  |
| `0x5A2D45` | `$5A:2D45` | TALES_OF_PHANTASIA | 961 | 1104 |  | tilemap, 1808 bytes |  |
| `0x5A3106` | `$5A:3106` | TALES_OF_PHANTASIA | 960 | 3417 |  |  |  |
| `0x5A34C6` | `$5A:34C6` | TALES_OF_PHANTASIA | 948 | 1552 | 4bpp |  |  |
| `0x5A387A` | `$5A:387A` | TALES_OF_PHANTASIA | 946 | 2424 |  |  |  |
| `0x5A3C2C` | `$5A:3C2C` | TALES_OF_PHANTASIA | 940 | 1944 |  |  |  |
| `0x5A3FD8` | `$5A:3FD8` | TALES_OF_PHANTASIA | 892 | 1752 |  |  |  |
| `0x5A4354` | `$5A:4354` | TALES_OF_PHANTASIA | 892 | 1045 |  | tilemap, 2040 bytes |  |
| `0x5A46D0` | `$5A:46D0` | TALES_OF_PHANTASIA | 884 | 2260 |  |  |  |
| `0x5A4A44` | `$5A:4A44` | TALES_OF_PHANTASIA | 875 | 1616 |  |  |  |
| `0x5A4DAF` | `$5A:4DAF` | TALES_OF_PHANTASIA | 871 | 1876 |  |  |  |
| `0x5A5116` | `$5A:5116` | TALES_OF_PHANTASIA | 870 | 2208 |  |  |  |
| `0x5A547C` | `$5A:547C` | TALES_OF_PHANTASIA | 866 | 2512 |  |  |  |
| `0x5A57DE` | `$5A:57DE` | TALES_OF_PHANTASIA | 866 | 2048 |  |  |  |
| `0x5A5B40` | `$5A:5B40` | TALES_OF_PHANTASIA | 851 | 6744 | 4bpp |  |  |
| `0x5A5E93` | `$5A:5E93` | TALES_OF_PHANTASIA | 839 | 1984 |  |  |  |
| `0x5A61DA` | `$5A:61DA` | TALES_OF_PHANTASIA | 830 | 1136 |  |  |  |
| `0x5A6518` | `$5A:6518` | TALES_OF_PHANTASIA | 828 | 1808 |  |  |  |
| `0x5A6854` | `$5A:6854` | TALES_OF_PHANTASIA | 826 | 2064 |  |  |  |
| `0x5A6B8E` | `$5A:6B8E` | TALES_OF_PHANTASIA | 820 | 1560 | 4bpp |  |  |
| `0x5A6EC2` | `$5A:6EC2` | TALES_OF_PHANTASIA | 814 | 876 |  | tilemap, 1280 bytes |  |
| `0x5A71F0` | `$5A:71F0` | TALES_OF_PHANTASIA | 814 | 4618 | 4bpp |  |  |
| `0x5A751E` | `$5A:751E` | TALES_OF_PHANTASIA | 814 | 1464 | 4bpp |  |  |
| `0x5A784C` | `$5A:784C` | TALES_OF_PHANTASIA | 799 | 1284 |  |  |  |
| `0x5A7B6B` | `$5A:7B6B` | TALES_OF_PHANTASIA | 793 | 5818 |  |  |  |
| `0x5A7E84` | `$5A:7E84` | TALES_OF_PHANTASIA | 792 | 1152 | 4bpp |  |  |
| `0x5A819C` | `$5A:819C` | TALES_OF_PHANTASIA | 786 | 2304 |  |  |  |
| `0x5A84AE` | `$5A:84AE` | TALES_OF_PHANTASIA | 768 | 3850 |  |  |  |
| `0x5A87AE` | `$5A:87AE` | TALES_OF_PHANTASIA | 766 | 2616 |  |  |  |
| `0x5A8AAC` | `$5A:8AAC` | TALES_OF_PHANTASIA | 765 | 1944 |  |  |  |
| `0x5A8DA9` | `$5A:8DA9` | TALES_OF_PHANTASIA | 765 | 896 |  | tilemap, 1464 bytes |  |
| `0x5A90A6` | `$5A:90A6` | TALES_OF_PHANTASIA | 754 | 1752 |  |  |  |
| `0x5A9398` | `$5A:9398` | TALES_OF_PHANTASIA | 754 | 3850 |  |  |  |
| `0x5A968A` | `$5A:968A` | TALES_OF_PHANTASIA | 745 | 1752 |  |  |  |
| `0x5A9973` | `$5A:9973` | TALES_OF_PHANTASIA | 742 | 1040 | 4bpp |  |  |
| `0x5A9C59` | `$5A:9C59` | TALES_OF_PHANTASIA | 715 | 1560 | 4bpp |  |  |
| `0x5A9F24` | `$5A:9F24` | TALES_OF_PHANTASIA | 715 | 1472 | 4bpp |  |  |
| `0x5AA1EF` | `$5A:A1EF` | TALES_OF_PHANTASIA | 714 | 3072 |  |  |  |
| `0x5AA4B9` | `$5A:A4B9` | TALES_OF_PHANTASIA | 709 | 1808 |  |  |  |
| `0x5AA77E` | `$5A:A77E` | TALES_OF_PHANTASIA | 698 | 1040 | 4bpp |  |  |
| `0x5AAA38` | `$5A:AA38` | TALES_OF_PHANTASIA | 694 | 2712 |  |  |  |
| `0x5AACEE` | `$5A:ACEE` | TALES_OF_PHANTASIA | 691 | 780 |  | tilemap, 1512 bytes |  |
| `0x5AAFA1` | `$5A:AFA1` | TALES_OF_PHANTASIA | 688 | 755 |  | tilemap, 1624 bytes |  |
| `0x5AB251` | `$5A:B251` | TALES_OF_PHANTASIA | 686 | 1316 |  |  |  |
| `0x5AB4FF` | `$5A:B4FF` | TALES_OF_PHANTASIA | 684 | 1677 |  |  |  |
| `0x5AB7AB` | `$5A:B7AB` | TALES_OF_PHANTASIA | 683 | 2520 | 4bpp |  |  |
| `0x5ABA56` | `$5A:BA56` | TALES_OF_PHANTASIA | 661 | 1248 |  |  |  |
| `0x5ABCEB` | `$5A:BCEB` | TALES_OF_PHANTASIA | 660 | 1464 | 4bpp |  |  |
| `0x5ABF7F` | `$5A:BF7F` | TALES_OF_PHANTASIA | 654 | 1296 |  |  |  |
| `0x5AC20D` | `$5A:C20D` | TALES_OF_PHANTASIA | 641 | 936 |  |  |  |
| `0x5AC48E` | `$5A:C48E` | TALES_OF_PHANTASIA | 626 | 1072 |  |  |  |
| `0x5AC700` | `$5A:C700` | TALES_OF_PHANTASIA | 626 | 976 |  |  |  |
| `0x5AC972` | `$5A:C972` | TALES_OF_PHANTASIA | 623 | 3082 |  |  |  |
| `0x5ACBE1` | `$5A:CBE1` | TALES_OF_PHANTASIA | 619 | 1464 |  |  |  |
| `0x5ACE4C` | `$5A:CE4C` | TALES_OF_PHANTASIA | 617 | 2712 |  |  |  |
| `0x5AD0B5` | `$5A:D0B5` | TALES_OF_PHANTASIA | 616 | 3082 | 4bpp |  |  |
| `0x5AD31D` | `$5A:D31D` | TALES_OF_PHANTASIA | 611 | 1680 |  |  |  |
| `0x5AD580` | `$5A:D580` | TALES_OF_PHANTASIA | 610 | 1677 | 4bpp |  |  |
| `0x5AD7E2` | `$5A:D7E2` | TALES_OF_PHANTASIA | 609 | 1008 | 4bpp |  |  |
| `0x5ADA43` | `$5A:DA43` | TALES_OF_PHANTASIA | 600 | 976 |  |  |  |
| `0x5ADC9B` | `$5A:DC9B` | TALES_OF_PHANTASIA | 599 | 976 |  |  |  |
| `0x5ADEF2` | `$5A:DEF2` | TALES_OF_PHANTASIA | 598 | 1296 |  |  |  |
| `0x5AE148` | `$5A:E148` | TALES_OF_PHANTASIA | 580 | 2230 |  |  |  |
| `0x5AE38C` | `$5A:E38C` | TALES_OF_PHANTASIA | 579 | 1336 | 4bpp |  |  |
| `0x5AE5CF` | `$5A:E5CF` | TALES_OF_PHANTASIA | 574 | 2712 |  |  |  |
| `0x5AE80D` | `$5A:E80D` | TALES_OF_PHANTASIA | 569 | 1552 | 4bpp |  |  |
| `0x5AEA46` | `$5A:EA46` | TALES_OF_PHANTASIA | 567 | 1284 |  |  |  |
| `0x5AEC7D` | `$5A:EC7D` | TALES_OF_PHANTASIA | 565 | 3082 | 4bpp |  |  |
| `0x5AEEB2` | `$5A:EEB2` | TALES_OF_PHANTASIA | 563 | 3082 | 4bpp |  |  |
| `0x5AF0E5` | `$5A:F0E5` | TALES_OF_PHANTASIA | 560 | 1928 |  |  |  |
| `0x5AF315` | `$5A:F315` | TALES_OF_PHANTASIA | 552 | 1024 |  |  |  |
| `0x5AF53D` | `$5A:F53D` | TALES_OF_PHANTASIA | 552 | 3082 |  |  |  |
| `0x5AF765` | `$5A:F765` | TALES_OF_PHANTASIA | 550 | 2170 |  |  |  |
| `0x5AF98B` | `$5A:F98B` | TALES_OF_PHANTASIA | 548 | 1716 |  |  |  |
| `0x5AFBAF` | `$5A:FBAF` | TALES_OF_PHANTASIA | 544 | 1284 | 4bpp |  |  |
| `0x5AFDCF` | `$5A:FDCF` | TALES_OF_PHANTASIA | 539 | 3082 | 4bpp |  |  |
| `0x5B0000` | `$5B:0000` | TALES_OF_PHANTASIA | 539 | 916 | 4bpp |  | `0x098CE4` |
| `0x5B021B` | `$5B:021B` | TALES_OF_PHANTASIA | 531 | 2890 |  |  |  |
| `0x5B042E` | `$5B:042E` | TALES_OF_PHANTASIA | 529 | 3082 | 4bpp |  |  |
| `0x5B063F` | `$5B:063F` | TALES_OF_PHANTASIA | 523 | 1176 |  |  |  |
| `0x5B084A` | `$5B:084A` | TALES_OF_PHANTASIA | 520 | 1552 |  |  |  |
| `0x5B0A52` | `$5B:0A52` | TALES_OF_PHANTASIA | 518 | 1136 |  |  |  |
| `0x5B0C58` | `$5B:0C58` | TALES_OF_PHANTASIA | 505 | 976 | 4bpp |  |  |
| `0x5B0E51` | `$5B:0E51` | TALES_OF_PHANTASIA | 505 | 1284 | 4bpp |  |  |
| `0x5B104A` | `$5B:104A` | TALES_OF_PHANTASIA | 502 | 1004 |  |  |  |
| `0x5B1240` | `$5B:1240` | TALES_OF_PHANTASIA | 502 | 1616 |  |  |  |
| `0x5B1436` | `$5B:1436` | TALES_OF_PHANTASIA | 500 | 509 |  | tilemap, 872 bytes |  |
| `0x5B162A` | `$5B:162A` | TALES_OF_PHANTASIA | 498 | 3082 |  |  |  |
| `0x5B181C` | `$5B:181C` | TALES_OF_PHANTASIA | 494 | 1168 |  |  |  |
| `0x5B1A0A` | `$5B:1A0A` | TALES_OF_PHANTASIA | 479 | 1396 | 4bpp |  |  |
| `0x5B1BE9` | `$5B:1BE9` | TALES_OF_PHANTASIA | 478 | 656 | 4bpp |  |  |
| `0x5B1DC7` | `$5B:1DC7` | TALES_OF_PHANTASIA | 477 | 515 |  | tilemap, 1264 bytes |  |
| `0x5B1FA4` | `$5B:1FA4` | TALES_OF_PHANTASIA | 471 | 768 | 4bpp |  |  |
| `0x5B217B` | `$5B:217B` | TALES_OF_PHANTASIA | 463 | 699 | 4bpp |  |  |
| `0x5B234A` | `$5B:234A` | TALES_OF_PHANTASIA | 461 | 976 | 4bpp |  |  |
| `0x5B2517` | `$5B:2517` | TALES_OF_PHANTASIA | 460 | 699 | 4bpp |  |  |
| `0x5B26E3` | `$5B:26E3` | TALES_OF_PHANTASIA | 460 | 976 |  |  |  |
| `0x5B28AF` | `$5B:28AF` | TALES_OF_PHANTASIA | 457 | 1752 |  |  |  |
| `0x5B2A78` | `$5B:2A78` | TALES_OF_PHANTASIA | 454 | 512 | 3bpp |  |  |
| `0x5B2C3E` | `$5B:2C3E` | TALES_OF_PHANTASIA | 450 | 1930 |  |  |  |
| `0x5B2E00` | `$5B:2E00` | TALES_OF_PHANTASIA | 448 | 699 | 4bpp |  |  |
| `0x5B2FC0` | `$5B:2FC0` | TALES_OF_PHANTASIA | 448 | 856 | 4bpp |  |  |
| `0x5B3180` | `$5B:3180` | TALES_OF_PHANTASIA | 444 | 976 |  |  |  |
| `0x5B333C` | `$5B:333C` | TALES_OF_PHANTASIA | 443 | 458 |  | tilemap, 624 bytes |  |
| `0x5B34F7` | `$5B:34F7` | TALES_OF_PHANTASIA | 443 | 656 |  |  |  |
| `0x5B36B2` | `$5B:36B2` | TALES_OF_PHANTASIA | 443 | 1312 |  |  |  |
| `0x5B386D` | `$5B:386D` | TALES_OF_PHANTASIA | 442 | 1744 |  |  |  |
| `0x5B3A27` | `$5B:3A27` | TALES_OF_PHANTASIA | 439 | 699 | 4bpp |  |  |
| `0x5B3BDE` | `$5B:3BDE` | TALES_OF_PHANTASIA | 439 | 784 |  |  |  |
| `0x5B3D95` | `$5B:3D95` | TALES_OF_PHANTASIA | 435 | 816 |  |  |  |
| `0x5B3F48` | `$5B:3F48` | TALES_OF_PHANTASIA | 435 | 832 | 4bpp |  |  |
| `0x5B40FB` | `$5B:40FB` | TALES_OF_PHANTASIA | 432 | 856 | 4bpp |  |  |
| `0x5B42AB` | `$5B:42AB` | TALES_OF_PHANTASIA | 429 | 1546 |  |  |  |
| `0x5B4458` | `$5B:4458` | TALES_OF_PHANTASIA | 424 | 1546 |  |  |  |
| `0x5B4600` | `$5B:4600` | TALES_OF_PHANTASIA | 418 | 736 | 4bpp |  |  |
| `0x5B47A2` | `$5B:47A2` | TALES_OF_PHANTASIA | 418 | 699 | 4bpp |  |  |
| `0x5B4944` | `$5B:4944` | TALES_OF_PHANTASIA | 417 | 699 | 4bpp |  |  |
| `0x5B4AE5` | `$5B:4AE5` | TALES_OF_PHANTASIA | 416 | 1336 |  |  |  |
| `0x5B4C85` | `$5B:4C85` | TALES_OF_PHANTASIA | 415 | 1176 | 4bpp |  |  |
| `0x5B4E24` | `$5B:4E24` | TALES_OF_PHANTASIA | 415 | 1928 |  |  |  |
| `0x5B4FC3` | `$5B:4FC3` | TALES_OF_PHANTASIA | 414 | 1136 | 4bpp |  |  |
| `0x5B5161` | `$5B:5161` | TALES_OF_PHANTASIA | 414 | 916 | 4bpp |  |  |
| `0x5B52FF` | `$5B:52FF` | TALES_OF_PHANTASIA | 411 | 976 |  |  |  |
| `0x5B549A` | `$5B:549A` | TALES_OF_PHANTASIA | 408 | 466 |  |  |  |
| `0x5B5632` | `$5B:5632` | TALES_OF_PHANTASIA | 403 | 1524 |  |  |  |
| `0x5B57C5` | `$5B:57C5` | TALES_OF_PHANTASIA | 402 | 1014 | 4bpp |  |  |
| `0x5B5957` | `$5B:5957` | TALES_OF_PHANTASIA | 400 | 776 |  |  |  |
| `0x5B5AE7` | `$5B:5AE7` | TALES_OF_PHANTASIA | 396 | 1419 | 4bpp |  |  |
| `0x5B5C73` | `$5B:5C73` | TALES_OF_PHANTASIA | 393 | 676 | 4bpp |  |  |
| `0x5B5DFC` | `$5B:5DFC` | TALES_OF_PHANTASIA | 389 | 466 |  |  |  |
| `0x5B5F81` | `$5B:5F81` | TALES_OF_PHANTASIA | 388 | 736 | 4bpp |  |  |
| `0x5B6105` | `$5B:6105` | TALES_OF_PHANTASIA | 387 | 808 |  |  |  |
| `0x5B6288` | `$5B:6288` | TALES_OF_PHANTASIA | 386 | 1024 |  |  |  |
| `0x5B640A` | `$5B:640A` | TALES_OF_PHANTASIA | 384 | 699 | 4bpp |  |  |
| `0x5B658A` | `$5B:658A` | TALES_OF_PHANTASIA | 383 | 826 | 4bpp |  |  |
| `0x5B6709` | `$5B:6709` | TALES_OF_PHANTASIA | 381 | 466 |  |  |  |
| `0x5B6886` | `$5B:6886` | TALES_OF_PHANTASIA | 380 | 699 | 4bpp |  |  |
| `0x5B6A02` | `$5B:6A02` | TALES_OF_PHANTASIA | 379 | 380 |  | tilemap, 704 bytes |  |
| `0x5B6B7D` | `$5B:6B7D` | TALES_OF_PHANTASIA | 377 | 699 | 4bpp |  |  |
| `0x5B6CF6` | `$5B:6CF6` | TALES_OF_PHANTASIA | 376 | 643 | 4bpp | tilemap, 2048 bytes |  |
| `0x5B6E6E` | `$5B:6E6E` | TALES_OF_PHANTASIA | 376 | 1150 |  |  |  |
| `0x5B6FE6` | `$5B:6FE6` | TALES_OF_PHANTASIA | 371 | 808 | 4bpp |  |  |
| `0x5B7159` | `$5B:7159` | TALES_OF_PHANTASIA | 370 | 466 |  |  |  |
| `0x5B72CB` | `$5B:72CB` | TALES_OF_PHANTASIA | 369 | 1464 | 4bpp |  |  |
| `0x5B743C` | `$5B:743C` | TALES_OF_PHANTASIA | 360 | 706 | 4bpp |  |  |
| `0x5B75A4` | `$5B:75A4` | TALES_OF_PHANTASIA | 360 | 399 |  | tilemap, 816 bytes |  |
| `0x5B770C` | `$5B:770C` | TALES_OF_PHANTASIA | 360 | 699 | 4bpp |  |  |
| `0x5B7874` | `$5B:7874` | TALES_OF_PHANTASIA | 360 | 466 |  |  |  |
| `0x5B79DC` | `$5B:79DC` | TALES_OF_PHANTASIA | 358 | 844 | 4bpp |  |  |
| `0x5B7B42` | `$5B:7B42` | TALES_OF_PHANTASIA | 357 | 466 |  |  |  |
| `0x5B7CA7` | `$5B:7CA7` | TALES_OF_PHANTASIA | 355 | 676 | 4bpp |  |  |
| `0x5B7E0A` | `$5B:7E0A` | TALES_OF_PHANTASIA | 354 | 879 | 4bpp |  |  |
| `0x5B7F6C` | `$5B:7F6C` | TALES_OF_PHANTASIA | 354 | 376 |  | tilemap, 1336 bytes |  |
| `0x5B80CE` | `$5B:80CE` | TALES_OF_PHANTASIA | 353 | 1032 |  |  |  |
| `0x5B822F` | `$5B:822F` | TALES_OF_PHANTASIA | 352 | 1644 | 4bpp |  |  |
| `0x5B838F` | `$5B:838F` | TALES_OF_PHANTASIA | 351 | 970 | 4bpp |  |  |
| `0x5B84EE` | `$5B:84EE` | TALES_OF_PHANTASIA | 349 | 646 | 4bpp |  |  |
| `0x5B864B` | `$5B:864B` | TALES_OF_PHANTASIA | 349 | 466 |  |  |  |
| `0x5B87A8` | `$5B:87A8` | TALES_OF_PHANTASIA | 348 | 916 | 4bpp |  |  |
| `0x5B8904` | `$5B:8904` | TALES_OF_PHANTASIA | 345 | 466 |  |  |  |
| `0x5B8A5D` | `$5B:8A5D` | TALES_OF_PHANTASIA | 342 | 814 | 4bpp |  |  |
| `0x5B8BB3` | `$5B:8BB3` | TALES_OF_PHANTASIA | 342 | 736 | 4bpp |  |  |
| `0x5B8D09` | `$5B:8D09` | TALES_OF_PHANTASIA | 342 | 736 | 4bpp |  |  |
| `0x5B8E5F` | `$5B:8E5F` | TALES_OF_PHANTASIA | 341 | 676 | 4bpp |  |  |
| `0x5B8FB4` | `$5B:8FB4` | TALES_OF_PHANTASIA | 341 | 466 |  |  |  |
| `0x5B9109` | `$5B:9109` | TALES_OF_PHANTASIA | 339 | 736 | 4bpp |  |  |
| `0x5B925C` | `$5B:925C` | TALES_OF_PHANTASIA | 337 | 616 | 4bpp |  |  |
| `0x5B93AD` | `$5B:93AD` | TALES_OF_PHANTASIA | 334 | 466 |  |  |  |
| `0x5B94FB` | `$5B:94FB` | TALES_OF_PHANTASIA | 330 | 466 |  |  |  |
| `0x5B9645` | `$5B:9645` | TALES_OF_PHANTASIA | 325 | 730 | 4bpp |  |  |
| `0x5B978A` | `$5B:978A` | TALES_OF_PHANTASIA | 325 | 736 |  |  |  |
| `0x5B98CF` | `$5B:98CF` | TALES_OF_PHANTASIA | 323 | 736 | 4bpp |  |  |
| `0x5B9A12` | `$5B:9A12` | TALES_OF_PHANTASIA | 318 | 616 | 4bpp |  |  |
| `0x5B9B50` | `$5B:9B50` | TALES_OF_PHANTASIA | 316 | 784 | 4bpp |  |  |
| `0x5B9C8C` | `$5B:9C8C` | TALES_OF_PHANTASIA | 316 | 466 |  |  |  |
| `0x5B9DC8` | `$5B:9DC8` | TALES_OF_PHANTASIA | 314 | 699 | 4bpp |  |  |
| `0x5B9F02` | `$5B:9F02` | TALES_OF_PHANTASIA | 313 | 353 |  | tilemap, 384 bytes |  |
| `0x5BA03B` | `$5B:A03B` | TALES_OF_PHANTASIA | 312 | 313 |  | tilemap, 752 bytes |  |
| `0x5BA173` | `$5B:A173` | TALES_OF_PHANTASIA | 312 | 466 |  |  |  |
| `0x5BA2AB` | `$5B:A2AB` | TALES_OF_PHANTASIA | 311 | 466 |  |  |  |
| `0x5BA3E2` | `$5B:A3E2` | TALES_OF_PHANTASIA | 311 | 466 |  |  |  |
| `0x5BA519` | `$5B:A519` | TALES_OF_PHANTASIA | 307 | 616 | 4bpp |  |  |
| `0x5BA64C` | `$5B:A64C` | TALES_OF_PHANTASIA | 307 | 466 |  |  |  |
| `0x5BA77F` | `$5B:A77F` | TALES_OF_PHANTASIA | 306 | 646 | 4bpp |  |  |
| `0x5BA8B1` | `$5B:A8B1` | TALES_OF_PHANTASIA | 305 | 768 |  |  |  |
| `0x5BA9E2` | `$5B:A9E2` | TALES_OF_PHANTASIA | 301 | 730 | 4bpp |  |  |
| `0x5BAB0F` | `$5B:AB0F` | TALES_OF_PHANTASIA | 300 | 1028 |  |  |  |
| `0x5BAC3B` | `$5B:AC3B` | TALES_OF_PHANTASIA | 296 | 736 | 4bpp |  |  |
| `0x5BAD63` | `$5B:AD63` | TALES_OF_PHANTASIA | 294 | 466 |  |  |  |
| `0x5BAE89` | `$5B:AE89` | TALES_OF_PHANTASIA | 294 | 848 | 4bpp |  |  |
| `0x5BAFAF` | `$5B:AFAF` | TALES_OF_PHANTASIA | 293 | 766 | 4bpp |  |  |
| `0x5BB0D4` | `$5B:B0D4` | TALES_OF_PHANTASIA | 292 | 283 |  | tilemap, 720 bytes |  |
| `0x5BB1F8` | `$5B:B1F8` | TALES_OF_PHANTASIA | 288 | 556 | 4bpp |  |  |
| `0x5BB318` | `$5B:B318` | TALES_OF_PHANTASIA | 285 | 1287 | 4bpp |  |  |
| `0x5BB435` | `$5B:B435` | TALES_OF_PHANTASIA | 283 | 466 |  |  |  |
| `0x5BB550` | `$5B:B550` | TALES_OF_PHANTASIA | 280 | 699 | 4bpp |  |  |
| `0x5BB668` | `$5B:B668` | TALES_OF_PHANTASIA | 277 | 295 |  | tilemap, 512 bytes |  |
| `0x5BB77D` | `$5B:B77D` | TALES_OF_PHANTASIA | 277 | 556 | 4bpp |  |  |
| `0x5BB892` | `$5B:B892` | TALES_OF_PHANTASIA | 276 | 466 |  |  |  |
| `0x5BB9A6` | `$5B:B9A6` | TALES_OF_PHANTASIA | 273 | 264 |  | tilemap, 872 bytes |  |
| `0x5BBAB7` | `$5B:BAB7` | TALES_OF_PHANTASIA | 269 | 766 | 4bpp |  |  |
| `0x5BBBC4` | `$5B:BBC4` | TALES_OF_PHANTASIA | 268 | 466 |  |  |  |
| `0x5BBCD0` | `$5B:BCD0` | TALES_OF_PHANTASIA | 267 | 556 | 4bpp |  |  |
| `0x5BBDDB` | `$5B:BDDB` | TALES_OF_PHANTASIA | 266 | 466 |  |  |  |
| `0x5BBEE5` | `$5B:BEE5` | TALES_OF_PHANTASIA | 265 | 776 |  |  |  |
| `0x5BBFEE` | `$5B:BFEE` | TALES_OF_PHANTASIA | 265 | 256 |  |  |  |
| `0x5BC0F7` | `$5B:C0F7` | TALES_OF_PHANTASIA | 263 | 466 |  |  |  |
| `0x5BC1FE` | `$5B:C1FE` | TALES_OF_PHANTASIA | 261 | 466 |  |  |  |
| `0x5BC303` | `$5B:C303` | TALES_OF_PHANTASIA | 257 | 1239 | 4bpp |  |  |
| `0x5BC404` | `$5B:C404` | TALES_OF_PHANTASIA | 256 | 466 |  |  |  |
| `0x5BC504` | `$5B:C504` | TALES_OF_PHANTASIA | 255 | 466 |  |  |  |
| `0x5BC603` | `$5B:C603` | TALES_OF_PHANTASIA | 255 | 466 |  |  |  |
| `0x5BC702` | `$5B:C702` | TALES_OF_PHANTASIA | 255 | 466 |  |  |  |
| `0x5BC801` | `$5B:C801` | TALES_OF_PHANTASIA | 255 | 766 | 4bpp |  |  |
| `0x5BC900` | `$5B:C900` | TALES_OF_PHANTASIA | 254 | 924 | 4bpp |  |  |
| `0x5BC9FE` | `$5B:C9FE` | TALES_OF_PHANTASIA | 251 | 496 |  |  |  |
| `0x5BCAF9` | `$5B:CAF9` | TALES_OF_PHANTASIA | 250 | 466 |  |  |  |
| `0x5BCBF3` | `$5B:CBF3` | TALES_OF_PHANTASIA | 245 | 744 | 4bpp |  |  |
| `0x5BCCE8` | `$5B:CCE8` | TALES_OF_PHANTASIA | 243 | 466 |  |  |  |
| `0x5BCDDB` | `$5B:CDDB` | TALES_OF_PHANTASIA | 241 | 699 | 4bpp |  |  |
| `0x5BCECC` | `$5B:CECC` | TALES_OF_PHANTASIA | 239 | 466 |  |  |  |
| `0x5BCFBB` | `$5B:CFBB` | TALES_OF_PHANTASIA | 238 | 706 | 4bpp |  |  |
| `0x5BD0A9` | `$5B:D0A9` | TALES_OF_PHANTASIA | 235 | 466 |  |  |  |
| `0x5BD194` | `$5B:D194` | TALES_OF_PHANTASIA | 233 | 466 |  |  |  |
| `0x5BD27D` | `$5B:D27D` | TALES_OF_PHANTASIA | 231 | 528 | 4bpp |  |  |
| `0x5BD364` | `$5B:D364` | TALES_OF_PHANTASIA | 231 | 466 |  |  |  |
| `0x5BD44B` | `$5B:D44B` | TALES_OF_PHANTASIA | 230 | 466 |  |  |  |
| `0x5BD531` | `$5B:D531` | TALES_OF_PHANTASIA | 227 | 736 | 4bpp |  |  |
| `0x5BD614` | `$5B:D614` | TALES_OF_PHANTASIA | 226 | 699 | 4bpp |  |  |
| `0x5BD6F6` | `$5B:D6F6` | TALES_OF_PHANTASIA | 223 | 706 | 4bpp |  |  |
| `0x5BD7D5` | `$5B:D7D5` | TALES_OF_PHANTASIA | 219 | 225 |  | tilemap, 688 bytes |  |
| `0x5BD8B0` | `$5B:D8B0` | TALES_OF_PHANTASIA | 219 | 466 |  |  |  |
| `0x5BD98B` | `$5B:D98B` | TALES_OF_PHANTASIA | 218 | 594 | 4bpp |  |  |
| `0x5BDA65` | `$5B:DA65` | TALES_OF_PHANTASIA | 215 | 676 | 4bpp |  |  |
| `0x5BDB3C` | `$5B:DB3C` | TALES_OF_PHANTASIA | 215 | 466 |  |  |  |
| `0x5BDC13` | `$5B:DC13` | TALES_OF_PHANTASIA | 212 | 466 |  |  |  |
| `0x5BDCE7` | `$5B:DCE7` | TALES_OF_PHANTASIA | 209 | 466 |  |  |  |
| `0x5BDDB8` | `$5B:DDB8` | TALES_OF_PHANTASIA | 208 | 466 |  |  |  |
| `0x5BDE88` | `$5B:DE88` | TALES_OF_PHANTASIA | 208 | 526 | 4bpp |  |  |
| `0x5BDF58` | `$5B:DF58` | TALES_OF_PHANTASIA | 207 | 699 | 4bpp |  |  |
| `0x5BE027` | `$5B:E027` | TALES_OF_PHANTASIA | 206 | 699 | 4bpp |  |  |
| `0x5BE0F5` | `$5B:E0F5` | TALES_OF_PHANTASIA | 206 | 616 | 4bpp |  |  |
| `0x5BE1C3` | `$5B:E1C3` | TALES_OF_PHANTASIA | 203 | 616 | 4bpp |  |  |
| `0x5BE28E` | `$5B:E28E` | TALES_OF_PHANTASIA | 202 | 526 | 4bpp |  |  |
| `0x5BE358` | `$5B:E358` | TALES_OF_PHANTASIA | 200 | 466 |  |  |  |
| `0x5BE420` | `$5B:E420` | TALES_OF_PHANTASIA | 198 | 466 |  |  |  |
| `0x5BE4E6` | `$5B:E4E6` | TALES_OF_PHANTASIA | 197 | 699 | 4bpp |  |  |
| `0x5BE5AB` | `$5B:E5AB` | TALES_OF_PHANTASIA | 196 | 466 |  |  |  |
| `0x5BE66F` | `$5B:E66F` | TALES_OF_PHANTASIA | 195 | 526 | 4bpp |  |  |
| `0x5BE732` | `$5B:E732` | TALES_OF_PHANTASIA | 193 | 466 |  |  |  |
| `0x5BE7F3` | `$5B:E7F3` | TALES_OF_PHANTASIA | 190 | 466 |  |  |  |
| `0x5BE8B1` | `$5B:E8B1` | TALES_OF_PHANTASIA | 188 | 466 |  |  |  |
| `0x5BE96D` | `$5B:E96D` | TALES_OF_PHANTASIA | 183 | 466 |  |  |  |
| `0x5BEA24` | `$5B:EA24` | TALES_OF_PHANTASIA | 183 | 466 |  |  |  |
| `0x5BEADB` | `$5B:EADB` | TALES_OF_PHANTASIA | 180 | 466 |  |  |  |
| `0x5BEB8F` | `$5B:EB8F` | TALES_OF_PHANTASIA | 179 | 466 |  |  |  |
| `0x5BEC42` | `$5B:EC42` | TALES_OF_PHANTASIA | 178 | 466 |  |  |  |
| `0x5BECF4` | `$5B:ECF4` | TALES_OF_PHANTASIA | 178 | 466 |  |  |  |
| `0x5BEDA6` | `$5B:EDA6` | TALES_OF_PHANTASIA | 177 | 256 |  |  |  |
| `0x5BEE57` | `$5B:EE57` | TALES_OF_PHANTASIA | 170 | 161 |  | tilemap, 472 bytes |  |
| `0x5BEF01` | `$5B:EF01` | TALES_OF_PHANTASIA | 169 | 466 |  |  |  |
| `0x5BEFAA` | `$5B:EFAA` | TALES_OF_PHANTASIA | 167 | 466 |  |  |  |
| `0x5BF051` | `$5B:F051` | TALES_OF_PHANTASIA | 166 | 466 |  |  |  |
| `0x5BF0F7` | `$5B:F0F7` | TALES_OF_PHANTASIA | 157 | 466 |  |  |  |
| `0x5BF194` | `$5B:F194` | TALES_OF_PHANTASIA | 146 | 466 |  |  |  |
| `0x5BF226` | `$5B:F226` | TALES_OF_PHANTASIA | 143 | 134 |  | tilemap, 280 bytes |  |
| `0x5BF2B5` | `$5B:F2B5` | TALES_OF_PHANTASIA | 141 | 466 |  |  |  |
| `0x5BF342` | `$5B:F342` | TALES_OF_PHANTASIA | 139 | 256 |  |  |  |
| `0x5BF3CD` | `$5B:F3CD` | TALES_OF_PHANTASIA | 136 | 466 |  |  |  |
| `0x5BF455` | `$5B:F455` | TALES_OF_PHANTASIA | 136 | 466 |  |  |  |
| `0x5BF4DD` | `$5B:F4DD` | TALES_OF_PHANTASIA | 135 | 624 |  |  |  |
| `0x5BF564` | `$5B:F564` | TALES_OF_PHANTASIA | 130 | 1032 |  |  |  |
| `0x5BF5E6` | `$5B:F5E6` | TALES_OF_PHANTASIA | 125 | 162 |  | tilemap, 984 bytes |  |
| `0x5BF663` | `$5B:F663` | TALES_OF_PHANTASIA | 118 | 244 |  |  |  |
| `0x5BF6D9` | `$5B:F6D9` | TALES_OF_PHANTASIA | 116 | 1032 |  |  |  |
| `0x5BF74D` | `$5B:F74D` | TALES_OF_PHANTASIA | 109 | 466 |  |  |  |
| `0x5BF7BA` | `$5B:F7BA` | TALES_OF_PHANTASIA | 102 | 253 |  |  |  |
| `0x5BF820` | `$5B:F820` | TALES_OF_PHANTASIA | 102 | 252 |  |  |  |
| `0x5BF886` | `$5B:F886` | TALES_OF_PHANTASIA | 91 | 388 |  |  |  |
| `0x5BF8E1` | `$5B:F8E1` | TALES_OF_PHANTASIA | 78 | 160 |  |  |  |
| `0x5BF92F` | `$5B:F92F` | TALES_OF_PHANTASIA | 68 | 255 |  |  |  |
| `0x5BF973` | `$5B:F973` | TALES_OF_PHANTASIA | 56 | 189 |  |  |  |
| `0x5BF9AB` | `$5B:F9AB` | TALES_OF_PHANTASIA | 55 | 109 |  |  |  |
| `0x5BF9E2` | `$5B:F9E2` | TALES_OF_PHANTASIA | 53 | 109 |  |  |  |
| `0x5BFA17` | `$5B:FA17` | TALES_OF_PHANTASIA | 43 | 86 |  |  |  |
| `0x5BFA42` | `$5B:FA42` | TALES_OF_PHANTASIA | 40 | 31 |  | tilemap, 48 bytes |  |
| `0x5BFA6A` | `$5B:FA6A` | TALES_OF_PHANTASIA | 34 | 167 |  |  |  |
| `0x5BFA8C` | `$5B:FA8C` | TALES_OF_PHANTASIA | 31 | 22 |  | tilemap, 112 bytes |  |
| `0x5BFAAB` | `$5B:FAAB` | TALES_OF_PHANTASIA | 18 | 90 |  |  |  |
| `0x5C0000` | `$5C:0000` | TALES_OF_PHANTASIA | 13989 | 16384 | 4bpp |  | `0x098CF4` |
| `0x5C36A5` | `$5C:36A5` | TALES_OF_PHANTASIA | 11979 | 16384 | 4bpp |  |  |
| `0x5C6570` | `$5C:6570` | TALES_OF_PHANTASIA | 11515 | 16384 | 4bpp |  |  |
| `0x5C926B` | `$5C:926B` | TALES_OF_PHANTASIA | 11415 | 16384 | 4bpp |  |  |
| `0x5CBF02` | `$5C:BF02` | TALES_OF_PHANTASIA | 11309 | 16384 | 4bpp |  |  |
| `0x5CEB2F` | `$5C:EB2F` | TALES_OF_PHANTASIA | 4340 | 12312 |  |  |  |
| `0x5CFC23` | `$5C:FC23` | TALES_OF_PHANTASIA | 965 | 3096 |  |  |  |
| `0x5D0000` | `$5D:0000` | TALES_OF_PHANTASIA | 9821 | 16384 | 4bpp |  | `0x098D04` |
| `0x5D265D` | `$5D:265D` | TALES_OF_PHANTASIA | 9789 | 16384 | 4bpp |  |  |
| `0x5D4C9A` | `$5D:4C9A` | TALES_OF_PHANTASIA | 9764 | 16384 | 4bpp |  |  |
| `0x5D72BE` | `$5D:72BE` | TALES_OF_PHANTASIA | 8913 | 16384 | 4bpp |  |  |
| `0x5D958F` | `$5D:958F` | TALES_OF_PHANTASIA | 6918 | 16384 | 4bpp |  |  |
| `0x5DB095` | `$5D:B095` | TALES_OF_PHANTASIA | 6851 | 16384 | 4bpp |  |  |
| `0x5DCB58` | `$5D:CB58` | TALES_OF_PHANTASIA | 6521 | 16384 | 4bpp |  |  |
| `0x5DE4D1` | `$5D:E4D1` | TALES_OF_PHANTASIA | 3959 | 12312 |  |  |  |
| `0x5DF448` | `$5D:F448` | TALES_OF_PHANTASIA | 2751 | 7168 |  |  |  |
| `0x5DFF07` | `$5D:FF07` | TALES_OF_PHANTASIA | 249 | 466 |  |  |  |
| `0x5E0000` | `$5E:0000` | TALES_OF_PHANTASIA | 3900 | 12312 |  |  |  |
| `0x5E0F3C` | `$5E:0F3C` | TALES_OF_PHANTASIA | 2246 | 12312 |  |  |  |
| `0x5E1802` | `$5E:1802` | TALES_OF_PHANTASIA | 1687 | 2988 |  |  |  |
| `0x5E1E99` | `$5E:1E99` | TALES_OF_PHANTASIA | 1238 | 4720 |  |  |  |
| `0x5E236F` | `$5E:236F` | TALES_OF_PHANTASIA | 1164 | 1320 |  | tilemap, 1688 bytes |  |
| `0x5E27FB` | `$5E:27FB` | TALES_OF_PHANTASIA | 1009 | 1115 |  | tilemap, 1784 bytes |  |
| `0x5E2BEC` | `$5E:2BEC` | TALES_OF_PHANTASIA | 1008 | 2274 |  |  |  |
| `0x5E2FDC` | `$5E:2FDC` | TALES_OF_PHANTASIA | 1003 | 2896 |  |  |  |
| `0x5E33C7` | `$5E:33C7` | TALES_OF_PHANTASIA | 1002 | 2274 |  |  |  |
| `0x5E37B1` | `$5E:37B1` | TALES_OF_PHANTASIA | 956 | 2064 |  |  |  |
| `0x5E3B6D` | `$5E:3B6D` | TALES_OF_PHANTASIA | 884 | 2556 |  |  |  |
| `0x5E3EE1` | `$5E:3EE1` | TALES_OF_PHANTASIA | 852 | 1144 |  |  |  |
| `0x5E4235` | `$5E:4235` | TALES_OF_PHANTASIA | 807 | 1144 |  |  |  |
| `0x5E455C` | `$5E:455C` | TALES_OF_PHANTASIA | 798 | 1144 |  |  |  |
| `0x5E487A` | `$5E:487A` | TALES_OF_PHANTASIA | 792 | 1144 |  |  |  |
| `0x5E4B92` | `$5E:4B92` | TALES_OF_PHANTASIA | 780 | 1144 |  |  |  |
| `0x5E4E9E` | `$5E:4E9E` | TALES_OF_PHANTASIA | 768 | 1144 |  |  |  |
| `0x5E519E` | `$5E:519E` | TALES_OF_PHANTASIA | 758 | 838 |  | tilemap, 1064 bytes |  |
| `0x5E5494` | `$5E:5494` | TALES_OF_PHANTASIA | 745 | 851 |  | tilemap, 1288 bytes |  |
| `0x5E577D` | `$5E:577D` | TALES_OF_PHANTASIA | 737 | 805 |  | tilemap, 1768 bytes |  |
| `0x5E5A5E` | `$5E:5A5E` | TALES_OF_PHANTASIA | 723 | 754 |  | tilemap, 1120 bytes |  |
| `0x5E5D31` | `$5E:5D31` | TALES_OF_PHANTASIA | 712 | 1040 | 4bpp |  |  |
| `0x5E5FF9` | `$5E:5FF9` | TALES_OF_PHANTASIA | 690 | 1789 |  |  |  |
| `0x5E62AB` | `$5E:62AB` | TALES_OF_PHANTASIA | 690 | 2199 |  |  |  |
| `0x5E655D` | `$5E:655D` | TALES_OF_PHANTASIA | 690 | 1040 | 4bpp |  |  |
| `0x5E680F` | `$5E:680F` | TALES_OF_PHANTASIA | 679 | 2199 |  |  |  |
| `0x5E6AB6` | `$5E:6AB6` | TALES_OF_PHANTASIA | 666 | 3250 |  |  |  |
| `0x5E6D50` | `$5E:6D50` | TALES_OF_PHANTASIA | 656 | 2139 | 4bpp |  |  |
| `0x5E6FE0` | `$5E:6FE0` | TALES_OF_PHANTASIA | 643 | 2217 | 4bpp |  |  |
| `0x5E7263` | `$5E:7263` | TALES_OF_PHANTASIA | 614 | 1048 |  |  |  |
| `0x5E74C9` | `$5E:74C9` | TALES_OF_PHANTASIA | 589 | 1872 |  |  |  |
| `0x5E7716` | `$5E:7716` | TALES_OF_PHANTASIA | 579 | 1486 |  |  |  |
| `0x5E7959` | `$5E:7959` | TALES_OF_PHANTASIA | 566 | 1396 |  |  |  |
| `0x5E7B8F` | `$5E:7B8F` | TALES_OF_PHANTASIA | 566 | 1560 |  |  |  |
| `0x5E7DC5` | `$5E:7DC5` | TALES_OF_PHANTASIA | 558 | 1806 |  |  |  |
| `0x5E7FF3` | `$5E:7FF3` | TALES_OF_PHANTASIA | 555 | 574 |  | tilemap, 1376 bytes |  |
| `0x5E821E` | `$5E:821E` | TALES_OF_PHANTASIA | 522 | 1346 |  |  |  |
| `0x5E8428` | `$5E:8428` | TALES_OF_PHANTASIA | 516 | 896 |  |  |  |
| `0x5E862C` | `$5E:862C` | TALES_OF_PHANTASIA | 516 | 1662 |  |  |  |
| `0x5E8830` | `$5E:8830` | TALES_OF_PHANTASIA | 513 | 763 | 4bpp | tilemap, 2048 bytes |  |
| `0x5E8A31` | `$5E:8A31` | TALES_OF_PHANTASIA | 491 | 1936 | 4bpp |  |  |
| `0x5E8C1C` | `$5E:8C1C` | TALES_OF_PHANTASIA | 482 | 1136 |  |  |  |
| `0x5E8DFE` | `$5E:8DFE` | TALES_OF_PHANTASIA | 476 | 1096 |  |  |  |
| `0x5E8FDA` | `$5E:8FDA` | TALES_OF_PHANTASIA | 472 | 1374 | 4bpp |  |  |
| `0x5E91B2` | `$5E:91B2` | TALES_OF_PHANTASIA | 450 | 1276 |  |  |  |
| `0x5E9374` | `$5E:9374` | TALES_OF_PHANTASIA | 448 | 1080 |  |  |  |
| `0x5E9534` | `$5E:9534` | TALES_OF_PHANTASIA | 446 | 512 | 4bpp |  |  |
| `0x5E96F2` | `$5E:96F2` | TALES_OF_PHANTASIA | 443 | 916 |  |  |  |
| `0x5E98AD` | `$5E:98AD` | TALES_OF_PHANTASIA | 434 | 856 | 4bpp |  |  |
| `0x5E9A5F` | `$5E:9A5F` | TALES_OF_PHANTASIA | 434 | 512 | 4bpp |  |  |
| `0x5E9C11` | `$5E:9C11` | TALES_OF_PHANTASIA | 420 | 916 |  |  |  |
| `0x5E9DB5` | `$5E:9DB5` | TALES_OF_PHANTASIA | 408 | 1595 |  |  |  |
| `0x5E9F4D` | `$5E:9F4D` | TALES_OF_PHANTASIA | 403 | 984 |  |  |  |
| `0x5EA0E0` | `$5E:A0E0` | TALES_OF_PHANTASIA | 402 | 1914 | 4bpp |  |  |
| `0x5EA272` | `$5E:A272` | TALES_OF_PHANTASIA | 383 | 1264 |  |  |  |
| `0x5EA3F1` | `$5E:A3F1` | TALES_OF_PHANTASIA | 378 | 466 |  |  |  |
| `0x5EA56B` | `$5E:A56B` | TALES_OF_PHANTASIA | 366 | 676 | 4bpp |  |  |
| `0x5EA6D9` | `$5E:A6D9` | TALES_OF_PHANTASIA | 365 | 1168 |  |  |  |
| `0x5EA846` | `$5E:A846` | TALES_OF_PHANTASIA | 363 | 988 | 4bpp |  |  |
| `0x5EA9B1` | `$5E:A9B1` | TALES_OF_PHANTASIA | 359 | 1034 |  |  |  |
| `0x5EAB18` | `$5E:AB18` | TALES_OF_PHANTASIA | 340 | 856 | 4bpp |  |  |
| `0x5EAC6C` | `$5E:AC6C` | TALES_OF_PHANTASIA | 337 | 976 | 4bpp |  |  |
| `0x5EADBD` | `$5E:ADBD` | TALES_OF_PHANTASIA | 335 | 766 | 4bpp |  |  |
| `0x5EAF0C` | `$5E:AF0C` | TALES_OF_PHANTASIA | 331 | 1168 |  |  |  |
| `0x5EB057` | `$5E:B057` | TALES_OF_PHANTASIA | 330 | 646 | 4bpp |  |  |
| `0x5EB1A1` | `$5E:B1A1` | TALES_OF_PHANTASIA | 329 | 736 | 4bpp |  |  |
| `0x5EB2EA` | `$5E:B2EA` | TALES_OF_PHANTASIA | 322 | 844 | 4bpp |  |  |
| `0x5EB42C` | `$5E:B42C` | TALES_OF_PHANTASIA | 314 | 766 | 4bpp |  |  |
| `0x5EB566` | `$5E:B566` | TALES_OF_PHANTASIA | 311 | 886 | 4bpp |  |  |
| `0x5EB69D` | `$5E:B69D` | TALES_OF_PHANTASIA | 310 | 706 | 4bpp |  |  |
| `0x5EB7D3` | `$5E:B7D3` | TALES_OF_PHANTASIA | 297 | 592 |  |  |  |
| `0x5EB8FC` | `$5E:B8FC` | TALES_OF_PHANTASIA | 290 | 699 | 4bpp |  |  |
| `0x5EBA1E` | `$5E:BA1E` | TALES_OF_PHANTASIA | 286 | 699 | 4bpp |  |  |
| `0x5EBB3C` | `$5E:BB3C` | TALES_OF_PHANTASIA | 282 | 834 | 3bpp |  |  |
| `0x5EBC56` | `$5E:BC56` | TALES_OF_PHANTASIA | 276 | 699 | 4bpp |  |  |
| `0x5EBD6A` | `$5E:BD6A` | TALES_OF_PHANTASIA | 271 | 586 | 4bpp |  |  |
| `0x5EBE79` | `$5E:BE79` | TALES_OF_PHANTASIA | 271 | 466 |  |  |  |
| `0x5EBF88` | `$5E:BF88` | TALES_OF_PHANTASIA | 269 | 699 | 4bpp |  |  |
| `0x5EC095` | `$5E:C095` | TALES_OF_PHANTASIA | 258 | 275 |  | tilemap, 720 bytes |  |
| `0x5EC197` | `$5E:C197` | TALES_OF_PHANTASIA | 258 | 466 |  |  |  |
| `0x5EC299` | `$5E:C299` | TALES_OF_PHANTASIA | 255 | 699 | 4bpp |  |  |
| `0x5EC398` | `$5E:C398` | TALES_OF_PHANTASIA | 255 | 946 | 4bpp |  |  |
| `0x5EC497` | `$5E:C497` | TALES_OF_PHANTASIA | 253 | 466 |  |  |  |
| `0x5EC594` | `$5E:C594` | TALES_OF_PHANTASIA | 252 | 466 |  |  |  |
| `0x5EC690` | `$5E:C690` | TALES_OF_PHANTASIA | 251 | 699 | 4bpp |  |  |
| `0x5EC78B` | `$5E:C78B` | TALES_OF_PHANTASIA | 250 | 466 |  |  |  |
| `0x5EC885` | `$5E:C885` | TALES_OF_PHANTASIA | 247 | 466 |  |  |  |
| `0x5EC97C` | `$5E:C97C` | TALES_OF_PHANTASIA | 246 | 699 | 4bpp |  |  |
| `0x5ECA72` | `$5E:CA72` | TALES_OF_PHANTASIA | 245 | 466 |  |  |  |
| `0x5ECB67` | `$5E:CB67` | TALES_OF_PHANTASIA | 243 | 466 |  |  |  |
| `0x5ECC5A` | `$5E:CC5A` | TALES_OF_PHANTASIA | 239 | 466 |  |  |  |
| `0x5ECD49` | `$5E:CD49` | TALES_OF_PHANTASIA | 238 | 466 |  |  |  |
| `0x5ECE37` | `$5E:CE37` | TALES_OF_PHANTASIA | 224 | 466 |  |  |  |
| `0x5ECF17` | `$5E:CF17` | TALES_OF_PHANTASIA | 221 | 976 | 4bpp |  |  |
| `0x5ECFF4` | `$5E:CFF4` | TALES_OF_PHANTASIA | 211 | 646 | 4bpp |  |  |
| `0x5ED0C7` | `$5E:D0C7` | TALES_OF_PHANTASIA | 202 | 466 |  |  |  |
| `0x5ED191` | `$5E:D191` | TALES_OF_PHANTASIA | 201 | 466 |  |  |  |
| `0x5ED25A` | `$5E:D25A` | TALES_OF_PHANTASIA | 162 | 264 |  |  |  |
| `0x5ED2FC` | `$5E:D2FC` | TALES_OF_PHANTASIA | 161 | 152 |  | tilemap, 512 bytes |  |
| `0x5ED39D` | `$5E:D39D` | TALES_OF_PHANTASIA | 145 | 148 |  | tilemap, 592 bytes |  |
| `0x5ED42E` | `$5E:D42E` | TALES_OF_PHANTASIA | 75 | 211 |  |  |  |
| `0x5ED479` | `$5E:D479` | TALES_OF_PHANTASIA | 69 | 140 |  |  |  |
| `0x5ED4BE` | `$5E:D4BE` | TALES_OF_PHANTASIA | 67 | 69 |  | tilemap, 72 bytes |  |
| `0x5ED501` | `$5E:D501` | TALES_OF_PHANTASIA | 55 | 96 |  |  |  |
| `0x5ED538` | `$5E:D538` | TALES_OF_PHANTASIA | 52 | 161 |  |  |  |
| `0x5ED56C` | `$5E:D56C` | TALES_OF_PHANTASIA | 49 | 223 |  |  |  |
| `0x5ED59D` | `$5E:D59D` | TALES_OF_PHANTASIA | 35 | 74 |  |  |  |
| `0x5F6D00` | `$5F:6D00` | TALES_OF_PHANTASIA | 23557 | 32768 | 4bpp |  |  |
| `0x5FC905` | `$5F:C905` | TALES_OF_PHANTASIA | 13935 | 32768 | 4bpp |  |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
210009   900  3200   211FE3   846  3008   214068   621  2208   214B21   576  2048
214D61   900  3200   2151AB   702  2496   215610   477  1696   21598B   486  1728
218009   900  3200   21AAED   720  2560   21BFFC   729  2592   21D8FB   630  2240
220009   900  3200   222C55   360  1280   223F63   882  3136   22564F   414  1472
2258BC   693  2464   227278   900  3200   2287AB   873  3104   228B14   900  3200
22BA42   522  1856   22D94D   675  2400   22E4E7   918  3264   22EC1C   909  3232
22EFC4   891  3168   22FE13   396  1408   230009   900  3200   236FF0   900  3200
238A45   459  1632   23B08E   558  1984   23C126   810  2880   23DA9A   936  3328
23DE4B   927  3296   23E217   891  3168   23E5A4   918  3264   23ECF4   918  3264
23F08A   936  3328   23F44D   909  3232   23F7F5   909  3232   23FB94   918  3264
240009   900  3200   246966   900  3200   24B499   549  1952   24BADB   747  2656
24CC1E   900  3200   250009   900  3200   251047   342  1216   25198F   666  2368
254EAE   567  2016   255FA9   900  3200   2567E3   594  2112   256A3E   891  3168
257FB9   792  2816   259117   846  3008   259900   621  2208   25BE29   900  3200
25C1FE   819  2912   25C6C6   495  1760   25C9DE   603  2144   25CCD2   747  2656
25E00D   324  1152   25E502   855  3040   25ECC7   666  2368   25F387   738  2624
25F68D   864  3072   25F9FF   738  2624   260009   900  3200   262E4D   756  2688
26552F   900  3200   26652E   405  1440   267C86   729  2592   26A2BD   900  3200
26B4A2   819  2912   26BD63   378  1344   26EFF1  4068 14464   270009   900  3200
2704EC   549  1952   271209   792  2816   272331   900  3200   2726B5   900  3200
272B86   567  2016   272E20   801  2848   273222   675  2400   273E1F   306  1088
27440F   900  3200   274793   900  3200   274E9B   900  3200   27521F   900  3200
2755C7   864  3072   275939   882  3136   275CC6   873  3104   276737   900  3200
276ABB   900  3200   276E51   882  3136   2771C3   900  3200   277547   900  3200
2778CB   900  3200   277C4F   900  3200   277FD3   900  3200   278357   675  2400
278603   900  3200   278990   891  3168   2790CE   837  2976   27B53A   513  1824
27BBE8   603  2144   27BE43   900  3200   27C1F4   855  3040   27C5C9   936  3328
27C983   918  3264   27CD22   927  3296   27D0DC   909  3232   27D553   702  2496
27FD8B   603  2144   310009   900  3200   312C8B   306  1088   313C27   900  3200
317818   900  3200   31B370   900  3200   31FCBD   801  2848   323381   864  3072
3237EF   666  2368   323AA4   900  3200   32579C   684  2432   3268A0   828  2944
327065   900  3200   32782A   711  2528   3281F9   900  3200   3286C1   576  2048
328A60   549  1952   32905A   819  2912   329882   531  1888   329E22   891  3168
32A1C1   864  3072   32A5BA   900  3200   32FC90   846  3008   330009   900  3200
33081F   630  2240   3318B7   882  3136   333177   900  3200   333663   540  1920
334101   522  1856   3343F5   666  2368   334743   720  2560   334B96   513  1824
33511B   900  3200   335610   531  1888   335BDD   846  3008   335F2B   423  1504
3360DB   900  3200   336993   468  1664   336EEB   900  3200   338E11   900  3200
33B571   720  2560   33EC9C   900  3200   33FAF4   900  3200   340009   900  3200
34081F   630  2240   340EBB   738  2624   341251   720  2560   341653   594  2112
34192C   765  2720   341D49   612  2176   341FAD   900  3200   342379   828  2944
3426B5   756  2688   3429B2   918  3264   342D63   891  3168   3430F0   900  3200
34347D   909  3232   34385B   837  2976   343F36   918  3264   3442CC   918  3264
3446BC   828  2944   344D97   612  2176   345004   918  3264   345730   918  3264
346CC6   900  3200   347080   297  1056   3483A0   918  3264   348736   918  3264
348ACC   918  3264   348E62   918  3264   34930F   918  3264   3496C9   882  3136
349A68   873  3104   349E10   855  3040   34A182   891  3168   34A545   846  3008
34AFBF   918  3264   34B379   918  3264   34C567   918  3264   34CC93   918  3264
34D152   315  1120   34D9C2   918  3264   34DD61   909  3232   34E823   909  3232
34F00C   936  3328   34FB04   936  3328   350711   900  3200   350A95   900  3200
350E19   900  3200   3511A6   891  3168   351572   819  2912   3518B7   882  3136
351D52   900  3200   3521ED   621  2208   3525D4   522  1856   3527DE   900  3200
353354   666  2368   353699   729  2592   355727   918  3264   355E53   918  3264
356915   918  3264   356CAB   918  3264   357E36   891  3168   3581B1   900  3200
35853E   891  3168   3588B9   900  3200   358C3D   900  3200   359B37   792  2816
35A1E5   918  3264   35A584   909  3232   35A974   918  3264   35AD0A   918  3264
35B4A2   810  2880   35B7D5   909  3232   35CDA1   918  3264   35D4DF   900  3200
35D87E   891  3168   35E514   522  1856   35F564   936  3328   35F90C   936  3328
35FCCF   792  2816   3603B1   900  3200   36158D   711  2528   36185D   900  3200
361BFC   873  3104   361FD1   792  2816   362A15   864  3072   362D75   756  2688
363072   918  3264   363408   918  3264   363B34   918  3264   363FCF   657  2336
364284   882  3136   3645F6   639  2272   364C6E   828  2944   365340   918  3264
365A6C   918  3264   365E6E   531  1888   367860   918  3264   3686B8   918  3264
368A57   909  3232   368DE4   576  2048   3693CC   909  3232   36A21B   918  3264
36A62F   423  1504   36A7DF  5796 20608   36BE8C   900  3200   36EED1   900  3200
36F2AF   810  2880   36FCE1   594  2112   370009   918  3264   37039F   918  3264
371614   918  3264   3719AA   918  3264   371D40   918  3264   37294F   495  1760
373D3E   810  2880   374071   918  3264   374ED2   909  3232   375592   918  3264
375931   909  3232   376054   918  3264   3763EA   918  3264   376780   783  2784
377C86   765  2720   377F8C   900  3200   3783D6   702  2496   3786B8   864  3072
378A21   891  3168   378DB7   873  3104   3797F2   882  3136   379B64   900  3200
37A5F0   594  2112   37A84B   918  3264   37ABE1   918  3264   37B6B5   900  3200
37BA54   468  1664   37BC31   918  3264   37BFD0   909  3232   37C3B7   828  2944
37C6F3   918  3264   37CAEC   819  2912   37CF6C   936  3328   37DA6D   927  3296
37DE0C   936  3328   37F05D   918  3264   37F819   900  3200   37FBA6   891  3168
380009   900  3200   380465   684  2432   3807AA   747  2656   380A95   900  3200
380FED   432  1536   381251   900  3200   3817D6   387  1376   381998   837  2976
381CDD   900  3200   382250   396  1408   3840E3   477  1696   3842C9   639  2272
384C59   900  3200   384FDD   900  3200   385361   549  1952   385976   837  2976
3865BB   918  3264   38707D   918  3264   3875DE   918  3264   3880A0   918  3264
388436   360  1280   388958   891  3168   388D24   837  2976   389069   918  3264
38951F  3933 13984   38AB8D   900  3200   38C2F7   900  3200   38C69F   864  3072
38CD8C   891  3168   38D5AB   936  3328   38DCFB   936  3328   38FE4E   423  1504
390009   918  3264   390774   855  3040   390ACB   909  3232   3911F7   918  3264
392E52   891  3168   3931F1   864  3072   393551   900  3200   394106   612  2176
39436A   891  3168   3946EE   936  3328   394B1D   801  2848   394E3E   936  3328
3951E6   720  2560   395843   900  3200   395BC7   900  3200   395F4B   747  2656
39623F   900  3200   3965D5   882  3136   396959   882  3136   3996BE  3321 11808
39BDA7   918  3264   39CE1B   918  3264   39D1B1   918  3264   39D57D   468  1664
39D75A   900  3200   39DB0B   855  3040   39DE62   900  3200   39E1E6   549  1952
39E414   918  3264   39E7AA   918  3264   39EB49   909  3232   39EF81   288  1024
39F0AA   900  3200   39F42E   900  3200   39F7BB   891  3168   39FD0A   747  2656
3A0009   900  3200   3A03A8   873  3104   3A071A   891  3168   3A0A9E   423  1504
3A0C4E   900  3200   3A0FD2   900  3200   3A1356   900  3200   3A1C17   900  3200
3A231F   423  1504   3A24CF   918  3264   3A2BFB   918  3264   3A2FA3   342  1216
3A3102   918  3264   3A382E   918  3264   3A3BC4   315  1120   3A3D08  3060 10880
3A4905   936  3328   3A4D6A   747  2656   3A5055   936  3328   3A54F9   936  3328
3A58A1   936  3328   3A5C52   927  3296   3A6CDD  3033 10784   3A8818   900  3200
3A8B9C   900  3200   3A8F32   297  1056   3AA3EC   711  2528   3AB39A   918  3264
3ABF34   900  3200   3AC2B8   900  3200   3AE1CC   900  3200   3AE550   900  3200
3AE8D4   900  3200   3AF0AB   900  3200   3AF42F   900  3200   3AF879   900  3200
3AFC18   873  3104   3B21DB   900  3200   3B255F   900  3200   3B28EC   891  3168
3B2D1B   900  3200   3B309F   900  3200   3B3423   900  3200   3B64D4   900  3200
3B6C00   864  3072   3B7359   900  3200   3B7AC4   900  3200   3B7E87   837  2976
3B81DE   882  3136   3B93E1   891  3168   3B9765   846  3008   3B9ABC   900  3200
3B9FF0   468  1664   3BA1C4   846  3008   3BCB1B   765  2720   3BCE21   900  3200
3BD1A5   900  3200   3BD838   918  3264   3BDF64   729  2592   3BF63B   900  3200
3BF9BF   900  3200   3C0009  2529  8992   3C09F3  2529  8992   3C1DC7   918  3264
3C218A   873  3104   3C2520   621  2208   3C2796   936  3328   3C47ED   900  3200
3C4B83   549  1952   3C4DB1   900  3200   3C56DE  2286  8128   3C637D   936  3328
3C6740   369  1312   3C719D  2214  7872   3C9C82   900  3200   3CA069   801  2848
3CA4E9   900  3200   3CA876   891  3168   3CAD50   900  3200   3CB125   819  2912
3CC65D  2097  7456   3CE6C6   900  3200   3CEA4A   900  3200   3CEEA6  1980  7040
3CF66B  1971  7008   3D25A8  1863  6624   3D2CF8  1863  6624   3D3448   900  3200
3D3814   828  2944   3D3B8F   900  3200   3D3F13   900  3200   3D42BB   900  3200
3D463F   900  3200   3D49DE   900  3200   3D4D62   900  3200   3D50F8   900  3200
3D5809  1782  6336   3D5F08   936  3328   3D62DD   801  2848   3D6607   900  3200
3D6A1B   729  2592   3D6CFD  1764  6272   3D880E   900  3200   3D8B92   756  2688
3D9237   720  2560   3D9510   936  3328   3D98B8   693  2464   3D9B76   936  3328
3D9F1E   693  2464   3DA83C   900  3200   3DAD28   342  1216   3DC737  1548  5504
3DCD4C  1548  5504   3DD973   900  3200   3DDD1B   585  2080   3DE555   900  3200
3DE8D9   603  2144   3DEB3D   900  3200   3DEEC1   603  2144   3DF125  1494  5312
3DF704   900  3200   3E0009  1485  5280   3E05DF  1476  5248   3E0BAC   900  3200
3E0F9C   459  1632   3E3362  1404  4992   3E38E4   900  3200   3E3C68   495  1760
3E43CA   900  3200   3E479F   387  1376   3E492B  1359  4832   3E4E83   900  3200
3E53D2  1341  4768   3E5918   900  3200   3E636A  1287  4576   3E6BFE   387  1376
3E6D8A   900  3200   3E7C74  1233  4384   3E8620  1215  4320   3E9475  1206  4288
3EA2AB  1188  4224   3EA758   900  3200   3EAADC   279   992   3EABFC   900  3200
3EB085  1125  4000   3EB4F3   900  3200   3EC224  1107  3936   3ECAB8   900  3200
3ED312   900  3200   3EDEF9   900  3200   3EE2BC   900  3200   3EF513   900  3200
3F0706   846  3008   3F0A5D   837  2976   3F0DAB   819  2912   3F10E7   810  2880
3F1A73   711  2528   3F228C   639  2272   3F2514   603  2144   3F2778   576  2048
3F29D3   531  1888   3F2BEF   504  1792   3F2DF0   486  1728   3F2FDF   477  1696
3F31C5   441  1568   3F3387   396  1408   3F36B0   378  1344   3F3981   324  1152
```
