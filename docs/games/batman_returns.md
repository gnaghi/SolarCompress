# Batman Returns (USA)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `E87DFDF6` |
| SHA-1 | `087f414d51c999e25ced561fe21503c559d8050f` |
| Mapping | LoROM |
| Listed in "Blocks" below | 469 blocks, 517128 bytes (49 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_KONAMI_2` | 176 | `$80:A439` | 244 | 162828 | 376245 | graphics, tilemaps |
| `SC_KONAMI_2_R` | 177 | `$80:A439` | 225 | 354300 | 547904 | tiles |
| `SC_SNES_BRR` | 114 | sound chip | 30 | 55845 | 198560 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Blocks were followed one after the other from those the code and tables point to. The routine of the game reproduced each of them, but some may never be used by the game.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x029AE5` | `$85:9AE5` | 3 | 24 | 11 |
| `0x029B39` | `$85:9B39` | 3 | 15 | 7 |
| `0x029B72` | `$85:9B72` | 3 | 51 | 17 |
| `0x029C12` | `$85:9C12` | 3 | 17 | 9 |
| `0x029C4C` | `$85:9C4C` | 3 | 13 | 7 |
| `0x029C7A` | `$85:9C7A` | 6 | 5 | 5 |
| `0x029CBD` | `$85:9CBD` | 4 | 18 | 6 |
| `0x029D85` | `$85:9D85` | 3 | 18 | 7 |
| `0x029DC8` | `$85:9DC8` | 3 | 39 | 16 |
| `0x029E6E` | `$85:9E6E` | 3 | 20 | 9 |
| `0x029EB9` | `$85:9EB9` | 6 | 4 | 4 |
| `0x029ED9` | `$85:9ED9` | 4 | 28 | 17 |
| `0x029F7F` | `$85:9F7F` | 4 | 24 | 15 |
| `0x02A00D` | `$85:A00D` | 4 | 20 | 13 |
| `0x02A071` | `$85:A071` | 3 | 15 | 6 |
| `0x02A08B` | `$85:A08B` | 4 | 26 | 14 |
| `0x02A11B` | `$85:A11B` | 4 | 20 | 13 |
| `0x02A18D` | `$85:A18D` | 4 | 20 | 12 |
| `0x02A1F7` | `$85:A1F7` | 4 | 9 | 8 |
| `0x02A25B` | `$85:A25B` | 3 | 15 | 6 |
| `0x02A275` | `$85:A275` | 4 | 22 | 10 |
| `0x02A2E3` | `$85:A2E3` | 4 | 18 | 12 |
| `0x02A347` | `$85:A347` | 4 | 16 | 11 |
| `0x02A38B` | `$85:A38B` | 3 | 17 | 6 |
| `0x02A3AB` | `$85:A3AB` | 4 | 20 | 11 |
| `0x02A3FF` | `$85:A3FF` | 3 | 21 | 9 |
| `0x02A42B` | `$85:A42B` | 4 | 22 | 12 |
| `0x02A4AA` | `$85:A4AA` | 3 | 27 | 10 |
| `0x02A506` | `$85:A506` | 4 | 16 | 11 |
| `0x02A548` | `$85:A548` | 4 | 38 | 18 |
| `0x02A602` | `$85:A602` | 4 | 53 | 21 |
| `0x02A6DA` | `$85:A6DA` | 3 | 17 | 6 |
| `0x02A702` | `$85:A702` | 4 | 48 | 24 |
| `0x02A7C9` | `$85:A7C9` | 4 | 29 | 15 |
| `0x02A844` | `$85:A844` | 4 | 11 | 6 |
| `0x02A877` | `$85:A877` | 4 | 41 | 21 |
| `0x02A922` | `$85:A922` | 4 | 23 | 12 |
| `0x02A992` | `$85:A992` | 8 | 4 | 4 |
| `0x02A9B5` | `$85:A9B5` | 4 | 27 | 14 |
| `0x02AA35` | `$85:AA35` | 8 | 4 | 4 |
| `0x02AA58` | `$85:AA58` | 4 | 57 | 29 |
| `0x02AB43` | `$85:AB43` | 4 | 53 | 27 |
| `0x02AC1E` | `$85:AC1E` | 4 | 55 | 28 |
| `0x02AD01` | `$85:AD01` | 4 | 37 | 19 |
| `0x02AD9C` | `$85:AD9C` | 4 | 25 | 13 |
| `0x02AE14` | `$85:AE14` | 8 | 4 | 4 |
| `0x02AE3E` | `$85:AE3E` | 4 | 29 | 15 |
| `0x02AEC0` | `$85:AEC0` | 4 | 21 | 11 |
| `0x02AF22` | `$85:AF22` | 4 | 11 | 6 |
| `0x02AF5C` | `$85:AF5C` | 4 | 11 | 6 |
| `0x02AF96` | `$85:AF96` | 4 | 31 | 16 |
| `0x02B020` | `$85:B020` | 4 | 31 | 16 |
| `0x02B0AA` | `$85:B0AA` | 4 | 25 | 13 |
| `0x02B11C` | `$85:B11C` | 4 | 25 | 13 |
| `0x02B182` | `$85:B182` | 4 | 28 | 14 |
| `0x02B1F4` | `$85:B1F4` | 4 | 28 | 14 |
| `0x02B278` | `$85:B278` | 4 | 33 | 17 |
| `0x02B310` | `$85:B310` | 4 | 41 | 21 |
| `0x02B3CE` | `$85:B3CE` | 4 | 41 | 21 |
| `0x02B4D3` | `$85:B4D3` | 8 | 4 | 4 |
| `0x02B4F6` | `$85:B4F6` | 8 | 4 | 4 |
| `0x02B519` | `$85:B519` | 4 | 31 | 16 |
| `0x02B5C0` | `$85:B5C0` | 4 | 21 | 11 |
| `0x02B61B` | `$85:B61B` | 4 | 61 | 31 |
| `0x02B716` | `$85:B716` | 4 | 15 | 8 |
| `0x02B795` | `$85:B795` | 3 | 13 | 6 |

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x033625` | `$86:B625` | KONAMI_2 | 846 | 1260 |  | `0x02A4F2`, `0x02B182` +1 |
| `0x033973` | `$86:B973` | KONAMI_2 | 173 | 259 |  |  |
| `0x033A20` | `$86:BA20` | KONAMI_2 | 77 | 86 |  | `0x02A4F8`, `0x029EB9` |
| `0x033A6D` | `$86:BA6D` | KONAMI_2 | 95 | 117 |  | `0x029EBF` |
| `0x033ACC` | `$86:BACC` | KONAMI_2 | 316 | 507 |  | `0x02A07D`, `0x029EC5` |
| `0x033C08` | `$86:BC08` | KONAMI_2 | 82 | 102 |  | `0x02A267`, `0x02A40B` |
| `0x033C5A` | `$86:BC5A` | KONAMI_2 | 851 | 1583 |  | `0x029EA7`, `0x02A261` +6 |
| `0x033FC8` | `$86:BFC8` | KONAMI_2 | 72 | 95 |  | `0x02A077`, `0x029ECB` |
| `0x034010` | `$86:C010` | KONAMI_2 | 655 | 1125 |  |  |
| `0x03429F` | `$86:C29F` | KONAMI_2 | 1187 | 2445 |  |  |
| `0x034742` | `$86:C742` | KONAMI_2 | 473 | 915 |  | `0x02A071`, `0x029F7F` |
| `0x03491B` | `$86:C91B` | KONAMI_2 | 1689 | 3461 |  | `0x02A411`, `0x02A6E0` |
| `0x034FB4` | `$86:CFB4` | KONAMI_2 | 1457 | 2510 |  | `0x02A417`, `0x02A6E6` |
| `0x035565` | `$86:D565` | KONAMI_2 | 1772 | 3459 |  | `0x02A26D`, `0x02A397` |
| `0x035C51` | `$86:DC51` | KONAMI_2 | 162 | 272 |  | `0x02A3A3`, `0x02A41D` |
| `0x035CF3` | `$86:DCF3` | KONAMI_2 | 1289 | 2750 |  | `0x02A548` |
| `0x0361FC` | `$86:E1FC` | KONAMI_2 | 626 | 1167 | 4bpp |  |
| `0x03646E` | `$86:E46E` | KONAMI_2 | 144 | 244 |  |  |
| `0x0364FE` | `$86:E4FE` | KONAMI_2 | 326 | 548 |  | `0x02A083` |
| `0x036644` | `$86:E644` | KONAMI_2 | 87 | 122 |  | `0x02A1F7` |
| `0x03669B` | `$86:E69B` | KONAMI_2 | 84 | 92 |  | `0x02A423` |
| `0x037084` | `$86:F084` | KONAMI_2 | 103 | 142 |  | `0x029C08`, `0x029C42` +1 |
| `0x03A36B` | `$87:A36B` | KONAMI_2 | 344 | 2048 |  | `0x029DC8` |
| `0x03A4C3` | `$87:A4C3` | KONAMI_2 | 265 | 2048 |  | `0x029DCE`, `0x029DD4` |
| `0x03A5CC` | `$87:A5CC` | KONAMI_2 | 244 | 2048 |  | `0x029DF5` |
| `0x03A6C0` | `$87:A6C0` | KONAMI_2 | 816 | 2048 |  | `0x029DFB` |
| `0x03A9F0` | `$87:A9F0` | KONAMI_2_R | 4691 | 8192 | 4bpp | `0x029DDA` |
| `0x03BC43` | `$87:BC43` | KONAMI_2_R | 3178 | 5088 | 4bpp | `0x029DE0` |
| `0x03C8AD` | `$87:C8AD` | KONAMI_2_R | 2721 | 4672 | 4bpp | `0x029DA9`, `0x029DEC` |
| `0x03D34E` | `$87:D34E` | KONAMI_2 | 224 | 2048 |  |  |
| `0x03D42E` | `$87:D42E` | KONAMI_2_R | 2745 | 5088 | 4bpp |  |
| `0x03DEE7` | `$87:DEE7` | KONAMI_2 | 499 | 2048 |  |  |
| `0x03E0DA` | `$87:E0DA` | KONAMI_2 | 43 | 512 | 4bpp |  |
| `0x03E529` | `$87:E529` | KONAMI_2 | 379 | 752 |  | `0x029C30` |
| `0x0642FD` | `$8C:C2FD` | KONAMI_2_R | 5037 | 6912 | 4bpp |  |
| `0x0656AA` | `$8C:D6AA` | KONAMI_2_R | 1122 | 1856 | 4bpp | `0x029CE5` |
| `0x065B0C` | `$8C:DB0C` | KONAMI_2 | 596 | 2048 |  | `0x029AFD` |
| `0x065D60` | `$8C:DD60` | KONAMI_2 | 723 | 1248 |  | `0x02A612` |
| `0x066033` | `$8C:E033` | KONAMI_2 | 384 | 1248 |  | `0x02A616` |
| `0x0661B3` | `$8C:E1B3` | KONAMI_2 | 751 | 2048 |  | `0x029E10` |
| `0x0664A2` | `$8C:E4A2` | KONAMI_2 | 254 | 2048 |  | `0x029E16` |
| `0x0665A0` | `$8C:E5A0` | KONAMI_2 | 150 | 2048 |  | `0x02A594` |
| `0x06C140` | `$8D:C140` | KONAMI_2_R | 1264 | 1952 | 4bpp | `0x02A2B1`, `0x02A467` |
| `0x06C630` | `$8D:C630` | KONAMI_2_R | 549 | 768 | 4bpp | `0x02A9BD`, `0x02AA60` +3 |
| `0x06C855` | `$8D:C855` | KONAMI_2_R | 346 | 416 |  | `0x02A9C5`, `0x02AA68` +3 |
| `0x06C9AF` | `$8D:C9AF` | KONAMI_2_R | 435 | 768 | 4bpp | `0x02A9CD`, `0x02AA70` +3 |
| `0x06CB62` | `$8D:CB62` | KONAMI_2_R | 1012 | 1280 | 4bpp | `0x02A9D5`, `0x02AA78` +3 |
| `0x06CF56` | `$8D:CF56` | KONAMI_2_R | 949 | 1216 | 4bpp | `0x02A9DD`, `0x02AA80` +3 |
| `0x06D30B` | `$8D:D30B` | KONAMI_2_R | 554 | 1024 | 4bpp | `0x02AA15`, `0x02AAB8` +3 |
| `0x070000` | `$8E:8000` | KONAMI_2 | 10823 | 14080 |  |  |
| `0x080000` | `$90:8000` | KONAMI_2 | 4565 | 15887 |  |  |
| `0x0811D5` | `$90:91D5` | KONAMI_2 | 1632 | 2357 |  |  |
| `0x081835` | `$90:9835` | KONAMI_2 | 2185 | 3003 |  |  |
| `0x0820BE` | `$90:A0BE` | KONAMI_2 | 3104 | 3971 |  |  |
| `0x082CDE` | `$90:ACDE` | KONAMI_2 | 340 | 392 |  |  |
| `0x082E32` | `$90:AE32` | KONAMI_2 | 808 | 1374 |  |  |
| `0x088000` | `$91:8000` | KONAMI_2 | 1936 | 2701 |  |  |
| `0x088790` | `$91:8790` | KONAMI_2 | 1116 | 1348 |  |  |
| `0x088BEC` | `$91:8BEC` | KONAMI_2 | 2043 | 2846 |  |  |
| `0x0893E7` | `$91:93E7` | KONAMI_2 | 1293 | 1752 |  |  |
| `0x0898F4` | `$91:98F4` | KONAMI_2 | 1871 | 2554 |  |  |
| `0x08A043` | `$91:A043` | KONAMI_2 | 2555 | 3364 |  |  |
| `0x08AA3E` | `$91:AA3E` | KONAMI_2 | 1507 | 2008 |  |  |
| `0x08B021` | `$91:B021` | KONAMI_2 | 3017 | 4232 |  |  |
| `0x08BBEA` | `$91:BBEA` | KONAMI_2 | 2780 | 3828 |  |  |
| `0x08C6C6` | `$91:C6C6` | KONAMI_2 | 1687 | 2395 |  |  |
| `0x08CD5D` | `$91:CD5D` | KONAMI_2 | 1434 | 1986 |  |  |
| `0x08D2F7` | `$91:D2F7` | KONAMI_2 | 2702 | 3711 |  |  |
| `0x08DD85` | `$91:DD85` | KONAMI_2 | 754 | 1020 |  |  |
| `0x08E077` | `$91:E077` | KONAMI_2 | 264 | 339 |  |  |
| `0x08E17F` | `$91:E17F` | KONAMI_2 | 603 | 898 |  |  |
| `0x08E3DA` | `$91:E3DA` | KONAMI_2 | 534 | 707 |  |  |
| `0x08E5F0` | `$91:E5F0` | KONAMI_2 | 362 | 473 |  |  |
| `0x08E75A` | `$91:E75A` | KONAMI_2 | 767 | 991 |  |  |
| `0x08EA59` | `$91:EA59` | KONAMI_2 | 1263 | 1521 |  |  |
| `0x08EF48` | `$91:EF48` | KONAMI_2 | 475 | 539 |  |  |
| `0x08F123` | `$91:F123` | KONAMI_2 | 570 | 729 |  |  |
| `0x08F35D` | `$91:F35D` | KONAMI_2 | 254 | 319 |  |  |
| `0x08F45B` | `$91:F45B` | KONAMI_2 | 245 | 271 |  |  |
| `0x090000` | `$92:8000` | KONAMI_2_R | 760 | 928 | 4bpp | `0x02A7C9`, `0x02A877` +5 |
| `0x0902F8` | `$92:82F8` | KONAMI_2_R | 692 | 1088 | 4bpp | `0x02A7D1`, `0x02A87F` +5 |
| `0x0905AC` | `$92:85AC` | KONAMI_2_R | 644 | 832 | 4bpp | `0x02A7D9`, `0x02A887` +5 |
| `0x090830` | `$92:8830` | KONAMI_2_R | 549 | 832 | 4bpp | `0x02A7E1`, `0x02A88F` +5 |
| `0x090A55` | `$92:8A55` | KONAMI_2_R | 756 | 928 | 4bpp | `0x02A7E9`, `0x02A897` +6 |
| `0x090D49` | `$92:8D49` | KONAMI_2 | 836 | 1056 | 4bpp | `0x02A831`, `0x02A8DF` +5 |
| `0x09108D` | `$92:908D` | KONAMI_2_R | 1313 | 1952 | 4bpp | `0x02A839`, `0x02A8E7` +5 |
| `0x0915AE` | `$92:95AE` | KONAMI_2_R | 1427 | 2016 | 4bpp | `0x02A7F1`, `0x02A89F` +6 |
| `0x091B41` | `$92:9B41` | KONAMI_2_R | 1227 | 1664 | 4bpp | `0x02A7F9`, `0x02A8A7` +6 |
| `0x09200C` | `$92:A00C` | KONAMI_2_R | 1330 | 2240 | 4bpp | `0x02A801`, `0x02A8AF` +6 |
| `0x09253E` | `$92:A53E` | KONAMI_2_R | 1402 | 1792 | 4bpp | `0x02A809`, `0x02A8B7` +6 |
| `0x092AB8` | `$92:AAB8` | KONAMI_2_R | 1047 | 1664 | 4bpp | `0x02A811`, `0x02A8BF` +6 |
| `0x092ECF` | `$92:AECF` | KONAMI_2_R | 404 | 800 | 4bpp | `0x02A819`, `0x02A8C7` +6 |
| `0x093063` | `$92:B063` | KONAMI_2_R | 1036 | 1664 | 4bpp | `0x02A821`, `0x02A8CF` +6 |
| `0x09346F` | `$92:B46F` | KONAMI_2_R | 1373 | 1856 | 4bpp | `0x02A829`, `0x02A8D7` +5 |
| `0x0939CC` | `$92:B9CC` | KONAMI_2 | 738 | 928 | 4bpp | `0x02ABC3`, `0x02AEC0` +1 |
| `0x093CAE` | `$92:BCAE` | KONAMI_2_R | 1568 | 2944 | 4bpp | `0x02ABCB`, `0x02AEC8` +1 |
| `0x0942CE` | `$92:C2CE` | KONAMI_2 | 1066 | 1600 | 4bpp | `0x02ABD3`, `0x02AED0` +1 |
| `0x0946F8` | `$92:C6F8` | KONAMI_2 | 865 | 1120 | 4bpp | `0x02ABDB`, `0x02AED8` +1 |
| `0x094A59` | `$92:CA59` | KONAMI_2 | 885 | 1120 | 4bpp | `0x02ABE3`, `0x02AEE0` +1 |
| `0x094DCE` | `$92:CDCE` | KONAMI_2 | 1071 | 1600 | 4bpp | `0x02AC13`, `0x02AF10` +1 |
| `0x0951FD` | `$92:D1FD` | KONAMI_2_R | 1204 | 1728 | 4bpp | `0x02ABEB`, `0x02AEE8` +1 |
| `0x0956B1` | `$92:D6B1` | KONAMI_2 | 1000 | 1248 | 4bpp | `0x02ABF3`, `0x02AEF0` +1 |
| `0x095A99` | `$92:DA99` | KONAMI_2 | 773 | 992 | 4bpp | `0x02ABFB`, `0x02AEF8` +1 |
| `0x095D9E` | `$92:DD9E` | KONAMI_2 | 653 | 864 | 4bpp | `0x02AC03`, `0x02AF00` +1 |
| `0x09602B` | `$92:E02B` | KONAMI_2_R | 713 | 960 | 4bpp | `0x02AC0B`, `0x02AF08` +1 |
| `0x0962F4` | `$92:E2F4` | KONAMI_2_R | 50 | 96 |  | `0x02A1D1` |
| `0x096326` | `$92:E326` | KONAMI_2_R | 225 | 384 |  | `0x029F35`, `0x02A049` +2 |
| `0x096407` | `$92:E407` | KONAMI_2_R | 1039 | 1312 | 4bpp | `0x02A9E5`, `0x02AA88` +3 |
| `0x096816` | `$92:E816` | KONAMI_2_R | 724 | 960 | 4bpp | `0x02AA0D`, `0x02AAB0` +3 |
| `0x096AEA` | `$92:EAEA` | KONAMI_2_R | 504 | 640 | 4bpp | `0x02A9B5`, `0x02AA58` +3 |
| `0x096CE2` | `$92:ECE2` | KONAMI_2_R | 420 | 704 | 4bpp | `0x02B736` |
| `0x096E86` | `$92:EE86` | KONAMI_2_R | 1170 | 1856 | 4bpp | `0x02A59C` |
| `0x097318` | `$92:F318` | KONAMI_2_R | 781 | 1728 | 4bpp | `0x02A5AC` |
| `0x097625` | `$92:F625` | KONAMI_2_R | 437 | 640 | 4bpp | `0x029FCB` |
| `0x0977DA` | `$92:F7DA` | KONAMI_2_R | 10 | 96 |  | `0x02A0C7` |
| `0x0977E4` | `$92:F7E4` | KONAMI_2_R | 34 | 96 |  | `0x02A0D7` |
| `0x097806` | `$92:F806` | KONAMI_2_R | 389 | 448 |  | `0x02B7AA` |
| `0x09798B` | `$92:F98B` | KONAMI_2_R | 555 | 800 | 4bpp | `0x02A0DF` |
| `0x097BB6` | `$92:FBB6` | KONAMI_2 | 345 | 2048 |  | `0x029CD9` |
| `0x097D0F` | `$92:FD0F` | KONAMI_2 | 161 | 2048 |  |  |
| `0x097DB0` | `$92:FDB0` | KONAMI_2 | 368 | 2048 |  |  |
| `0x097F20` | `$92:FF20` | KONAMI_2 | 128 | 192 |  |  |
| `0x09B732` | `$93:B732` | KONAMI_2_R | 522 | 1024 | 4bpp | `0x029B09`, `0x029C36` +17 |
| `0x09B93C` | `$93:B93C` | KONAMI_2_R | 2436 | 4096 | 4bpp | `0x029B0F`, `0x029C3C` +19 |
| `0x09C2C0` | `$93:C2C0` | KONAMI_2_R | 4532 | 7168 | 4bpp |  |
| `0x09D474` | `$93:D474` | KONAMI_2_R | 3543 | 7232 | 4bpp |  |
| `0x09E24B` | `$93:E24B` | KONAMI_2_R | 1741 | 3008 | 4bpp |  |
| `0x09E918` | `$93:E918` | KONAMI_2_R | 570 | 960 | 4bpp |  |
| `0x09EB52` | `$93:EB52` | KONAMI_2_R | 524 | 768 | 4bpp | `0x02A992`, `0x02AA35` +1 |
| `0x09ED5E` | `$93:ED5E` | KONAMI_2_R | 596 | 768 | 4bpp | `0x02A99A`, `0x02AA3D` +1 |
| `0x09EFB2` | `$93:EFB2` | KONAMI_2_R | 804 | 992 | 4bpp | `0x02A9A2`, `0x02AA45` +1 |
| `0x09F2D6` | `$93:F2D6` | KONAMI_2_R | 796 | 928 | 4bpp | `0x02A9AA`, `0x02AA4D` +1 |
| `0x09F5F2` | `$93:F5F2` | KONAMI_2_R | 888 | 1792 | 4bpp | `0x02A5BC` |
| `0x0A0000` | `$94:8000` | KONAMI_2_R | 1821 | 2528 | 4bpp | `0x02A844`, `0x02A8EF` +6 |
| `0x0A071D` | `$94:871D` | KONAMI_2_R | 1853 | 2464 | 4bpp | `0x029FC3`, `0x02A84C` +7 |
| `0x0A0E5A` | `$94:8E5A` | KONAMI_2_R | 1721 | 2400 | 4bpp | `0x02A854`, `0x02A8FF` +6 |
| `0x0A1513` | `$94:9513` | KONAMI_2_R | 1910 | 2496 | 4bpp | `0x02A85C`, `0x02A907` +6 |
| `0x0A1C89` | `$94:9C89` | KONAMI_2_R | 1174 | 1856 | 4bpp | `0x02A864`, `0x02A90F` +6 |
| `0x0A211F` | `$94:A11F` | KONAMI_2_R | 680 | 1024 | 4bpp | `0x02A86C`, `0x02A917` +6 |
| `0x0A25C7` | `$94:A5C7` | KONAMI_2 | 730 | 1152 | 4bpp | `0x02AAC0`, `0x02AB43` +2 |
| `0x0A28A1` | `$94:A8A1` | KONAMI_2_R | 464 | 832 | 4bpp | `0x02AAC8`, `0x02AB4B` +2 |
| `0x0A2A71` | `$94:AA71` | KONAMI_2_R | 318 | 704 | 4bpp | `0x02AAD0`, `0x02AB53` +2 |
| `0x0A2BAF` | `$94:ABAF` | KONAMI_2_R | 384 | 768 | 4bpp | `0x02AAD8`, `0x02AB5B` +2 |
| `0x0A2D2F` | `$94:AD2F` | KONAMI_2_R | 406 | 704 | 4bpp | `0x02AAE0`, `0x02AB63` +2 |
| `0x0A2EC5` | `$94:AEC5` | KONAMI_2_R | 626 | 960 | 4bpp | `0x02AAE8`, `0x02AB6B` +2 |
| `0x0A3137` | `$94:B137` | KONAMI_2_R | 1015 | 1792 | 4bpp | `0x02AAF0`, `0x02AB73` +2 |
| `0x0A352E` | `$94:B52E` | KONAMI_2 | 684 | 1024 | 4bpp | `0x02AAF8`, `0x02AB7B` +2 |
| `0x0A37DA` | `$94:B7DA` | KONAMI_2_R | 767 | 1024 | 4bpp | `0x02AB00`, `0x02AB83` +2 |
| `0x0A3AD9` | `$94:BAD9` | KONAMI_2_R | 206 | 704 | 4bpp | `0x02AB08`, `0x02AB8B` +2 |
| `0x0A3BA7` | `$94:BBA7` | KONAMI_2_R | 679 | 896 | 4bpp | `0x02AB10`, `0x02AB93` +2 |
| `0x0A3E4E` | `$94:BE4E` | KONAMI_2_R | 644 | 896 | 4bpp | `0x02AB18`, `0x02AB9B` +2 |
| `0x0A40D2` | `$94:C0D2` | KONAMI_2_R | 693 | 928 | 4bpp | `0x02AB20`, `0x02ABA3` +2 |
| `0x0A4387` | `$94:C387` | KONAMI_2_R | 1121 | 1856 | 4bpp | `0x02AB28`, `0x02ABAB` +2 |
| `0x0A47E8` | `$94:C7E8` | KONAMI_2_R | 554 | 896 | 4bpp | `0x02AB30`, `0x02ABB3` +2 |
| `0x0A4A12` | `$94:CA12` | KONAMI_2_R | 954 | 1536 | 4bpp | `0x02AB38`, `0x02ABBB` +2 |
| `0x0A4DCC` | `$94:CDCC` | KONAMI_2_R | 5662 | 8192 | 4bpp |  |
| `0x0A63EA` | `$94:E3EA` | KONAMI_2_R | 5871 | 8192 | 4bpp |  |
| `0x0A7AD9` | `$94:FAD9` | KONAMI_2_R | 579 | 896 | 4bpp | `0x02B71E` |
| `0x0A7D1C` | `$94:FD1C` | KONAMI_2_R | 298 | 352 |  |  |
| `0x0A7E46` | `$94:FE46` | KONAMI_2 | 158 | 384 |  | `0x029F87` |
| `0x0A7EE4` | `$94:FEE4` | KONAMI_2 | 252 | 512 |  | `0x02A00D` |
| `0x0A8000` | `$95:8000` | KONAMI_2_R | 1001 | 1152 | 4bpp | `0x02A9ED`, `0x02AA90` +3 |
| `0x0A83E9` | `$95:83E9` | KONAMI_2_R | 972 | 1120 | 4bpp | `0x02A9F5`, `0x02AA98` +3 |
| `0x0A87B5` | `$95:87B5` | KONAMI_2_R | 949 | 1216 | 4bpp | `0x02A9FD`, `0x02AAA0` +3 |
| `0x0A8B6A` | `$95:8B6A` | KONAMI_2_R | 797 | 992 | 4bpp | `0x02AA05`, `0x02AAA8` +3 |
| `0x0A8E87` | `$95:8E87` | KONAMI_2 | 897 | 1408 | 4bpp | `0x02AC96`, `0x02B18E` +1 |
| `0x0A9208` | `$95:9208` | KONAMI_2_R | 900 | 2112 | 4bpp | `0x02AC9E`, `0x02B196` +1 |
| `0x0A958C` | `$95:958C` | KONAMI_2 | 687 | 896 | 4bpp | `0x02ACA6`, `0x02B19E` +1 |
| `0x0A983B` | `$95:983B` | KONAMI_2_R | 1038 | 1664 | 4bpp | `0x02ACAE`, `0x02B1A6` +1 |
| `0x0A9C49` | `$95:9C49` | KONAMI_2_R | 818 | 1120 | 4bpp | `0x02ACB6`, `0x02B1AE` +1 |
| `0x0A9F7B` | `$95:9F7B` | KONAMI_2_R | 900 | 1728 | 4bpp | `0x02ACBE`, `0x02B1B6` +1 |
| `0x0AA2FF` | `$95:A2FF` | KONAMI_2_R | 680 | 928 | 4bpp | `0x02ACC6`, `0x02B1BE` +1 |
| `0x0AA5A7` | `$95:A5A7` | KONAMI_2_R | 875 | 1600 | 4bpp | `0x02ACCE`, `0x02B1C6` +1 |
| `0x0AA912` | `$95:A912` | KONAMI_2_R | 850 | 1120 | 4bpp | `0x02ACD6`, `0x02B1CE` +1 |
| `0x0AAC64` | `$95:AC64` | KONAMI_2_R | 1032 | 1600 | 4bpp | `0x02ACDE`, `0x02B1D6` +1 |
| `0x0AB06C` | `$95:B06C` | KONAMI_2_R | 1090 | 1600 | 4bpp | `0x02ACE6`, `0x02B1DE` +1 |
| `0x0AB4AE` | `$95:B4AE` | KONAMI_2_R | 933 | 1280 | 4bpp | `0x02ACEE`, `0x02B1E6` +1 |
| `0x0AB853` | `$95:B853` | KONAMI_2_R | 75 | 192 |  | `0x02ACF6`, `0x02B1EE` +1 |
| `0x0AB89E` | `$95:B89E` | KONAMI_2_R | 1871 | 3008 | 4bpp | `0x02A6B2`, `0x02B4D3` +1 |
| `0x0ABFED` | `$95:BFED` | KONAMI_2_R | 1211 | 1888 | 4bpp | `0x02A6BA`, `0x02B4DB` +1 |
| `0x0AC4A8` | `$95:C4A8` | KONAMI_2_R | 1014 | 1664 | 4bpp | `0x02B4E3`, `0x02B506` |
| `0x0AC89E` | `$95:C89E` | KONAMI_2_R | 934 | 1600 | 4bpp | `0x02B4EB`, `0x02B50E` |
| `0x0ACC44` | `$95:CC44` | KONAMI_2_R | 1147 | 1728 | 4bpp | `0x02B519` |
| `0x0AD0BF` | `$95:D0BF` | KONAMI_2_R | 1060 | 1728 | 4bpp | `0x02B521` |
| `0x0AD4E3` | `$95:D4E3` | KONAMI_2_R | 1627 | 2688 | 4bpp | `0x02B529` |
| `0x0ADB3E` | `$95:DB3E` | KONAMI_2_R | 1256 | 1856 | 4bpp | `0x02A74E`, `0x02B531` |
| `0x0AE026` | `$95:E026` | KONAMI_2_R | 1153 | 1600 | 4bpp | `0x02A756`, `0x02B539` |
| `0x0AE4A7` | `$95:E4A7` | KONAMI_2_R | 975 | 1600 | 4bpp | `0x02A75E`, `0x02B541` |
| `0x0AE876` | `$95:E876` | KONAMI_2_R | 1052 | 1664 | 4bpp | `0x02A766`, `0x02B549` |
| `0x0AEC92` | `$95:EC92` | KONAMI_2_R | 866 | 1184 | 4bpp | `0x02A76E`, `0x02B551` |
| `0x0AEFF4` | `$95:EFF4` | KONAMI_2_R | 835 | 1088 | 4bpp | `0x02A776`, `0x02B559` |
| `0x0AF337` | `$95:F337` | KONAMI_2_R | 766 | 1312 | 4bpp | `0x02A77E`, `0x02B561` |
| `0x0AF635` | `$95:F635` | KONAMI_2_R | 270 | 640 |  | `0x02A79E`, `0x02B581` |
| `0x0AF743` | `$95:F743` | KONAMI_2_R | 454 | 960 |  | `0x02A7AE`, `0x02B591` |
| `0x0AF909` | `$95:F909` | KONAMI_2 | 1287 | 1952 | 4bpp |  |
| `0x0AFE10` | `$95:FE10` | KONAMI_2 | 132 | 160 |  |  |
| `0x0AFE94` | `$95:FE94` | KONAMI_2 | 151 | 256 |  | `0x02B7B3` |
| `0x0AFF2B` | `$95:FF2B` | KONAMI_2 | 126 | 256 |  | `0x02B7B9` |
| `0x0B0000` | `$96:8000` | KONAMI_2_R | 986 | 1376 | 4bpp | `0x02A786`, `0x02B569` |
| `0x0B03DA` | `$96:83DA` | KONAMI_2_R | 938 | 1280 | 4bpp | `0x02A78E`, `0x02B571` |
| `0x0B0784` | `$96:8784` | KONAMI_2_R | 470 | 960 |  | `0x02A7A6`, `0x02B589` |
| `0x0B095A` | `$96:895A` | KONAMI_2_R | 680 | 1024 | 4bpp | `0x02A736` |
| `0x0B0C02` | `$96:8C02` | KONAMI_2_R | 117 | 256 |  | `0x02A746` |
| `0x0B0C77` | `$96:8C77` | KONAMI_2_R | 406 | 672 | 4bpp | `0x02B5C0` |
| `0x0B0E0D` | `$96:8E0D` | KONAMI_2_R | 462 | 672 | 4bpp | `0x02B5C8` |
| `0x0B0FDB` | `$96:8FDB` | KONAMI_2_R | 388 | 704 | 4bpp | `0x02B5D0` |
| `0x0B115F` | `$96:915F` | KONAMI_2_R | 419 | 736 | 4bpp | `0x02B5D8` |
| `0x0B1302` | `$96:9302` | KONAMI_2_R | 339 | 704 | 4bpp | `0x02B5E0` |
| `0x0B1455` | `$96:9455` | KONAMI_2_R | 372 | 704 | 4bpp | `0x02B5E8` |
| `0x0B15C9` | `$96:95C9` | KONAMI_2_R | 338 | 672 | 4bpp | `0x02B5F0` |
| `0x0B171B` | `$96:971B` | KONAMI_2_R | 324 | 608 | 4bpp | `0x02B5F8` |
| `0x0B185F` | `$96:985F` | KONAMI_2_R | 332 | 704 | 4bpp | `0x02B600` |
| `0x0B19AB` | `$96:99AB` | KONAMI_2_R | 383 | 672 | 4bpp | `0x02B608` |
| `0x0B1B2A` | `$96:9B2A` | KONAMI_2 | 379 | 736 | 4bpp | `0x02B610` |
| `0x0B1CA5` | `$96:9CA5` | KONAMI_2_R | 442 | 704 | 4bpp | `0x02B61B` |
| `0x0B1E5F` | `$96:9E5F` | KONAMI_2_R | 407 | 736 | 4bpp | `0x02B623` |
| `0x0B1FF6` | `$96:9FF6` | KONAMI_2_R | 321 | 672 | 4bpp | `0x02B62B` |
| `0x0B2137` | `$96:A137` | KONAMI_2_R | 369 | 672 | 4bpp | `0x02B633` |
| `0x0B22A8` | `$96:A2A8` | KONAMI_2_R | 390 | 736 | 4bpp | `0x02B63B` |
| `0x0B242E` | `$96:A42E` | KONAMI_2_R | 415 | 704 | 4bpp | `0x02B643` |
| `0x0B25CD` | `$96:A5CD` | KONAMI_2_R | 393 | 672 | 4bpp | `0x02B64B` |
| `0x0B2756` | `$96:A756` | KONAMI_2_R | 389 | 704 | 4bpp | `0x02B653` |
| `0x0B28DB` | `$96:A8DB` | KONAMI_2_R | 351 | 672 | 4bpp | `0x02B65B` |
| `0x0B2A3A` | `$96:AA3A` | KONAMI_2_R | 329 | 640 | 4bpp | `0x02B663` |
| `0x0B2B83` | `$96:AB83` | KONAMI_2_R | 495 | 832 | 4bpp | `0x02B66B` |
| `0x0B2D72` | `$96:AD72` | KONAMI_2 | 606 | 928 | 4bpp | `0x02B673` |
| `0x0B2FD0` | `$96:AFD0` | KONAMI_2_R | 349 | 704 | 4bpp | `0x02B67B` |
| `0x0B312D` | `$96:B12D` | KONAMI_2_R | 492 | 768 | 4bpp | `0x02B683` |
| `0x0B3319` | `$96:B319` | KONAMI_2 | 377 | 640 | 4bpp | `0x02B68B` |
| `0x0B3492` | `$96:B492` | KONAMI_2_R | 420 | 672 | 4bpp | `0x02B693` |
| `0x0B3636` | `$96:B636` | KONAMI_2_R | 444 | 800 | 4bpp | `0x02B69B` |
| `0x0B37F2` | `$96:B7F2` | KONAMI_2_R | 569 | 736 | 4bpp | `0x02B6A3` |
| `0x0B3A2B` | `$96:BA2B` | KONAMI_2_R | 433 | 736 | 4bpp | `0x02B6AB` |
| `0x0B3BDC` | `$96:BBDC` | KONAMI_2_R | 318 | 704 | 4bpp | `0x02B6B3` |
| `0x0B3D1A` | `$96:BD1A` | KONAMI_2_R | 398 | 608 | 4bpp | `0x02B6BB` |
| `0x0B3EA8` | `$96:BEA8` | KONAMI_2_R | 673 | 928 | 4bpp | `0x02B6C3` |
| `0x0B4149` | `$96:C149` | KONAMI_2_R | 406 | 704 | 4bpp | `0x02B6CB` |
| `0x0B42DF` | `$96:C2DF` | KONAMI_2_R | 176 | 704 | 4bpp | `0x02B6D3` |
| `0x0B438F` | `$96:C38F` | KONAMI_2_R | 350 | 640 | 4bpp | `0x02B6DB` |
| `0x0B44ED` | `$96:C4ED` | KONAMI_2_R | 286 | 768 | 4bpp | `0x02B6E3` |
| `0x0B460B` | `$96:C60B` | KONAMI_2_R | 271 | 640 | 4bpp | `0x02B6EB` |
| `0x0B471A` | `$96:C71A` | KONAMI_2_R | 165 | 704 | 4bpp | `0x02B6F3` |
| `0x0B47BF` | `$96:C7BF` | KONAMI_2_R | 325 | 736 | 4bpp | `0x02B6FB` |
| `0x0B4904` | `$96:C904` | KONAMI_2 | 274 | 800 | 4bpp | `0x02B703` |
| `0x0B4A16` | `$96:CA16` | KONAMI_2 | 269 | 768 | 4bpp | `0x02B70B` |
| `0x0B4B23` | `$96:CB23` | KONAMI_2_R | 1009 | 1152 | 4bpp | `0x02A3EF`, `0x02A46F` |
| `0x0B4F14` | `$96:CF14` | KONAMI_2 | 1355 | 2560 | 4bpp | `0x02B716` |
| `0x0B545F` | `$96:D45F` | KONAMI_2_R | 444 | 768 | 4bpp | `0x02B726` |
| `0x0B561B` | `$96:D61B` | KONAMI_2_R | 363 | 704 | 4bpp | `0x02B72E` |
| `0x0B5786` | `$96:D786` | KONAMI_2_R | 564 | 832 | 4bpp | `0x02B73E` |
| `0x0B59BA` | `$96:D9BA` | KONAMI_2_R | 844 | 1792 | 4bpp | `0x02B746` |
| `0x0B5D06` | `$96:DD06` | KONAMI_2_R | 1127 | 2848 | 4bpp | `0x02B74E` |
| `0x0B616D` | `$96:E16D` | KONAMI_2_R | 633 | 1728 | 4bpp | `0x02A5A4` |
| `0x0B63E6` | `$96:E3E6` | KONAMI_2_R | 1666 | 3008 | 4bpp | `0x02A5C4` |
| `0x0B6A68` | `$96:EA68` | KONAMI_2_R | 748 | 1664 | 4bpp | `0x02A5CC` |
| `0x0B6D54` | `$96:ED54` | KONAMI_2 | 2159 | 3072 | 4bpp |  |
| `0x0B75C3` | `$96:F5C3` | KONAMI_2_R | 262 | 448 |  |  |
| `0x0B76C9` | `$96:F6C9` | KONAMI_2 | 1119 | 1568 | 4bpp | `0x02A606` |
| `0x0B7B28` | `$96:FB28` | KONAMI_2 | 416 | 1568 | 4bpp | `0x02A60A` |
| `0x0B7CC8` | `$96:FCC8` | KONAMI_2 | 461 | 592 |  | `0x02A6FE` |
| `0x0B7E95` | `$96:FE95` | KONAMI_2 | 211 | 592 |  | `0x02A702` |
| `0x0B8000` | `$97:8000` | KONAMI_2 | 98 | 768 | 4bpp |  |
| `0x0B8062` | `$97:8062` | KONAMI_2 | 133 | 272 |  |  |
| `0x0B80E7` | `$97:80E7` | KONAMI_2 | 17 | 272 |  |  |
| `0x0B80F8` | `$97:80F8` | KONAMI_2 | 1547 | 8192 |  | `0x029E6E` |
| `0x0B8703` | `$97:8703` | KONAMI_2 | 388 | 2048 |  | `0x029E77`, `0x02A4AA` |
| `0x0B8887` | `$97:8887` | KONAMI_2 | 818 | 2048 |  | `0x02A4B0` |
| `0x0B8BB9` | `$97:8BB9` | KONAMI_2_R | 4498 | 8192 | 4bpp | `0x029E83`, `0x02A4B6` |
| `0x0B9D4B` | `$97:9D4B` | KONAMI_2_R | 1704 | 2848 | 4bpp | `0x029E89`, `0x02A4BC` |
| `0x0BA405` | `$97:A405` | KONAMI_2 | 129 | 2048 |  | `0x029C2A` |
| `0x0BA486` | `$97:A486` | KONAMI_2 | 147 | 384 |  | `0x029ED9` |
| `0x0BA519` | `$97:A519` | KONAMI_2 | 1142 | 1632 | 4bpp | `0x029EDD` |
| `0x0BA98F` | `$97:A98F` | KONAMI_2 | 498 | 1632 | 4bpp | `0x029EE1` |
| `0x0BAB81` | `$97:AB81` | KONAMI_2 | 93 | 256 |  | `0x029EE5` |
| `0x0BABDE` | `$97:ABDE` | KONAMI_2 | 904 | 1264 | 4bpp | `0x029EE9` |
| `0x0BAF66` | `$97:AF66` | KONAMI_2 | 294 | 1264 |  | `0x029EED` |
| `0x0BB08C` | `$97:B08C` | KONAMI_2 | 36 | 742 |  | `0x029EF1` |
| `0x0BB0B0` | `$97:B0B0` | KONAMI_2 | 2757 | 5120 | 4bpp | `0x029EFD` |
| `0x0BBB75` | `$97:BB75` | KONAMI_2_R | 4563 | 7200 | 4bpp | `0x029F0D` |
| `0x0BCD48` | `$97:CD48` | KONAMI_2_R | 3767 | 5248 | 4bpp | `0x029F15` |
| `0x0BDBFF` | `$97:DBFF` | KONAMI_2_R | 3821 | 6208 | 4bpp |  |
| `0x0BEAEC` | `$97:EAEC` | KONAMI_2_R | 732 | 1408 | 4bpp | `0x02A5B4` |
| `0x0BF408` | `$97:F408` | KONAMI_2_R | 129 | 224 |  | `0x02A796`, `0x02B579` |
| `0x0BF489` | `$97:F489` | KONAMI_2_R | 130 | 256 |  | `0x02A73E` |
| `0x0BF50B` | `$97:F50B` | KONAMI_2_R | 188 | 256 |  |  |
| `0x0BF5C7` | `$97:F5C7` | KONAMI_2 | 233 | 2048 |  | `0x029DB2` |
| `0x0BF6B0` | `$97:F6B0` | KONAMI_2 | 604 | 2048 |  | `0x029DB8` |
| `0x0BF90C` | `$97:F90C` | KONAMI_2 | 1113 | 1408 | 4bpp | `0x02A97A`, `0x02AA1D` +1 |
| `0x0BFD65` | `$97:FD65` | KONAMI_2 | 178 | 2048 |  | `0x029AEB`, `0x029E25` +2 |
| `0x0BFE17` | `$97:FE17` | KONAMI_2_R | 241 | 512 | 4bpp | `0x02A3E7` |
| `0x0C0000` | `$98:8000` | KONAMI_2 | 830 | 2048 |  | `0x029E7D` |
| `0x0C033E` | `$98:833E` | KONAMI_2_R | 1483 | 2784 | 4bpp | `0x029F05` |
| `0x0C0909` | `$98:8909` | KONAMI_2 | 168 | 2048 |  | `0x029F2D` |
| `0x0C09B1` | `$98:89B1` | KONAMI_2 | 541 | 2048 |  | `0x029F1D` |
| `0x0C0BCE` | `$98:8BCE` | KONAMI_2 | 102 | 2048 |  | `0x029F25` |
| `0x0C0C34` | `$98:8C34` | KONAMI_2_R | 5634 | 8128 | 4bpp |  |
| `0x0C2236` | `$98:A236` | KONAMI_2 | 94 | 256 |  | `0x029F93` |
| `0x0C2294` | `$98:A294` | KONAMI_2 | 845 | 1328 | 4bpp | `0x029F8B` |
| `0x0C25E1` | `$98:A5E1` | KONAMI_2 | 343 | 1328 | 4bpp | `0x029F8F` |
| `0x0C2738` | `$98:A738` | KONAMI_2 | 944 | 1312 |  | `0x029F97` |
| `0x0C2AE8` | `$98:AAE8` | KONAMI_2 | 300 | 1312 | 3bpp | `0x029F9B` |
| `0x0C2C14` | `$98:AC14` | KONAMI_2 | 60 | 668 |  | `0x029F9F` |
| `0x0C2C50` | `$98:AC50` | KONAMI_2_R | 6028 | 8192 | 4bpp | `0x029FAB` |
| `0x0C43DC` | `$98:C3DC` | KONAMI_2_R | 5782 | 8192 | 4bpp | `0x029FB3` |
| `0x0C5A72` | `$98:DA72` | KONAMI_2_R | 3435 | 5056 | 4bpp | `0x029FBB` |
| `0x0C67DD` | `$98:E7DD` | KONAMI_2_R | 5450 | 8192 | 4bpp | `0x02A031` |
| `0x0C7D27` | `$98:FD27` | KONAMI_2 | 642 | 2048 |  | `0x029AE5`, `0x029E1F` +2 |
| `0x0C8000` | `$99:8000` | KONAMI_2 | 54 | 256 |  | `0x02A019` |
| `0x0C8036` | `$99:8036` | KONAMI_2 | 1441 | 2048 |  | `0x02A011` |
| `0x0C85D7` | `$99:85D7` | KONAMI_2 | 465 | 2048 |  | `0x02A015` |
| `0x0C87A8` | `$99:87A8` | KONAMI_2 | 326 | 512 | 4bpp | `0x02A01D` |
| `0x0C88EE` | `$99:88EE` | KONAMI_2 | 152 | 512 |  | `0x02A021` |
| `0x0C8986` | `$99:8986` | KONAMI_2 | 39 | 461 |  | `0x02A025` |
| `0x0C89AD` | `$99:89AD` | KONAMI_2 | 5361 | 8192 | 4bpp | `0x02A039`, `0x02A58C` |
| `0x0C9E9E` | `$99:9E9E` | KONAMI_2_R | 3135 | 4672 | 4bpp | `0x02A041` |
| `0x0CAADD` | `$99:AADD` | KONAMI_2 | 732 | 1536 | 4bpp | `0x02A08B` |
| `0x0CADB9` | `$99:ADB9` | KONAMI_2 | 123 | 576 | 4bpp | `0x02A097` |
| `0x0CAE34` | `$99:AE34` | KONAMI_2 | 2145 | 3296 |  | `0x02A08F` |
| `0x0CB695` | `$99:B695` | KONAMI_2 | 886 | 3296 |  | `0x02A093` |
| `0x0CBA0B` | `$99:BA0B` | KONAMI_2 | 319 | 560 |  | `0x02A09B` |
| `0x0CBB4A` | `$99:BB4A` | KONAMI_2 | 76 | 560 | 4bpp | `0x02A09F` |
| `0x0CBB96` | `$99:BB96` | KONAMI_2 | 38 | 435 |  | `0x02A0A3` |
| `0x0CBBBC` | `$99:BBBC` | KONAMI_2_R | 5060 | 8192 | 4bpp | `0x02A0AF` |
| `0x0CCF80` | `$99:CF80` | KONAMI_2_R | 2983 | 5728 | 4bpp | `0x02A0B7` |
| `0x0CDB27` | `$99:DB27` | KONAMI_2 | 286 | 384 |  | `0x02A11B` |
| `0x0CDC45` | `$99:DC45` | KONAMI_2 | 23 | 192 |  | `0x02A127` |
| `0x0CDC5C` | `$99:DC5C` | KONAMI_2 | 2016 | 3104 | 4bpp | `0x02A11F` |
| `0x0CE43C` | `$99:E43C` | KONAMI_2 | 943 | 3104 |  | `0x02A123` |
| `0x0CE7EB` | `$99:E7EB` | KONAMI_2 | 32 | 80 |  | `0x02A12B` |
| `0x0CE80B` | `$99:E80B` | KONAMI_2 | 26 | 80 |  | `0x02A12F` |
| `0x0CE825` | `$99:E825` | KONAMI_2 | 31 | 768 |  | `0x02A133` |
| `0x0CE844` | `$99:E844` | KONAMI_2 | 337 | 576 |  | `0x02A18D` |
| `0x0CE995` | `$99:E995` | KONAMI_2 | 29 | 128 |  | `0x02A199` |
| `0x0CE9B2` | `$99:E9B2` | KONAMI_2 | 1039 | 1840 | 4bpp | `0x02A191` |
| `0x0CEDC1` | `$99:EDC1` | KONAMI_2 | 439 | 1840 | 4bpp | `0x02A195` |
| `0x0CEF78` | `$99:EF78` | KONAMI_2 | 151 | 208 |  | `0x02A19D` |
| `0x0CF00F` | `$99:F00F` | KONAMI_2 | 86 | 208 |  | `0x02A1A1` |
| `0x0D0000` | `$9A:8000` | KONAMI_2_R | 5712 | 8192 | 4bpp | `0x02A13F` |
| `0x0D1650` | `$9A:9650` | KONAMI_2_R | 5185 | 8192 | 4bpp | `0x02A147` |
| `0x0D2A91` | `$9A:AA91` | KONAMI_2_R | 3608 | 5248 | 4bpp | `0x02A14F` |
| `0x0D38A9` | `$9A:B8A9` | KONAMI_2_R | 1488 | 2944 | 4bpp | `0x02A157`, `0x02A62E` +1 |
| `0x0D3E79` | `$9A:BE79` | KONAMI_2_R | 5244 | 8192 | 4bpp | `0x02A1B1` |
| `0x0D52F5` | `$9A:D2F5` | KONAMI_2_R | 1160 | 2016 | 4bpp | `0x02A1B9` |
| `0x0D577D` | `$9A:D77D` | KONAMI_2 | 1061 | 2112 | 4bpp | `0x02A1FF` |
| `0x0D5BA2` | `$9A:DBA2` | KONAMI_2 | 58 | 128 |  | `0x02A20B` |
| `0x0D5BDC` | `$9A:DBDC` | KONAMI_2 | 1944 | 2752 |  | `0x02A203` |
| `0x0D6374` | `$9A:E374` | KONAMI_2 | 756 | 2752 |  | `0x02A207` |
| `0x0D6668` | `$9A:E668` | KONAMI_2 | 288 | 480 |  | `0x02A20F` |
| `0x0D6788` | `$9A:E788` | KONAMI_2 | 66 | 480 |  | `0x02A213` |
| `0x0D67CA` | `$9A:E7CA` | KONAMI_2 | 43 | 360 |  | `0x02A217` |
| `0x0D67F5` | `$9A:E7F5` | KONAMI_2 | 107 | 192 |  | `0x02A275` |
| `0x0D6860` | `$9A:E860` | KONAMI_2 | 41 | 128 |  | `0x02A281` |
| `0x0D6889` | `$9A:E889` | KONAMI_2 | 909 | 1328 | 4bpp | `0x02A279` |
| `0x0D6C16` | `$9A:EC16` | KONAMI_2 | 174 | 1328 |  | `0x02A27D` |
| `0x0D6CC4` | `$9A:ECC4` | KONAMI_2 | 158 | 304 |  | `0x02A285` |
| `0x0D6D62` | `$9A:ED62` | KONAMI_2 | 76 | 304 |  | `0x02A289` |
| `0x0D8000` | `$9B:8000` | KONAMI_2_R | 1989 | 3328 | 4bpp |  |
| `0x0D87C5` | `$9B:87C5` | KONAMI_2 | 294 | 2048 |  |  |
| `0x0D88EB` | `$9B:88EB` | KONAMI_2_R | 5452 | 8192 | 4bpp | `0x02A299`, `0x02A44F` |
| `0x0D9E37` | `$9B:9E37` | KONAMI_2_R | 3219 | 4608 | 4bpp | `0x02A2A1` |
| `0x0DAACA` | `$9B:AACA` | KONAMI_2 | 644 | 3584 | 4bpp | `0x02A0BF`, `0x02A2A9` +1 |
| `0x0DAD4E` | `$9B:AD4E` | KONAMI_2 | 111 | 192 |  | `0x02A2E3`, `0x02A347` +1 |
| `0x0DADBD` | `$9B:ADBD` | KONAMI_2 | 45 | 256 |  | `0x02A2EF`, `0x02A353` +1 |
| `0x0DADEA` | `$9B:ADEA` | KONAMI_2 | 782 | 1312 | 4bpp | `0x02A3AF`, `0x02A2E7` +1 |
| `0x0DB0F8` | `$9B:B0F8` | KONAMI_2 | 151 | 1312 |  | `0x02A2EB`, `0x02A34F` +1 |
| `0x0DB18F` | `$9B:B18F` | KONAMI_2 | 71 | 128 |  | `0x02A3BB`, `0x02A2F3` +1 |
| `0x0DB1D6` | `$9B:B1D6` | KONAMI_2 | 31 | 128 |  | `0x02A2F7`, `0x02A35B` +1 |
| `0x0DB1F5` | `$9B:B1F5` | KONAMI_2 | 25 | 232 |  | `0x02A2FB`, `0x02A35F` +1 |
| `0x0DB20E` | `$9B:B20E` | KONAMI_2_R | 4049 | 7424 | 4bpp | `0x02A307`, `0x02A36B` +1 |
| `0x0DC1DF` | `$9B:C1DF` | KONAMI_2 | 109 | 224 |  | `0x02A317`, `0x02A37B` +1 |
| `0x0DC24C` | `$9B:C24C` | KONAMI_2 | 175 | 2048 |  | `0x02A30F`, `0x02A373` +1 |
| `0x0DC2FB` | `$9B:C2FB` | KONAMI_2 | 92 | 192 |  | `0x02A42B` |
| `0x0DC357` | `$9B:C357` | KONAMI_2 | 40 | 128 |  | `0x02A437` |
| `0x0DC37F` | `$9B:C37F` | KONAMI_2 | 634 | 864 |  | `0x02A42F` |
| `0x0DC5F9` | `$9B:C5F9` | KONAMI_2 | 203 | 864 |  | `0x02A433` |
| `0x0DC6C4` | `$9B:C6C4` | KONAMI_2 | 143 | 256 |  | `0x02A43B` |
| `0x0DC753` | `$9B:C753` | KONAMI_2 | 56 | 256 |  | `0x02A43F` |
| `0x0DC78B` | `$9B:C78B` | KONAMI_2 | 12 | 629 |  | `0x02A443` |
| `0x0DC797` | `$9B:C797` | KONAMI_2_R | 3148 | 5152 | 4bpp | `0x02A45F` |
| `0x0DD3E3` | `$9B:D3E3` | KONAMI_2_R | 2791 | 3552 | 4bpp |  |
| `0x0DDECA` | `$9B:DECA` | KONAMI_2 | 349 | 2048 |  |  |
| `0x0DE027` | `$9B:E027` | KONAMI_2_R | 5988 | 8192 | 4bpp | `0x029D9D` |
| `0x0DF78B` | `$9B:F78B` | KONAMI_2 | 370 | 2048 |  | `0x029D85`, `0x029D8B` |
| `0x0DF8FD` | `$9B:F8FD` | KONAMI_2 | 379 | 2048 |  | `0x029D91`, `0x029D97` |
| `0x0DFA78` | `$9B:FA78` | KONAMI_2 | 427 | 2048 |  | `0x029BAE`, `0x029BD8` +3 |
| `0x0DFC23` | `$9B:FC23` | KONAMI_2 | 637 | 2048 |  | `0x029BF6`, `0x029C18` +1 |
| `0x0DFEA0` | `$9B:FEA0` | KONAMI_2 | 207 | 873 | 4bpp |  |
| `0x0E0000` | `$9C:8000` | KONAMI_2 | 251 | 576 |  | `0x02A506` |
| `0x0E00FB` | `$9C:80FB` | KONAMI_2 | 95 | 320 |  | `0x02A512` |
| `0x0E015A` | `$9C:815A` | KONAMI_2 | 801 | 2208 | 4bpp | `0x02A50A` |
| `0x0E047B` | `$9C:847B` | KONAMI_2 | 534 | 2208 | 4bpp | `0x02A50E` |
| `0x0E0691` | `$9C:8691` | KONAMI_2 | 325 | 592 | 4bpp | `0x02A516` |
| `0x0E07D6` | `$9C:87D6` | KONAMI_2 | 187 | 592 | 4bpp | `0x02A51A` |
| `0x0E0891` | `$9C:8891` | KONAMI_2 | 40 | 370 |  | `0x02A51E` |
| `0x0E08B9` | `$9C:88B9` | KONAMI_2_R | 5551 | 8192 | 4bpp | `0x02A52A` |
| `0x0E1E68` | `$9C:9E68` | KONAMI_2_R | 2258 | 3648 | 4bpp | `0x02A532` |
| `0x0E273A` | `$9C:A73A` | KONAMI_2 | 59 | 128 |  | `0x02A560` |
| `0x0E2775` | `$9C:A775` | KONAMI_2 | 719 | 832 | 4bpp | `0x02A568` |
| `0x0E2A44` | `$9C:AA44` | KONAMI_2 | 300 | 832 | 4bpp | `0x02A570` |
| `0x0E2B70` | `$9C:AB70` | KONAMI_2 | 32 | 434 |  | `0x02A578` |
| `0x0E2B90` | `$9C:AB90` | KONAMI_2_R | 5536 | 8032 | 4bpp | `0x02A584` |
| `0x0E4130` | `$9C:C130` | KONAMI_2 | 160 | 320 |  | `0x02A602` |
| `0x0E41D0` | `$9C:C1D0` | KONAMI_2 | 268 | 576 |  | `0x02A60E` |
| `0x0E42DC` | `$9C:C2DC` | KONAMI_2 | 481 | 2048 | 4bpp | `0x02A6C2` |
| `0x0E44BD` | `$9C:C4BD` | KONAMI_2_R | 4085 | 5504 | 4bpp | `0x02A6AA` |
| `0x0E54B2` | `$9C:D4B2` | KONAMI_2_R | 3173 | 4128 | 4bpp |  |
| `0x0E6117` | `$9C:E117` | KONAMI_2_R | 3377 | 4128 | 4bpp |  |
| `0x0E6E48` | `$9C:EE48` | KONAMI_2 | 96 | 128 |  | `0x029D01` |
| `0x0E6EA8` | `$9C:EEA8` | KONAMI_2 | 369 | 2048 |  |  |
| `0x0E7019` | `$9C:F019` | KONAMI_2 | 196 | 2048 |  | `0x02A726` |
| `0x0E70DD` | `$9C:F0DD` | KONAMI_2 | 175 | 2048 |  | `0x02A72E` |
| `0x0E718C` | `$9C:F18C` | KONAMI_2_R | 26 | 608 |  | `0x029C92` |
| `0x0E71A6` | `$9C:F1A6` | KONAMI_2_R | 1638 | 2752 | 4bpp | `0x029DA3` |
| `0x0E780C` | `$9C:F80C` | KONAMI_2_R | 594 | 1824 | 4bpp | `0x029BA5` |
| `0x0E7A5E` | `$9C:FA5E` | KONAMI_2 | 673 | 2048 |  | `0x029E34` |
| `0x0E8000` | `$9D:8000` | KONAMI_2_R | 3335 | 5248 | 4bpp | `0x02A626`, `0x02A68A` |
| `0x0E8D07` | `$9D:8D07` | KONAMI_2_R | 5545 | 8192 | 4bpp | `0x02A636`, `0x02A69A` |
| `0x0EA2B0` | `$9D:A2B0` | KONAMI_2_R | 834 | 1440 | 4bpp | `0x02A63E`, `0x02A6A2` |
| `0x0EA5F2` | `$9D:A5F2` | KONAMI_2 | 88 | 192 |  | `0x02A666` |
| `0x0EA64A` | `$9D:A64A` | KONAMI_2 | 659 | 832 | 4bpp | `0x02A66E` |
| `0x0EA8DD` | `$9D:A8DD` | KONAMI_2 | 201 | 832 | 4bpp | `0x02A676` |
| `0x0EA9A6` | `$9D:A9A6` | KONAMI_2 | 10 | 196 |  | `0x02A67E` |
| `0x0EA9B0` | `$9D:A9B0` | KONAMI_2 | 389 | 576 | 4bpp | `0x02A70A` |
| `0x0EAB35` | `$9D:AB35` | KONAMI_2 | 180 | 576 | 4bpp | `0x02A70E` |
| `0x0EABE9` | `$9D:ABE9` | KONAMI_2 | 6 | 244 |  | `0x02A712` |
| `0x0EABEF` | `$9D:ABEF` | KONAMI_2_R | 4889 | 7808 | 4bpp | `0x02A71E` |
| `0x0EBF08` | `$9D:BF08` | KONAMI_2_R | 5155 | 8192 | 4bpp | `0x029E95`, `0x02A4C8` |
| `0x0ED32B` | `$9D:D32B` | KONAMI_2_R | 2166 | 3392 | 4bpp | `0x029E9B`, `0x02A4CE` +1 |
| `0x0EDBA1` | `$9D:DBA1` | KONAMI_2_R | 2362 | 3392 | 4bpp | `0x029EA1`, `0x02A4D4` |
| `0x0EE4DB` | `$9D:E4DB` | KONAMI_2 | 5937 | 8160 | 4bpp | `0x029AF1`, `0x029E2B` +2 |
| `0x0EFC0C` | `$9D:FC0C` | KONAMI_2_R | 1012 | 1344 | 4bpp | `0x029E0A` |
| `0x0F0000` | `$9E:8000` | KONAMI_2 | 3639 | 6400 | 4bpp | `0x029BBA`, `0x029BFC` +2 |
| `0x0F0E37` | `$9E:8E37` | KONAMI_2_R | 5199 | 7808 | 4bpp | `0x029C02`, `0x029C24` +1 |
| `0x0F2286` | `$9E:A286` | KONAMI_2_R | 4595 | 5760 | 4bpp | `0x029B81`, `0x029BB4` +1 |
| `0x0F3479` | `$9E:B479` | KONAMI_2_R | 1589 | 2144 | 4bpp | `0x029B72` |
| `0x0F3AAE` | `$9E:BAAE` | KONAMI_2_R | 926 | 1536 | 4bpp | `0x029B5D` |
| `0x0F3E4C` | `$9E:BE4C` | KONAMI_2 | 238 | 2048 |  | `0x029BC3` |
| `0x0F3F3A` | `$9E:BF3A` | KONAMI_2 | 304 | 2048 |  | `0x029BE1` |
| `0x0F406A` | `$9E:C06A` | KONAMI_2 | 228 | 2048 |  | `0x029BE7` |
| `0x0F414E` | `$9E:C14E` | KONAMI_2 | 245 | 2048 |  | `0x029BCF` |
| `0x0F4243` | `$9E:C243` | KONAMI_2_R | 4775 | 8192 | 4bpp | `0x029E04` |
| `0x0F54EA` | `$9E:D4EA` | KONAMI_2_R | 5696 | 7744 | 4bpp | `0x029E3A` |
| `0x0F8000` | `$9F:8000` | KONAMI_2_R | 4035 | 4512 | 4bpp | `0x029B24` |
| `0x0F8FC3` | `$9F:8FC3` | KONAMI_2_R | 3216 | 4064 | 4bpp | `0x029B2A` |
| `0x0F9C53` | `$9F:9C53` | KONAMI_2 | 412 | 2048 | 4bpp | `0x029B18` |
| `0x0F9DEF` | `$9F:9DEF` | KONAMI_2 | 395 | 2048 |  | `0x029B1E` |
| `0x0F9F7A` | `$9F:9F7A` | KONAMI_2 | 470 | 1216 | 4bpp | `0x029B96` |
| `0x0FA150` | `$9F:A150` | KONAMI_2 | 152 | 2048 |  | `0x029B57` |
| `0x0FA1E8` | `$9F:A1E8` | KONAMI_2_R | 3552 | 4544 | 4bpp | `0x029B3F` |
| `0x0FAFC8` | `$9F:AFC8` | KONAMI_2 | 474 | 2048 |  | `0x029B7B` |
| `0x0FB1A2` | `$9F:B1A2` | KONAMI_2_R | 3590 | 4128 | 4bpp |  |
| `0x0FBFA8` | `$9F:BFA8` | KONAMI_2 | 371 | 2048 |  |  |
| `0x0FC11B` | `$9F:C11B` | KONAMI_2 | 372 | 2048 |  |  |
| `0x0FC28F` | `$9F:C28F` | KONAMI_2_R | 2898 | 4032 | 4bpp |  |
| `0x0FCDE1` | `$9F:CDE1` | KONAMI_2_R | 2524 | 3424 | 4bpp |  |
| `0x0FD7BD` | `$9F:D7BD` | KONAMI_2 | 375 | 2048 | 3bpp |  |
| `0x0FD934` | `$9F:D934` | KONAMI_2 | 359 | 2048 |  |  |
| `0x0FDA9B` | `$9F:DA9B` | KONAMI_2 | 482 | 768 | 4bpp |  |
| `0x0FDC7D` | `$9F:DC7D` | KONAMI_2 | 371 | 2048 |  | `0x029CF5` |
| `0x0FDDF0` | `$9F:DDF0` | KONAMI_2 | 309 | 2048 |  | `0x029CCD` |
| `0x0FDF25` | `$9F:DF25` | KONAMI_2 | 200 | 2048 |  | `0x029B48` |
| `0x0FDFED` | `$9F:DFED` | KONAMI_2_R | 1728 | 2336 | 4bpp | `0x029B4E` |
| `0x0FE6AD` | `$9F:E6AD` | KONAMI_2_R | 372 | 2048 | 4bpp | `0x029B63` |
| `0x0FE821` | `$9F:E821` | KONAMI_2_R | 144 | 960 | 4bpp |  |
| `0x0FE8B1` | `$9F:E8B1` | KONAMI_2 | 331 | 2048 |  | `0x029AF7` |
| `0x0FE9FC` | `$9F:E9FC` | KONAMI_2 | 411 | 2048 | 4bpp | `0x029B39` |
| `0x0FEB97` | `$9F:EB97` | KONAMI_2 | 261 | 2048 |  | `0x029B8A` |
| `0x0FEC9C` | `$9F:EC9C` | KONAMI_2 | 272 | 2048 |  | `0x029B90` |
| `0x0FEDAC` | `$9F:EDAC` | KONAMI_2 | 319 | 2048 |  | `0x029B9F` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
072B45   369  1312   072CB6  3861 13728   073BCB   954  3392   073FE8  1539  5472
0745EB   531  1888   074858  2988 10624   075404  4437 15776   076559   360  1280
0766C1  4536 16128   078002   999  3552   0784CA   639  2272   07874B   999  3552
078B32   639  2272   078DB1  1206  4288   079267   666  2368   079501   999  3552
0798EA  1980  7040   07A0A6   990  3520   07BE0D  3978 14144   07CD97  1485  5280
07D364   999  3552   07D74B  5778 20544   08315C  1206  4288   0836E1   666  2368
08397B  1485  5280   083F48   999  3552   08432F  1386  4928   08489B  3141 11168
0854E0  2052  7296   085CE4  3978 14144
```
