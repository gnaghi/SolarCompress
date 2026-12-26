# Breath of Fire II (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 3145728 bytes (0x300000), no copier header |
| CRC-32 | `A4AB3B33` |
| SHA-1 | `d429dbcbfae8c8d1749029841002a8dec6f55890` |
| Mapping | HiROM |
| Listed in "Blocks" below | 4124 blocks, 1082384 bytes (34 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_BREATH_OF_FIRE_2_TEXT` | 259 | reads its words at `$C0:765A` | 3624 | 246494 | 312797 | dialogue |
| `SC_BREATH_OF_FIRE_2` | 257 | `$C0:4D2F` | 500 | 842156 | 1046352 | graphics |
| `SC_SNES_BRR` | 114 | sound chip | 51 | 120429 | 428192 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Graphics: tables at `0x0EC000` (25 entries), `0x110000` (243), `0x176000` (10), `0x179000` (45), `0x17C000` (83), `0x1C7805` (254), `0x220000` (38) and `0x230000` (46): 24-bit pointer, then the decompressed size on 16 bits. Bit 7 of the bank set: not compressed (187 entries, not listed). Bit 6 set: add `SC_BOF2_MARKED`, 65536, to the size in `Format2`, as below.
- Texts: 16-bit table at `0x22E000`. Entries 0 to 0x3D0 count from `0x290000`, up to 0x794 from `0x2A0000`, up to 0xD6F from `0x2B0000`, the others from `0x2C0000`. The dictionary is at `0x22DE00`.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x0EC01E` | `$CE:C01E` | 5 | 4 | 4 |
| `0x110000` | `$D1:0000` | 5 | 56 | 36 |
| `0x110168` | `$D1:0168` | 5 | 8 | 6 |
| `0x1101D1` | `$D1:01D1` | 5 | 16 | 14 |
| `0x110276` | `$D1:0276` | 5 | 21 | 17 |
| `0x11034D` | `$D1:034D` | 5 | 34 | 25 |
| `0x110488` | `$D1:0488` | 5 | 11 | 10 |
| `0x1C7814` | `$DC:7814` | 5 | 12 | 8 |
| `0x1C7882` | `$DC:7882` | 5 | 33 | 21 |
| `0x1C7995` | `$DC:7995` | 5 | 30 | 23 |
| `0x1C7A94` | `$DC:7A94` | 5 | 17 | 12 |
| `0x1C7B52` | `$DC:7B52` | 5 | 71 | 39 |

## Not covered

- 91 of the 3624 texts do not end where the next one starts.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x0EC0D0` | `$CE:C0D0` | BREATH_OF_FIRE_2 | 7957 | 11280 | 76816 |  |  |
| `0x0EDFE6` | `$CE:DFE6` | BREATH_OF_FIRE_2 | 8116 | 11280 | 76816 | 4bpp |  |
| `0x0EFF9B` | `$CE:FF9B` | BREATH_OF_FIRE_2 | 6573 | 11280 | 76816 | 4bpp |  |
| `0x0F1949` | `$CF:1949` | BREATH_OF_FIRE_2 | 7237 | 11280 | 76816 |  | `0x0EC01E` |
| `0x0F358E` | `$CF:358E` | BREATH_OF_FIRE_2 | 6743 | 11280 | 76816 | 4bpp | `0x0EC023` |
| `0x0F4FE5` | `$CF:4FE5` | BREATH_OF_FIRE_2 | 6842 | 11280 | 76816 | 4bpp | `0x0EC028` |
| `0x0F6A9F` | `$CF:6A9F` | BREATH_OF_FIRE_2 | 7942 | 11280 | 76816 | 4bpp | `0x0EC02D` |
| `0x0F89A5` | `$CF:89A5` | BREATH_OF_FIRE_2 | 7232 | 11280 | 76816 | 4bpp |  |
| `0x0FA5E5` | `$CF:A5E5` | BREATH_OF_FIRE_2 | 7086 | 11280 | 76816 | 4bpp |  |
| `0x0FC193` | `$CF:C193` | BREATH_OF_FIRE_2 | 6662 | 11280 | 76816 | 4bpp |  |
| `0x0FDB9A` | `$CF:DB9A` | BREATH_OF_FIRE_2 | 8738 | 11280 | 76816 |  |  |
| `0x0FFDBD` | `$CF:FDBD` | BREATH_OF_FIRE_2 | 6471 | 11280 | 76816 | 4bpp |  |
| `0x101705` | `$D0:1705` | BREATH_OF_FIRE_2 | 7904 | 11280 | 76816 | 4bpp |  |
| `0x1035E6` | `$D0:35E6` | BREATH_OF_FIRE_2 | 6781 | 11280 | 76816 | 4bpp |  |
| `0x105064` | `$D0:5064` | BREATH_OF_FIRE_2 | 6459 | 11280 | 76816 | 4bpp |  |
| `0x10699F` | `$D0:699F` | BREATH_OF_FIRE_2 | 7822 | 11280 | 76816 | 4bpp |  |
| `0x10882D` | `$D0:882D` | BREATH_OF_FIRE_2 | 7853 | 11280 | 76816 |  |  |
| `0x110500` | `$D1:0500` | BREATH_OF_FIRE_2 | 320 | 512 | 66048 |  | `0x110000` |
| `0x110640` | `$D1:0640` | BREATH_OF_FIRE_2 | 19538 | 21312 | 86848 | 4bpp | `0x110005` |
| `0x115292` | `$D1:5292` | BREATH_OF_FIRE_2 | 768 | 1408 | 1408 | 4bpp |  |
| `0x115592` | `$D1:5592` | BREATH_OF_FIRE_2 | 422 | 512 | 512 | 4bpp |  |
| `0x115738` | `$D1:5738` | BREATH_OF_FIRE_2 | 210 | 384 | 65920 |  | `0x110014` |
| `0x11580A` | `$D1:580A` | BREATH_OF_FIRE_2 | 6205 | 7168 | 72704 | 4bpp | `0x110019` |
| `0x117047` | `$D1:7047` | BREATH_OF_FIRE_2 | 624 | 896 | 66432 | 4bpp | `0x11001E` |
| `0x1172B7` | `$D1:72B7` | BREATH_OF_FIRE_2 | 809 | 896 | 66432 | 4bpp | `0x110023` |
| `0x1175E0` | `$D1:75E0` | BREATH_OF_FIRE_2 | 778 | 896 | 66432 | 4bpp | `0x110028` |
| `0x1178EA` | `$D1:78EA` | BREATH_OF_FIRE_2 | 575 | 640 | 66176 | 4bpp | `0x11002D` |
| `0x117B29` | `$D1:7B29` | BREATH_OF_FIRE_2 | 1396 | 1792 | 67328 | 4bpp | `0x110032` |
| `0x11809D` | `$D1:809D` | BREATH_OF_FIRE_2 | 710 | 992 | 992 | 4bpp | `0x110037` |
| `0x118363` | `$D1:8363` | BREATH_OF_FIRE_2 | 500 | 704 | 66240 |  |  |
| `0x118557` | `$D1:8557` | BREATH_OF_FIRE_2 | 605 | 864 | 864 | 4bpp | `0x110041` |
| `0x1187B4` | `$D1:87B4` | BREATH_OF_FIRE_2 | 414 | 512 | 512 | 4bpp | `0x110046` |
| `0x118952` | `$D1:8952` | BREATH_OF_FIRE_2 | 401 | 512 | 512 | 4bpp | `0x11004B` |
| `0x118AE3` | `$D1:8AE3` | BREATH_OF_FIRE_2 | 890 | 992 | 992 | 4bpp | `0x110050` |
| `0x118E5D` | `$D1:8E5D` | BREATH_OF_FIRE_2 | 477 | 512 | 66048 | 4bpp |  |
| `0x11903A` | `$D1:903A` | BREATH_OF_FIRE_2 | 882 | 896 | 66432 | 4bpp |  |
| `0x1193AC` | `$D1:93AC` | BREATH_OF_FIRE_2 | 703 | 928 | 928 | 4bpp | `0x11005F` |
| `0x11966B` | `$D1:966B` | BREATH_OF_FIRE_2 | 6529 | 7200 | 72736 | 4bpp |  |
| `0x11AFEC` | `$D1:AFEC` | BREATH_OF_FIRE_2 | 2525 | 3008 | 3008 | 4bpp | `0x110069` |
| `0x11B9C9` | `$D1:B9C9` | BREATH_OF_FIRE_2 | 1300 | 1504 | 67040 | 4bpp |  |
| `0x11BEDD` | `$D1:BEDD` | BREATH_OF_FIRE_2 | 713 | 800 | 66336 | 4bpp |  |
| `0x11C1A6` | `$D1:C1A6` | BREATH_OF_FIRE_2 | 608 | 704 | 704 |  | `0x110078` |
| `0x11C406` | `$D1:C406` | BREATH_OF_FIRE_2 | 439 | 512 | 512 |  | `0x11007D` |
| `0x11C5BD` | `$D1:C5BD` | BREATH_OF_FIRE_2 | 2071 | 2432 | 67968 | 4bpp |  |
| `0x11CDD4` | `$D1:CDD4` | BREATH_OF_FIRE_2 | 472 | 512 | 512 | 4bpp | `0x110087` |
| `0x11CFAC` | `$D1:CFAC` | BREATH_OF_FIRE_2 | 415 | 512 | 66048 | 4bpp |  |
| `0x11D14B` | `$D1:D14B` | BREATH_OF_FIRE_2 | 2084 | 2592 | 2592 | 4bpp | `0x110091` |
| `0x11D96F` | `$D1:D96F` | BREATH_OF_FIRE_2 | 722 | 800 | 66336 | 4bpp |  |
| `0x11DC41` | `$D1:DC41` | BREATH_OF_FIRE_2 | 374 | 384 | 65920 |  |  |
| `0x11DDB7` | `$D1:DDB7` | BREATH_OF_FIRE_2 | 2794 | 3392 | 68928 | 4bpp |  |
| `0x11E8A1` | `$D1:E8A1` | BREATH_OF_FIRE_2 | 372 | 512 | 512 | 4bpp | `0x1100A5` |
| `0x11EA15` | `$D1:EA15` | BREATH_OF_FIRE_2 | 2593 | 2912 | 68448 | 4bpp |  |
| `0x11F436` | `$D1:F436` | BREATH_OF_FIRE_2 | 1731 | 1920 | 67456 | 4bpp |  |
| `0x11FAF9` | `$D1:FAF9` | BREATH_OF_FIRE_2 | 8560 | 9728 | 75264 | 4bpp |  |
| `0x121C69` | `$D2:1C69` | BREATH_OF_FIRE_2 | 5086 | 6048 | 71584 | 4bpp | `0x1100B9` |
| `0x123047` | `$D2:3047` | BREATH_OF_FIRE_2 | 655 | 768 | 66304 | 4bpp | `0x1100BE` |
| `0x1232D6` | `$D2:32D6` | BREATH_OF_FIRE_2 | 1286 | 1536 | 67072 | 4bpp | `0x1100C3` |
| `0x1237DC` | `$D2:37DC` | BREATH_OF_FIRE_2 | 487 | 608 | 66144 | 4bpp | `0x1100C8` |
| `0x1239C3` | `$D2:39C3` | BREATH_OF_FIRE_2 | 876 | 1024 | 66560 | 4bpp | `0x1100CD` |
| `0x123D2F` | `$D2:3D2F` | BREATH_OF_FIRE_2 | 804 | 960 | 66496 | 4bpp | `0x1100D2` |
| `0x124053` | `$D2:4053` | BREATH_OF_FIRE_2 | 3105 | 3808 | 69344 | 4bpp | `0x1100D7` |
| `0x124C74` | `$D2:4C74` | BREATH_OF_FIRE_2 | 1123 | 1408 | 66944 | 4bpp | `0x1100DC` |
| `0x1250D7` | `$D2:50D7` | BREATH_OF_FIRE_2 | 457 | 512 | 512 | 4bpp |  |
| `0x1252A0` | `$D2:52A0` | BREATH_OF_FIRE_2 | 2803 | 3296 | 68832 | 4bpp | `0x1100E6` |
| `0x125D93` | `$D2:5D93` | BREATH_OF_FIRE_2 | 2018 | 2272 | 67808 | 4bpp | `0x1100EB` |
| `0x126575` | `$D2:6575` | BREATH_OF_FIRE_2 | 531 | 576 | 66112 | 4bpp | `0x1100F0` |
| `0x126DA8` | `$D2:6DA8` | BREATH_OF_FIRE_2 | 1058 | 1248 | 66784 | 4bpp | `0x1100FA` |
| `0x1271CA` | `$D2:71CA` | BREATH_OF_FIRE_2 | 1082 | 1344 | 1344 | 4bpp |  |
| `0x127604` | `$D2:7604` | BREATH_OF_FIRE_2 | 676 | 736 | 66272 | 4bpp | `0x110104` |
| `0x1278A8` | `$D2:78A8` | BREATH_OF_FIRE_2 | 849 | 1024 | 1024 | 4bpp |  |
| `0x127BF9` | `$D2:7BF9` | BREATH_OF_FIRE_2 | 116 | 160 | 65696 |  | `0x11010E` |
| `0x127C6D` | `$D2:7C6D` | BREATH_OF_FIRE_2 | 1252 | 1504 | 67040 | 4bpp | `0x110113` |
| `0x128151` | `$D2:8151` | BREATH_OF_FIRE_2 | 5153 | 5792 | 71328 | 4bpp |  |
| `0x129572` | `$D2:9572` | BREATH_OF_FIRE_2 | 641 | 928 | 66464 | 4bpp |  |
| `0x1297F3` | `$D2:97F3` | BREATH_OF_FIRE_2 | 590 | 832 | 66368 | 4bpp |  |
| `0x129A41` | `$D2:9A41` | BREATH_OF_FIRE_2 | 910 | 1024 | 66560 | 4bpp |  |
| `0x129DCF` | `$D2:9DCF` | BREATH_OF_FIRE_2 | 772 | 928 | 66464 | 4bpp |  |
| `0x12A0D3` | `$D2:A0D3` | BREATH_OF_FIRE_2 | 5084 | 6656 | 72192 | 4bpp |  |
| `0x12B4AF` | `$D2:B4AF` | BREATH_OF_FIRE_2 | 941 | 1024 | 66560 | 4bpp |  |
| `0x12B85C` | `$D2:B85C` | BREATH_OF_FIRE_2 | 3617 | 4512 | 70048 | 4bpp |  |
| `0x12C67D` | `$D2:C67D` | BREATH_OF_FIRE_2 | 2245 | 2560 | 68096 | 4bpp |  |
| `0x12CF42` | `$D2:CF42` | BREATH_OF_FIRE_2 | 1442 | 1536 | 67072 | 4bpp |  |
| `0x12D4E4` | `$D2:D4E4` | BREATH_OF_FIRE_2 | 1842 | 2048 | 67584 | 4bpp |  |
| `0x12DC96` | `$D2:DC96` | BREATH_OF_FIRE_2 | 247 | 256 | 65792 |  |  |
| `0x12E34D` | `$D2:E34D` | BREATH_OF_FIRE_2 | 3696 | 4352 | 69888 | 4bpp |  |
| `0x12F1BD` | `$D2:F1BD` | BREATH_OF_FIRE_2 | 6639 | 7168 | 72704 | 4bpp |  |
| `0x130BAC` | `$D3:0BAC` | BREATH_OF_FIRE_2 | 5809 | 6912 | 72448 | 4bpp | `0x110168` |
| `0x13225D` | `$D3:225D` | BREATH_OF_FIRE_2 | 3485 | 4160 | 69696 | 4bpp | `0x11016D` |
| `0x132FFA` | `$D3:2FFA` | BREATH_OF_FIRE_2 | 1108 | 1216 | 66752 | 4bpp | `0x110172` |
| `0x13344E` | `$D3:344E` | BREATH_OF_FIRE_2 | 10812 | 12256 | 77792 | 4bpp | `0x110177` |
| `0x135E8A` | `$D3:5E8A` | BREATH_OF_FIRE_2 | 9730 | 11776 | 11776 | 4bpp |  |
| `0x13848C` | `$D3:848C` | BREATH_OF_FIRE_2 | 1123 | 1504 | 1504 | 4bpp | `0x110181` |
| `0x1388EF` | `$D3:88EF` | BREATH_OF_FIRE_2 | 4051 | 4064 | 69600 | 4bpp |  |
| `0x1398C2` | `$D3:98C2` | BREATH_OF_FIRE_2 | 1858 | 1920 | 1920 | 4bpp | `0x11018B` |
| `0x13A004` | `$D3:A004` | BREATH_OF_FIRE_2 | 1929 | 2048 | 67584 | 4bpp |  |
| `0x13AF8D` | `$D3:AF8D` | BREATH_OF_FIRE_2 | 3372 | 3712 | 69248 | 4bpp |  |
| `0x13BCB9` | `$D3:BCB9` | BREATH_OF_FIRE_2 | 2669 | 2912 | 68448 | 4bpp |  |
| `0x13C726` | `$D3:C726` | BREATH_OF_FIRE_2 | 3277 | 3968 | 69504 | 4bpp |  |
| `0x13D3F3` | `$D3:D3F3` | BREATH_OF_FIRE_2 | 888 | 1024 | 66560 | 4bpp |  |
| `0x13D76B` | `$D3:D76B` | BREATH_OF_FIRE_2 | 1701 | 1920 | 67456 | 4bpp |  |
| `0x13DE10` | `$D3:DE10` | BREATH_OF_FIRE_2 | 623 | 736 | 66272 | 4bpp |  |
| `0x13E07F` | `$D3:E07F` | BREATH_OF_FIRE_2 | 1588 | 1696 | 67232 | 4bpp |  |
| `0x13E6B3` | `$D3:E6B3` | BREATH_OF_FIRE_2 | 4028 | 4288 | 69824 | 4bpp |  |
| `0x13F66F` | `$D3:F66F` | BREATH_OF_FIRE_2 | 713 | 832 | 66368 | 4bpp |  |
| `0x13F938` | `$D3:F938` | BREATH_OF_FIRE_2 | 1714 | 1824 | 67360 | 4bpp |  |
| `0x14026A` | `$D4:026A` | BREATH_OF_FIRE_2 | 3512 | 4064 | 69600 | 4bpp | `0x1101D1` |
| `0x141022` | `$D4:1022` | BREATH_OF_FIRE_2 | 1750 | 2208 | 67744 | 4bpp | `0x1101D6` |
| `0x1416F8` | `$D4:16F8` | BREATH_OF_FIRE_2 | 2191 | 2592 | 68128 | 4bpp | `0x1101DB` |
| `0x141F87` | `$D4:1F87` | BREATH_OF_FIRE_2 | 929 | 1216 | 66752 | 4bpp | `0x1101E0` |
| `0x142328` | `$D4:2328` | BREATH_OF_FIRE_2 | 1571 | 1888 | 67424 | 4bpp | `0x1101E5` |
| `0x14294B` | `$D4:294B` | BREATH_OF_FIRE_2 | 348 | 416 | 65952 |  | `0x1101EA` |
| `0x142AA7` | `$D4:2AA7` | BREATH_OF_FIRE_2 | 4155 | 5088 | 70624 | 4bpp | `0x1101EF` |
| `0x143AE2` | `$D4:3AE2` | BREATH_OF_FIRE_2 | 2163 | 2592 | 68128 | 4bpp | `0x1101F4` |
| `0x144355` | `$D4:4355` | BREATH_OF_FIRE_2 | 2786 | 3424 | 68960 | 4bpp | `0x1101F9` |
| `0x144E37` | `$D4:4E37` | BREATH_OF_FIRE_2 | 3593 | 3936 | 69472 | 4bpp | `0x1101FE` |
| `0x145C40` | `$D4:5C40` | BREATH_OF_FIRE_2 | 948 | 1216 | 1216 | 4bpp |  |
| `0x145FF4` | `$D4:5FF4` | BREATH_OF_FIRE_2 | 2106 | 2304 | 67840 | 4bpp | `0x110208` |
| `0x14682E` | `$D4:682E` | BREATH_OF_FIRE_2 | 5508 | 5952 | 71488 | 4bpp | `0x11020D` |
| `0x147DB2` | `$D4:7DB2` | BREATH_OF_FIRE_2 | 3412 | 4000 | 69536 | 4bpp | `0x110212` |
| `0x148B06` | `$D4:8B06` | BREATH_OF_FIRE_2 | 3428 | 3904 | 69440 | 4bpp |  |
| `0x14986A` | `$D4:986A` | BREATH_OF_FIRE_2 | 1076 | 1344 | 1344 |  | `0x11021C` |
| `0x149C9E` | `$D4:9C9E` | BREATH_OF_FIRE_2 | 1311 | 1536 | 67072 | 4bpp |  |
| `0x14A1BD` | `$D4:A1BD` | BREATH_OF_FIRE_2 | 1252 | 1600 | 67136 | 4bpp |  |
| `0x14A6A1` | `$D4:A6A1` | BREATH_OF_FIRE_2 | 1993 | 2112 | 67648 | 4bpp |  |
| `0x14AE6A` | `$D4:AE6A` | BREATH_OF_FIRE_2 | 688 | 832 | 66368 | 4bpp |  |
| `0x14B11A` | `$D4:B11A` | BREATH_OF_FIRE_2 | 734 | 896 | 66432 | 4bpp |  |
| `0x14B3F8` | `$D4:B3F8` | BREATH_OF_FIRE_2 | 2169 | 2176 | 67712 | 4bpp |  |
| `0x14BC71` | `$D4:BC71` | BREATH_OF_FIRE_2 | 1049 | 1216 | 66752 | 4bpp |  |
| `0x14C08A` | `$D4:C08A` | BREATH_OF_FIRE_2 | 355 | 512 | 512 | 4bpp |  |
| `0x14C1ED` | `$D4:C1ED` | BREATH_OF_FIRE_2 | 1695 | 2016 | 67552 | 4bpp |  |
| `0x14C88C` | `$D4:C88C` | BREATH_OF_FIRE_2 | 365 | 448 | 448 |  |  |
| `0x14C9F9` | `$D4:C9F9` | BREATH_OF_FIRE_2 | 3220 | 3584 | 69120 | 4bpp |  |
| `0x14D68D` | `$D4:D68D` | BREATH_OF_FIRE_2 | 766 | 1024 | 1024 | 4bpp |  |
| `0x14D98B` | `$D4:D98B` | BREATH_OF_FIRE_2 | 969 | 1120 | 66656 | 4bpp |  |
| `0x14DD54` | `$D4:DD54` | BREATH_OF_FIRE_2 | 781 | 960 | 66496 | 4bpp |  |
| `0x14E061` | `$D4:E061` | BREATH_OF_FIRE_2 | 2616 | 2912 | 68448 | 4bpp |  |
| `0x14EA99` | `$D4:EA99` | BREATH_OF_FIRE_2 | 2262 | 2784 | 68320 | 4bpp |  |
| `0x14F36F` | `$D4:F36F` | BREATH_OF_FIRE_2 | 5699 | 6528 | 72064 | 4bpp |  |
| `0x1509B2` | `$D5:09B2` | BREATH_OF_FIRE_2 | 2468 | 2976 | 68512 | 4bpp | `0x110276` |
| `0x151356` | `$D5:1356` | BREATH_OF_FIRE_2 | 3065 | 3456 | 68992 | 4bpp | `0x11027B` |
| `0x151F4F` | `$D5:1F4F` | BREATH_OF_FIRE_2 | 7800 | 8192 | 73728 | 4bpp | `0x110280` |
| `0x153DC7` | `$D5:3DC7` | BREATH_OF_FIRE_2 | 3318 | 4096 | 69632 | 4bpp | `0x110285` |
| `0x154ABD` | `$D5:4ABD` | BREATH_OF_FIRE_2 | 750 | 960 | 66496 | 4bpp | `0x11028A` |
| `0x154F6B` | `$D5:4F6B` | BREATH_OF_FIRE_2 | 1480 | 1856 | 1856 | 4bpp |  |
| `0x155533` | `$D5:5533` | BREATH_OF_FIRE_2 | 1193 | 1312 | 66848 | 4bpp | `0x110299` |
| `0x1559DC` | `$D5:59DC` | BREATH_OF_FIRE_2 | 2935 | 3584 | 69120 | 4bpp | `0x11029E` |
| `0x156553` | `$D5:6553` | BREATH_OF_FIRE_2 | 754 | 1024 | 66560 | 4bpp | `0x1102A3` |
| `0x156845` | `$D5:6845` | BREATH_OF_FIRE_2 | 443 | 512 | 66048 | 4bpp | `0x1102A8` |
| `0x156A00` | `$D5:6A00` | BREATH_OF_FIRE_2 | 454 | 512 | 66048 | 4bpp | `0x1102AD` |
| `0x156BC6` | `$D5:6BC6` | BREATH_OF_FIRE_2 | 384 | 512 | 66048 | 4bpp | `0x1102B2` |
| `0x156D46` | `$D5:6D46` | BREATH_OF_FIRE_2 | 842 | 960 | 66496 | 4bpp | `0x1102B7` |
| `0x157090` | `$D5:7090` | BREATH_OF_FIRE_2 | 1562 | 2048 | 67584 | 4bpp | `0x1102BC` |
| `0x1576AA` | `$D5:76AA` | BREATH_OF_FIRE_2 | 1723 | 1952 | 67488 | 4bpp | `0x1102C1` |
| `0x157D65` | `$D5:7D65` | BREATH_OF_FIRE_2 | 790 | 992 | 66528 | 4bpp | `0x1102C6` |
| `0x15807B` | `$D5:807B` | BREATH_OF_FIRE_2 | 221 | 288 | 288 |  | `0x1102CB` |
| `0x158158` | `$D5:8158` | BREATH_OF_FIRE_2 | 490 | 512 | 66048 | 4bpp |  |
| `0x158342` | `$D5:8342` | BREATH_OF_FIRE_2 | 1635 | 2016 | 67552 | 4bpp |  |
| `0x1589A5` | `$D5:89A5` | BREATH_OF_FIRE_2 | 642 | 832 | 832 | 4bpp | `0x1102DA` |
| `0x158C27` | `$D5:8C27` | BREATH_OF_FIRE_2 | 742 | 864 | 66400 | 4bpp |  |
| `0x158F0D` | `$D5:8F0D` | BREATH_OF_FIRE_2 | 3333 | 4096 | 69632 | 4bpp |  |
| `0x159C12` | `$D5:9C12` | BREATH_OF_FIRE_2 | 2332 | 3072 | 68608 | 4bpp |  |
| `0x15A52E` | `$D5:A52E` | BREATH_OF_FIRE_2 | 725 | 1024 | 66560 | 4bpp |  |
| `0x15A803` | `$D5:A803` | BREATH_OF_FIRE_2 | 572 | 736 | 66272 | 4bpp |  |
| `0x15AA3F` | `$D5:AA3F` | BREATH_OF_FIRE_2 | 411 | 448 | 65984 |  |  |
| `0x15ABDA` | `$D5:ABDA` | BREATH_OF_FIRE_2 | 411 | 512 | 66048 | 4bpp |  |
| `0x15AD75` | `$D5:AD75` | BREATH_OF_FIRE_2 | 337 | 512 | 66048 | 4bpp |  |
| `0x15AEC6` | `$D5:AEC6` | BREATH_OF_FIRE_2 | 745 | 1024 | 66560 | 4bpp |  |
| `0x15B1AF` | `$D5:B1AF` | BREATH_OF_FIRE_2 | 387 | 512 | 512 | 4bpp |  |
| `0x15B332` | `$D5:B332` | BREATH_OF_FIRE_2 | 601 | 864 | 66400 | 4bpp |  |
| `0x15B58B` | `$D5:B58B` | BREATH_OF_FIRE_2 | 583 | 704 | 66240 | 4bpp |  |
| `0x15B7D2` | `$D5:B7D2` | BREATH_OF_FIRE_2 | 3469 | 4096 | 69632 | 4bpp |  |
| `0x15C55F` | `$D5:C55F` | BREATH_OF_FIRE_2 | 331 | 512 | 512 | 4bpp |  |
| `0x15C6AA` | `$D5:C6AA` | BREATH_OF_FIRE_2 | 851 | 1024 | 66560 | 4bpp |  |
| `0x15C9FD` | `$D5:C9FD` | BREATH_OF_FIRE_2 | 2187 | 3072 | 3072 | 4bpp |  |
| `0x15D288` | `$D5:D288` | BREATH_OF_FIRE_2 | 419 | 512 | 66048 | 4bpp |  |
| `0x15D42B` | `$D5:D42B` | BREATH_OF_FIRE_2 | 793 | 1024 | 66560 | 4bpp |  |
| `0x15D744` | `$D5:D744` | BREATH_OF_FIRE_2 | 1589 | 2048 | 67584 | 4bpp |  |
| `0x15DD79` | `$D5:DD79` | BREATH_OF_FIRE_2 | 425 | 512 | 66048 | 4bpp |  |
| `0x15DF22` | `$D5:DF22` | BREATH_OF_FIRE_2 | 434 | 512 | 66048 | 4bpp |  |
| `0x15E0D4` | `$D5:E0D4` | BREATH_OF_FIRE_2 | 3457 | 4096 | 69632 | 4bpp |  |
| `0x15EE55` | `$D5:EE55` | BREATH_OF_FIRE_2 | 354 | 480 | 480 |  | `0x11034D` |
| `0x15EFB7` | `$D5:EFB7` | BREATH_OF_FIRE_2 | 109 | 128 | 128 |  | `0x110352` |
| `0x15F024` | `$D5:F024` | BREATH_OF_FIRE_2 | 792 | 960 | 66496 | 4bpp |  |
| `0x15F33C` | `$D5:F33C` | BREATH_OF_FIRE_2 | 4001 | 4608 | 70144 | 4bpp |  |
| `0x1602DD` | `$D6:02DD` | BREATH_OF_FIRE_2 | 810 | 1024 | 66560 | 4bpp | `0x110361` |
| `0x160607` | `$D6:0607` | BREATH_OF_FIRE_2 | 1862 | 2048 | 67584 | 4bpp | `0x110366` |
| `0x160D4D` | `$D6:0D4D` | BREATH_OF_FIRE_2 | 316 | 512 | 66048 | 4bpp | `0x11036B` |
| `0x160E89` | `$D6:0E89` | BREATH_OF_FIRE_2 | 828 | 1024 | 66560 | 4bpp | `0x110370` |
| `0x1611C5` | `$D6:11C5` | BREATH_OF_FIRE_2 | 351 | 512 | 512 | 4bpp |  |
| `0x161324` | `$D6:1324` | BREATH_OF_FIRE_2 | 1138 | 1536 | 67072 | 4bpp | `0x11037A` |
| `0x161796` | `$D6:1796` | BREATH_OF_FIRE_2 | 1110 | 1536 | 67072 | 4bpp | `0x11037F` |
| `0x161BEC` | `$D6:1BEC` | BREATH_OF_FIRE_2 | 748 | 1024 | 66560 | 4bpp | `0x110384` |
| `0x161ED8` | `$D6:1ED8` | BREATH_OF_FIRE_2 | 470 | 512 | 66048 | 4bpp | `0x110389` |
| `0x1620AE` | `$D6:20AE` | BREATH_OF_FIRE_2 | 3026 | 4096 | 69632 | 4bpp | `0x11038E` |
| `0x162C80` | `$D6:2C80` | BREATH_OF_FIRE_2 | 734 | 1024 | 1024 | 4bpp |  |
| `0x162F5E` | `$D6:2F5E` | BREATH_OF_FIRE_2 | 792 | 1024 | 66560 | 4bpp | `0x110398` |
| `0x163276` | `$D6:3276` | BREATH_OF_FIRE_2 | 3369 | 4096 | 69632 | 4bpp | `0x11039D` |
| `0x163F9F` | `$D6:3F9F` | BREATH_OF_FIRE_2 | 807 | 1024 | 66560 | 4bpp | `0x1103A2` |
| `0x1642C6` | `$D6:42C6` | BREATH_OF_FIRE_2 | 1061 | 1536 | 1536 | 4bpp |  |
| `0x1646EB` | `$D6:46EB` | BREATH_OF_FIRE_2 | 362 | 512 | 512 | 4bpp |  |
| `0x164855` | `$D6:4855` | BREATH_OF_FIRE_2 | 1641 | 2048 | 67584 | 4bpp | `0x1103B1` |
| `0x164EBE` | `$D6:4EBE` | BREATH_OF_FIRE_2 | 846 | 1024 | 66560 | 4bpp | `0x1103B6` |
| `0x16520C` | `$D6:520C` | BREATH_OF_FIRE_2 | 407 | 512 | 66048 | 4bpp | `0x1103BB` |
| `0x1653A3` | `$D6:53A3` | BREATH_OF_FIRE_2 | 353 | 512 | 66048 |  | `0x1103C0` |
| `0x165504` | `$D6:5504` | BREATH_OF_FIRE_2 | 701 | 1024 | 66560 | 4bpp | `0x1103C5` |
| `0x1657C1` | `$D6:57C1` | BREATH_OF_FIRE_2 | 6819 | 8192 | 73728 | 4bpp | `0x1103CA` |
| `0x167264` | `$D6:7264` | BREATH_OF_FIRE_2 | 1367 | 2048 | 67584 | 4bpp | `0x1103CF` |
| `0x1677BB` | `$D6:77BB` | BREATH_OF_FIRE_2 | 817 | 1024 | 66560 | 4bpp | `0x1103D4` |
| `0x167AEC` | `$D6:7AEC` | BREATH_OF_FIRE_2 | 225 | 288 | 288 |  |  |
| `0x167BCD` | `$D6:7BCD` | BREATH_OF_FIRE_2 | 1336 | 1504 | 67040 | 4bpp | `0x1103DE` |
| `0x168105` | `$D6:8105` | BREATH_OF_FIRE_2 | 352 | 512 | 512 | 4bpp | `0x1103E3` |
| `0x168265` | `$D6:8265` | BREATH_OF_FIRE_2 | 1795 | 2016 | 67552 | 4bpp |  |
| `0x168968` | `$D6:8968` | BREATH_OF_FIRE_2 | 754 | 992 | 66528 | 4bpp |  |
| `0x168C5A` | `$D6:8C5A` | BREATH_OF_FIRE_2 | 228 | 288 | 288 |  | `0x1103F2` |
| `0x168D3E` | `$D6:8D3E` | BREATH_OF_FIRE_2 | 377 | 480 | 66016 |  |  |
| `0x168EB7` | `$D6:8EB7` | BREATH_OF_FIRE_2 | 890 | 1024 | 66560 | 4bpp |  |
| `0x169231` | `$D6:9231` | BREATH_OF_FIRE_2 | 3565 | 4096 | 69632 | 4bpp |  |
| `0x16A01E` | `$D6:A01E` | BREATH_OF_FIRE_2 | 3628 | 4096 | 69632 | 4bpp |  |
| `0x16AE4A` | `$D6:AE4A` | BREATH_OF_FIRE_2 | 378 | 416 | 65952 |  |  |
| `0x16AFC4` | `$D6:AFC4` | BREATH_OF_FIRE_2 | 816 | 928 | 66464 | 4bpp |  |
| `0x16B2F4` | `$D6:B2F4` | BREATH_OF_FIRE_2 | 331 | 480 | 66016 |  |  |
| `0x16B43F` | `$D6:B43F` | BREATH_OF_FIRE_2 | 552 | 832 | 66368 | 4bpp |  |
| `0x16B667` | `$D6:B667` | BREATH_OF_FIRE_2 | 2622 | 2976 | 68512 | 4bpp |  |
| `0x16C0A5` | `$D6:C0A5` | BREATH_OF_FIRE_2 | 1425 | 1536 | 67072 | 4bpp |  |
| `0x16C636` | `$D6:C636` | BREATH_OF_FIRE_2 | 344 | 448 | 65984 |  |  |
| `0x16C78E` | `$D6:C78E` | BREATH_OF_FIRE_2 | 1352 | 1504 | 67040 | 4bpp |  |
| `0x16CCD6` | `$D6:CCD6` | BREATH_OF_FIRE_2 | 413 | 448 | 448 |  |  |
| `0x16CE73` | `$D6:CE73` | BREATH_OF_FIRE_2 | 1670 | 2016 | 67552 | 4bpp |  |
| `0x16D4F9` | `$D6:D4F9` | BREATH_OF_FIRE_2 | 702 | 1024 | 66560 | 4bpp |  |
| `0x16D7B7` | `$D6:D7B7` | BREATH_OF_FIRE_2 | 660 | 768 | 66304 | 4bpp |  |
| `0x16DA4B` | `$D6:DA4B` | BREATH_OF_FIRE_2 | 408 | 448 | 448 |  |  |
| `0x16DBE3` | `$D6:DBE3` | BREATH_OF_FIRE_2 | 433 | 512 | 512 | 4bpp |  |
| `0x16DD94` | `$D6:DD94` | BREATH_OF_FIRE_2 | 369 | 512 | 512 | 4bpp |  |
| `0x16DF05` | `$D6:DF05` | BREATH_OF_FIRE_2 | 295 | 384 | 65920 |  |  |
| `0x16E02C` | `$D6:E02C` | BREATH_OF_FIRE_2 | 1411 | 1504 | 67040 | 4bpp |  |
| `0x16E5AF` | `$D6:E5AF` | BREATH_OF_FIRE_2 | 162 | 224 | 224 |  |  |
| `0x16E651` | `$D6:E651` | BREATH_OF_FIRE_2 | 213 | 224 | 65760 |  |  |
| `0x16E726` | `$D6:E726` | BREATH_OF_FIRE_2 | 1705 | 2112 | 67648 | 4bpp |  |
| `0x16EDCF` | `$D6:EDCF` | BREATH_OF_FIRE_2 | 304 | 384 | 65920 |  |  |
| `0x16EEFF` | `$D6:EEFF` | BREATH_OF_FIRE_2 | 182 | 224 | 65760 |  |  |
| `0x16EFB5` | `$D6:EFB5` | BREATH_OF_FIRE_2 | 3223 | 3616 | 69152 | 4bpp |  |
| `0x16FC4C` | `$D6:FC4C` | BREATH_OF_FIRE_2 | 249 | 320 | 65856 |  |  |
| `0x16FD45` | `$D6:FD45` | BREATH_OF_FIRE_2 | 762 | 864 | 66400 | 4bpp |  |
| `0x17003F` | `$D7:003F` | BREATH_OF_FIRE_2 | 1324 | 1568 | 67104 | 4bpp | `0x110488` |
| `0x17056B` | `$D7:056B` | BREATH_OF_FIRE_2 | 662 | 736 | 66272 | 4bpp | `0x11048D` |
| `0x170801` | `$D7:0801` | BREATH_OF_FIRE_2 | 1363 | 1536 | 67072 | 4bpp | `0x110492` |
| `0x170D54` | `$D7:0D54` | BREATH_OF_FIRE_2 | 126 | 192 | 192 |  |  |
| `0x170DD2` | `$D7:0DD2` | BREATH_OF_FIRE_2 | 434 | 512 | 66048 | 4bpp | `0x11049C` |
| `0x170F84` | `$D7:0F84` | BREATH_OF_FIRE_2 | 2508 | 2944 | 68480 | 4bpp | `0x1104A1` |
| `0x171950` | `$D7:1950` | BREATH_OF_FIRE_2 | 1338 | 1632 | 67168 | 4bpp | `0x1104A6` |
| `0x171E8A` | `$D7:1E8A` | BREATH_OF_FIRE_2 | 1232 | 1504 | 67040 | 4bpp | `0x1104AB` |
| `0x17235A` | `$D7:235A` | BREATH_OF_FIRE_2 | 1245 | 1504 | 67040 | 4bpp | `0x1104B0` |
| `0x172837` | `$D7:2837` | BREATH_OF_FIRE_2 | 1301 | 1568 | 67104 | 4bpp | `0x1104B5` |
| `0x172D4C` | `$D7:2D4C` | BREATH_OF_FIRE_2 | 1069 | 1248 | 66784 | 4bpp | `0x1104BA` |
| `0x185AC0` | `$D8:5AC0` | BREATH_OF_FIRE_2 | 964 | 1152 | 66688 | 4bpp |  |
| `0x185E84` | `$D8:5E84` | BREATH_OF_FIRE_2 | 785 | 992 | 66528 | 4bpp |  |
| `0x1D0880` | `$DD:0880` | BREATH_OF_FIRE_2 | 13 | 32 | 32 |  |  |
| `0x1D088D` | `$DD:088D` | BREATH_OF_FIRE_2 | 820 | 960 | 66496 | 4bpp | `0x1C7814` |
| `0x1D0BC1` | `$DD:0BC1` | BREATH_OF_FIRE_2 | 904 | 1312 | 1312 | 4bpp |  |
| `0x1D0F49` | `$DD:0F49` | BREATH_OF_FIRE_2 | 1403 | 1472 | 67008 | 4bpp | `0x1C781E` |
| `0x1D14C4` | `$DD:14C4` | BREATH_OF_FIRE_2 | 411 | 512 | 66048 | 4bpp | `0x1C7823` |
| `0x1D165F` | `$DD:165F` | BREATH_OF_FIRE_2 | 634 | 1184 | 66720 | 4bpp | `0x1C7828` |
| `0x1D18D9` | `$DD:18D9` | BREATH_OF_FIRE_2 | 63 | 128 | 65664 |  | `0x1C782D` |
| `0x1D1918` | `$DD:1918` | BREATH_OF_FIRE_2 | 3358 | 4160 | 4160 | 4bpp |  |
| `0x1D2636` | `$DD:2636` | BREATH_OF_FIRE_2 | 617 | 736 | 736 | 4bpp |  |
| `0x1D289F` | `$DD:289F` | BREATH_OF_FIRE_2 | 2141 | 2560 | 68096 | 4bpp | `0x1C783C` |
| `0x1D30FC` | `$DD:30FC` | BREATH_OF_FIRE_2 | 701 | 1120 | 66656 | 4bpp | `0x1C7841` |
| `0x1D33B9` | `$DD:33B9` | BREATH_OF_FIRE_2 | 141 | 192 | 192 |  |  |
| `0x1D3446` | `$DD:3446` | BREATH_OF_FIRE_2 | 1868 | 1984 | 67520 | 4bpp | `0x1C784B` |
| `0x1D3B92` | `$DD:3B92` | BREATH_OF_FIRE_2 | 4416 | 5120 | 5120 | 4bpp |  |
| `0x1D4CD2` | `$DD:4CD2` | BREATH_OF_FIRE_2 | 1059 | 1440 | 1440 | 4bpp |  |
| `0x1D50F5` | `$DD:50F5` | BREATH_OF_FIRE_2 | 481 | 512 | 512 | 4bpp |  |
| `0x1D52D6` | `$DD:52D6` | BREATH_OF_FIRE_2 | 342 | 736 | 736 | 4bpp |  |
| `0x1D542C` | `$DD:542C` | BREATH_OF_FIRE_2 | 156 | 256 | 256 |  |  |
| `0x1D54C8` | `$DD:54C8` | BREATH_OF_FIRE_2 | 999 | 1152 | 66688 | 4bpp |  |
| `0x1D58AF` | `$DD:58AF` | BREATH_OF_FIRE_2 | 454 | 544 | 544 | 4bpp |  |
| `0x1D5A75` | `$DD:5A75` | BREATH_OF_FIRE_2 | 847 | 1088 | 1088 | 4bpp |  |
| `0x1D5DC4` | `$DD:5DC4` | BREATH_OF_FIRE_2 | 123 | 160 | 160 |  |  |
| `0x1D5E3F` | `$DD:5E3F` | BREATH_OF_FIRE_2 | 408 | 512 | 512 | 4bpp |  |
| `0x1D5FD7` | `$DD:5FD7` | BREATH_OF_FIRE_2 | 982 | 1184 | 66720 | 4bpp | `0x1C7882` |
| `0x1D63AD` | `$DD:63AD` | BREATH_OF_FIRE_2 | 29 | 32 | 32 |  |  |
| `0x1D63CA` | `$DD:63CA` | BREATH_OF_FIRE_2 | 39 | 64 | 65600 |  | `0x1C788C` |
| `0x1D63F1` | `$DD:63F1` | BREATH_OF_FIRE_2 | 94 | 96 | 65632 |  | `0x1C7891` |
| `0x1D644F` | `$DD:644F` | BREATH_OF_FIRE_2 | 703 | 896 | 896 | 4bpp |  |
| `0x1D670E` | `$DD:670E` | BREATH_OF_FIRE_2 | 697 | 992 | 992 | 4bpp |  |
| `0x1D69C7` | `$DD:69C7` | BREATH_OF_FIRE_2 | 180 | 256 | 65792 |  | `0x1C78A0` |
| `0x1D6A7B` | `$DD:6A7B` | BREATH_OF_FIRE_2 | 173 | 256 | 256 |  |  |
| `0x1D6B28` | `$DD:6B28` | BREATH_OF_FIRE_2 | 125 | 128 | 65664 |  | `0x1C78AA` |
| `0x1D6BA5` | `$DD:6BA5` | BREATH_OF_FIRE_2 | 247 | 288 | 288 |  |  |
| `0x1D6C9C` | `$DD:6C9C` | BREATH_OF_FIRE_2 | 189 | 192 | 65728 |  | `0x1C78B4` |
| `0x1D6D59` | `$DD:6D59` | BREATH_OF_FIRE_2 | 290 | 320 | 65856 |  | `0x1C78B9` |
| `0x1D6E7B` | `$DD:6E7B` | BREATH_OF_FIRE_2 | 269 | 384 | 65920 |  | `0x1C78BE` |
| `0x1D6F88` | `$DD:6F88` | BREATH_OF_FIRE_2 | 547 | 896 | 66432 | 4bpp | `0x1C78C3` |
| `0x1D71AB` | `$DD:71AB` | BREATH_OF_FIRE_2 | 1010 | 1344 | 1344 | 4bpp |  |
| `0x1D759D` | `$DD:759D` | BREATH_OF_FIRE_2 | 202 | 224 | 65760 |  | `0x1C78CD` |
| `0x1D7667` | `$DD:7667` | BREATH_OF_FIRE_2 | 53 | 64 | 64 |  |  |
| `0x1D769C` | `$DD:769C` | BREATH_OF_FIRE_2 | 520 | 576 | 66112 | 4bpp | `0x1C78D7` |
| `0x1D78A4` | `$DD:78A4` | BREATH_OF_FIRE_2 | 989 | 1024 | 66560 | 4bpp | `0x1C78DC` |
| `0x1D7C81` | `$DD:7C81` | BREATH_OF_FIRE_2 | 15 | 32 | 32 |  |  |
| `0x1D7C90` | `$DD:7C90` | BREATH_OF_FIRE_2 | 870 | 992 | 66528 | 4bpp | `0x1C78E6` |
| `0x1D7FF6` | `$DD:7FF6` | BREATH_OF_FIRE_2 | 244 | 256 | 65792 |  | `0x1C78EB` |
| `0x1D80EA` | `$DD:80EA` | BREATH_OF_FIRE_2 | 311 | 384 | 384 |  | `0x1C78F0` |
| `0x1D83A1` | `$DD:83A1` | BREATH_OF_FIRE_2 | 173 | 288 | 288 |  | `0x1C78FA` |
| `0x1D844E` | `$DD:844E` | BREATH_OF_FIRE_2 | 2035 | 2368 | 2368 | 4bpp | `0x1C78FF` |
| `0x1D8C41` | `$DD:8C41` | BREATH_OF_FIRE_2 | 53 | 64 | 64 |  | `0x1C7904` |
| `0x1D8C76` | `$DD:8C76` | BREATH_OF_FIRE_2 | 310 | 352 | 65888 |  |  |
| `0x1D8DAC` | `$DD:8DAC` | BREATH_OF_FIRE_2 | 382 | 416 | 65952 |  |  |
| `0x1D8F2A` | `$DD:8F2A` | BREATH_OF_FIRE_2 | 6 | 32 | 32 |  | `0x1C7913` |
| `0x1D8F30` | `$DD:8F30` | BREATH_OF_FIRE_2 | 1815 | 2144 | 2144 | 4bpp | `0x1C7918` |
| `0x1D9647` | `$DD:9647` | BREATH_OF_FIRE_2 | 1467 | 1792 | 67328 | 4bpp |  |
| `0x1D9C02` | `$DD:9C02` | BREATH_OF_FIRE_2 | 1291 | 1536 | 1536 | 4bpp | `0x1C7922` |
| `0x1DA10D` | `$DD:A10D` | BREATH_OF_FIRE_2 | 3185 | 3776 | 69312 | 4bpp |  |
| `0x1DAD7E` | `$DD:AD7E` | BREATH_OF_FIRE_2 | 9213 | 9216 | 74752 | 4bpp |  |
| `0x1DD17B` | `$DD:D17B` | BREATH_OF_FIRE_2 | 821 | 832 | 66368 | 4bpp |  |
| `0x1DD5B0` | `$DD:D5B0` | BREATH_OF_FIRE_2 | 641 | 800 | 66336 | 4bpp |  |
| `0x1DD831` | `$DD:D831` | BREATH_OF_FIRE_2 | 755 | 928 | 66464 | 4bpp |  |
| `0x1DDB24` | `$DD:DB24` | BREATH_OF_FIRE_2 | 725 | 1024 | 66560 | 4bpp |  |
| `0x1DDDF9` | `$DD:DDF9` | BREATH_OF_FIRE_2 | 806 | 896 | 896 | 4bpp |  |
| `0x1DE11F` | `$DD:E11F` | BREATH_OF_FIRE_2 | 597 | 640 | 640 | 4bpp |  |
| `0x1DE374` | `$DD:E374` | BREATH_OF_FIRE_2 | 357 | 512 | 66048 | 4bpp |  |
| `0x1DE4D9` | `$DD:E4D9` | BREATH_OF_FIRE_2 | 232 | 288 | 288 |  |  |
| `0x1DE5C1` | `$DD:E5C1` | BREATH_OF_FIRE_2 | 239 | 256 | 65792 |  |  |
| `0x1DE6B0` | `$DD:E6B0` | BREATH_OF_FIRE_2 | 56 | 64 | 64 |  |  |
| `0x1DE6E8` | `$DD:E6E8` | BREATH_OF_FIRE_2 | 865 | 928 | 66464 | 4bpp |  |
| `0x1DEA49` | `$DD:EA49` | BREATH_OF_FIRE_2 | 861 | 992 | 66528 | 4bpp |  |
| `0x1DEDA6` | `$DD:EDA6` | BREATH_OF_FIRE_2 | 208 | 256 | 65792 |  |  |
| `0x1DEE76` | `$DD:EE76` | BREATH_OF_FIRE_2 | 2039 | 2528 | 68064 | 4bpp |  |
| `0x1DFA6D` | `$DD:FA6D` | BREATH_OF_FIRE_2 | 369 | 384 | 65920 |  |  |
| `0x1DFBDE` | `$DD:FBDE` | BREATH_OF_FIRE_2 | 392 | 544 | 66080 | 4bpp |  |
| `0x1DFD66` | `$DD:FD66` | BREATH_OF_FIRE_2 | 260 | 288 | 65824 |  |  |
| `0x1DFE6A` | `$DD:FE6A` | BREATH_OF_FIRE_2 | 224 | 256 | 65792 |  |  |
| `0x1DFF4A` | `$DD:FF4A` | BREATH_OF_FIRE_2 | 147 | 224 | 224 |  | `0x1C7995` |
| `0x1DFFDD` | `$DD:FFDD` | BREATH_OF_FIRE_2 | 148 | 192 | 65728 |  |  |
| `0x1E0071` | `$DE:0071` | BREATH_OF_FIRE_2 | 3146 | 3552 | 69088 | 4bpp | `0x1C799F` |
| `0x1E0CBB` | `$DE:0CBB` | BREATH_OF_FIRE_2 | 3926 | 4800 | 70336 | 4bpp | `0x1C79A4` |
| `0x1E1C11` | `$DE:1C11` | BREATH_OF_FIRE_2 | 1518 | 1760 | 67296 | 4bpp | `0x1C79A9` |
| `0x1E21FF` | `$DE:21FF` | BREATH_OF_FIRE_2 | 1159 | 1312 | 66848 | 4bpp | `0x1C79AE` |
| `0x1E2686` | `$DE:2686` | BREATH_OF_FIRE_2 | 1202 | 1312 | 66848 | 4bpp | `0x1C79B3` |
| `0x1E2E38` | `$DE:2E38` | BREATH_OF_FIRE_2 | 263 | 320 | 320 |  |  |
| `0x1E2F3F` | `$DE:2F3F` | BREATH_OF_FIRE_2 | 590 | 768 | 768 | 4bpp |  |
| `0x1E318D` | `$DE:318D` | BREATH_OF_FIRE_2 | 182 | 256 | 65792 |  | `0x1C79C7` |
| `0x1E3243` | `$DE:3243` | BREATH_OF_FIRE_2 | 2154 | 2560 | 68096 | 4bpp | `0x1C79CC` |
| `0x1E3AAD` | `$DE:3AAD` | BREATH_OF_FIRE_2 | 1220 | 1280 | 66816 | 4bpp | `0x1C79D1` |
| `0x1E3F71` | `$DE:3F71` | BREATH_OF_FIRE_2 | 114 | 128 | 65664 |  | `0x1C79D6` |
| `0x1E3FE3` | `$DE:3FE3` | BREATH_OF_FIRE_2 | 1312 | 1536 | 67072 | 4bpp | `0x1C79DB` |
| `0x1E4503` | `$DE:4503` | BREATH_OF_FIRE_2 | 847 | 992 | 66528 | 4bpp | `0x1C79E0` |
| `0x1E4852` | `$DE:4852` | BREATH_OF_FIRE_2 | 2629 | 3040 | 68576 | 4bpp | `0x1C79E5` |
| `0x1E5297` | `$DE:5297` | BREATH_OF_FIRE_2 | 558 | 768 | 66304 | 4bpp | `0x1C79EA` |
| `0x1E54C5` | `$DE:54C5` | BREATH_OF_FIRE_2 | 707 | 896 | 896 | 4bpp |  |
| `0x1E5788` | `$DE:5788` | BREATH_OF_FIRE_2 | 624 | 704 | 704 | 4bpp |  |
| `0x1E59F8` | `$DE:59F8` | BREATH_OF_FIRE_2 | 2240 | 2880 | 68416 | 4bpp | `0x1C79F9` |
| `0x1E62B8` | `$DE:62B8` | BREATH_OF_FIRE_2 | 1265 | 1376 | 66912 | 4bpp | `0x1C79FE` |
| `0x1E67A9` | `$DE:67A9` | BREATH_OF_FIRE_2 | 1390 | 1504 | 67040 | 4bpp | `0x1C7A03` |
| `0x1E6D17` | `$DE:6D17` | BREATH_OF_FIRE_2 | 4048 | 5120 | 70656 | 4bpp | `0x1C7A08` |
| `0x1E7CE7` | `$DE:7CE7` | BREATH_OF_FIRE_2 | 272 | 320 | 65856 |  | `0x1C7A0D` |
| `0x1E7DF7` | `$DE:7DF7` | BREATH_OF_FIRE_2 | 797 | 832 | 66368 | 4bpp | `0x1C7A12` |
| `0x1E8114` | `$DE:8114` | BREATH_OF_FIRE_2 | 457 | 672 | 672 | 4bpp | `0x1C7A17` |
| `0x1E82DD` | `$DE:82DD` | BREATH_OF_FIRE_2 | 1552 | 1920 | 1920 | 4bpp | `0x1C7A1C` |
| `0x1E88ED` | `$DE:88ED` | BREATH_OF_FIRE_2 | 2832 | 3200 | 68736 | 4bpp |  |
| `0x1E93FD` | `$DE:93FD` | BREATH_OF_FIRE_2 | 331 | 480 | 480 |  | `0x1C7A26` |
| `0x1E9548` | `$DE:9548` | BREATH_OF_FIRE_2 | 1859 | 2144 | 67680 | 4bpp |  |
| `0x1E9C8B` | `$DE:9C8B` | BREATH_OF_FIRE_2 | 2770 | 3072 | 68608 | 4bpp |  |
| `0x1EA75D` | `$DE:A75D` | BREATH_OF_FIRE_2 | 978 | 1024 | 66560 | 4bpp |  |
| `0x1EAB2F` | `$DE:AB2F` | BREATH_OF_FIRE_2 | 1121 | 1184 | 66720 | 4bpp |  |
| `0x1EAF90` | `$DE:AF90` | BREATH_OF_FIRE_2 | 243 | 256 | 65792 |  |  |
| `0x1EB083` | `$DE:B083` | BREATH_OF_FIRE_2 | 671 | 704 | 66240 | 4bpp |  |
| `0x1EB322` | `$DE:B322` | BREATH_OF_FIRE_2 | 1547 | 1696 | 67232 | 4bpp |  |
| `0x1EBA0D` | `$DE:BA0D` | BREATH_OF_FIRE_2 | 858 | 960 | 66496 | 4bpp |  |
| `0x1EBD67` | `$DE:BD67` | BREATH_OF_FIRE_2 | 718 | 800 | 66336 | 4bpp |  |
| `0x1EC035` | `$DE:C035` | BREATH_OF_FIRE_2 | 2313 | 2560 | 68096 | 4bpp |  |
| `0x1EC93E` | `$DE:C93E` | BREATH_OF_FIRE_2 | 1427 | 1696 | 67232 | 4bpp |  |
| `0x1ECED1` | `$DE:CED1` | BREATH_OF_FIRE_2 | 2075 | 2432 | 2432 | 4bpp |  |
| `0x1ED6EC` | `$DE:D6EC` | BREATH_OF_FIRE_2 | 2236 | 2464 | 68000 | 4bpp |  |
| `0x1EDFA8` | `$DE:DFA8` | BREATH_OF_FIRE_2 | 3756 | 4480 | 70016 | 4bpp |  |
| `0x1EEE54` | `$DE:EE54` | BREATH_OF_FIRE_2 | 155 | 288 | 288 |  |  |
| `0x1EEEEF` | `$DE:EEEF` | BREATH_OF_FIRE_2 | 504 | 576 | 66112 | 4bpp |  |
| `0x1EF0E7` | `$DE:F0E7` | BREATH_OF_FIRE_2 | 292 | 320 | 65856 |  |  |
| `0x1EF20B` | `$DE:F20B` | BREATH_OF_FIRE_2 | 1376 | 1440 | 66976 | 4bpp |  |
| `0x1EF76B` | `$DE:F76B` | BREATH_OF_FIRE_2 | 1225 | 1248 | 66784 | 4bpp |  |
| `0x1EFC34` | `$DE:FC34` | BREATH_OF_FIRE_2 | 3134 | 3776 | 69312 | 4bpp |  |
| `0x1F0872` | `$DF:0872` | BREATH_OF_FIRE_2 | 1402 | 1824 | 67360 | 4bpp | `0x1C7A94` |
| `0x1F0DEC` | `$DF:0DEC` | BREATH_OF_FIRE_2 | 306 | 352 | 352 |  |  |
| `0x1F0F1E` | `$DF:0F1E` | BREATH_OF_FIRE_2 | 2028 | 2176 | 67712 | 4bpp | `0x1C7A9E` |
| `0x1F170A` | `$DF:170A` | BREATH_OF_FIRE_2 | 2146 | 2656 | 68192 | 4bpp | `0x1C7AA3` |
| `0x1F1F6C` | `$DF:1F6C` | BREATH_OF_FIRE_2 | 1014 | 1056 | 66592 | 4bpp | `0x1C7AA8` |
| `0x1F2362` | `$DF:2362` | BREATH_OF_FIRE_2 | 1158 | 1440 | 66976 | 4bpp | `0x1C7AAD` |
| `0x1F28C8` | `$DF:28C8` | BREATH_OF_FIRE_2 | 1134 | 1184 | 66720 | 4bpp | `0x1C7AB7` |
| `0x1F2DF6` | `$DF:2DF6` | BREATH_OF_FIRE_2 | 3012 | 3552 | 69088 | 4bpp | `0x1C7AC1` |
| `0x1F39BA` | `$DF:39BA` | BREATH_OF_FIRE_2 | 1987 | 2656 | 2656 | 4bpp |  |
| `0x1F417D` | `$DF:417D` | BREATH_OF_FIRE_2 | 4041 | 5280 | 70816 | 4bpp | `0x1C7ACB` |
| `0x1F5146` | `$DF:5146` | BREATH_OF_FIRE_2 | 2130 | 2592 | 2592 | 4bpp |  |
| `0x1F5998` | `$DF:5998` | BREATH_OF_FIRE_2 | 4723 | 5600 | 71136 | 4bpp | `0x1C7AD5` |
| `0x1F6C0B` | `$DF:6C0B` | BREATH_OF_FIRE_2 | 2425 | 3072 | 68608 | 4bpp | `0x1C7ADA` |
| `0x1F7584` | `$DF:7584` | BREATH_OF_FIRE_2 | 1146 | 1312 | 66848 | 4bpp | `0x1C7ADF` |
| `0x1F79FE` | `$DF:79FE` | BREATH_OF_FIRE_2 | 3947 | 4480 | 70016 | 4bpp | `0x1C7AE4` |
| `0x1F8969` | `$DF:8969` | BREATH_OF_FIRE_2 | 501 | 512 | 66048 | 4bpp |  |
| `0x1F8B5E` | `$DF:8B5E` | BREATH_OF_FIRE_2 | 693 | 768 | 66304 | 4bpp |  |
| `0x1F8E13` | `$DF:8E13` | BREATH_OF_FIRE_2 | 2523 | 2848 | 68384 | 4bpp |  |
| `0x1F97EE` | `$DF:97EE` | BREATH_OF_FIRE_2 | 1410 | 1728 | 67264 | 4bpp |  |
| `0x1F9D70` | `$DF:9D70` | BREATH_OF_FIRE_2 | 1180 | 1760 | 67296 | 4bpp |  |
| `0x1FA20C` | `$DF:A20C` | BREATH_OF_FIRE_2 | 1186 | 1248 | 66784 | 4bpp |  |
| `0x1FA6AE` | `$DF:A6AE` | BREATH_OF_FIRE_2 | 4202 | 4992 | 70528 | 4bpp |  |
| `0x1FB718` | `$DF:B718` | BREATH_OF_FIRE_2 | 2287 | 2592 | 68128 | 4bpp |  |
| `0x1FC007` | `$DF:C007` | BREATH_OF_FIRE_2 | 1071 | 1408 | 1408 | 4bpp |  |
| `0x1FC436` | `$DF:C436` | BREATH_OF_FIRE_2 | 807 | 1248 | 1248 | 4bpp |  |
| `0x1FC75D` | `$DF:C75D` | BREATH_OF_FIRE_2 | 1122 | 1312 | 66848 | 4bpp |  |
| `0x1FCBBF` | `$DF:CBBF` | BREATH_OF_FIRE_2 | 2031 | 2496 | 68032 | 4bpp |  |
| `0x1FD3AE` | `$DF:D3AE` | BREATH_OF_FIRE_2 | 803 | 1024 | 1024 | 4bpp |  |
| `0x1FD6D1` | `$DF:D6D1` | BREATH_OF_FIRE_2 | 247 | 320 | 320 |  |  |
| `0x1FD7C8` | `$DF:D7C8` | BREATH_OF_FIRE_2 | 1495 | 1824 | 67360 | 4bpp |  |
| `0x1FDD9F` | `$DF:DD9F` | BREATH_OF_FIRE_2 | 4622 | 5344 | 70880 | 4bpp |  |
| `0x1FEFAD` | `$DF:EFAD` | BREATH_OF_FIRE_2 | 520 | 576 | 66112 | 4bpp |  |
| `0x1FF1B5` | `$DF:F1B5` | BREATH_OF_FIRE_2 | 1220 | 1376 | 66912 | 4bpp |  |
| `0x1FF679` | `$DF:F679` | BREATH_OF_FIRE_2 | 917 | 960 | 66496 | 4bpp |  |
| `0x1FFA0E` | `$DF:FA0E` | BREATH_OF_FIRE_2 | 994 | 1088 | 66624 | 4bpp |  |
| `0x1FFDF0` | `$DF:FDF0` | BREATH_OF_FIRE_2 | 1514 | 1984 | 67520 | 4bpp |  |
| `0x2003DA` | `$E0:03DA` | BREATH_OF_FIRE_2 | 1122 | 1216 | 66752 | 4bpp | `0x1C7B52` |
| `0x20083C` | `$E0:083C` | BREATH_OF_FIRE_2 | 1102 | 1312 | 66848 | 4bpp | `0x1C7B57` |
| `0x200C8A` | `$E0:0C8A` | BREATH_OF_FIRE_2 | 716 | 800 | 66336 | 4bpp | `0x1C7B5C` |
| `0x200F56` | `$E0:0F56` | BREATH_OF_FIRE_2 | 1393 | 1504 | 67040 | 4bpp | `0x1C7B61` |
| `0x2014C7` | `$E0:14C7` | BREATH_OF_FIRE_2 | 1076 | 1088 | 66624 | 4bpp | `0x1C7B66` |
| `0x2018FB` | `$E0:18FB` | BREATH_OF_FIRE_2 | 858 | 1024 | 1024 | 4bpp |  |
| `0x201C55` | `$E0:1C55` | BREATH_OF_FIRE_2 | 1198 | 1312 | 66848 | 4bpp | `0x1C7B70` |
| `0x202103` | `$E0:2103` | BREATH_OF_FIRE_2 | 107 | 128 | 128 |  |  |
| `0x20216E` | `$E0:216E` | BREATH_OF_FIRE_2 | 893 | 960 | 66496 | 4bpp | `0x1C7B7A` |
| `0x2024EB` | `$E0:24EB` | BREATH_OF_FIRE_2 | 161 | 192 | 192 |  |  |
| `0x20258C` | `$E0:258C` | BREATH_OF_FIRE_2 | 587 | 672 | 66208 | 4bpp | `0x1C7B84` |
| `0x2027D7` | `$E0:27D7` | BREATH_OF_FIRE_2 | 1894 | 2368 | 2368 | 4bpp |  |
| `0x202F3D` | `$E0:2F3D` | BREATH_OF_FIRE_2 | 1517 | 1664 | 67200 | 4bpp | `0x1C7B8E` |
| `0x20352A` | `$E0:352A` | BREATH_OF_FIRE_2 | 787 | 1024 | 1024 | 4bpp |  |
| `0x20383D` | `$E0:383D` | BREATH_OF_FIRE_2 | 1081 | 1376 | 66912 | 4bpp | `0x1C7B98` |
| `0x203C76` | `$E0:3C76` | BREATH_OF_FIRE_2 | 1670 | 2176 | 2176 | 4bpp |  |
| `0x2042FC` | `$E0:42FC` | BREATH_OF_FIRE_2 | 1543 | 1920 | 67456 | 4bpp | `0x1C7BA2` |
| `0x204903` | `$E0:4903` | BREATH_OF_FIRE_2 | 1824 | 2752 | 2752 | 4bpp |  |
| `0x205023` | `$E0:5023` | BREATH_OF_FIRE_2 | 2487 | 3168 | 3168 | 4bpp |  |
| `0x2059DA` | `$E0:59DA` | BREATH_OF_FIRE_2 | 1886 | 2432 | 2432 | 4bpp |  |
| `0x206138` | `$E0:6138` | BREATH_OF_FIRE_2 | 175 | 224 | 65760 |  | `0x1C7BB6` |
| `0x2061E7` | `$E0:61E7` | BREATH_OF_FIRE_2 | 368 | 448 | 448 |  |  |
| `0x206357` | `$E0:6357` | BREATH_OF_FIRE_2 | 2371 | 3072 | 68608 | 4bpp | `0x1C7BC0` |
| `0x206C9A` | `$E0:6C9A` | BREATH_OF_FIRE_2 | 2209 | 2752 | 68288 | 4bpp | `0x1C7BC5` |
| `0x20753B` | `$E0:753B` | BREATH_OF_FIRE_2 | 1350 | 1536 | 67072 | 4bpp | `0x1C7BCA` |
| `0x207A81` | `$E0:7A81` | BREATH_OF_FIRE_2 | 136 | 160 | 160 |  |  |
| `0x207B09` | `$E0:7B09` | BREATH_OF_FIRE_2 | 300 | 352 | 352 |  |  |
| `0x207C35` | `$E0:7C35` | BREATH_OF_FIRE_2 | 765 | 864 | 66400 | 4bpp | `0x1C7BD9` |
| `0x207F32` | `$E0:7F32` | BREATH_OF_FIRE_2 | 895 | 896 | 66432 | 4bpp | `0x1C7BDE` |
| `0x2082B1` | `$E0:82B1` | BREATH_OF_FIRE_2 | 844 | 1024 | 66560 | 4bpp |  |
| `0x2085FD` | `$E0:85FD` | BREATH_OF_FIRE_2 | 1075 | 1152 | 66688 | 4bpp |  |
| `0x208A30` | `$E0:8A30` | BREATH_OF_FIRE_2 | 1272 | 1792 | 1792 | 4bpp | `0x1C7BED` |
| `0x208F28` | `$E0:8F28` | BREATH_OF_FIRE_2 | 1638 | 1920 | 1920 | 4bpp | `0x1C7BF2` |
| `0x20958E` | `$E0:958E` | BREATH_OF_FIRE_2 | 5018 | 6400 | 6400 | 4bpp | `0x1C7BF7` |
| `0x20A928` | `$E0:A928` | BREATH_OF_FIRE_2 | 1729 | 1888 | 67424 | 4bpp |  |
| `0x20AFE9` | `$E0:AFE9` | BREATH_OF_FIRE_2 | 327 | 384 | 384 |  | `0x1C7C01` |
| `0x20B130` | `$E0:B130` | BREATH_OF_FIRE_2 | 460 | 480 | 66016 |  |  |
| `0x20B2FC` | `$E0:B2FC` | BREATH_OF_FIRE_2 | 402 | 576 | 576 | 4bpp | `0x1C7C0B` |
| `0x20B48E` | `$E0:B48E` | BREATH_OF_FIRE_2 | 61 | 64 | 64 |  | `0x1C7C10` |
| `0x20B4CB` | `$E0:B4CB` | BREATH_OF_FIRE_2 | 100 | 128 | 128 |  | `0x1C7C15` |
| `0x20B52F` | `$E0:B52F` | BREATH_OF_FIRE_2 | 546 | 640 | 66176 | 4bpp |  |
| `0x20B751` | `$E0:B751` | BREATH_OF_FIRE_2 | 216 | 256 | 256 |  | `0x1C7C1F` |
| `0x20B829` | `$E0:B829` | BREATH_OF_FIRE_2 | 772 | 800 | 66336 | 4bpp |  |
| `0x20BB2D` | `$E0:BB2D` | BREATH_OF_FIRE_2 | 379 | 448 | 65984 |  |  |
| `0x20BCA8` | `$E0:BCA8` | BREATH_OF_FIRE_2 | 2421 | 2944 | 2944 | 4bpp | `0x1C7C2E` |
| `0x20C61D` | `$E0:C61D` | BREATH_OF_FIRE_2 | 229 | 256 | 65792 |  |  |
| `0x20C702` | `$E0:C702` | BREATH_OF_FIRE_2 | 1277 | 1536 | 67072 | 4bpp |  |
| `0x20CBFF` | `$E0:CBFF` | BREATH_OF_FIRE_2 | 814 | 1024 | 66560 | 4bpp |  |
| `0x20CF2D` | `$E0:CF2D` | BREATH_OF_FIRE_2 | 117 | 128 | 128 |  | `0x1C7C42` |
| `0x20CFA2` | `$E0:CFA2` | BREATH_OF_FIRE_2 | 440 | 480 | 66016 |  |  |
| `0x20D15A` | `$E0:D15A` | BREATH_OF_FIRE_2 | 840 | 1056 | 1056 | 4bpp | `0x1C7C4C` |
| `0x20DFC2` | `$E0:DFC2` | BREATH_OF_FIRE_2 | 6184 | 7200 | 72736 | 4bpp |  |
| `0x20F7EA` | `$E0:F7EA` | BREATH_OF_FIRE_2 | 2085 | 2880 | 68416 | 4bpp |  |
| `0x21000F` | `$E1:000F` | BREATH_OF_FIRE_2 | 920 | 960 | 66496 | 4bpp | `0x1C7C60` |
| `0x2103A7` | `$E1:03A7` | BREATH_OF_FIRE_2 | 1477 | 1728 | 67264 | 4bpp | `0x1C7C65` |
| `0x21096C` | `$E1:096C` | BREATH_OF_FIRE_2 | 916 | 992 | 66528 | 4bpp | `0x1C7C6A` |
| `0x210D00` | `$E1:0D00` | BREATH_OF_FIRE_2 | 263 | 288 | 288 |  |  |
| `0x210E07` | `$E1:0E07` | BREATH_OF_FIRE_2 | 3919 | 5056 | 70592 | 4bpp | `0x1C7C74` |
| `0x211D56` | `$E1:1D56` | BREATH_OF_FIRE_2 | 3217 | 3712 | 69248 | 4bpp | `0x1C7C79` |
| `0x2129E7` | `$E1:29E7` | BREATH_OF_FIRE_2 | 4068 | 5856 | 5856 | 4bpp |  |
| `0x2139CB` | `$E1:39CB` | BREATH_OF_FIRE_2 | 979 | 1536 | 1536 | 4bpp |  |
| `0x213D9E` | `$E1:3D9E` | BREATH_OF_FIRE_2 | 603 | 832 | 66368 | 4bpp | `0x1C7C88` |
| `0x213FF9` | `$E1:3FF9` | BREATH_OF_FIRE_2 | 6882 | 8192 | 73728 | 4bpp | `0x1C7C8D` |
| `0x215ADB` | `$E1:5ADB` | BREATH_OF_FIRE_2 | 1951 | 2304 | 67840 | 4bpp | `0x1C7C92` |
| `0x21627A` | `$E1:627A` | BREATH_OF_FIRE_2 | 817 | 1632 | 1632 | 4bpp |  |
| `0x2165AB` | `$E1:65AB` | BREATH_OF_FIRE_2 | 1965 | 6080 | 6080 |  |  |
| `0x216D58` | `$E1:6D58` | BREATH_OF_FIRE_2 | 25 | 32 | 32 |  |  |
| `0x216D71` | `$E1:6D71` | BREATH_OF_FIRE_2 | 382 | 384 | 65920 |  | `0x1C7CA6` |
| `0x216EEF` | `$E1:6EEF` | BREATH_OF_FIRE_2 | 4998 | 6272 | 71808 | 4bpp | `0x1C7CAB` |
| `0x218275` | `$E1:8275` | BREATH_OF_FIRE_2 | 109 | 128 | 128 |  | `0x1C7CB0` |
| `0x2182E2` | `$E1:82E2` | BREATH_OF_FIRE_2 | 2289 | 2368 | 67904 | 4bpp |  |
| `0x218BD3` | `$E1:8BD3` | BREATH_OF_FIRE_2 | 5680 | 6784 | 72320 | 4bpp |  |
| `0x21A203` | `$E1:A203` | BREATH_OF_FIRE_2 | 1929 | 2336 | 67872 | 4bpp |  |
| `0x21A98C` | `$E1:A98C` | BREATH_OF_FIRE_2 | 2618 | 3104 | 68640 | 4bpp |  |
| `0x21B3C6` | `$E1:B3C6` | BREATH_OF_FIRE_2 | 1241 | 1632 | 1632 | 4bpp |  |
| `0x21B89F` | `$E1:B89F` | BREATH_OF_FIRE_2 | 1862 | 2048 | 67584 | 4bpp |  |
| `0x21BFE5` | `$E1:BFE5` | BREATH_OF_FIRE_2 | 1435 | 1600 | 67136 | 4bpp |  |
| `0x21C580` | `$E1:C580` | BREATH_OF_FIRE_2 | 634 | 768 | 66304 | 4bpp |  |
| `0x21C7FA` | `$E1:C7FA` | BREATH_OF_FIRE_2 | 2351 | 2560 | 68096 | 4bpp |  |
| `0x21D129` | `$E1:D129` | BREATH_OF_FIRE_2 | 1960 | 2144 | 67680 | 4bpp |  |
| `0x21D8D1` | `$E1:D8D1` | BREATH_OF_FIRE_2 | 2633 | 2848 | 68384 | 4bpp |  |
| `0x21E31A` | `$E1:E31A` | BREATH_OF_FIRE_2 | 2039 | 2336 | 67872 | 4bpp |  |
| `0x21EB11` | `$E1:EB11` | BREATH_OF_FIRE_2 | 1067 | 1216 | 66752 | 4bpp |  |
| `0x21EF3C` | `$E1:EF3C` | BREATH_OF_FIRE_2 | 2400 | 2976 | 2976 | 4bpp |  |
| `0x290000` | `$E9:0000` | BREATH_OF_FIRE_2_TEXT | 34 | 37 |  |  |  |
| `0x290022` | `$E9:0022` | BREATH_OF_FIRE_2_TEXT | 109 | 144 |  |  |  |
| `0x29008F` | `$E9:008F` | BREATH_OF_FIRE_2_TEXT | 25 | 30 |  |  |  |
| `0x2900A8` | `$E9:00A8` | BREATH_OF_FIRE_2_TEXT | 50 | 62 |  |  |  |
| `0x2900DA` | `$E9:00DA` | BREATH_OF_FIRE_2_TEXT | 12 | 17 |  |  |  |
| `0x2900E6` | `$E9:00E6` | BREATH_OF_FIRE_2_TEXT | 25 | 36 |  |  |  |
| `0x2900FF` | `$E9:00FF` | BREATH_OF_FIRE_2_TEXT | 64 | 103 |  |  |  |
| `0x290129` | `$E9:0129` | BREATH_OF_FIRE_2_TEXT | 22 | 40 |  |  |  |
| `0x29013F` | `$E9:013F` | BREATH_OF_FIRE_2_TEXT | 72 | 98 |  |  |  |
| `0x290187` | `$E9:0187` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x29019D` | `$E9:019D` | BREATH_OF_FIRE_2_TEXT | 73 | 98 |  |  |  |
| `0x2901E6` | `$E9:01E6` | BREATH_OF_FIRE_2_TEXT | 26 | 36 |  |  |  |
| `0x290200` | `$E9:0200` | BREATH_OF_FIRE_2_TEXT | 65 | 80 |  |  |  |
| `0x290241` | `$E9:0241` | BREATH_OF_FIRE_2_TEXT | 38 | 50 |  |  |  |
| `0x290267` | `$E9:0267` | BREATH_OF_FIRE_2_TEXT | 61 | 75 |  |  |  |
| `0x2902A4` | `$E9:02A4` | BREATH_OF_FIRE_2_TEXT | 94 | 130 |  |  |  |
| `0x290302` | `$E9:0302` | BREATH_OF_FIRE_2_TEXT | 44 | 52 |  |  |  |
| `0x29032E` | `$E9:032E` | BREATH_OF_FIRE_2_TEXT | 46 | 68 |  |  |  |
| `0x29035C` | `$E9:035C` | BREATH_OF_FIRE_2_TEXT | 76 | 100 |  |  |  |
| `0x2903A8` | `$E9:03A8` | BREATH_OF_FIRE_2_TEXT | 87 | 117 |  |  |  |
| `0x2903FF` | `$E9:03FF` | BREATH_OF_FIRE_2_TEXT | 61 | 77 |  |  |  |
| `0x29043C` | `$E9:043C` | BREATH_OF_FIRE_2_TEXT | 74 | 104 |  |  |  |
| `0x290486` | `$E9:0486` | BREATH_OF_FIRE_2_TEXT | 83 | 110 |  |  |  |
| `0x2904D9` | `$E9:04D9` | BREATH_OF_FIRE_2_TEXT | 29 | 42 |  |  |  |
| `0x2904F6` | `$E9:04F6` | BREATH_OF_FIRE_2_TEXT | 37 | 51 |  |  |  |
| `0x29051B` | `$E9:051B` | BREATH_OF_FIRE_2_TEXT | 49 | 72 |  |  |  |
| `0x29054C` | `$E9:054C` | BREATH_OF_FIRE_2_TEXT | 98 | 128 |  |  |  |
| `0x2905AE` | `$E9:05AE` | BREATH_OF_FIRE_2_TEXT | 25 | 35 |  |  |  |
| `0x2905C7` | `$E9:05C7` | BREATH_OF_FIRE_2_TEXT | 45 | 54 |  |  |  |
| `0x2905F4` | `$E9:05F4` | BREATH_OF_FIRE_2_TEXT | 149 | 203 |  |  |  |
| `0x290689` | `$E9:0689` | BREATH_OF_FIRE_2_TEXT | 83 | 110 |  |  |  |
| `0x2906DC` | `$E9:06DC` | BREATH_OF_FIRE_2_TEXT | 41 | 51 |  |  |  |
| `0x290705` | `$E9:0705` | BREATH_OF_FIRE_2_TEXT | 39 | 48 |  |  |  |
| `0x29072C` | `$E9:072C` | BREATH_OF_FIRE_2_TEXT | 81 | 111 |  |  |  |
| `0x29077D` | `$E9:077D` | BREATH_OF_FIRE_2_TEXT | 105 | 142 |  |  |  |
| `0x2907E6` | `$E9:07E6` | BREATH_OF_FIRE_2_TEXT | 120 | 156 |  |  |  |
| `0x29085E` | `$E9:085E` | BREATH_OF_FIRE_2_TEXT | 41 | 53 |  |  |  |
| `0x290887` | `$E9:0887` | BREATH_OF_FIRE_2_TEXT | 31 | 44 |  |  |  |
| `0x2908A6` | `$E9:08A6` | BREATH_OF_FIRE_2_TEXT | 31 | 52 |  |  |  |
| `0x2908C5` | `$E9:08C5` | BREATH_OF_FIRE_2_TEXT | 209 | 270 |  |  |  |
| `0x290996` | `$E9:0996` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2909A2` | `$E9:09A2` | BREATH_OF_FIRE_2_TEXT | 44 | 51 |  |  |  |
| `0x2909CE` | `$E9:09CE` | BREATH_OF_FIRE_2_TEXT | 224 | 313 |  |  |  |
| `0x290AAE` | `$E9:0AAE` | BREATH_OF_FIRE_2_TEXT | 229 | 318 |  |  |  |
| `0x290B93` | `$E9:0B93` | BREATH_OF_FIRE_2_TEXT | 131 | 158 |  |  |  |
| `0x290C16` | `$E9:0C16` | BREATH_OF_FIRE_2_TEXT | 175 | 220 |  |  |  |
| `0x290CC5` | `$E9:0CC5` | BREATH_OF_FIRE_2_TEXT | 36 | 37 |  |  |  |
| `0x290CE9` | `$E9:0CE9` | BREATH_OF_FIRE_2_TEXT | 39 | 53 |  |  |  |
| `0x290D10` | `$E9:0D10` | BREATH_OF_FIRE_2_TEXT | 56 | 62 |  |  |  |
| `0x290D48` | `$E9:0D48` | BREATH_OF_FIRE_2_TEXT | 74 | 92 |  |  |  |
| `0x290D92` | `$E9:0D92` | BREATH_OF_FIRE_2_TEXT | 67 | 80 |  |  |  |
| `0x290DD5` | `$E9:0DD5` | BREATH_OF_FIRE_2_TEXT | 43 | 58 |  |  |  |
| `0x290E00` | `$E9:0E00` | BREATH_OF_FIRE_2_TEXT | 39 | 47 |  |  |  |
| `0x290E27` | `$E9:0E27` | BREATH_OF_FIRE_2_TEXT | 25 | 31 |  |  |  |
| `0x290E40` | `$E9:0E40` | BREATH_OF_FIRE_2_TEXT | 21 | 28 |  |  |  |
| `0x290E55` | `$E9:0E55` | BREATH_OF_FIRE_2_TEXT | 103 | 138 |  |  |  |
| `0x290EBC` | `$E9:0EBC` | BREATH_OF_FIRE_2_TEXT | 98 | 125 |  |  |  |
| `0x290F1E` | `$E9:0F1E` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x290F35` | `$E9:0F35` | BREATH_OF_FIRE_2_TEXT | 53 | 66 |  |  |  |
| `0x290F6A` | `$E9:0F6A` | BREATH_OF_FIRE_2_TEXT | 40 | 47 |  |  |  |
| `0x290F92` | `$E9:0F92` | BREATH_OF_FIRE_2_TEXT | 40 | 46 |  |  |  |
| `0x290FBA` | `$E9:0FBA` | BREATH_OF_FIRE_2_TEXT | 27 | 36 |  |  |  |
| `0x290FD5` | `$E9:0FD5` | BREATH_OF_FIRE_2_TEXT | 93 | 118 |  |  |  |
| `0x291032` | `$E9:1032` | BREATH_OF_FIRE_2_TEXT | 37 | 51 |  |  |  |
| `0x291057` | `$E9:1057` | BREATH_OF_FIRE_2_TEXT | 44 | 60 |  |  |  |
| `0x291083` | `$E9:1083` | BREATH_OF_FIRE_2_TEXT | 55 | 59 |  |  |  |
| `0x2910BA` | `$E9:10BA` | BREATH_OF_FIRE_2_TEXT | 72 | 87 |  |  |  |
| `0x291102` | `$E9:1102` | BREATH_OF_FIRE_2_TEXT | 44 | 59 |  |  |  |
| `0x29112E` | `$E9:112E` | BREATH_OF_FIRE_2_TEXT | 71 | 92 |  |  |  |
| `0x291175` | `$E9:1175` | BREATH_OF_FIRE_2_TEXT | 138 | 165 |  |  |  |
| `0x2911FF` | `$E9:11FF` | BREATH_OF_FIRE_2_TEXT | 77 | 93 |  |  |  |
| `0x29124C` | `$E9:124C` | BREATH_OF_FIRE_2_TEXT | 49 | 64 |  |  |  |
| `0x29127D` | `$E9:127D` | BREATH_OF_FIRE_2_TEXT | 106 | 129 |  |  |  |
| `0x2912E7` | `$E9:12E7` | BREATH_OF_FIRE_2_TEXT | 85 | 105 |  |  |  |
| `0x29133C` | `$E9:133C` | BREATH_OF_FIRE_2_TEXT | 29 | 48 |  |  |  |
| `0x291359` | `$E9:1359` | BREATH_OF_FIRE_2_TEXT | 95 | 136 |  |  |  |
| `0x2913B8` | `$E9:13B8` | BREATH_OF_FIRE_2_TEXT | 87 | 110 |  |  |  |
| `0x29140F` | `$E9:140F` | BREATH_OF_FIRE_2_TEXT | 87 | 115 |  |  |  |
| `0x291466` | `$E9:1466` | BREATH_OF_FIRE_2_TEXT | 105 | 133 |  |  |  |
| `0x2914CF` | `$E9:14CF` | BREATH_OF_FIRE_2_TEXT | 76 | 99 |  |  |  |
| `0x29151B` | `$E9:151B` | BREATH_OF_FIRE_2_TEXT | 102 | 137 |  |  |  |
| `0x291581` | `$E9:1581` | BREATH_OF_FIRE_2_TEXT | 71 | 85 |  |  |  |
| `0x2915C8` | `$E9:15C8` | BREATH_OF_FIRE_2_TEXT | 38 | 43 |  |  |  |
| `0x2915EE` | `$E9:15EE` | BREATH_OF_FIRE_2_TEXT | 61 | 72 |  |  |  |
| `0x29162B` | `$E9:162B` | BREATH_OF_FIRE_2_TEXT | 81 | 108 |  |  |  |
| `0x29167C` | `$E9:167C` | BREATH_OF_FIRE_2_TEXT | 26 | 33 |  |  |  |
| `0x291696` | `$E9:1696` | BREATH_OF_FIRE_2_TEXT | 166 | 215 |  |  |  |
| `0x29170F` | `$E9:170F` | BREATH_OF_FIRE_2_TEXT | 45 | 56 |  |  |  |
| `0x29173C` | `$E9:173C` | BREATH_OF_FIRE_2_TEXT | 60 | 80 |  |  |  |
| `0x291778` | `$E9:1778` | BREATH_OF_FIRE_2_TEXT | 58 | 75 |  |  |  |
| `0x2917B2` | `$E9:17B2` | BREATH_OF_FIRE_2_TEXT | 26 | 46 |  |  |  |
| `0x2917CC` | `$E9:17CC` | BREATH_OF_FIRE_2_TEXT | 85 | 121 |  |  |  |
| `0x291821` | `$E9:1821` | BREATH_OF_FIRE_2_TEXT | 89 | 115 |  |  |  |
| `0x29187A` | `$E9:187A` | BREATH_OF_FIRE_2_TEXT | 33 | 36 |  |  |  |
| `0x29189B` | `$E9:189B` | BREATH_OF_FIRE_2_TEXT | 98 | 135 |  |  |  |
| `0x2918FD` | `$E9:18FD` | BREATH_OF_FIRE_2_TEXT | 45 | 66 |  |  |  |
| `0x29192A` | `$E9:192A` | BREATH_OF_FIRE_2_TEXT | 67 | 94 |  |  |  |
| `0x29196D` | `$E9:196D` | BREATH_OF_FIRE_2_TEXT | 80 | 93 |  |  |  |
| `0x2919BD` | `$E9:19BD` | BREATH_OF_FIRE_2_TEXT | 69 | 81 |  |  |  |
| `0x291A02` | `$E9:1A02` | BREATH_OF_FIRE_2_TEXT | 56 | 66 |  |  |  |
| `0x291A3A` | `$E9:1A3A` | BREATH_OF_FIRE_2_TEXT | 55 | 60 |  |  |  |
| `0x291A71` | `$E9:1A71` | BREATH_OF_FIRE_2_TEXT | 46 | 52 |  |  |  |
| `0x291A9F` | `$E9:1A9F` | BREATH_OF_FIRE_2_TEXT | 116 | 139 |  |  |  |
| `0x291B13` | `$E9:1B13` | BREATH_OF_FIRE_2_TEXT | 121 | 154 |  |  |  |
| `0x291B8C` | `$E9:1B8C` | BREATH_OF_FIRE_2_TEXT | 60 | 77 |  |  |  |
| `0x291BC8` | `$E9:1BC8` | BREATH_OF_FIRE_2_TEXT | 71 | 85 |  |  |  |
| `0x291C0F` | `$E9:1C0F` | BREATH_OF_FIRE_2_TEXT | 127 | 155 |  |  |  |
| `0x291C8E` | `$E9:1C8E` | BREATH_OF_FIRE_2_TEXT | 94 | 111 |  |  |  |
| `0x291CEC` | `$E9:1CEC` | BREATH_OF_FIRE_2_TEXT | 44 | 51 |  |  |  |
| `0x291D18` | `$E9:1D18` | BREATH_OF_FIRE_2_TEXT | 98 | 116 |  |  |  |
| `0x291D7A` | `$E9:1D7A` | BREATH_OF_FIRE_2_TEXT | 79 | 96 |  |  |  |
| `0x291DC9` | `$E9:1DC9` | BREATH_OF_FIRE_2_TEXT | 25 | 29 |  |  |  |
| `0x291DE2` | `$E9:1DE2` | BREATH_OF_FIRE_2_TEXT | 15 | 17 |  |  |  |
| `0x291DF1` | `$E9:1DF1` | BREATH_OF_FIRE_2_TEXT | 74 | 91 |  |  |  |
| `0x291E3B` | `$E9:1E3B` | BREATH_OF_FIRE_2_TEXT | 39 | 45 |  |  |  |
| `0x291E62` | `$E9:1E62` | BREATH_OF_FIRE_2_TEXT | 16 | 16 |  |  |  |
| `0x291E72` | `$E9:1E72` | BREATH_OF_FIRE_2_TEXT | 41 | 46 |  |  |  |
| `0x291E9B` | `$E9:1E9B` | BREATH_OF_FIRE_2_TEXT | 19 | 20 |  |  |  |
| `0x291EAE` | `$E9:1EAE` | BREATH_OF_FIRE_2_TEXT | 45 | 57 |  |  |  |
| `0x291EDB` | `$E9:1EDB` | BREATH_OF_FIRE_2_TEXT | 79 | 104 |  |  |  |
| `0x291F2A` | `$E9:1F2A` | BREATH_OF_FIRE_2_TEXT | 39 | 55 |  |  |  |
| `0x291F51` | `$E9:1F51` | BREATH_OF_FIRE_2_TEXT | 58 | 82 |  |  |  |
| `0x291F8B` | `$E9:1F8B` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x291FA0` | `$E9:1FA0` | BREATH_OF_FIRE_2_TEXT | 47 | 58 |  |  |  |
| `0x291FCF` | `$E9:1FCF` | BREATH_OF_FIRE_2_TEXT | 60 | 71 |  |  |  |
| `0x29200B` | `$E9:200B` | BREATH_OF_FIRE_2_TEXT | 119 | 152 |  |  |  |
| `0x292082` | `$E9:2082` | BREATH_OF_FIRE_2_TEXT | 33 | 52 |  |  |  |
| `0x2920A3` | `$E9:20A3` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x2920DB` | `$E9:20DB` | BREATH_OF_FIRE_2_TEXT | 55 | 74 |  |  |  |
| `0x292112` | `$E9:2112` | BREATH_OF_FIRE_2_TEXT | 15 | 22 |  |  |  |
| `0x292121` | `$E9:2121` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x292143` | `$E9:2143` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x29218A` | `$E9:218A` | BREATH_OF_FIRE_2_TEXT | 27 | 31 |  |  |  |
| `0x2921A5` | `$E9:21A5` | BREATH_OF_FIRE_2_TEXT | 57 | 68 |  |  |  |
| `0x2921DE` | `$E9:21DE` | BREATH_OF_FIRE_2_TEXT | 155 | 189 |  |  |  |
| `0x292279` | `$E9:2279` | BREATH_OF_FIRE_2_TEXT | 115 | 138 |  |  |  |
| `0x2922EC` | `$E9:22EC` | BREATH_OF_FIRE_2_TEXT | 99 | 120 |  |  |  |
| `0x29234F` | `$E9:234F` | BREATH_OF_FIRE_2_TEXT | 102 | 130 |  |  |  |
| `0x2923B5` | `$E9:23B5` | BREATH_OF_FIRE_2_TEXT | 56 | 71 |  |  |  |
| `0x2923ED` | `$E9:23ED` | BREATH_OF_FIRE_2_TEXT | 82 | 98 |  |  |  |
| `0x29243F` | `$E9:243F` | BREATH_OF_FIRE_2_TEXT | 74 | 94 |  |  |  |
| `0x292489` | `$E9:2489` | BREATH_OF_FIRE_2_TEXT | 130 | 163 |  |  |  |
| `0x29250B` | `$E9:250B` | BREATH_OF_FIRE_2_TEXT | 110 | 140 |  |  |  |
| `0x292579` | `$E9:2579` | BREATH_OF_FIRE_2_TEXT | 65 | 79 |  |  |  |
| `0x2925BA` | `$E9:25BA` | BREATH_OF_FIRE_2_TEXT | 11 | 16 |  |  |  |
| `0x2925C5` | `$E9:25C5` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x292610` | `$E9:2610` | BREATH_OF_FIRE_2_TEXT | 105 | 148 |  |  |  |
| `0x292679` | `$E9:2679` | BREATH_OF_FIRE_2_TEXT | 110 | 157 |  |  |  |
| `0x2926E7` | `$E9:26E7` | BREATH_OF_FIRE_2_TEXT | 78 | 97 |  |  |  |
| `0x292735` | `$E9:2735` | BREATH_OF_FIRE_2_TEXT | 73 | 90 |  |  |  |
| `0x29277E` | `$E9:277E` | BREATH_OF_FIRE_2_TEXT | 62 | 74 |  |  |  |
| `0x2927BC` | `$E9:27BC` | BREATH_OF_FIRE_2_TEXT | 39 | 54 |  |  |  |
| `0x2927E3` | `$E9:27E3` | BREATH_OF_FIRE_2_TEXT | 136 | 177 |  |  |  |
| `0x29286B` | `$E9:286B` | BREATH_OF_FIRE_2_TEXT | 119 | 153 |  |  |  |
| `0x2928E2` | `$E9:28E2` | BREATH_OF_FIRE_2_TEXT | 25 | 31 |  |  |  |
| `0x2928FB` | `$E9:28FB` | BREATH_OF_FIRE_2_TEXT | 78 | 96 |  |  |  |
| `0x292949` | `$E9:2949` | BREATH_OF_FIRE_2_TEXT | 41 | 48 |  |  |  |
| `0x292972` | `$E9:2972` | BREATH_OF_FIRE_2_TEXT | 107 | 131 |  |  |  |
| `0x2929DD` | `$E9:29DD` | BREATH_OF_FIRE_2_TEXT | 27 | 30 |  |  |  |
| `0x2929F8` | `$E9:29F8` | BREATH_OF_FIRE_2_TEXT | 52 | 69 |  |  |  |
| `0x292A2C` | `$E9:2A2C` | BREATH_OF_FIRE_2_TEXT | 53 | 67 |  |  |  |
| `0x292A61` | `$E9:2A61` | BREATH_OF_FIRE_2_TEXT | 126 | 149 |  |  |  |
| `0x292ADF` | `$E9:2ADF` | BREATH_OF_FIRE_2_TEXT | 98 | 114 |  |  |  |
| `0x292B41` | `$E9:2B41` | BREATH_OF_FIRE_2_TEXT | 129 | 169 |  |  |  |
| `0x292BC2` | `$E9:2BC2` | BREATH_OF_FIRE_2_TEXT | 60 | 78 |  |  |  |
| `0x292BFE` | `$E9:2BFE` | BREATH_OF_FIRE_2_TEXT | 96 | 130 |  |  |  |
| `0x292C5E` | `$E9:2C5E` | BREATH_OF_FIRE_2_TEXT | 82 | 95 |  |  |  |
| `0x292CB0` | `$E9:2CB0` | BREATH_OF_FIRE_2_TEXT | 73 | 99 |  |  |  |
| `0x292CF9` | `$E9:2CF9` | BREATH_OF_FIRE_2_TEXT | 122 | 153 |  |  |  |
| `0x292D73` | `$E9:2D73` | BREATH_OF_FIRE_2_TEXT | 166 | 221 |  |  |  |
| `0x292E19` | `$E9:2E19` | BREATH_OF_FIRE_2_TEXT | 39 | 50 |  |  |  |
| `0x292E40` | `$E9:2E40` | BREATH_OF_FIRE_2_TEXT | 60 | 73 |  |  |  |
| `0x292E7C` | `$E9:2E7C` | BREATH_OF_FIRE_2_TEXT | 60 | 74 |  |  |  |
| `0x292EB8` | `$E9:2EB8` | BREATH_OF_FIRE_2_TEXT | 76 | 100 |  |  |  |
| `0x292F04` | `$E9:2F04` | BREATH_OF_FIRE_2_TEXT | 22 | 26 |  |  |  |
| `0x292F1A` | `$E9:2F1A` | BREATH_OF_FIRE_2_TEXT | 65 | 76 |  |  |  |
| `0x292F5B` | `$E9:2F5B` | BREATH_OF_FIRE_2_TEXT | 101 | 124 |  |  |  |
| `0x292FC0` | `$E9:2FC0` | BREATH_OF_FIRE_2_TEXT | 69 | 85 |  |  |  |
| `0x293005` | `$E9:3005` | BREATH_OF_FIRE_2_TEXT | 85 | 107 |  |  |  |
| `0x29305A` | `$E9:305A` | BREATH_OF_FIRE_2_TEXT | 64 | 78 |  |  |  |
| `0x29309A` | `$E9:309A` | BREATH_OF_FIRE_2_TEXT | 95 | 122 |  |  |  |
| `0x2930F9` | `$E9:30F9` | BREATH_OF_FIRE_2_TEXT | 71 | 88 |  |  |  |
| `0x293140` | `$E9:3140` | BREATH_OF_FIRE_2_TEXT | 138 | 169 |  |  |  |
| `0x2931CA` | `$E9:31CA` | BREATH_OF_FIRE_2_TEXT | 170 | 222 |  |  |  |
| `0x293240` | `$E9:3240` | BREATH_OF_FIRE_2_TEXT | 52 | 69 |  |  |  |
| `0x293274` | `$E9:3274` | BREATH_OF_FIRE_2_TEXT | 73 | 107 |  |  |  |
| `0x2932BD` | `$E9:32BD` | BREATH_OF_FIRE_2_TEXT | 45 | 53 |  |  |  |
| `0x2932EA` | `$E9:32EA` | BREATH_OF_FIRE_2_TEXT | 113 | 151 |  |  |  |
| `0x29335B` | `$E9:335B` | BREATH_OF_FIRE_2_TEXT | 79 | 92 |  |  |  |
| `0x2933AA` | `$E9:33AA` | BREATH_OF_FIRE_2_TEXT | 50 | 69 |  |  |  |
| `0x2933DC` | `$E9:33DC` | BREATH_OF_FIRE_2_TEXT | 82 | 103 |  |  |  |
| `0x29342E` | `$E9:342E` | BREATH_OF_FIRE_2_TEXT | 87 | 109 |  |  |  |
| `0x293485` | `$E9:3485` | BREATH_OF_FIRE_2_TEXT | 75 | 105 |  |  |  |
| `0x2934D0` | `$E9:34D0` | BREATH_OF_FIRE_2_TEXT | 75 | 84 |  |  |  |
| `0x29351B` | `$E9:351B` | BREATH_OF_FIRE_2_TEXT | 65 | 86 |  |  |  |
| `0x29355C` | `$E9:355C` | BREATH_OF_FIRE_2_TEXT | 144 | 198 |  |  |  |
| `0x2935EC` | `$E9:35EC` | BREATH_OF_FIRE_2_TEXT | 34 | 44 |  |  |  |
| `0x29360E` | `$E9:360E` | BREATH_OF_FIRE_2_TEXT | 61 | 70 |  |  |  |
| `0x29364B` | `$E9:364B` | BREATH_OF_FIRE_2_TEXT | 37 | 43 |  |  |  |
| `0x293670` | `$E9:3670` | BREATH_OF_FIRE_2_TEXT | 35 | 40 |  |  |  |
| `0x293693` | `$E9:3693` | BREATH_OF_FIRE_2_TEXT | 104 | 134 |  |  |  |
| `0x2936FB` | `$E9:36FB` | BREATH_OF_FIRE_2_TEXT | 88 | 114 |  |  |  |
| `0x293753` | `$E9:3753` | BREATH_OF_FIRE_2_TEXT | 66 | 91 |  |  |  |
| `0x293795` | `$E9:3795` | BREATH_OF_FIRE_2_TEXT | 94 | 125 |  |  |  |
| `0x2937F3` | `$E9:37F3` | BREATH_OF_FIRE_2_TEXT | 122 | 171 |  |  |  |
| `0x29386D` | `$E9:386D` | BREATH_OF_FIRE_2_TEXT | 87 | 115 |  |  |  |
| `0x2938C4` | `$E9:38C4` | BREATH_OF_FIRE_2_TEXT | 73 | 94 |  |  |  |
| `0x29390D` | `$E9:390D` | BREATH_OF_FIRE_2_TEXT | 105 | 133 |  |  |  |
| `0x293976` | `$E9:3976` | BREATH_OF_FIRE_2_TEXT | 70 | 92 |  |  |  |
| `0x2939BC` | `$E9:39BC` | BREATH_OF_FIRE_2_TEXT | 51 | 62 |  |  |  |
| `0x2939EF` | `$E9:39EF` | BREATH_OF_FIRE_2_TEXT | 54 | 83 |  |  |  |
| `0x293A25` | `$E9:3A25` | BREATH_OF_FIRE_2_TEXT | 112 | 145 |  |  |  |
| `0x293A95` | `$E9:3A95` | BREATH_OF_FIRE_2_TEXT | 77 | 94 |  |  |  |
| `0x293AE2` | `$E9:3AE2` | BREATH_OF_FIRE_2_TEXT | 60 | 80 |  |  |  |
| `0x293B1E` | `$E9:3B1E` | BREATH_OF_FIRE_2_TEXT | 60 | 89 |  |  |  |
| `0x293B5A` | `$E9:3B5A` | BREATH_OF_FIRE_2_TEXT | 181 | 234 |  |  |  |
| `0x293BBA` | `$E9:3BBA` | BREATH_OF_FIRE_2_TEXT | 85 | 119 |  |  |  |
| `0x293C0F` | `$E9:3C0F` | BREATH_OF_FIRE_2_TEXT | 41 | 49 |  |  |  |
| `0x293C38` | `$E9:3C38` | BREATH_OF_FIRE_2_TEXT | 168 | 201 |  |  |  |
| `0x293CE0` | `$E9:3CE0` | BREATH_OF_FIRE_2_TEXT | 56 | 74 |  |  |  |
| `0x293D18` | `$E9:3D18` | BREATH_OF_FIRE_2_TEXT | 72 | 87 |  |  |  |
| `0x293D60` | `$E9:3D60` | BREATH_OF_FIRE_2_TEXT | 111 | 138 |  |  |  |
| `0x293DCF` | `$E9:3DCF` | BREATH_OF_FIRE_2_TEXT | 60 | 70 |  |  |  |
| `0x293E0B` | `$E9:3E0B` | BREATH_OF_FIRE_2_TEXT | 71 | 101 |  |  |  |
| `0x293E52` | `$E9:3E52` | BREATH_OF_FIRE_2_TEXT | 91 | 124 |  |  |  |
| `0x293EAD` | `$E9:3EAD` | BREATH_OF_FIRE_2_TEXT | 120 | 158 |  |  |  |
| `0x293F25` | `$E9:3F25` | BREATH_OF_FIRE_2_TEXT | 70 | 93 |  |  |  |
| `0x293F6B` | `$E9:3F6B` | BREATH_OF_FIRE_2_TEXT | 79 | 103 |  |  |  |
| `0x293FBA` | `$E9:3FBA` | BREATH_OF_FIRE_2_TEXT | 41 | 60 |  |  |  |
| `0x293FE3` | `$E9:3FE3` | BREATH_OF_FIRE_2_TEXT | 34 | 45 |  |  |  |
| `0x294005` | `$E9:4005` | BREATH_OF_FIRE_2_TEXT | 84 | 111 |  |  |  |
| `0x294059` | `$E9:4059` | BREATH_OF_FIRE_2_TEXT | 20 | 20 |  |  |  |
| `0x29406D` | `$E9:406D` | BREATH_OF_FIRE_2_TEXT | 50 | 65 |  |  |  |
| `0x29409F` | `$E9:409F` | BREATH_OF_FIRE_2_TEXT | 7 | 8 |  |  |  |
| `0x2940A6` | `$E9:40A6` | BREATH_OF_FIRE_2_TEXT | 41 | 45 |  |  |  |
| `0x2940CF` | `$E9:40CF` | BREATH_OF_FIRE_2_TEXT | 82 | 95 |  |  |  |
| `0x294121` | `$E9:4121` | BREATH_OF_FIRE_2_TEXT | 98 | 120 |  |  |  |
| `0x294183` | `$E9:4183` | BREATH_OF_FIRE_2_TEXT | 178 | 216 |  |  |  |
| `0x294235` | `$E9:4235` | BREATH_OF_FIRE_2_TEXT | 276 | 369 |  |  |  |
| `0x2942B9` | `$E9:42B9` | BREATH_OF_FIRE_2_TEXT | 144 | 197 |  |  |  |
| `0x294349` | `$E9:4349` | BREATH_OF_FIRE_2_TEXT | 41 | 53 |  |  |  |
| `0x294372` | `$E9:4372` | BREATH_OF_FIRE_2_TEXT | 26 | 33 |  |  |  |
| `0x29438C` | `$E9:438C` | BREATH_OF_FIRE_2_TEXT | 109 | 136 |  |  |  |
| `0x2943F9` | `$E9:43F9` | BREATH_OF_FIRE_2_TEXT | 30 | 37 |  |  |  |
| `0x294417` | `$E9:4417` | BREATH_OF_FIRE_2_TEXT | 120 | 156 |  |  |  |
| `0x29448F` | `$E9:448F` | BREATH_OF_FIRE_2_TEXT | 111 | 141 |  |  |  |
| `0x2944FE` | `$E9:44FE` | BREATH_OF_FIRE_2_TEXT | 36 | 46 |  |  |  |
| `0x294522` | `$E9:4522` | BREATH_OF_FIRE_2_TEXT | 146 | 182 |  |  |  |
| `0x2945B4` | `$E9:45B4` | BREATH_OF_FIRE_2_TEXT | 31 | 34 |  |  |  |
| `0x2945D3` | `$E9:45D3` | BREATH_OF_FIRE_2_TEXT | 38 | 58 |  |  |  |
| `0x2945F9` | `$E9:45F9` | BREATH_OF_FIRE_2_TEXT | 138 | 164 |  |  |  |
| `0x294683` | `$E9:4683` | BREATH_OF_FIRE_2_TEXT | 44 | 57 |  |  |  |
| `0x2946AF` | `$E9:46AF` | BREATH_OF_FIRE_2_TEXT | 120 | 175 |  |  |  |
| `0x294727` | `$E9:4727` | BREATH_OF_FIRE_2_TEXT | 34 | 42 |  |  |  |
| `0x294749` | `$E9:4749` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x294760` | `$E9:4760` | BREATH_OF_FIRE_2_TEXT | 31 | 34 |  |  |  |
| `0x29477F` | `$E9:477F` | BREATH_OF_FIRE_2_TEXT | 32 | 32 |  |  |  |
| `0x29479F` | `$E9:479F` | BREATH_OF_FIRE_2_TEXT | 86 | 112 |  |  |  |
| `0x2947F5` | `$E9:47F5` | BREATH_OF_FIRE_2_TEXT | 99 | 134 |  |  |  |
| `0x294858` | `$E9:4858` | BREATH_OF_FIRE_2_TEXT | 60 | 70 |  |  |  |
| `0x294894` | `$E9:4894` | BREATH_OF_FIRE_2_TEXT | 16 | 21 |  |  |  |
| `0x2948A4` | `$E9:48A4` | BREATH_OF_FIRE_2_TEXT | 107 | 132 |  |  |  |
| `0x29490F` | `$E9:490F` | BREATH_OF_FIRE_2_TEXT | 42 | 54 |  |  |  |
| `0x294939` | `$E9:4939` | BREATH_OF_FIRE_2_TEXT | 138 | 174 |  |  |  |
| `0x2949C3` | `$E9:49C3` | BREATH_OF_FIRE_2_TEXT | 38 | 54 |  |  |  |
| `0x2949E9` | `$E9:49E9` | BREATH_OF_FIRE_2_TEXT | 108 | 144 |  |  |  |
| `0x294A55` | `$E9:4A55` | BREATH_OF_FIRE_2_TEXT | 86 | 103 |  |  |  |
| `0x294AAB` | `$E9:4AAB` | BREATH_OF_FIRE_2_TEXT | 27 | 31 |  |  |  |
| `0x294AC6` | `$E9:4AC6` | BREATH_OF_FIRE_2_TEXT | 98 | 122 |  |  |  |
| `0x294B28` | `$E9:4B28` | BREATH_OF_FIRE_2_TEXT | 91 | 114 |  |  |  |
| `0x294B83` | `$E9:4B83` | BREATH_OF_FIRE_2_TEXT | 206 | 276 |  |  |  |
| `0x294C51` | `$E9:4C51` | BREATH_OF_FIRE_2_TEXT | 124 | 144 |  |  |  |
| `0x294CCD` | `$E9:4CCD` | BREATH_OF_FIRE_2_TEXT | 177 | 237 |  |  |  |
| `0x294D7E` | `$E9:4D7E` | BREATH_OF_FIRE_2_TEXT | 78 | 105 |  |  |  |
| `0x294DCC` | `$E9:4DCC` | BREATH_OF_FIRE_2_TEXT | 142 | 181 |  |  |  |
| `0x294E5A` | `$E9:4E5A` | BREATH_OF_FIRE_2_TEXT | 124 | 156 |  |  |  |
| `0x294ED6` | `$E9:4ED6` | BREATH_OF_FIRE_2_TEXT | 114 | 131 |  |  |  |
| `0x294F48` | `$E9:4F48` | BREATH_OF_FIRE_2_TEXT | 143 | 174 |  |  |  |
| `0x294FD7` | `$E9:4FD7` | BREATH_OF_FIRE_2_TEXT | 32 | 42 |  |  |  |
| `0x294FF7` | `$E9:4FF7` | BREATH_OF_FIRE_2_TEXT | 133 | 159 |  |  |  |
| `0x29507C` | `$E9:507C` | BREATH_OF_FIRE_2_TEXT | 66 | 78 |  |  |  |
| `0x2950BE` | `$E9:50BE` | BREATH_OF_FIRE_2_TEXT | 29 | 30 |  |  |  |
| `0x2950DB` | `$E9:50DB` | BREATH_OF_FIRE_2_TEXT | 117 | 148 |  |  |  |
| `0x295150` | `$E9:5150` | BREATH_OF_FIRE_2_TEXT | 27 | 28 |  |  |  |
| `0x29516B` | `$E9:516B` | BREATH_OF_FIRE_2_TEXT | 83 | 101 |  |  |  |
| `0x2951BE` | `$E9:51BE` | BREATH_OF_FIRE_2_TEXT | 73 | 91 |  |  |  |
| `0x295207` | `$E9:5207` | BREATH_OF_FIRE_2_TEXT | 50 | 58 |  |  |  |
| `0x295239` | `$E9:5239` | BREATH_OF_FIRE_2_TEXT | 97 | 109 |  |  |  |
| `0x29529A` | `$E9:529A` | BREATH_OF_FIRE_2_TEXT | 136 | 168 |  |  |  |
| `0x295322` | `$E9:5322` | BREATH_OF_FIRE_2_TEXT | 47 | 53 |  |  |  |
| `0x295351` | `$E9:5351` | BREATH_OF_FIRE_2_TEXT | 77 | 122 |  |  |  |
| `0x29539E` | `$E9:539E` | BREATH_OF_FIRE_2_TEXT | 129 | 170 |  |  |  |
| `0x29541F` | `$E9:541F` | BREATH_OF_FIRE_2_TEXT | 238 | 305 |  |  |  |
| `0x29550D` | `$E9:550D` | BREATH_OF_FIRE_2_TEXT | 35 | 44 |  |  |  |
| `0x295530` | `$E9:5530` | BREATH_OF_FIRE_2_TEXT | 129 | 168 |  |  |  |
| `0x2955B1` | `$E9:55B1` | BREATH_OF_FIRE_2_TEXT | 230 | 297 |  |  |  |
| `0x295697` | `$E9:5697` | BREATH_OF_FIRE_2_TEXT | 131 | 163 |  |  |  |
| `0x29571A` | `$E9:571A` | BREATH_OF_FIRE_2_TEXT | 101 | 123 |  |  |  |
| `0x29577F` | `$E9:577F` | BREATH_OF_FIRE_2_TEXT | 44 | 64 |  |  |  |
| `0x2957AB` | `$E9:57AB` | BREATH_OF_FIRE_2_TEXT | 139 | 170 |  |  |  |
| `0x295836` | `$E9:5836` | BREATH_OF_FIRE_2_TEXT | 83 | 109 |  |  |  |
| `0x295889` | `$E9:5889` | BREATH_OF_FIRE_2_TEXT | 49 | 55 |  |  |  |
| `0x2958BA` | `$E9:58BA` | BREATH_OF_FIRE_2_TEXT | 102 | 116 |  |  |  |
| `0x295920` | `$E9:5920` | BREATH_OF_FIRE_2_TEXT | 134 | 171 |  |  |  |
| `0x2959A6` | `$E9:59A6` | BREATH_OF_FIRE_2_TEXT | 46 | 59 |  |  |  |
| `0x2959D4` | `$E9:59D4` | BREATH_OF_FIRE_2_TEXT | 71 | 89 |  |  |  |
| `0x295A1B` | `$E9:5A1B` | BREATH_OF_FIRE_2_TEXT | 133 | 162 |  |  |  |
| `0x295AA0` | `$E9:5AA0` | BREATH_OF_FIRE_2_TEXT | 69 | 83 |  |  |  |
| `0x295AE5` | `$E9:5AE5` | BREATH_OF_FIRE_2_TEXT | 43 | 48 |  |  |  |
| `0x295B10` | `$E9:5B10` | BREATH_OF_FIRE_2_TEXT | 50 | 69 |  |  |  |
| `0x295B42` | `$E9:5B42` | BREATH_OF_FIRE_2_TEXT | 98 | 122 |  |  |  |
| `0x295BA4` | `$E9:5BA4` | BREATH_OF_FIRE_2_TEXT | 53 | 72 |  |  |  |
| `0x295BD9` | `$E9:5BD9` | BREATH_OF_FIRE_2_TEXT | 104 | 121 |  |  |  |
| `0x295C41` | `$E9:5C41` | BREATH_OF_FIRE_2_TEXT | 48 | 62 |  |  |  |
| `0x295CA7` | `$E9:5CA7` | BREATH_OF_FIRE_2_TEXT | 80 | 99 |  |  |  |
| `0x295CF7` | `$E9:5CF7` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x295D11` | `$E9:5D11` | BREATH_OF_FIRE_2_TEXT | 93 | 122 |  |  |  |
| `0x295D57` | `$E9:5D57` | BREATH_OF_FIRE_2_TEXT | 23 | 29 |  |  |  |
| `0x295D6E` | `$E9:5D6E` | BREATH_OF_FIRE_2_TEXT | 115 | 151 |  |  |  |
| `0x295DB7` | `$E9:5DB7` | BREATH_OF_FIRE_2_TEXT | 42 | 52 |  |  |  |
| `0x295DE1` | `$E9:5DE1` | BREATH_OF_FIRE_2_TEXT | 105 | 133 |  |  |  |
| `0x295E4A` | `$E9:5E4A` | BREATH_OF_FIRE_2_TEXT | 50 | 58 |  |  |  |
| `0x295E7C` | `$E9:5E7C` | BREATH_OF_FIRE_2_TEXT | 51 | 63 |  |  |  |
| `0x295EAF` | `$E9:5EAF` | BREATH_OF_FIRE_2_TEXT | 67 | 83 |  |  |  |
| `0x295EF2` | `$E9:5EF2` | BREATH_OF_FIRE_2_TEXT | 22 | 25 |  |  |  |
| `0x295F08` | `$E9:5F08` | BREATH_OF_FIRE_2_TEXT | 52 | 68 |  |  |  |
| `0x295F3C` | `$E9:5F3C` | BREATH_OF_FIRE_2_TEXT | 26 | 29 |  |  |  |
| `0x295F56` | `$E9:5F56` | BREATH_OF_FIRE_2_TEXT | 79 | 99 |  |  |  |
| `0x295FA5` | `$E9:5FA5` | BREATH_OF_FIRE_2_TEXT | 50 | 62 |  |  |  |
| `0x295FD7` | `$E9:5FD7` | BREATH_OF_FIRE_2_TEXT | 58 | 75 |  |  |  |
| `0x296011` | `$E9:6011` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x296025` | `$E9:6025` | BREATH_OF_FIRE_2_TEXT | 66 | 76 |  |  |  |
| `0x296067` | `$E9:6067` | BREATH_OF_FIRE_2_TEXT | 56 | 70 |  |  |  |
| `0x29609F` | `$E9:609F` | BREATH_OF_FIRE_2_TEXT | 17 | 18 |  |  |  |
| `0x2960B0` | `$E9:60B0` | BREATH_OF_FIRE_2_TEXT | 53 | 70 |  |  |  |
| `0x2960E5` | `$E9:60E5` | BREATH_OF_FIRE_2_TEXT | 131 | 155 |  |  |  |
| `0x296168` | `$E9:6168` | BREATH_OF_FIRE_2_TEXT | 73 | 93 |  |  |  |
| `0x2961B1` | `$E9:61B1` | BREATH_OF_FIRE_2_TEXT | 106 | 130 |  |  |  |
| `0x29621B` | `$E9:621B` | BREATH_OF_FIRE_2_TEXT | 164 | 207 |  |  |  |
| `0x2962BF` | `$E9:62BF` | BREATH_OF_FIRE_2_TEXT | 16 | 22 |  |  |  |
| `0x2962CF` | `$E9:62CF` | BREATH_OF_FIRE_2_TEXT | 169 | 208 |  |  |  |
| `0x296378` | `$E9:6378` | BREATH_OF_FIRE_2_TEXT | 13 | 18 |  |  |  |
| `0x296385` | `$E9:6385` | BREATH_OF_FIRE_2_TEXT | 55 | 66 |  |  |  |
| `0x2963BC` | `$E9:63BC` | BREATH_OF_FIRE_2_TEXT | 26 | 29 |  |  |  |
| `0x2963D6` | `$E9:63D6` | BREATH_OF_FIRE_2_TEXT | 44 | 56 |  |  |  |
| `0x296402` | `$E9:6402` | BREATH_OF_FIRE_2_TEXT | 69 | 92 |  |  |  |
| `0x296447` | `$E9:6447` | BREATH_OF_FIRE_2_TEXT | 62 | 75 |  |  |  |
| `0x296485` | `$E9:6485` | BREATH_OF_FIRE_2_TEXT | 62 | 68 |  |  |  |
| `0x2964C3` | `$E9:64C3` | BREATH_OF_FIRE_2_TEXT | 196 | 245 |  |  |  |
| `0x296587` | `$E9:6587` | BREATH_OF_FIRE_2_TEXT | 89 | 108 |  |  |  |
| `0x2965E0` | `$E9:65E0` | BREATH_OF_FIRE_2_TEXT | 132 | 146 |  |  |  |
| `0x296664` | `$E9:6664` | BREATH_OF_FIRE_2_TEXT | 33 | 46 |  |  |  |
| `0x296685` | `$E9:6685` | BREATH_OF_FIRE_2_TEXT | 13 | 14 |  |  |  |
| `0x296692` | `$E9:6692` | BREATH_OF_FIRE_2_TEXT | 27 | 31 |  |  |  |
| `0x2966AD` | `$E9:66AD` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2966C0` | `$E9:66C0` | BREATH_OF_FIRE_2_TEXT | 65 | 89 |  |  |  |
| `0x296701` | `$E9:6701` | BREATH_OF_FIRE_2_TEXT | 49 | 58 |  |  |  |
| `0x296732` | `$E9:6732` | BREATH_OF_FIRE_2_TEXT | 134 | 167 |  |  |  |
| `0x2967B8` | `$E9:67B8` | BREATH_OF_FIRE_2_TEXT | 121 | 149 |  |  |  |
| `0x296831` | `$E9:6831` | BREATH_OF_FIRE_2_TEXT | 92 | 108 |  |  |  |
| `0x29688D` | `$E9:688D` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x29689F` | `$E9:689F` | BREATH_OF_FIRE_2_TEXT | 9 | 10 |  |  |  |
| `0x2968A8` | `$E9:68A8` | BREATH_OF_FIRE_2_TEXT | 114 | 141 |  |  |  |
| `0x29691A` | `$E9:691A` | BREATH_OF_FIRE_2_TEXT | 36 | 49 |  |  |  |
| `0x29693E` | `$E9:693E` | BREATH_OF_FIRE_2_TEXT | 61 | 67 |  |  |  |
| `0x29697B` | `$E9:697B` | BREATH_OF_FIRE_2_TEXT | 174 | 231 |  |  |  |
| `0x296A29` | `$E9:6A29` | BREATH_OF_FIRE_2_TEXT | 148 | 196 |  |  |  |
| `0x296A8D` | `$E9:6A8D` | BREATH_OF_FIRE_2_TEXT | 48 | 64 |  |  |  |
| `0x296ABD` | `$E9:6ABD` | BREATH_OF_FIRE_2_TEXT | 39 | 49 |  |  |  |
| `0x296AE4` | `$E9:6AE4` | BREATH_OF_FIRE_2_TEXT | 66 | 78 |  |  |  |
| `0x296B26` | `$E9:6B26` | BREATH_OF_FIRE_2_TEXT | 23 | 29 |  |  |  |
| `0x296B3D` | `$E9:6B3D` | BREATH_OF_FIRE_2_TEXT | 91 | 119 |  |  |  |
| `0x296B98` | `$E9:6B98` | BREATH_OF_FIRE_2_TEXT | 52 | 68 |  |  |  |
| `0x296BCC` | `$E9:6BCC` | BREATH_OF_FIRE_2_TEXT | 55 | 66 |  |  |  |
| `0x296C03` | `$E9:6C03` | BREATH_OF_FIRE_2_TEXT | 68 | 77 |  |  |  |
| `0x296C47` | `$E9:6C47` | BREATH_OF_FIRE_2_TEXT | 84 | 104 |  |  |  |
| `0x296C9B` | `$E9:6C9B` | BREATH_OF_FIRE_2_TEXT | 77 | 92 |  |  |  |
| `0x296CE8` | `$E9:6CE8` | BREATH_OF_FIRE_2_TEXT | 69 | 80 |  |  |  |
| `0x296D2D` | `$E9:6D2D` | BREATH_OF_FIRE_2_TEXT | 98 | 115 |  |  |  |
| `0x296D8F` | `$E9:6D8F` | BREATH_OF_FIRE_2_TEXT | 8 | 12 |  |  |  |
| `0x296D97` | `$E9:6D97` | BREATH_OF_FIRE_2_TEXT | 83 | 100 |  |  |  |
| `0x296DEA` | `$E9:6DEA` | BREATH_OF_FIRE_2_TEXT | 111 | 140 |  |  |  |
| `0x296E59` | `$E9:6E59` | BREATH_OF_FIRE_2_TEXT | 16 | 16 |  |  |  |
| `0x296E69` | `$E9:6E69` | BREATH_OF_FIRE_2_TEXT | 51 | 63 |  |  |  |
| `0x296E9C` | `$E9:6E9C` | BREATH_OF_FIRE_2_TEXT | 183 | 228 |  |  |  |
| `0x296F53` | `$E9:6F53` | BREATH_OF_FIRE_2_TEXT | 19 | 26 |  |  |  |
| `0x296F66` | `$E9:6F66` | BREATH_OF_FIRE_2_TEXT | 42 | 53 |  |  |  |
| `0x296F90` | `$E9:6F90` | BREATH_OF_FIRE_2_TEXT | 43 | 55 |  |  |  |
| `0x296FBB` | `$E9:6FBB` | BREATH_OF_FIRE_2_TEXT | 46 | 51 |  |  |  |
| `0x296FE9` | `$E9:6FE9` | BREATH_OF_FIRE_2_TEXT | 49 | 62 |  |  |  |
| `0x29701A` | `$E9:701A` | BREATH_OF_FIRE_2_TEXT | 53 | 71 |  |  |  |
| `0x29704F` | `$E9:704F` | BREATH_OF_FIRE_2_TEXT | 164 | 203 |  |  |  |
| `0x2970F3` | `$E9:70F3` | BREATH_OF_FIRE_2_TEXT | 74 | 95 |  |  |  |
| `0x29713D` | `$E9:713D` | BREATH_OF_FIRE_2_TEXT | 48 | 63 |  |  |  |
| `0x29716D` | `$E9:716D` | BREATH_OF_FIRE_2_TEXT | 291 | 384 |  |  |  |
| `0x297290` | `$E9:7290` | BREATH_OF_FIRE_2_TEXT | 49 | 56 |  |  |  |
| `0x2972C1` | `$E9:72C1` | BREATH_OF_FIRE_2_TEXT | 56 | 67 |  |  |  |
| `0x2972F9` | `$E9:72F9` | BREATH_OF_FIRE_2_TEXT | 44 | 61 |  |  |  |
| `0x297325` | `$E9:7325` | BREATH_OF_FIRE_2_TEXT | 13 | 17 |  |  |  |
| `0x297332` | `$E9:7332` | BREATH_OF_FIRE_2_TEXT | 55 | 69 |  |  |  |
| `0x297369` | `$E9:7369` | BREATH_OF_FIRE_2_TEXT | 64 | 96 |  |  |  |
| `0x2973A9` | `$E9:73A9` | BREATH_OF_FIRE_2_TEXT | 14 | 17 |  |  |  |
| `0x2973B7` | `$E9:73B7` | BREATH_OF_FIRE_2_TEXT | 71 | 90 |  |  |  |
| `0x2973FE` | `$E9:73FE` | BREATH_OF_FIRE_2_TEXT | 120 | 140 |  |  |  |
| `0x297476` | `$E9:7476` | BREATH_OF_FIRE_2_TEXT | 213 | 265 |  |  |  |
| `0x2974C1` | `$E9:74C1` | BREATH_OF_FIRE_2_TEXT | 138 | 173 |  |  |  |
| `0x29754B` | `$E9:754B` | BREATH_OF_FIRE_2_TEXT | 39 | 44 |  |  |  |
| `0x297572` | `$E9:7572` | BREATH_OF_FIRE_2_TEXT | 152 | 185 |  |  |  |
| `0x29760A` | `$E9:760A` | BREATH_OF_FIRE_2_TEXT | 30 | 40 |  |  |  |
| `0x297628` | `$E9:7628` | BREATH_OF_FIRE_2_TEXT | 78 | 99 |  |  |  |
| `0x297676` | `$E9:7676` | BREATH_OF_FIRE_2_TEXT | 43 | 52 |  |  |  |
| `0x2976A1` | `$E9:76A1` | BREATH_OF_FIRE_2_TEXT | 67 | 82 |  |  |  |
| `0x2976E4` | `$E9:76E4` | BREATH_OF_FIRE_2_TEXT | 44 | 53 |  |  |  |
| `0x297710` | `$E9:7710` | BREATH_OF_FIRE_2_TEXT | 8 | 9 |  |  |  |
| `0x297718` | `$E9:7718` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x297731` | `$E9:7731` | BREATH_OF_FIRE_2_TEXT | 15 | 16 |  |  |  |
| `0x297740` | `$E9:7740` | BREATH_OF_FIRE_2_TEXT | 55 | 66 |  |  |  |
| `0x297777` | `$E9:7777` | BREATH_OF_FIRE_2_TEXT | 65 | 86 |  |  |  |
| `0x2977B8` | `$E9:77B8` | BREATH_OF_FIRE_2_TEXT | 27 | 29 |  |  |  |
| `0x2977D3` | `$E9:77D3` | BREATH_OF_FIRE_2_TEXT | 104 | 130 |  |  |  |
| `0x29783B` | `$E9:783B` | BREATH_OF_FIRE_2_TEXT | 87 | 111 |  |  |  |
| `0x297892` | `$E9:7892` | BREATH_OF_FIRE_2_TEXT | 125 | 148 |  |  |  |
| `0x29790F` | `$E9:790F` | BREATH_OF_FIRE_2_TEXT | 110 | 129 |  |  |  |
| `0x29797D` | `$E9:797D` | BREATH_OF_FIRE_2_TEXT | 65 | 78 |  |  |  |
| `0x2979BE` | `$E9:79BE` | BREATH_OF_FIRE_2_TEXT | 81 | 98 |  |  |  |
| `0x297A0F` | `$E9:7A0F` | BREATH_OF_FIRE_2_TEXT | 89 | 108 |  |  |  |
| `0x297A68` | `$E9:7A68` | BREATH_OF_FIRE_2_TEXT | 74 | 92 |  |  |  |
| `0x297AB2` | `$E9:7AB2` | BREATH_OF_FIRE_2_TEXT | 37 | 40 |  |  |  |
| `0x297AD7` | `$E9:7AD7` | BREATH_OF_FIRE_2_TEXT | 132 | 166 |  |  |  |
| `0x297B5B` | `$E9:7B5B` | BREATH_OF_FIRE_2_TEXT | 71 | 99 |  |  |  |
| `0x297BA2` | `$E9:7BA2` | BREATH_OF_FIRE_2_TEXT | 111 | 143 |  |  |  |
| `0x297C11` | `$E9:7C11` | BREATH_OF_FIRE_2_TEXT | 81 | 98 |  |  |  |
| `0x297C62` | `$E9:7C62` | BREATH_OF_FIRE_2_TEXT | 67 | 77 |  |  |  |
| `0x297CA5` | `$E9:7CA5` | BREATH_OF_FIRE_2_TEXT | 34 | 47 |  |  |  |
| `0x297CC7` | `$E9:7CC7` | BREATH_OF_FIRE_2_TEXT | 46 | 56 |  |  |  |
| `0x297CF5` | `$E9:7CF5` | BREATH_OF_FIRE_2_TEXT | 67 | 90 |  |  |  |
| `0x297D38` | `$E9:7D38` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x297D4F` | `$E9:7D4F` | BREATH_OF_FIRE_2_TEXT | 75 | 89 |  |  |  |
| `0x297D9A` | `$E9:7D9A` | BREATH_OF_FIRE_2_TEXT | 117 | 141 |  |  |  |
| `0x297E0F` | `$E9:7E0F` | BREATH_OF_FIRE_2_TEXT | 114 | 145 |  |  |  |
| `0x297E81` | `$E9:7E81` | BREATH_OF_FIRE_2_TEXT | 79 | 104 |  |  |  |
| `0x297ED0` | `$E9:7ED0` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x297EE6` | `$E9:7EE6` | BREATH_OF_FIRE_2_TEXT | 54 | 62 |  |  |  |
| `0x297F1C` | `$E9:7F1C` | BREATH_OF_FIRE_2_TEXT | 19 | 26 |  |  |  |
| `0x297F2F` | `$E9:7F2F` | BREATH_OF_FIRE_2_TEXT | 104 | 137 |  |  |  |
| `0x297F97` | `$E9:7F97` | BREATH_OF_FIRE_2_TEXT | 126 | 164 |  |  |  |
| `0x298015` | `$E9:8015` | BREATH_OF_FIRE_2_TEXT | 145 | 185 |  |  |  |
| `0x2980A6` | `$E9:80A6` | BREATH_OF_FIRE_2_TEXT | 50 | 63 |  |  |  |
| `0x2980D8` | `$E9:80D8` | BREATH_OF_FIRE_2_TEXT | 50 | 59 |  |  |  |
| `0x29810A` | `$E9:810A` | BREATH_OF_FIRE_2_TEXT | 40 | 47 |  |  |  |
| `0x298132` | `$E9:8132` | BREATH_OF_FIRE_2_TEXT | 69 | 84 |  |  |  |
| `0x298177` | `$E9:8177` | BREATH_OF_FIRE_2_TEXT | 67 | 89 |  |  |  |
| `0x2981BA` | `$E9:81BA` | BREATH_OF_FIRE_2_TEXT | 27 | 30 |  |  |  |
| `0x2981D5` | `$E9:81D5` | BREATH_OF_FIRE_2_TEXT | 36 | 46 |  |  |  |
| `0x2981F9` | `$E9:81F9` | BREATH_OF_FIRE_2_TEXT | 41 | 51 |  |  |  |
| `0x298222` | `$E9:8222` | BREATH_OF_FIRE_2_TEXT | 26 | 34 |  |  |  |
| `0x29823C` | `$E9:823C` | BREATH_OF_FIRE_2_TEXT | 22 | 29 |  |  |  |
| `0x298252` | `$E9:8252` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x29826C` | `$E9:826C` | BREATH_OF_FIRE_2_TEXT | 39 | 50 |  |  |  |
| `0x298293` | `$E9:8293` | BREATH_OF_FIRE_2_TEXT | 28 | 29 |  |  |  |
| `0x2982AF` | `$E9:82AF` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x2982C9` | `$E9:82C9` | BREATH_OF_FIRE_2_TEXT | 118 | 153 |  |  |  |
| `0x29833F` | `$E9:833F` | BREATH_OF_FIRE_2_TEXT | 75 | 101 |  |  |  |
| `0x29838A` | `$E9:838A` | BREATH_OF_FIRE_2_TEXT | 33 | 46 |  |  |  |
| `0x2983AB` | `$E9:83AB` | BREATH_OF_FIRE_2_TEXT | 65 | 85 |  |  |  |
| `0x2983EC` | `$E9:83EC` | BREATH_OF_FIRE_2_TEXT | 68 | 102 |  |  |  |
| `0x298430` | `$E9:8430` | BREATH_OF_FIRE_2_TEXT | 51 | 64 |  |  |  |
| `0x298463` | `$E9:8463` | BREATH_OF_FIRE_2_TEXT | 21 | 44 |  |  |  |
| `0x298478` | `$E9:8478` | BREATH_OF_FIRE_2_TEXT | 48 | 56 |  |  |  |
| `0x2984A8` | `$E9:84A8` | BREATH_OF_FIRE_2_TEXT | 47 | 61 |  |  |  |
| `0x2984D7` | `$E9:84D7` | BREATH_OF_FIRE_2_TEXT | 47 | 57 |  |  |  |
| `0x298506` | `$E9:8506` | BREATH_OF_FIRE_2_TEXT | 41 | 57 |  |  |  |
| `0x29852F` | `$E9:852F` | BREATH_OF_FIRE_2_TEXT | 26 | 36 |  |  |  |
| `0x298549` | `$E9:8549` | BREATH_OF_FIRE_2_TEXT | 72 | 97 |  |  |  |
| `0x298591` | `$E9:8591` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x2985A6` | `$E9:85A6` | BREATH_OF_FIRE_2_TEXT | 41 | 47 |  |  |  |
| `0x2985CF` | `$E9:85CF` | BREATH_OF_FIRE_2_TEXT | 49 | 63 |  |  |  |
| `0x298600` | `$E9:8600` | BREATH_OF_FIRE_2_TEXT | 59 | 76 |  |  |  |
| `0x29863B` | `$E9:863B` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x298647` | `$E9:8647` | BREATH_OF_FIRE_2_TEXT | 113 | 138 |  |  |  |
| `0x2986B8` | `$E9:86B8` | BREATH_OF_FIRE_2_TEXT | 26 | 42 |  |  |  |
| `0x2986D2` | `$E9:86D2` | BREATH_OF_FIRE_2_TEXT | 77 | 99 |  |  |  |
| `0x29871F` | `$E9:871F` | BREATH_OF_FIRE_2_TEXT | 10 | 10 |  |  |  |
| `0x298729` | `$E9:8729` | BREATH_OF_FIRE_2_TEXT | 91 | 115 |  |  |  |
| `0x298784` | `$E9:8784` | BREATH_OF_FIRE_2_TEXT | 199 | 253 |  |  |  |
| `0x29884B` | `$E9:884B` | BREATH_OF_FIRE_2_TEXT | 256 | 337 |  |  |  |
| `0x2988B3` | `$E9:88B3` | BREATH_OF_FIRE_2_TEXT | 152 | 193 |  |  |  |
| `0x29894B` | `$E9:894B` | BREATH_OF_FIRE_2_TEXT | 57 | 81 |  |  |  |
| `0x298984` | `$E9:8984` | BREATH_OF_FIRE_2_TEXT | 71 | 100 |  |  |  |
| `0x2989CB` | `$E9:89CB` | BREATH_OF_FIRE_2_TEXT | 64 | 83 |  |  |  |
| `0x298A0B` | `$E9:8A0B` | BREATH_OF_FIRE_2_TEXT | 65 | 81 |  |  |  |
| `0x298A4C` | `$E9:8A4C` | BREATH_OF_FIRE_2_TEXT | 65 | 79 |  |  |  |
| `0x298A8D` | `$E9:8A8D` | BREATH_OF_FIRE_2_TEXT | 87 | 115 |  |  |  |
| `0x298AE4` | `$E9:8AE4` | BREATH_OF_FIRE_2_TEXT | 40 | 46 |  |  |  |
| `0x298B0C` | `$E9:8B0C` | BREATH_OF_FIRE_2_TEXT | 45 | 52 |  |  |  |
| `0x298B39` | `$E9:8B39` | BREATH_OF_FIRE_2_TEXT | 57 | 74 |  |  |  |
| `0x298B72` | `$E9:8B72` | BREATH_OF_FIRE_2_TEXT | 79 | 101 |  |  |  |
| `0x298BC1` | `$E9:8BC1` | BREATH_OF_FIRE_2_TEXT | 89 | 113 |  |  |  |
| `0x298C1A` | `$E9:8C1A` | BREATH_OF_FIRE_2_TEXT | 93 | 119 |  |  |  |
| `0x298C77` | `$E9:8C77` | BREATH_OF_FIRE_2_TEXT | 126 | 163 |  |  |  |
| `0x298CF5` | `$E9:8CF5` | BREATH_OF_FIRE_2_TEXT | 122 | 154 |  |  |  |
| `0x298D6F` | `$E9:8D6F` | BREATH_OF_FIRE_2_TEXT | 114 | 148 |  |  |  |
| `0x298DE1` | `$E9:8DE1` | BREATH_OF_FIRE_2_TEXT | 41 | 53 |  |  |  |
| `0x298E0A` | `$E9:8E0A` | BREATH_OF_FIRE_2_TEXT | 137 | 189 |  |  |  |
| `0x298E93` | `$E9:8E93` | BREATH_OF_FIRE_2_TEXT | 69 | 81 |  |  |  |
| `0x298ED8` | `$E9:8ED8` | BREATH_OF_FIRE_2_TEXT | 21 | 32 |  |  |  |
| `0x298EED` | `$E9:8EED` | BREATH_OF_FIRE_2_TEXT | 26 | 36 |  |  |  |
| `0x298F07` | `$E9:8F07` | BREATH_OF_FIRE_2_TEXT | 128 | 173 |  |  |  |
| `0x298F87` | `$E9:8F87` | BREATH_OF_FIRE_2_TEXT | 74 | 101 |  |  |  |
| `0x298FD1` | `$E9:8FD1` | BREATH_OF_FIRE_2_TEXT | 50 | 62 |  |  |  |
| `0x299003` | `$E9:9003` | BREATH_OF_FIRE_2_TEXT | 25 | 33 |  |  |  |
| `0x29901C` | `$E9:901C` | BREATH_OF_FIRE_2_TEXT | 63 | 75 |  |  |  |
| `0x29905B` | `$E9:905B` | BREATH_OF_FIRE_2_TEXT | 37 | 45 |  |  |  |
| `0x299080` | `$E9:9080` | BREATH_OF_FIRE_2_TEXT | 70 | 89 |  |  |  |
| `0x2990C6` | `$E9:90C6` | BREATH_OF_FIRE_2_TEXT | 68 | 89 |  |  |  |
| `0x29910A` | `$E9:910A` | BREATH_OF_FIRE_2_TEXT | 80 | 111 |  |  |  |
| `0x29915A` | `$E9:915A` | BREATH_OF_FIRE_2_TEXT | 67 | 83 |  |  |  |
| `0x29919D` | `$E9:919D` | BREATH_OF_FIRE_2_TEXT | 51 | 66 |  |  |  |
| `0x2991D0` | `$E9:91D0` | BREATH_OF_FIRE_2_TEXT | 39 | 53 |  |  |  |
| `0x2991F7` | `$E9:91F7` | BREATH_OF_FIRE_2_TEXT | 93 | 126 |  |  |  |
| `0x299254` | `$E9:9254` | BREATH_OF_FIRE_2_TEXT | 121 | 161 |  |  |  |
| `0x2992CD` | `$E9:92CD` | BREATH_OF_FIRE_2_TEXT | 45 | 58 |  |  |  |
| `0x2992FA` | `$E9:92FA` | BREATH_OF_FIRE_2_TEXT | 23 | 37 |  |  |  |
| `0x299311` | `$E9:9311` | BREATH_OF_FIRE_2_TEXT | 57 | 60 |  |  |  |
| `0x29934A` | `$E9:934A` | BREATH_OF_FIRE_2_TEXT | 49 | 63 |  |  |  |
| `0x29937B` | `$E9:937B` | BREATH_OF_FIRE_2_TEXT | 54 | 75 |  |  |  |
| `0x2993B1` | `$E9:93B1` | BREATH_OF_FIRE_2_TEXT | 93 | 129 |  |  |  |
| `0x29940E` | `$E9:940E` | BREATH_OF_FIRE_2_TEXT | 76 | 104 |  |  |  |
| `0x29945A` | `$E9:945A` | BREATH_OF_FIRE_2_TEXT | 83 | 120 |  |  |  |
| `0x2994AD` | `$E9:94AD` | BREATH_OF_FIRE_2_TEXT | 83 | 101 |  |  |  |
| `0x299500` | `$E9:9500` | BREATH_OF_FIRE_2_TEXT | 115 | 153 |  |  |  |
| `0x299573` | `$E9:9573` | BREATH_OF_FIRE_2_TEXT | 81 | 103 |  |  |  |
| `0x2995C4` | `$E9:95C4` | BREATH_OF_FIRE_2_TEXT | 56 | 71 |  |  |  |
| `0x2995FC` | `$E9:95FC` | BREATH_OF_FIRE_2_TEXT | 40 | 50 |  |  |  |
| `0x299624` | `$E9:9624` | BREATH_OF_FIRE_2_TEXT | 69 | 82 |  |  |  |
| `0x299669` | `$E9:9669` | BREATH_OF_FIRE_2_TEXT | 113 | 140 |  |  |  |
| `0x2996DA` | `$E9:96DA` | BREATH_OF_FIRE_2_TEXT | 44 | 55 |  |  |  |
| `0x299706` | `$E9:9706` | BREATH_OF_FIRE_2_TEXT | 72 | 78 |  |  |  |
| `0x29974E` | `$E9:974E` | BREATH_OF_FIRE_2_TEXT | 17 | 24 |  |  |  |
| `0x29975F` | `$E9:975F` | BREATH_OF_FIRE_2_TEXT | 87 | 104 |  |  |  |
| `0x2997B6` | `$E9:97B6` | BREATH_OF_FIRE_2_TEXT | 93 | 117 |  |  |  |
| `0x299813` | `$E9:9813` | BREATH_OF_FIRE_2_TEXT | 49 | 67 |  |  |  |
| `0x299844` | `$E9:9844` | BREATH_OF_FIRE_2_TEXT | 35 | 45 |  |  |  |
| `0x299867` | `$E9:9867` | BREATH_OF_FIRE_2_TEXT | 88 | 113 |  |  |  |
| `0x2998BF` | `$E9:98BF` | BREATH_OF_FIRE_2_TEXT | 46 | 53 |  |  |  |
| `0x2998ED` | `$E9:98ED` | BREATH_OF_FIRE_2_TEXT | 37 | 47 |  |  |  |
| `0x299912` | `$E9:9912` | BREATH_OF_FIRE_2_TEXT | 29 | 39 |  |  |  |
| `0x29992F` | `$E9:992F` | BREATH_OF_FIRE_2_TEXT | 69 | 84 |  |  |  |
| `0x299974` | `$E9:9974` | BREATH_OF_FIRE_2_TEXT | 86 | 107 |  |  |  |
| `0x2999CA` | `$E9:99CA` | BREATH_OF_FIRE_2_TEXT | 123 | 152 |  |  |  |
| `0x299A45` | `$E9:9A45` | BREATH_OF_FIRE_2_TEXT | 44 | 55 |  |  |  |
| `0x299A71` | `$E9:9A71` | BREATH_OF_FIRE_2_TEXT | 119 | 145 |  |  |  |
| `0x299AE8` | `$E9:9AE8` | BREATH_OF_FIRE_2_TEXT | 192 | 245 |  |  |  |
| `0x299BA8` | `$E9:9BA8` | BREATH_OF_FIRE_2_TEXT | 50 | 58 |  |  |  |
| `0x299BDA` | `$E9:9BDA` | BREATH_OF_FIRE_2_TEXT | 43 | 59 |  |  |  |
| `0x299C05` | `$E9:9C05` | BREATH_OF_FIRE_2_TEXT | 63 | 77 |  |  |  |
| `0x299C44` | `$E9:9C44` | BREATH_OF_FIRE_2_TEXT | 66 | 81 |  |  |  |
| `0x299C86` | `$E9:9C86` | BREATH_OF_FIRE_2_TEXT | 59 | 71 |  |  |  |
| `0x299CC1` | `$E9:9CC1` | BREATH_OF_FIRE_2_TEXT | 35 | 40 |  |  |  |
| `0x299CE4` | `$E9:9CE4` | BREATH_OF_FIRE_2_TEXT | 101 | 132 |  |  |  |
| `0x299D49` | `$E9:9D49` | BREATH_OF_FIRE_2_TEXT | 113 | 157 |  |  |  |
| `0x299DBA` | `$E9:9DBA` | BREATH_OF_FIRE_2_TEXT | 106 | 137 |  |  |  |
| `0x299E24` | `$E9:9E24` | BREATH_OF_FIRE_2_TEXT | 115 | 154 |  |  |  |
| `0x299E97` | `$E9:9E97` | BREATH_OF_FIRE_2_TEXT | 127 | 159 |  |  |  |
| `0x299F16` | `$E9:9F16` | BREATH_OF_FIRE_2_TEXT | 44 | 58 |  |  |  |
| `0x299F42` | `$E9:9F42` | BREATH_OF_FIRE_2_TEXT | 63 | 76 |  |  |  |
| `0x299F81` | `$E9:9F81` | BREATH_OF_FIRE_2_TEXT | 23 | 29 |  |  |  |
| `0x299F98` | `$E9:9F98` | BREATH_OF_FIRE_2_TEXT | 47 | 60 |  |  |  |
| `0x299FC7` | `$E9:9FC7` | BREATH_OF_FIRE_2_TEXT | 61 | 74 |  |  |  |
| `0x29A004` | `$E9:A004` | BREATH_OF_FIRE_2_TEXT | 88 | 110 |  |  |  |
| `0x29A05C` | `$E9:A05C` | BREATH_OF_FIRE_2_TEXT | 81 | 106 |  |  |  |
| `0x29A0AD` | `$E9:A0AD` | BREATH_OF_FIRE_2_TEXT | 55 | 62 |  |  |  |
| `0x29A0E4` | `$E9:A0E4` | BREATH_OF_FIRE_2_TEXT | 86 | 106 |  |  |  |
| `0x29A13A` | `$E9:A13A` | BREATH_OF_FIRE_2_TEXT | 101 | 113 |  |  |  |
| `0x29A19F` | `$E9:A19F` | BREATH_OF_FIRE_2_TEXT | 39 | 49 |  |  |  |
| `0x29A1C6` | `$E9:A1C6` | BREATH_OF_FIRE_2_TEXT | 60 | 74 |  |  |  |
| `0x29A202` | `$E9:A202` | BREATH_OF_FIRE_2_TEXT | 55 | 74 |  |  |  |
| `0x29A239` | `$E9:A239` | BREATH_OF_FIRE_2_TEXT | 43 | 56 |  |  |  |
| `0x29A264` | `$E9:A264` | BREATH_OF_FIRE_2_TEXT | 58 | 71 |  |  |  |
| `0x29A29E` | `$E9:A29E` | BREATH_OF_FIRE_2_TEXT | 37 | 44 |  |  |  |
| `0x29A2C3` | `$E9:A2C3` | BREATH_OF_FIRE_2_TEXT | 101 | 129 |  |  |  |
| `0x29A328` | `$E9:A328` | BREATH_OF_FIRE_2_TEXT | 75 | 98 |  |  |  |
| `0x29A373` | `$E9:A373` | BREATH_OF_FIRE_2_TEXT | 44 | 57 |  |  |  |
| `0x29A39F` | `$E9:A39F` | BREATH_OF_FIRE_2_TEXT | 67 | 87 |  |  |  |
| `0x29A3E2` | `$E9:A3E2` | BREATH_OF_FIRE_2_TEXT | 47 | 56 |  |  |  |
| `0x29A411` | `$E9:A411` | BREATH_OF_FIRE_2_TEXT | 39 | 52 |  |  |  |
| `0x29A438` | `$E9:A438` | BREATH_OF_FIRE_2_TEXT | 18 | 24 |  |  |  |
| `0x29A44A` | `$E9:A44A` | BREATH_OF_FIRE_2_TEXT | 31 | 34 |  |  |  |
| `0x29A469` | `$E9:A469` | BREATH_OF_FIRE_2_TEXT | 38 | 51 |  |  |  |
| `0x29A48F` | `$E9:A48F` | BREATH_OF_FIRE_2_TEXT | 128 | 161 |  |  |  |
| `0x29A50F` | `$E9:A50F` | BREATH_OF_FIRE_2_TEXT | 34 | 44 |  |  |  |
| `0x29A531` | `$E9:A531` | BREATH_OF_FIRE_2_TEXT | 25 | 32 |  |  |  |
| `0x29A54A` | `$E9:A54A` | BREATH_OF_FIRE_2_TEXT | 23 | 42 |  |  |  |
| `0x29A561` | `$E9:A561` | BREATH_OF_FIRE_2_TEXT | 31 | 40 |  |  |  |
| `0x29A580` | `$E9:A580` | BREATH_OF_FIRE_2_TEXT | 105 | 135 |  |  |  |
| `0x29A5E9` | `$E9:A5E9` | BREATH_OF_FIRE_2_TEXT | 76 | 108 |  |  |  |
| `0x29A635` | `$E9:A635` | BREATH_OF_FIRE_2_TEXT | 68 | 83 |  |  |  |
| `0x29A679` | `$E9:A679` | BREATH_OF_FIRE_2_TEXT | 41 | 58 |  |  |  |
| `0x29A6A2` | `$E9:A6A2` | BREATH_OF_FIRE_2_TEXT | 92 | 110 |  |  |  |
| `0x29A6FE` | `$E9:A6FE` | BREATH_OF_FIRE_2_TEXT | 67 | 86 |  |  |  |
| `0x29A741` | `$E9:A741` | BREATH_OF_FIRE_2_TEXT | 95 | 119 |  |  |  |
| `0x29A7A0` | `$E9:A7A0` | BREATH_OF_FIRE_2_TEXT | 90 | 109 |  |  |  |
| `0x29A7FA` | `$E9:A7FA` | BREATH_OF_FIRE_2_TEXT | 114 | 134 |  |  |  |
| `0x29A86C` | `$E9:A86C` | BREATH_OF_FIRE_2_TEXT | 101 | 118 |  |  |  |
| `0x29A8D1` | `$E9:A8D1` | BREATH_OF_FIRE_2_TEXT | 67 | 90 |  |  |  |
| `0x29A914` | `$E9:A914` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x29A92D` | `$E9:A92D` | BREATH_OF_FIRE_2_TEXT | 132 | 161 |  |  |  |
| `0x29A9B1` | `$E9:A9B1` | BREATH_OF_FIRE_2_TEXT | 124 | 145 |  |  |  |
| `0x29AA2D` | `$E9:AA2D` | BREATH_OF_FIRE_2_TEXT | 68 | 79 |  |  |  |
| `0x29AA71` | `$E9:AA71` | BREATH_OF_FIRE_2_TEXT | 61 | 72 |  |  |  |
| `0x29AAAE` | `$E9:AAAE` | BREATH_OF_FIRE_2_TEXT | 80 | 101 |  |  |  |
| `0x29AAFE` | `$E9:AAFE` | BREATH_OF_FIRE_2_TEXT | 56 | 70 |  |  |  |
| `0x29AB36` | `$E9:AB36` | BREATH_OF_FIRE_2_TEXT | 69 | 80 |  |  |  |
| `0x29AB7B` | `$E9:AB7B` | BREATH_OF_FIRE_2_TEXT | 40 | 44 |  |  |  |
| `0x29ABA3` | `$E9:ABA3` | BREATH_OF_FIRE_2_TEXT | 42 | 49 |  |  |  |
| `0x29ABCD` | `$E9:ABCD` | BREATH_OF_FIRE_2_TEXT | 48 | 59 |  |  |  |
| `0x29ABFD` | `$E9:ABFD` | BREATH_OF_FIRE_2_TEXT | 60 | 71 |  |  |  |
| `0x29AC39` | `$E9:AC39` | BREATH_OF_FIRE_2_TEXT | 93 | 109 |  |  |  |
| `0x29AC96` | `$E9:AC96` | BREATH_OF_FIRE_2_TEXT | 128 | 161 |  |  |  |
| `0x29AD16` | `$E9:AD16` | BREATH_OF_FIRE_2_TEXT | 75 | 97 |  |  |  |
| `0x29AD61` | `$E9:AD61` | BREATH_OF_FIRE_2_TEXT | 122 | 148 |  |  |  |
| `0x29ADDB` | `$E9:ADDB` | BREATH_OF_FIRE_2_TEXT | 28 | 35 |  |  |  |
| `0x29ADF7` | `$E9:ADF7` | BREATH_OF_FIRE_2_TEXT | 107 | 132 |  |  |  |
| `0x29AE62` | `$E9:AE62` | BREATH_OF_FIRE_2_TEXT | 60 | 79 |  |  |  |
| `0x29AE9E` | `$E9:AE9E` | BREATH_OF_FIRE_2_TEXT | 142 | 178 |  |  |  |
| `0x29AF2C` | `$E9:AF2C` | BREATH_OF_FIRE_2_TEXT | 93 | 114 |  |  |  |
| `0x29AF89` | `$E9:AF89` | BREATH_OF_FIRE_2_TEXT | 51 | 66 |  |  |  |
| `0x29AFBC` | `$E9:AFBC` | BREATH_OF_FIRE_2_TEXT | 79 | 93 |  |  |  |
| `0x29B00B` | `$E9:B00B` | BREATH_OF_FIRE_2_TEXT | 63 | 84 |  |  |  |
| `0x29B04A` | `$E9:B04A` | BREATH_OF_FIRE_2_TEXT | 53 | 66 |  |  |  |
| `0x29B07F` | `$E9:B07F` | BREATH_OF_FIRE_2_TEXT | 79 | 99 |  |  |  |
| `0x29B0CE` | `$E9:B0CE` | BREATH_OF_FIRE_2_TEXT | 70 | 88 |  |  |  |
| `0x29B114` | `$E9:B114` | BREATH_OF_FIRE_2_TEXT | 47 | 66 |  |  |  |
| `0x29B143` | `$E9:B143` | BREATH_OF_FIRE_2_TEXT | 55 | 79 |  |  |  |
| `0x29B17A` | `$E9:B17A` | BREATH_OF_FIRE_2_TEXT | 75 | 104 |  |  |  |
| `0x29B1C5` | `$E9:B1C5` | BREATH_OF_FIRE_2_TEXT | 246 | 333 |  |  |  |
| `0x29B2A4` | `$E9:B2A4` | BREATH_OF_FIRE_2_TEXT | 23 | 31 |  |  |  |
| `0x29B2BB` | `$E9:B2BB` | BREATH_OF_FIRE_2_TEXT | 43 | 52 |  |  |  |
| `0x29B2E6` | `$E9:B2E6` | BREATH_OF_FIRE_2_TEXT | 69 | 86 |  |  |  |
| `0x29B32B` | `$E9:B32B` | BREATH_OF_FIRE_2_TEXT | 59 | 72 |  |  |  |
| `0x29B366` | `$E9:B366` | BREATH_OF_FIRE_2_TEXT | 179 | 216 |  |  |  |
| `0x29B419` | `$E9:B419` | BREATH_OF_FIRE_2_TEXT | 78 | 98 |  |  |  |
| `0x29B467` | `$E9:B467` | BREATH_OF_FIRE_2_TEXT | 71 | 97 |  |  |  |
| `0x29B4AE` | `$E9:B4AE` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x29B4BF` | `$E9:B4BF` | BREATH_OF_FIRE_2_TEXT | 34 | 44 |  |  |  |
| `0x29B4E1` | `$E9:B4E1` | BREATH_OF_FIRE_2_TEXT | 50 | 65 |  |  |  |
| `0x29B513` | `$E9:B513` | BREATH_OF_FIRE_2_TEXT | 32 | 42 |  |  |  |
| `0x29B533` | `$E9:B533` | BREATH_OF_FIRE_2_TEXT | 82 | 110 |  |  |  |
| `0x29B585` | `$E9:B585` | BREATH_OF_FIRE_2_TEXT | 34 | 47 |  |  |  |
| `0x29B5A7` | `$E9:B5A7` | BREATH_OF_FIRE_2_TEXT | 52 | 62 |  |  |  |
| `0x29B5DB` | `$E9:B5DB` | BREATH_OF_FIRE_2_TEXT | 122 | 164 |  |  |  |
| `0x29B655` | `$E9:B655` | BREATH_OF_FIRE_2_TEXT | 111 | 130 |  |  |  |
| `0x29B6C4` | `$E9:B6C4` | BREATH_OF_FIRE_2_TEXT | 43 | 61 |  |  |  |
| `0x29B6EF` | `$E9:B6EF` | BREATH_OF_FIRE_2_TEXT | 109 | 135 |  |  |  |
| `0x29B75C` | `$E9:B75C` | BREATH_OF_FIRE_2_TEXT | 38 | 45 |  |  |  |
| `0x29B782` | `$E9:B782` | BREATH_OF_FIRE_2_TEXT | 135 | 170 |  |  |  |
| `0x29B809` | `$E9:B809` | BREATH_OF_FIRE_2_TEXT | 82 | 99 |  |  |  |
| `0x29B85B` | `$E9:B85B` | BREATH_OF_FIRE_2_TEXT | 51 | 67 |  |  |  |
| `0x29B88E` | `$E9:B88E` | BREATH_OF_FIRE_2_TEXT | 124 | 156 |  |  |  |
| `0x29B90A` | `$E9:B90A` | BREATH_OF_FIRE_2_TEXT | 128 | 158 |  |  |  |
| `0x29B98A` | `$E9:B98A` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x29B9E9` | `$E9:B9E9` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x29BA70` | `$E9:BA70` | BREATH_OF_FIRE_2_TEXT | 91 | 124 |  |  |  |
| `0x29BACB` | `$E9:BACB` | BREATH_OF_FIRE_2_TEXT | 119 | 164 |  |  |  |
| `0x29BB42` | `$E9:BB42` | BREATH_OF_FIRE_2_TEXT | 78 | 93 |  |  |  |
| `0x29BB90` | `$E9:BB90` | BREATH_OF_FIRE_2_TEXT | 95 | 112 |  |  |  |
| `0x29BBEF` | `$E9:BBEF` | BREATH_OF_FIRE_2_TEXT | 21 | 24 |  |  |  |
| `0x29BC04` | `$E9:BC04` | BREATH_OF_FIRE_2_TEXT | 29 | 35 |  |  |  |
| `0x29BC21` | `$E9:BC21` | BREATH_OF_FIRE_2_TEXT | 43 | 51 |  |  |  |
| `0x29BC4C` | `$E9:BC4C` | BREATH_OF_FIRE_2_TEXT | 55 | 67 |  |  |  |
| `0x29BC83` | `$E9:BC83` | BREATH_OF_FIRE_2_TEXT | 21 | 24 |  |  |  |
| `0x29BC98` | `$E9:BC98` | BREATH_OF_FIRE_2_TEXT | 52 | 64 |  |  |  |
| `0x29BCCC` | `$E9:BCCC` | BREATH_OF_FIRE_2_TEXT | 115 | 144 |  |  |  |
| `0x29BD3F` | `$E9:BD3F` | BREATH_OF_FIRE_2_TEXT | 96 | 120 |  |  |  |
| `0x29BD9F` | `$E9:BD9F` | BREATH_OF_FIRE_2_TEXT | 68 | 88 |  |  |  |
| `0x29BDE3` | `$E9:BDE3` | BREATH_OF_FIRE_2_TEXT | 63 | 79 |  |  |  |
| `0x29BE22` | `$E9:BE22` | BREATH_OF_FIRE_2_TEXT | 44 | 61 |  |  |  |
| `0x29BE4E` | `$E9:BE4E` | BREATH_OF_FIRE_2_TEXT | 58 | 81 |  |  |  |
| `0x29BE88` | `$E9:BE88` | BREATH_OF_FIRE_2_TEXT | 65 | 81 |  |  |  |
| `0x29BEC9` | `$E9:BEC9` | BREATH_OF_FIRE_2_TEXT | 83 | 100 |  |  |  |
| `0x29BF1C` | `$E9:BF1C` | BREATH_OF_FIRE_2_TEXT | 71 | 91 |  |  |  |
| `0x29BF63` | `$E9:BF63` | BREATH_OF_FIRE_2_TEXT | 67 | 80 |  |  |  |
| `0x29BFA6` | `$E9:BFA6` | BREATH_OF_FIRE_2_TEXT | 109 | 137 |  |  |  |
| `0x29C013` | `$E9:C013` | BREATH_OF_FIRE_2_TEXT | 83 | 111 |  |  |  |
| `0x29C066` | `$E9:C066` | BREATH_OF_FIRE_2_TEXT | 90 | 108 |  |  |  |
| `0x29C0C0` | `$E9:C0C0` | BREATH_OF_FIRE_2_TEXT | 15 | 16 |  |  |  |
| `0x29C0CF` | `$E9:C0CF` | BREATH_OF_FIRE_2_TEXT | 47 | 65 |  |  |  |
| `0x29C0FE` | `$E9:C0FE` | BREATH_OF_FIRE_2_TEXT | 78 | 100 |  |  |  |
| `0x29C14C` | `$E9:C14C` | BREATH_OF_FIRE_2_TEXT | 102 | 124 |  |  |  |
| `0x29C1B2` | `$E9:C1B2` | BREATH_OF_FIRE_2_TEXT | 155 | 202 |  |  |  |
| `0x29C24D` | `$E9:C24D` | BREATH_OF_FIRE_2_TEXT | 60 | 76 |  |  |  |
| `0x29C289` | `$E9:C289` | BREATH_OF_FIRE_2_TEXT | 94 | 142 |  |  |  |
| `0x29C2E7` | `$E9:C2E7` | BREATH_OF_FIRE_2_TEXT | 32 | 47 |  |  |  |
| `0x29C307` | `$E9:C307` | BREATH_OF_FIRE_2_TEXT | 61 | 83 |  |  |  |
| `0x29C344` | `$E9:C344` | BREATH_OF_FIRE_2_TEXT | 59 | 83 |  |  |  |
| `0x29C37F` | `$E9:C37F` | BREATH_OF_FIRE_2_TEXT | 88 | 113 |  |  |  |
| `0x29C3D7` | `$E9:C3D7` | BREATH_OF_FIRE_2_TEXT | 41 | 52 |  |  |  |
| `0x29C400` | `$E9:C400` | BREATH_OF_FIRE_2_TEXT | 40 | 49 |  |  |  |
| `0x29C428` | `$E9:C428` | BREATH_OF_FIRE_2_TEXT | 49 | 66 |  |  |  |
| `0x29C459` | `$E9:C459` | BREATH_OF_FIRE_2_TEXT | 74 | 99 |  |  |  |
| `0x29C4A3` | `$E9:C4A3` | BREATH_OF_FIRE_2_TEXT | 65 | 94 |  |  |  |
| `0x29C4E4` | `$E9:C4E4` | BREATH_OF_FIRE_2_TEXT | 53 | 67 |  |  |  |
| `0x29C519` | `$E9:C519` | BREATH_OF_FIRE_2_TEXT | 78 | 101 |  |  |  |
| `0x29C567` | `$E9:C567` | BREATH_OF_FIRE_2_TEXT | 64 | 95 |  |  |  |
| `0x29C5A7` | `$E9:C5A7` | BREATH_OF_FIRE_2_TEXT | 76 | 110 |  |  |  |
| `0x29C5F3` | `$E9:C5F3` | BREATH_OF_FIRE_2_TEXT | 46 | 65 |  |  |  |
| `0x29C621` | `$E9:C621` | BREATH_OF_FIRE_2_TEXT | 97 | 123 |  |  |  |
| `0x29C682` | `$E9:C682` | BREATH_OF_FIRE_2_TEXT | 48 | 59 |  |  |  |
| `0x29C6B2` | `$E9:C6B2` | BREATH_OF_FIRE_2_TEXT | 58 | 79 |  |  |  |
| `0x29C6EC` | `$E9:C6EC` | BREATH_OF_FIRE_2_TEXT | 80 | 106 |  |  |  |
| `0x29C73C` | `$E9:C73C` | BREATH_OF_FIRE_2_TEXT | 61 | 77 |  |  |  |
| `0x29C779` | `$E9:C779` | BREATH_OF_FIRE_2_TEXT | 64 | 80 |  |  |  |
| `0x29C7B9` | `$E9:C7B9` | BREATH_OF_FIRE_2_TEXT | 74 | 93 |  |  |  |
| `0x29C803` | `$E9:C803` | BREATH_OF_FIRE_2_TEXT | 71 | 91 |  |  |  |
| `0x29C84A` | `$E9:C84A` | BREATH_OF_FIRE_2_TEXT | 128 | 160 |  |  |  |
| `0x29C8CA` | `$E9:C8CA` | BREATH_OF_FIRE_2_TEXT | 130 | 165 |  |  |  |
| `0x29C94C` | `$E9:C94C` | BREATH_OF_FIRE_2_TEXT | 93 | 124 |  |  |  |
| `0x29C9A9` | `$E9:C9A9` | BREATH_OF_FIRE_2_TEXT | 92 | 113 |  |  |  |
| `0x29CA05` | `$E9:CA05` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x29CA18` | `$E9:CA18` | BREATH_OF_FIRE_2_TEXT | 19 | 21 |  |  |  |
| `0x29CA2B` | `$E9:CA2B` | BREATH_OF_FIRE_2_TEXT | 56 | 67 |  |  |  |
| `0x29CA63` | `$E9:CA63` | BREATH_OF_FIRE_2_TEXT | 78 | 95 |  |  |  |
| `0x29CAB1` | `$E9:CAB1` | BREATH_OF_FIRE_2_TEXT | 44 | 52 |  |  |  |
| `0x29CADD` | `$E9:CADD` | BREATH_OF_FIRE_2_TEXT | 124 | 151 |  |  |  |
| `0x29CB59` | `$E9:CB59` | BREATH_OF_FIRE_2_TEXT | 99 | 117 |  |  |  |
| `0x29CBBC` | `$E9:CBBC` | BREATH_OF_FIRE_2_TEXT | 52 | 74 |  |  |  |
| `0x29CBF0` | `$E9:CBF0` | BREATH_OF_FIRE_2_TEXT | 92 | 108 |  |  |  |
| `0x29CC4C` | `$E9:CC4C` | BREATH_OF_FIRE_2_TEXT | 134 | 177 |  |  |  |
| `0x29CCD2` | `$E9:CCD2` | BREATH_OF_FIRE_2_TEXT | 74 | 110 |  |  |  |
| `0x29CD1C` | `$E9:CD1C` | BREATH_OF_FIRE_2_TEXT | 54 | 66 |  |  |  |
| `0x29CD52` | `$E9:CD52` | BREATH_OF_FIRE_2_TEXT | 58 | 77 |  |  |  |
| `0x29CD8C` | `$E9:CD8C` | BREATH_OF_FIRE_2_TEXT | 103 | 135 |  |  |  |
| `0x29CDF3` | `$E9:CDF3` | BREATH_OF_FIRE_2_TEXT | 83 | 108 |  |  |  |
| `0x29CE46` | `$E9:CE46` | BREATH_OF_FIRE_2_TEXT | 45 | 65 |  |  |  |
| `0x29CE73` | `$E9:CE73` | BREATH_OF_FIRE_2_TEXT | 41 | 49 |  |  |  |
| `0x29CE9C` | `$E9:CE9C` | BREATH_OF_FIRE_2_TEXT | 68 | 85 |  |  |  |
| `0x29CEE0` | `$E9:CEE0` | BREATH_OF_FIRE_2_TEXT | 49 | 71 |  |  |  |
| `0x29CF11` | `$E9:CF11` | BREATH_OF_FIRE_2_TEXT | 111 | 137 |  |  |  |
| `0x29CF80` | `$E9:CF80` | BREATH_OF_FIRE_2_TEXT | 26 | 34 |  |  |  |
| `0x29CF9A` | `$E9:CF9A` | BREATH_OF_FIRE_2_TEXT | 76 | 98 |  |  |  |
| `0x29CFE6` | `$E9:CFE6` | BREATH_OF_FIRE_2_TEXT | 57 | 82 |  |  |  |
| `0x29D01F` | `$E9:D01F` | BREATH_OF_FIRE_2_TEXT | 54 | 76 |  |  |  |
| `0x29D055` | `$E9:D055` | BREATH_OF_FIRE_2_TEXT | 72 | 84 |  |  |  |
| `0x29D09D` | `$E9:D09D` | BREATH_OF_FIRE_2_TEXT | 53 | 62 |  |  |  |
| `0x29D0D2` | `$E9:D0D2` | BREATH_OF_FIRE_2_TEXT | 64 | 81 |  |  |  |
| `0x29D112` | `$E9:D112` | BREATH_OF_FIRE_2_TEXT | 23 | 29 |  |  |  |
| `0x29D129` | `$E9:D129` | BREATH_OF_FIRE_2_TEXT | 28 | 32 |  |  |  |
| `0x29D145` | `$E9:D145` | BREATH_OF_FIRE_2_TEXT | 14 | 15 |  |  |  |
| `0x29D153` | `$E9:D153` | BREATH_OF_FIRE_2_TEXT | 23 | 32 |  |  |  |
| `0x29D16A` | `$E9:D16A` | BREATH_OF_FIRE_2_TEXT | 24 | 31 |  |  |  |
| `0x29D182` | `$E9:D182` | BREATH_OF_FIRE_2_TEXT | 57 | 63 |  |  |  |
| `0x29D1BB` | `$E9:D1BB` | BREATH_OF_FIRE_2_TEXT | 14 | 21 |  |  |  |
| `0x29D1C9` | `$E9:D1C9` | BREATH_OF_FIRE_2_TEXT | 51 | 62 |  |  |  |
| `0x29D1FC` | `$E9:D1FC` | BREATH_OF_FIRE_2_TEXT | 40 | 52 |  |  |  |
| `0x29D224` | `$E9:D224` | BREATH_OF_FIRE_2_TEXT | 15 | 23 |  |  |  |
| `0x29D233` | `$E9:D233` | BREATH_OF_FIRE_2_TEXT | 19 | 32 |  |  |  |
| `0x29D246` | `$E9:D246` | BREATH_OF_FIRE_2_TEXT | 52 | 65 |  |  |  |
| `0x29D27A` | `$E9:D27A` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x29D291` | `$E9:D291` | BREATH_OF_FIRE_2_TEXT | 95 | 128 |  |  |  |
| `0x29D2F0` | `$E9:D2F0` | BREATH_OF_FIRE_2_TEXT | 57 | 63 |  |  |  |
| `0x29D329` | `$E9:D329` | BREATH_OF_FIRE_2_TEXT | 34 | 38 |  |  |  |
| `0x29D34B` | `$E9:D34B` | BREATH_OF_FIRE_2_TEXT | 14 | 20 |  |  |  |
| `0x29D359` | `$E9:D359` | BREATH_OF_FIRE_2_TEXT | 37 | 57 |  |  |  |
| `0x29D37E` | `$E9:D37E` | BREATH_OF_FIRE_2_TEXT | 187 | 234 |  |  |  |
| `0x29D439` | `$E9:D439` | BREATH_OF_FIRE_2_TEXT | 72 | 88 |  |  |  |
| `0x29D481` | `$E9:D481` | BREATH_OF_FIRE_2_TEXT | 18 | 29 |  |  |  |
| `0x29D493` | `$E9:D493` | BREATH_OF_FIRE_2_TEXT | 34 | 45 |  |  |  |
| `0x29D4B5` | `$E9:D4B5` | BREATH_OF_FIRE_2_TEXT | 32 | 42 |  |  |  |
| `0x29D4D5` | `$E9:D4D5` | BREATH_OF_FIRE_2_TEXT | 132 | 156 |  |  |  |
| `0x29D559` | `$E9:D559` | BREATH_OF_FIRE_2_TEXT | 61 | 84 |  |  |  |
| `0x29D596` | `$E9:D596` | BREATH_OF_FIRE_2_TEXT | 135 | 182 |  |  |  |
| `0x29D61D` | `$E9:D61D` | BREATH_OF_FIRE_2_TEXT | 93 | 128 |  |  |  |
| `0x29D67A` | `$E9:D67A` | BREATH_OF_FIRE_2_TEXT | 20 | 27 |  |  |  |
| `0x29D68E` | `$E9:D68E` | BREATH_OF_FIRE_2_TEXT | 25 | 34 |  |  |  |
| `0x29D6A7` | `$E9:D6A7` | BREATH_OF_FIRE_2_TEXT | 20 | 25 |  |  |  |
| `0x29D6BB` | `$E9:D6BB` | BREATH_OF_FIRE_2_TEXT | 61 | 74 |  |  |  |
| `0x29D6F8` | `$E9:D6F8` | BREATH_OF_FIRE_2_TEXT | 59 | 75 |  |  |  |
| `0x29D733` | `$E9:D733` | BREATH_OF_FIRE_2_TEXT | 34 | 42 |  |  |  |
| `0x29D755` | `$E9:D755` | BREATH_OF_FIRE_2_TEXT | 29 | 38 |  |  |  |
| `0x29D772` | `$E9:D772` | BREATH_OF_FIRE_2_TEXT | 67 | 87 |  |  |  |
| `0x29D7B5` | `$E9:D7B5` | BREATH_OF_FIRE_2_TEXT | 53 | 63 |  |  |  |
| `0x29D7EA` | `$E9:D7EA` | BREATH_OF_FIRE_2_TEXT | 43 | 54 |  |  |  |
| `0x29D815` | `$E9:D815` | BREATH_OF_FIRE_2_TEXT | 59 | 74 |  |  |  |
| `0x29D850` | `$E9:D850` | BREATH_OF_FIRE_2_TEXT | 46 | 63 |  |  |  |
| `0x29D87E` | `$E9:D87E` | BREATH_OF_FIRE_2_TEXT | 112 | 131 |  |  |  |
| `0x29D8EE` | `$E9:D8EE` | BREATH_OF_FIRE_2_TEXT | 32 | 39 |  |  |  |
| `0x29D90E` | `$E9:D90E` | BREATH_OF_FIRE_2_TEXT | 20 | 23 |  |  |  |
| `0x29D922` | `$E9:D922` | BREATH_OF_FIRE_2_TEXT | 47 | 63 |  |  |  |
| `0x29D951` | `$E9:D951` | BREATH_OF_FIRE_2_TEXT | 10 | 16 |  |  |  |
| `0x29D95B` | `$E9:D95B` | BREATH_OF_FIRE_2_TEXT | 48 | 55 |  |  |  |
| `0x29D98B` | `$E9:D98B` | BREATH_OF_FIRE_2_TEXT | 45 | 55 |  |  |  |
| `0x29D9B8` | `$E9:D9B8` | BREATH_OF_FIRE_2_TEXT | 28 | 33 |  |  |  |
| `0x29D9D4` | `$E9:D9D4` | BREATH_OF_FIRE_2_TEXT | 24 | 31 |  |  |  |
| `0x29D9EC` | `$E9:D9EC` | BREATH_OF_FIRE_2_TEXT | 14 | 16 |  |  |  |
| `0x29D9FA` | `$E9:D9FA` | BREATH_OF_FIRE_2_TEXT | 188 | 241 |  |  |  |
| `0x29DAB6` | `$E9:DAB6` | BREATH_OF_FIRE_2_TEXT | 282 | 358 |  |  |  |
| `0x29DBD0` | `$E9:DBD0` | BREATH_OF_FIRE_2_TEXT | 62 | 72 |  |  |  |
| `0x29DC0E` | `$E9:DC0E` | BREATH_OF_FIRE_2_TEXT | 200 | 272 |  |  |  |
| `0x29DCD6` | `$E9:DCD6` | BREATH_OF_FIRE_2_TEXT | 108 | 144 |  |  |  |
| `0x29DD42` | `$E9:DD42` | BREATH_OF_FIRE_2_TEXT | 126 | 164 |  |  |  |
| `0x29DDC0` | `$E9:DDC0` | BREATH_OF_FIRE_2_TEXT | 94 | 118 |  |  |  |
| `0x29DE1E` | `$E9:DE1E` | BREATH_OF_FIRE_2_TEXT | 10 | 10 |  |  |  |
| `0x29DE28` | `$E9:DE28` | BREATH_OF_FIRE_2_TEXT | 41 | 47 |  |  |  |
| `0x29DE51` | `$E9:DE51` | BREATH_OF_FIRE_2_TEXT | 61 | 83 |  |  |  |
| `0x29DE8E` | `$E9:DE8E` | BREATH_OF_FIRE_2_TEXT | 101 | 125 |  |  |  |
| `0x29DEF3` | `$E9:DEF3` | BREATH_OF_FIRE_2_TEXT | 78 | 97 |  |  |  |
| `0x29DF41` | `$E9:DF41` | BREATH_OF_FIRE_2_TEXT | 52 | 63 |  |  |  |
| `0x29DF75` | `$E9:DF75` | BREATH_OF_FIRE_2_TEXT | 67 | 85 |  |  |  |
| `0x29DFB8` | `$E9:DFB8` | BREATH_OF_FIRE_2_TEXT | 66 | 97 |  |  |  |
| `0x29DFFA` | `$E9:DFFA` | BREATH_OF_FIRE_2_TEXT | 47 | 50 |  |  |  |
| `0x29E029` | `$E9:E029` | BREATH_OF_FIRE_2_TEXT | 173 | 224 |  |  |  |
| `0x29E0D6` | `$E9:E0D6` | BREATH_OF_FIRE_2_TEXT | 57 | 79 |  |  |  |
| `0x29E10F` | `$E9:E10F` | BREATH_OF_FIRE_2_TEXT | 51 | 62 |  |  |  |
| `0x29E142` | `$E9:E142` | BREATH_OF_FIRE_2_TEXT | 40 | 55 |  |  |  |
| `0x29E16A` | `$E9:E16A` | BREATH_OF_FIRE_2_TEXT | 13 | 21 |  |  |  |
| `0x29E177` | `$E9:E177` | BREATH_OF_FIRE_2_TEXT | 28 | 39 |  |  |  |
| `0x29E193` | `$E9:E193` | BREATH_OF_FIRE_2_TEXT | 19 | 28 |  |  |  |
| `0x29E1A6` | `$E9:E1A6` | BREATH_OF_FIRE_2_TEXT | 27 | 30 |  |  |  |
| `0x29E1C1` | `$E9:E1C1` | BREATH_OF_FIRE_2_TEXT | 42 | 44 |  |  |  |
| `0x29E1EB` | `$E9:E1EB` | BREATH_OF_FIRE_2_TEXT | 17 | 23 |  |  |  |
| `0x29E1FC` | `$E9:E1FC` | BREATH_OF_FIRE_2_TEXT | 18 | 23 |  |  |  |
| `0x29E20E` | `$E9:E20E` | BREATH_OF_FIRE_2_TEXT | 44 | 59 |  |  |  |
| `0x29E23A` | `$E9:E23A` | BREATH_OF_FIRE_2_TEXT | 52 | 58 |  |  |  |
| `0x29E26E` | `$E9:E26E` | BREATH_OF_FIRE_2_TEXT | 27 | 30 |  |  |  |
| `0x29E289` | `$E9:E289` | BREATH_OF_FIRE_2_TEXT | 47 | 68 |  |  |  |
| `0x29E2B8` | `$E9:E2B8` | BREATH_OF_FIRE_2_TEXT | 151 | 185 |  |  |  |
| `0x29E34F` | `$E9:E34F` | BREATH_OF_FIRE_2_TEXT | 68 | 96 |  |  |  |
| `0x29E393` | `$E9:E393` | BREATH_OF_FIRE_2_TEXT | 74 | 105 |  |  |  |
| `0x29E3DD` | `$E9:E3DD` | BREATH_OF_FIRE_2_TEXT | 74 | 100 |  |  |  |
| `0x29E427` | `$E9:E427` | BREATH_OF_FIRE_2_TEXT | 96 | 126 |  |  |  |
| `0x29E487` | `$E9:E487` | BREATH_OF_FIRE_2_TEXT | 115 | 157 |  |  |  |
| `0x29E4FA` | `$E9:E4FA` | BREATH_OF_FIRE_2_TEXT | 70 | 95 |  |  |  |
| `0x29E540` | `$E9:E540` | BREATH_OF_FIRE_2_TEXT | 123 | 146 |  |  |  |
| `0x29E5BB` | `$E9:E5BB` | BREATH_OF_FIRE_2_TEXT | 103 | 124 |  |  |  |
| `0x29E622` | `$E9:E622` | BREATH_OF_FIRE_2_TEXT | 55 | 73 |  |  |  |
| `0x29E659` | `$E9:E659` | BREATH_OF_FIRE_2_TEXT | 32 | 38 |  |  |  |
| `0x29E679` | `$E9:E679` | BREATH_OF_FIRE_2_TEXT | 87 | 110 |  |  |  |
| `0x29E6D0` | `$E9:E6D0` | BREATH_OF_FIRE_2_TEXT | 88 | 125 |  |  |  |
| `0x29E728` | `$E9:E728` | BREATH_OF_FIRE_2_TEXT | 63 | 82 |  |  |  |
| `0x29E767` | `$E9:E767` | BREATH_OF_FIRE_2_TEXT | 56 | 70 |  |  |  |
| `0x29E79F` | `$E9:E79F` | BREATH_OF_FIRE_2_TEXT | 41 | 52 |  |  |  |
| `0x29E7C8` | `$E9:E7C8` | BREATH_OF_FIRE_2_TEXT | 55 | 73 |  |  |  |
| `0x29E7FF` | `$E9:E7FF` | BREATH_OF_FIRE_2_TEXT | 76 | 92 |  |  |  |
| `0x29E84B` | `$E9:E84B` | BREATH_OF_FIRE_2_TEXT | 42 | 47 |  |  |  |
| `0x29E875` | `$E9:E875` | BREATH_OF_FIRE_2_TEXT | 28 | 33 |  |  |  |
| `0x29E891` | `$E9:E891` | BREATH_OF_FIRE_2_TEXT | 85 | 100 |  |  |  |
| `0x29E8E6` | `$E9:E8E6` | BREATH_OF_FIRE_2_TEXT | 102 | 131 |  |  |  |
| `0x29E94C` | `$E9:E94C` | BREATH_OF_FIRE_2_TEXT | 96 | 124 |  |  |  |
| `0x29E9AC` | `$E9:E9AC` | BREATH_OF_FIRE_2_TEXT | 50 | 67 |  |  |  |
| `0x29E9DE` | `$E9:E9DE` | BREATH_OF_FIRE_2_TEXT | 157 | 187 |  |  |  |
| `0x29EA7B` | `$E9:EA7B` | BREATH_OF_FIRE_2_TEXT | 49 | 72 |  |  |  |
| `0x29EAAC` | `$E9:EAAC` | BREATH_OF_FIRE_2_TEXT | 81 | 100 |  |  |  |
| `0x29EAFD` | `$E9:EAFD` | BREATH_OF_FIRE_2_TEXT | 102 | 141 |  |  |  |
| `0x29EB63` | `$E9:EB63` | BREATH_OF_FIRE_2_TEXT | 128 | 166 |  |  |  |
| `0x29EBE3` | `$E9:EBE3` | BREATH_OF_FIRE_2_TEXT | 75 | 96 |  |  |  |
| `0x29EC2E` | `$E9:EC2E` | BREATH_OF_FIRE_2_TEXT | 41 | 54 |  |  |  |
| `0x29EC57` | `$E9:EC57` | BREATH_OF_FIRE_2_TEXT | 22 | 30 |  |  |  |
| `0x29EC6D` | `$E9:EC6D` | BREATH_OF_FIRE_2_TEXT | 33 | 50 |  |  |  |
| `0x29EC8E` | `$E9:EC8E` | BREATH_OF_FIRE_2_TEXT | 31 | 40 |  |  |  |
| `0x29ECAD` | `$E9:ECAD` | BREATH_OF_FIRE_2_TEXT | 74 | 106 |  |  |  |
| `0x29ECF7` | `$E9:ECF7` | BREATH_OF_FIRE_2_TEXT | 45 | 58 |  |  |  |
| `0x29ED24` | `$E9:ED24` | BREATH_OF_FIRE_2_TEXT | 81 | 108 |  |  |  |
| `0x29ED75` | `$E9:ED75` | BREATH_OF_FIRE_2_TEXT | 61 | 74 |  |  |  |
| `0x29EDB2` | `$E9:EDB2` | BREATH_OF_FIRE_2_TEXT | 9 | 15 |  |  |  |
| `0x29EDBB` | `$E9:EDBB` | BREATH_OF_FIRE_2_TEXT | 48 | 65 |  |  |  |
| `0x29EDEB` | `$E9:EDEB` | BREATH_OF_FIRE_2_TEXT | 115 | 147 |  |  |  |
| `0x29EE5E` | `$E9:EE5E` | BREATH_OF_FIRE_2_TEXT | 93 | 122 |  |  |  |
| `0x29EEBB` | `$E9:EEBB` | BREATH_OF_FIRE_2_TEXT | 30 | 42 |  |  |  |
| `0x29EED9` | `$E9:EED9` | BREATH_OF_FIRE_2_TEXT | 43 | 60 |  |  |  |
| `0x29EF04` | `$E9:EF04` | BREATH_OF_FIRE_2_TEXT | 35 | 49 |  |  |  |
| `0x29EF27` | `$E9:EF27` | BREATH_OF_FIRE_2_TEXT | 147 | 192 |  |  |  |
| `0x29EFBA` | `$E9:EFBA` | BREATH_OF_FIRE_2_TEXT | 30 | 34 |  |  |  |
| `0x29EFD8` | `$E9:EFD8` | BREATH_OF_FIRE_2_TEXT | 94 | 114 |  |  |  |
| `0x29F036` | `$E9:F036` | BREATH_OF_FIRE_2_TEXT | 145 | 193 |  |  |  |
| `0x29F0C7` | `$E9:F0C7` | BREATH_OF_FIRE_2_TEXT | 163 | 195 |  |  |  |
| `0x29F16A` | `$E9:F16A` | BREATH_OF_FIRE_2_TEXT | 111 | 139 |  |  |  |
| `0x29F1D9` | `$E9:F1D9` | BREATH_OF_FIRE_2_TEXT | 150 | 179 |  |  |  |
| `0x29F26F` | `$E9:F26F` | BREATH_OF_FIRE_2_TEXT | 92 | 121 |  |  |  |
| `0x29F2CB` | `$E9:F2CB` | BREATH_OF_FIRE_2_TEXT | 75 | 104 |  |  |  |
| `0x29F316` | `$E9:F316` | BREATH_OF_FIRE_2_TEXT | 12 | 20 |  |  |  |
| `0x29F322` | `$E9:F322` | BREATH_OF_FIRE_2_TEXT | 114 | 144 |  |  |  |
| `0x29F394` | `$E9:F394` | BREATH_OF_FIRE_2_TEXT | 18 | 26 |  |  |  |
| `0x29F3A6` | `$E9:F3A6` | BREATH_OF_FIRE_2_TEXT | 80 | 98 |  |  |  |
| `0x29F3F6` | `$E9:F3F6` | BREATH_OF_FIRE_2_TEXT | 52 | 58 |  |  |  |
| `0x29F42A` | `$E9:F42A` | BREATH_OF_FIRE_2_TEXT | 95 | 118 |  |  |  |
| `0x29F489` | `$E9:F489` | BREATH_OF_FIRE_2_TEXT | 25 | 30 |  |  |  |
| `0x29F4A2` | `$E9:F4A2` | BREATH_OF_FIRE_2_TEXT | 33 | 39 |  |  |  |
| `0x29F4C3` | `$E9:F4C3` | BREATH_OF_FIRE_2_TEXT | 88 | 105 |  |  |  |
| `0x29F51B` | `$E9:F51B` | BREATH_OF_FIRE_2_TEXT | 120 | 155 |  |  |  |
| `0x29F593` | `$E9:F593` | BREATH_OF_FIRE_2_TEXT | 93 | 127 |  |  |  |
| `0x29F5F0` | `$E9:F5F0` | BREATH_OF_FIRE_2_TEXT | 40 | 48 |  |  |  |
| `0x29F618` | `$E9:F618` | BREATH_OF_FIRE_2_TEXT | 73 | 94 |  |  |  |
| `0x29F661` | `$E9:F661` | BREATH_OF_FIRE_2_TEXT | 29 | 33 |  |  |  |
| `0x29F67E` | `$E9:F67E` | BREATH_OF_FIRE_2_TEXT | 44 | 54 |  |  |  |
| `0x29F6AA` | `$E9:F6AA` | BREATH_OF_FIRE_2_TEXT | 151 | 189 |  |  |  |
| `0x29F741` | `$E9:F741` | BREATH_OF_FIRE_2_TEXT | 15 | 23 |  |  |  |
| `0x29F750` | `$E9:F750` | BREATH_OF_FIRE_2_TEXT | 104 | 128 |  |  |  |
| `0x29F7B8` | `$E9:F7B8` | BREATH_OF_FIRE_2_TEXT | 78 | 95 |  |  |  |
| `0x29F806` | `$E9:F806` | BREATH_OF_FIRE_2_TEXT | 102 | 119 |  |  |  |
| `0x29F86C` | `$E9:F86C` | BREATH_OF_FIRE_2_TEXT | 125 | 150 |  |  |  |
| `0x29F8E9` | `$E9:F8E9` | BREATH_OF_FIRE_2_TEXT | 57 | 66 |  |  |  |
| `0x29F922` | `$E9:F922` | BREATH_OF_FIRE_2_TEXT | 230 | 273 |  |  |  |
| `0x29FA08` | `$E9:FA08` | BREATH_OF_FIRE_2_TEXT | 128 | 151 |  |  |  |
| `0x29FA88` | `$E9:FA88` | BREATH_OF_FIRE_2_TEXT | 51 | 61 |  |  |  |
| `0x29FABB` | `$E9:FABB` | BREATH_OF_FIRE_2_TEXT | 38 | 44 |  |  |  |
| `0x29FAE1` | `$E9:FAE1` | BREATH_OF_FIRE_2_TEXT | 193 | 233 |  |  |  |
| `0x29FBA2` | `$E9:FBA2` | BREATH_OF_FIRE_2_TEXT | 52 | 62 |  |  |  |
| `0x29FBD6` | `$E9:FBD6` | BREATH_OF_FIRE_2_TEXT | 24 | 34 |  |  |  |
| `0x29FBEE` | `$E9:FBEE` | BREATH_OF_FIRE_2_TEXT | 153 | 194 |  |  |  |
| `0x29FC87` | `$E9:FC87` | BREATH_OF_FIRE_2_TEXT | 153 | 186 |  |  |  |
| `0x29FD20` | `$E9:FD20` | BREATH_OF_FIRE_2_TEXT | 108 | 139 |  |  |  |
| `0x29FD8C` | `$E9:FD8C` | BREATH_OF_FIRE_2_TEXT | 19 | 19 |  |  |  |
| `0x29FD9F` | `$E9:FD9F` | BREATH_OF_FIRE_2_TEXT | 98 | 131 |  |  |  |
| `0x29FE01` | `$E9:FE01` | BREATH_OF_FIRE_2_TEXT | 15 | 22 |  |  |  |
| `0x29FE10` | `$E9:FE10` | BREATH_OF_FIRE_2_TEXT | 22 | 33 |  |  |  |
| `0x29FE26` | `$E9:FE26` | BREATH_OF_FIRE_2_TEXT | 11 | 16 |  |  |  |
| `0x29FE31` | `$E9:FE31` | BREATH_OF_FIRE_2_TEXT | 94 | 124 |  |  |  |
| `0x29FE8F` | `$E9:FE8F` | BREATH_OF_FIRE_2_TEXT | 36 | 42 |  |  |  |
| `0x29FEB3` | `$E9:FEB3` | BREATH_OF_FIRE_2_TEXT | 58 | 66 |  |  |  |
| `0x29FEED` | `$E9:FEED` | BREATH_OF_FIRE_2_TEXT | 37 | 41 |  |  |  |
| `0x29FF12` | `$E9:FF12` | BREATH_OF_FIRE_2_TEXT | 63 | 89 |  |  |  |
| `0x29FF51` | `$E9:FF51` | BREATH_OF_FIRE_2_TEXT | 92 | 139 |  |  |  |
| `0x29FFAD` | `$E9:FFAD` | BREATH_OF_FIRE_2_TEXT | 56 | 83 |  |  |  |
| `0x2A0000` | `$EA:0000` | BREATH_OF_FIRE_2_TEXT | 62 | 82 |  |  |  |
| `0x2A003E` | `$EA:003E` | BREATH_OF_FIRE_2_TEXT | 61 | 69 |  |  |  |
| `0x2A007B` | `$EA:007B` | BREATH_OF_FIRE_2_TEXT | 56 | 65 |  |  |  |
| `0x2A00B3` | `$EA:00B3` | BREATH_OF_FIRE_2_TEXT | 91 | 105 |  |  |  |
| `0x2A010E` | `$EA:010E` | BREATH_OF_FIRE_2_TEXT | 36 | 50 |  |  |  |
| `0x2A0132` | `$EA:0132` | BREATH_OF_FIRE_2_TEXT | 40 | 44 |  |  |  |
| `0x2A015A` | `$EA:015A` | BREATH_OF_FIRE_2_TEXT | 33 | 40 |  |  |  |
| `0x2A017B` | `$EA:017B` | BREATH_OF_FIRE_2_TEXT | 71 | 86 |  |  |  |
| `0x2A01C2` | `$EA:01C2` | BREATH_OF_FIRE_2_TEXT | 194 | 257 |  |  |  |
| `0x2A0284` | `$EA:0284` | BREATH_OF_FIRE_2_TEXT | 85 | 104 |  |  |  |
| `0x2A02D9` | `$EA:02D9` | BREATH_OF_FIRE_2_TEXT | 27 | 33 |  |  |  |
| `0x2A02F4` | `$EA:02F4` | BREATH_OF_FIRE_2_TEXT | 26 | 35 |  |  |  |
| `0x2A030E` | `$EA:030E` | BREATH_OF_FIRE_2_TEXT | 126 | 164 |  |  |  |
| `0x2A038C` | `$EA:038C` | BREATH_OF_FIRE_2_TEXT | 115 | 140 |  |  |  |
| `0x2A03FF` | `$EA:03FF` | BREATH_OF_FIRE_2_TEXT | 12 | 19 |  |  |  |
| `0x2A040B` | `$EA:040B` | BREATH_OF_FIRE_2_TEXT | 25 | 37 |  |  |  |
| `0x2A0424` | `$EA:0424` | BREATH_OF_FIRE_2_TEXT | 61 | 90 |  |  |  |
| `0x2A0461` | `$EA:0461` | BREATH_OF_FIRE_2_TEXT | 179 | 238 |  |  |  |
| `0x2A0514` | `$EA:0514` | BREATH_OF_FIRE_2_TEXT | 31 | 36 |  |  |  |
| `0x2A0533` | `$EA:0533` | BREATH_OF_FIRE_2_TEXT | 94 | 114 |  |  |  |
| `0x2A0591` | `$EA:0591` | BREATH_OF_FIRE_2_TEXT | 113 | 147 |  |  |  |
| `0x2A0602` | `$EA:0602` | BREATH_OF_FIRE_2_TEXT | 58 | 71 |  |  |  |
| `0x2A063C` | `$EA:063C` | BREATH_OF_FIRE_2_TEXT | 35 | 39 |  |  |  |
| `0x2A065F` | `$EA:065F` | BREATH_OF_FIRE_2_TEXT | 34 | 39 |  |  |  |
| `0x2A0681` | `$EA:0681` | BREATH_OF_FIRE_2_TEXT | 170 | 213 |  |  |  |
| `0x2A072B` | `$EA:072B` | BREATH_OF_FIRE_2_TEXT | 33 | 43 |  |  |  |
| `0x2A074C` | `$EA:074C` | BREATH_OF_FIRE_2_TEXT | 51 | 60 |  |  |  |
| `0x2A077F` | `$EA:077F` | BREATH_OF_FIRE_2_TEXT | 26 | 40 |  |  |  |
| `0x2A0799` | `$EA:0799` | BREATH_OF_FIRE_2_TEXT | 150 | 181 |  |  |  |
| `0x2A082F` | `$EA:082F` | BREATH_OF_FIRE_2_TEXT | 128 | 172 |  |  |  |
| `0x2A08AF` | `$EA:08AF` | BREATH_OF_FIRE_2_TEXT | 213 | 277 |  |  |  |
| `0x2A0977` | `$EA:0977` | BREATH_OF_FIRE_2_TEXT | 13 | 14 |  |  |  |
| `0x2A0984` | `$EA:0984` | BREATH_OF_FIRE_2_TEXT | 23 | 34 |  |  |  |
| `0x2A099B` | `$EA:099B` | BREATH_OF_FIRE_2_TEXT | 116 | 142 |  |  |  |
| `0x2A0A0F` | `$EA:0A0F` | BREATH_OF_FIRE_2_TEXT | 21 | 30 |  |  |  |
| `0x2A0A24` | `$EA:0A24` | BREATH_OF_FIRE_2_TEXT | 131 | 175 |  |  |  |
| `0x2A0AA7` | `$EA:0AA7` | BREATH_OF_FIRE_2_TEXT | 178 | 214 |  |  |  |
| `0x2A0B59` | `$EA:0B59` | BREATH_OF_FIRE_2_TEXT | 105 | 142 |  |  |  |
| `0x2A0BC2` | `$EA:0BC2` | BREATH_OF_FIRE_2_TEXT | 97 | 126 |  |  |  |
| `0x2A0C23` | `$EA:0C23` | BREATH_OF_FIRE_2_TEXT | 108 | 151 |  |  |  |
| `0x2A0C8F` | `$EA:0C8F` | BREATH_OF_FIRE_2_TEXT | 73 | 92 |  |  |  |
| `0x2A0CD8` | `$EA:0CD8` | BREATH_OF_FIRE_2_TEXT | 44 | 51 |  |  |  |
| `0x2A0D04` | `$EA:0D04` | BREATH_OF_FIRE_2_TEXT | 34 | 43 |  |  |  |
| `0x2A0D26` | `$EA:0D26` | BREATH_OF_FIRE_2_TEXT | 66 | 89 |  |  |  |
| `0x2A0D68` | `$EA:0D68` | BREATH_OF_FIRE_2_TEXT | 115 | 155 |  |  |  |
| `0x2A0DDB` | `$EA:0DDB` | BREATH_OF_FIRE_2_TEXT | 139 | 179 |  |  |  |
| `0x2A0E66` | `$EA:0E66` | BREATH_OF_FIRE_2_TEXT | 129 | 159 |  |  |  |
| `0x2A0EE7` | `$EA:0EE7` | BREATH_OF_FIRE_2_TEXT | 101 | 143 |  |  |  |
| `0x2A0F4C` | `$EA:0F4C` | BREATH_OF_FIRE_2_TEXT | 39 | 49 |  |  |  |
| `0x2A0F73` | `$EA:0F73` | BREATH_OF_FIRE_2_TEXT | 37 | 50 |  |  |  |
| `0x2A0F98` | `$EA:0F98` | BREATH_OF_FIRE_2_TEXT | 83 | 108 |  |  |  |
| `0x2A0FEB` | `$EA:0FEB` | BREATH_OF_FIRE_2_TEXT | 54 | 74 |  |  |  |
| `0x2A1021` | `$EA:1021` | BREATH_OF_FIRE_2_TEXT | 114 | 136 |  |  |  |
| `0x2A1093` | `$EA:1093` | BREATH_OF_FIRE_2_TEXT | 57 | 72 |  |  |  |
| `0x2A10CC` | `$EA:10CC` | BREATH_OF_FIRE_2_TEXT | 69 | 89 |  |  |  |
| `0x2A1111` | `$EA:1111` | BREATH_OF_FIRE_2_TEXT | 121 | 149 |  |  |  |
| `0x2A118A` | `$EA:118A` | BREATH_OF_FIRE_2_TEXT | 71 | 95 |  |  |  |
| `0x2A11D1` | `$EA:11D1` | BREATH_OF_FIRE_2_TEXT | 35 | 46 |  |  |  |
| `0x2A11F4` | `$EA:11F4` | BREATH_OF_FIRE_2_TEXT | 25 | 31 |  |  |  |
| `0x2A120D` | `$EA:120D` | BREATH_OF_FIRE_2_TEXT | 105 | 134 |  |  |  |
| `0x2A1276` | `$EA:1276` | BREATH_OF_FIRE_2_TEXT | 83 | 103 |  |  |  |
| `0x2A12C9` | `$EA:12C9` | BREATH_OF_FIRE_2_TEXT | 49 | 72 |  |  |  |
| `0x2A12FA` | `$EA:12FA` | BREATH_OF_FIRE_2_TEXT | 14 | 19 |  |  |  |
| `0x2A1308` | `$EA:1308` | BREATH_OF_FIRE_2_TEXT | 64 | 78 |  |  |  |
| `0x2A1348` | `$EA:1348` | BREATH_OF_FIRE_2_TEXT | 31 | 38 |  |  |  |
| `0x2A1367` | `$EA:1367` | BREATH_OF_FIRE_2_TEXT | 28 | 33 |  |  |  |
| `0x2A1383` | `$EA:1383` | BREATH_OF_FIRE_2_TEXT | 56 | 78 |  |  |  |
| `0x2A13BB` | `$EA:13BB` | BREATH_OF_FIRE_2_TEXT | 53 | 83 |  |  |  |
| `0x2A13F0` | `$EA:13F0` | BREATH_OF_FIRE_2_TEXT | 92 | 118 |  |  |  |
| `0x2A144C` | `$EA:144C` | BREATH_OF_FIRE_2_TEXT | 27 | 30 |  |  |  |
| `0x2A1467` | `$EA:1467` | BREATH_OF_FIRE_2_TEXT | 133 | 172 |  |  |  |
| `0x2A14EC` | `$EA:14EC` | BREATH_OF_FIRE_2_TEXT | 62 | 82 |  |  |  |
| `0x2A152A` | `$EA:152A` | BREATH_OF_FIRE_2_TEXT | 38 | 45 |  |  |  |
| `0x2A1550` | `$EA:1550` | BREATH_OF_FIRE_2_TEXT | 32 | 33 |  |  |  |
| `0x2A1570` | `$EA:1570` | BREATH_OF_FIRE_2_TEXT | 60 | 69 |  |  |  |
| `0x2A15AC` | `$EA:15AC` | BREATH_OF_FIRE_2_TEXT | 97 | 126 |  |  |  |
| `0x2A160D` | `$EA:160D` | BREATH_OF_FIRE_2_TEXT | 8 | 8 |  |  |  |
| `0x2A1615` | `$EA:1615` | BREATH_OF_FIRE_2_TEXT | 10 | 14 |  |  |  |
| `0x2A161F` | `$EA:161F` | BREATH_OF_FIRE_2_TEXT | 8 | 13 |  |  |  |
| `0x2A1627` | `$EA:1627` | BREATH_OF_FIRE_2_TEXT | 168 | 204 |  |  |  |
| `0x2A16CF` | `$EA:16CF` | BREATH_OF_FIRE_2_TEXT | 107 | 135 |  |  |  |
| `0x2A173A` | `$EA:173A` | BREATH_OF_FIRE_2_TEXT | 203 | 251 |  |  |  |
| `0x2A1805` | `$EA:1805` | BREATH_OF_FIRE_2_TEXT | 31 | 36 |  |  |  |
| `0x2A1824` | `$EA:1824` | BREATH_OF_FIRE_2_TEXT | 32 | 45 |  |  |  |
| `0x2A1844` | `$EA:1844` | BREATH_OF_FIRE_2_TEXT | 38 | 52 |  |  |  |
| `0x2A186A` | `$EA:186A` | BREATH_OF_FIRE_2_TEXT | 65 | 69 |  |  |  |
| `0x2A18AB` | `$EA:18AB` | BREATH_OF_FIRE_2_TEXT | 114 | 144 |  |  |  |
| `0x2A191D` | `$EA:191D` | BREATH_OF_FIRE_2_TEXT | 116 | 147 |  |  |  |
| `0x2A1991` | `$EA:1991` | BREATH_OF_FIRE_2_TEXT | 109 | 131 |  |  |  |
| `0x2A19FE` | `$EA:19FE` | BREATH_OF_FIRE_2_TEXT | 55 | 62 |  |  |  |
| `0x2A1A35` | `$EA:1A35` | BREATH_OF_FIRE_2_TEXT | 92 | 112 |  |  |  |
| `0x2A1A91` | `$EA:1A91` | BREATH_OF_FIRE_2_TEXT | 65 | 78 |  |  |  |
| `0x2A1AD2` | `$EA:1AD2` | BREATH_OF_FIRE_2_TEXT | 72 | 93 |  |  |  |
| `0x2A1B1A` | `$EA:1B1A` | BREATH_OF_FIRE_2_TEXT | 103 | 130 |  |  |  |
| `0x2A1B81` | `$EA:1B81` | BREATH_OF_FIRE_2_TEXT | 73 | 85 |  |  |  |
| `0x2A1BCA` | `$EA:1BCA` | BREATH_OF_FIRE_2_TEXT | 29 | 31 |  |  |  |
| `0x2A1BE7` | `$EA:1BE7` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2A1BFB` | `$EA:1BFB` | BREATH_OF_FIRE_2_TEXT | 114 | 142 |  |  |  |
| `0x2A1C6D` | `$EA:1C6D` | BREATH_OF_FIRE_2_TEXT | 66 | 85 |  |  |  |
| `0x2A1CAF` | `$EA:1CAF` | BREATH_OF_FIRE_2_TEXT | 56 | 72 |  |  |  |
| `0x2A1CE7` | `$EA:1CE7` | BREATH_OF_FIRE_2_TEXT | 90 | 114 |  |  |  |
| `0x2A1D41` | `$EA:1D41` | BREATH_OF_FIRE_2_TEXT | 131 | 154 |  |  |  |
| `0x2A1DC4` | `$EA:1DC4` | BREATH_OF_FIRE_2_TEXT | 47 | 62 |  |  |  |
| `0x2A1DF3` | `$EA:1DF3` | BREATH_OF_FIRE_2_TEXT | 58 | 68 |  |  |  |
| `0x2A1E2D` | `$EA:1E2D` | BREATH_OF_FIRE_2_TEXT | 90 | 111 |  |  |  |
| `0x2A1E87` | `$EA:1E87` | BREATH_OF_FIRE_2_TEXT | 66 | 86 |  |  |  |
| `0x2A1EC9` | `$EA:1EC9` | BREATH_OF_FIRE_2_TEXT | 25 | 25 |  |  |  |
| `0x2A1EE2` | `$EA:1EE2` | BREATH_OF_FIRE_2_TEXT | 32 | 32 |  |  |  |
| `0x2A1F02` | `$EA:1F02` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2A1F17` | `$EA:1F17` | BREATH_OF_FIRE_2_TEXT | 15 | 20 |  |  |  |
| `0x2A1F26` | `$EA:1F26` | BREATH_OF_FIRE_2_TEXT | 8 | 8 |  |  |  |
| `0x2A1F2E` | `$EA:1F2E` | BREATH_OF_FIRE_2_TEXT | 110 | 141 |  |  |  |
| `0x2A1F9C` | `$EA:1F9C` | BREATH_OF_FIRE_2_TEXT | 81 | 101 |  |  |  |
| `0x2A1FED` | `$EA:1FED` | BREATH_OF_FIRE_2_TEXT | 133 | 164 |  |  |  |
| `0x2A2072` | `$EA:2072` | BREATH_OF_FIRE_2_TEXT | 172 | 227 |  |  |  |
| `0x2A211E` | `$EA:211E` | BREATH_OF_FIRE_2_TEXT | 109 | 136 |  |  |  |
| `0x2A218B` | `$EA:218B` | BREATH_OF_FIRE_2_TEXT | 37 | 52 |  |  |  |
| `0x2A21B0` | `$EA:21B0` | BREATH_OF_FIRE_2_TEXT | 58 | 69 |  |  |  |
| `0x2A21EA` | `$EA:21EA` | BREATH_OF_FIRE_2_TEXT | 50 | 67 |  |  |  |
| `0x2A221C` | `$EA:221C` | BREATH_OF_FIRE_2_TEXT | 87 | 109 |  |  |  |
| `0x2A2273` | `$EA:2273` | BREATH_OF_FIRE_2_TEXT | 101 | 121 |  |  |  |
| `0x2A22D8` | `$EA:22D8` | BREATH_OF_FIRE_2_TEXT | 79 | 98 |  |  |  |
| `0x2A2327` | `$EA:2327` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2A2338` | `$EA:2338` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2A2349` | `$EA:2349` | BREATH_OF_FIRE_2_TEXT | 47 | 62 |  |  |  |
| `0x2A2378` | `$EA:2378` | BREATH_OF_FIRE_2_TEXT | 74 | 97 |  |  |  |
| `0x2A23C2` | `$EA:23C2` | BREATH_OF_FIRE_2_TEXT | 202 | 249 |  |  |  |
| `0x2A248C` | `$EA:248C` | BREATH_OF_FIRE_2_TEXT | 48 | 55 |  |  |  |
| `0x2A24BC` | `$EA:24BC` | BREATH_OF_FIRE_2_TEXT | 38 | 51 |  |  |  |
| `0x2A24E2` | `$EA:24E2` | BREATH_OF_FIRE_2_TEXT | 62 | 79 |  |  |  |
| `0x2A2520` | `$EA:2520` | BREATH_OF_FIRE_2_TEXT | 57 | 66 |  |  |  |
| `0x2A2559` | `$EA:2559` | BREATH_OF_FIRE_2_TEXT | 60 | 73 |  |  |  |
| `0x2A2595` | `$EA:2595` | BREATH_OF_FIRE_2_TEXT | 27 | 41 |  |  |  |
| `0x2A25B0` | `$EA:25B0` | BREATH_OF_FIRE_2_TEXT | 130 | 157 |  |  |  |
| `0x2A2632` | `$EA:2632` | BREATH_OF_FIRE_2_TEXT | 46 | 54 |  |  |  |
| `0x2A2660` | `$EA:2660` | BREATH_OF_FIRE_2_TEXT | 48 | 58 |  |  |  |
| `0x2A2690` | `$EA:2690` | BREATH_OF_FIRE_2_TEXT | 51 | 63 |  |  |  |
| `0x2A26C3` | `$EA:26C3` | BREATH_OF_FIRE_2_TEXT | 19 | 22 |  |  |  |
| `0x2A26D6` | `$EA:26D6` | BREATH_OF_FIRE_2_TEXT | 60 | 83 |  |  |  |
| `0x2A2712` | `$EA:2712` | BREATH_OF_FIRE_2_TEXT | 56 | 69 |  |  |  |
| `0x2A274A` | `$EA:274A` | BREATH_OF_FIRE_2_TEXT | 56 | 74 |  |  |  |
| `0x2A2782` | `$EA:2782` | BREATH_OF_FIRE_2_TEXT | 34 | 39 |  |  |  |
| `0x2A27A4` | `$EA:27A4` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2A27BB` | `$EA:27BB` | BREATH_OF_FIRE_2_TEXT | 85 | 109 |  |  |  |
| `0x2A2810` | `$EA:2810` | BREATH_OF_FIRE_2_TEXT | 51 | 59 |  |  |  |
| `0x2A2843` | `$EA:2843` | BREATH_OF_FIRE_2_TEXT | 21 | 23 |  |  |  |
| `0x2A2858` | `$EA:2858` | BREATH_OF_FIRE_2_TEXT | 56 | 69 |  |  |  |
| `0x2A2890` | `$EA:2890` | BREATH_OF_FIRE_2_TEXT | 44 | 58 |  |  |  |
| `0x2A28BC` | `$EA:28BC` | BREATH_OF_FIRE_2_TEXT | 94 | 127 |  |  |  |
| `0x2A291A` | `$EA:291A` | BREATH_OF_FIRE_2_TEXT | 39 | 42 |  |  |  |
| `0x2A2941` | `$EA:2941` | BREATH_OF_FIRE_2_TEXT | 46 | 51 |  |  |  |
| `0x2A296F` | `$EA:296F` | BREATH_OF_FIRE_2_TEXT | 38 | 45 |  |  |  |
| `0x2A2995` | `$EA:2995` | BREATH_OF_FIRE_2_TEXT | 24 | 29 |  |  |  |
| `0x2A29AD` | `$EA:29AD` | BREATH_OF_FIRE_2_TEXT | 106 | 128 |  |  |  |
| `0x2A2A17` | `$EA:2A17` | BREATH_OF_FIRE_2_TEXT | 184 | 216 |  |  |  |
| `0x2A2ACF` | `$EA:2ACF` | BREATH_OF_FIRE_2_TEXT | 57 | 70 |  |  |  |
| `0x2A2B08` | `$EA:2B08` | BREATH_OF_FIRE_2_TEXT | 62 | 77 |  |  |  |
| `0x2A2B46` | `$EA:2B46` | BREATH_OF_FIRE_2_TEXT | 52 | 59 |  |  |  |
| `0x2A2B7A` | `$EA:2B7A` | BREATH_OF_FIRE_2_TEXT | 101 | 123 |  |  |  |
| `0x2A2BDF` | `$EA:2BDF` | BREATH_OF_FIRE_2_TEXT | 33 | 33 |  |  |  |
| `0x2A2C00` | `$EA:2C00` | BREATH_OF_FIRE_2_TEXT | 162 | 203 |  |  |  |
| `0x2A2C51` | `$EA:2C51` | BREATH_OF_FIRE_2_TEXT | 81 | 108 |  |  |  |
| `0x2A2CA2` | `$EA:2CA2` | BREATH_OF_FIRE_2_TEXT | 100 | 124 |  |  |  |
| `0x2A2D06` | `$EA:2D06` | BREATH_OF_FIRE_2_TEXT | 142 | 175 |  |  |  |
| `0x2A2D94` | `$EA:2D94` | BREATH_OF_FIRE_2_TEXT | 30 | 37 |  |  |  |
| `0x2A2DB2` | `$EA:2DB2` | BREATH_OF_FIRE_2_TEXT | 55 | 71 |  |  |  |
| `0x2A2DE9` | `$EA:2DE9` | BREATH_OF_FIRE_2_TEXT | 16 | 21 |  |  |  |
| `0x2A2DF9` | `$EA:2DF9` | BREATH_OF_FIRE_2_TEXT | 15 | 15 |  |  |  |
| `0x2A2E08` | `$EA:2E08` | BREATH_OF_FIRE_2_TEXT | 147 | 203 |  |  |  |
| `0x2A2E9B` | `$EA:2E9B` | BREATH_OF_FIRE_2_TEXT | 20 | 32 |  |  |  |
| `0x2A2EAF` | `$EA:2EAF` | BREATH_OF_FIRE_2_TEXT | 69 | 87 |  |  |  |
| `0x2A2EF4` | `$EA:2EF4` | BREATH_OF_FIRE_2_TEXT | 35 | 39 |  |  |  |
| `0x2A2F17` | `$EA:2F17` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2A2F28` | `$EA:2F28` | BREATH_OF_FIRE_2_TEXT | 49 | 62 |  |  |  |
| `0x2A2F59` | `$EA:2F59` | BREATH_OF_FIRE_2_TEXT | 22 | 29 |  |  |  |
| `0x2A2F6F` | `$EA:2F6F` | BREATH_OF_FIRE_2_TEXT | 31 | 44 |  |  |  |
| `0x2A2F8E` | `$EA:2F8E` | BREATH_OF_FIRE_2_TEXT | 49 | 56 |  |  |  |
| `0x2A2FBF` | `$EA:2FBF` | BREATH_OF_FIRE_2_TEXT | 31 | 38 |  |  |  |
| `0x2A2FDE` | `$EA:2FDE` | BREATH_OF_FIRE_2_TEXT | 135 | 170 |  |  |  |
| `0x2A3065` | `$EA:3065` | BREATH_OF_FIRE_2_TEXT | 41 | 51 |  |  |  |
| `0x2A308E` | `$EA:308E` | BREATH_OF_FIRE_2_TEXT | 48 | 60 |  |  |  |
| `0x2A30BE` | `$EA:30BE` | BREATH_OF_FIRE_2_TEXT | 29 | 30 |  |  |  |
| `0x2A30DB` | `$EA:30DB` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2A30ED` | `$EA:30ED` | BREATH_OF_FIRE_2_TEXT | 67 | 82 |  |  |  |
| `0x2A3130` | `$EA:3130` | BREATH_OF_FIRE_2_TEXT | 40 | 54 |  |  |  |
| `0x2A3158` | `$EA:3158` | BREATH_OF_FIRE_2_TEXT | 33 | 40 |  |  |  |
| `0x2A3179` | `$EA:3179` | BREATH_OF_FIRE_2_TEXT | 41 | 49 |  |  |  |
| `0x2A31A2` | `$EA:31A2` | BREATH_OF_FIRE_2_TEXT | 29 | 37 |  |  |  |
| `0x2A31BF` | `$EA:31BF` | BREATH_OF_FIRE_2_TEXT | 60 | 69 |  |  |  |
| `0x2A31FB` | `$EA:31FB` | BREATH_OF_FIRE_2_TEXT | 85 | 95 |  |  |  |
| `0x2A3250` | `$EA:3250` | BREATH_OF_FIRE_2_TEXT | 99 | 124 |  |  |  |
| `0x2A32B3` | `$EA:32B3` | BREATH_OF_FIRE_2_TEXT | 19 | 20 |  |  |  |
| `0x2A32C6` | `$EA:32C6` | BREATH_OF_FIRE_2_TEXT | 120 | 152 |  |  |  |
| `0x2A333E` | `$EA:333E` | BREATH_OF_FIRE_2_TEXT | 138 | 193 |  |  |  |
| `0x2A33C8` | `$EA:33C8` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2A33DA` | `$EA:33DA` | BREATH_OF_FIRE_2_TEXT | 48 | 52 |  |  |  |
| `0x2A340A` | `$EA:340A` | BREATH_OF_FIRE_2_TEXT | 37 | 49 |  |  |  |
| `0x2A342F` | `$EA:342F` | BREATH_OF_FIRE_2_TEXT | 106 | 131 |  |  |  |
| `0x2A3499` | `$EA:3499` | BREATH_OF_FIRE_2_TEXT | 65 | 79 |  |  |  |
| `0x2A34DA` | `$EA:34DA` | BREATH_OF_FIRE_2_TEXT | 54 | 67 |  |  |  |
| `0x2A3510` | `$EA:3510` | BREATH_OF_FIRE_2_TEXT | 94 | 114 |  |  |  |
| `0x2A356E` | `$EA:356E` | BREATH_OF_FIRE_2_TEXT | 97 | 121 |  |  |  |
| `0x2A35CF` | `$EA:35CF` | BREATH_OF_FIRE_2_TEXT | 49 | 62 |  |  |  |
| `0x2A3600` | `$EA:3600` | BREATH_OF_FIRE_2_TEXT | 52 | 64 |  |  |  |
| `0x2A3634` | `$EA:3634` | BREATH_OF_FIRE_2_TEXT | 87 | 103 |  |  |  |
| `0x2A368B` | `$EA:368B` | BREATH_OF_FIRE_2_TEXT | 98 | 118 |  |  |  |
| `0x2A36ED` | `$EA:36ED` | BREATH_OF_FIRE_2_TEXT | 40 | 50 |  |  |  |
| `0x2A3715` | `$EA:3715` | BREATH_OF_FIRE_2_TEXT | 130 | 167 |  |  |  |
| `0x2A3797` | `$EA:3797` | BREATH_OF_FIRE_2_TEXT | 65 | 79 |  |  |  |
| `0x2A37D8` | `$EA:37D8` | BREATH_OF_FIRE_2_TEXT | 122 | 154 |  |  |  |
| `0x2A3852` | `$EA:3852` | BREATH_OF_FIRE_2_TEXT | 24 | 34 |  |  |  |
| `0x2A386A` | `$EA:386A` | BREATH_OF_FIRE_2_TEXT | 145 | 183 |  |  |  |
| `0x2A38FB` | `$EA:38FB` | BREATH_OF_FIRE_2_TEXT | 83 | 103 |  |  |  |
| `0x2A394E` | `$EA:394E` | BREATH_OF_FIRE_2_TEXT | 141 | 182 |  |  |  |
| `0x2A39DB` | `$EA:39DB` | BREATH_OF_FIRE_2_TEXT | 62 | 87 |  |  |  |
| `0x2A3A19` | `$EA:3A19` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2A3A33` | `$EA:3A33` | BREATH_OF_FIRE_2_TEXT | 121 | 139 |  |  |  |
| `0x2A3AAC` | `$EA:3AAC` | BREATH_OF_FIRE_2_TEXT | 60 | 69 |  |  |  |
| `0x2A3AE8` | `$EA:3AE8` | BREATH_OF_FIRE_2_TEXT | 29 | 34 |  |  |  |
| `0x2A3B05` | `$EA:3B05` | BREATH_OF_FIRE_2_TEXT | 29 | 36 |  |  |  |
| `0x2A3B22` | `$EA:3B22` | BREATH_OF_FIRE_2_TEXT | 63 | 77 |  |  |  |
| `0x2A3B61` | `$EA:3B61` | BREATH_OF_FIRE_2_TEXT | 63 | 77 |  |  |  |
| `0x2A3BA0` | `$EA:3BA0` | BREATH_OF_FIRE_2_TEXT | 102 | 139 |  |  |  |
| `0x2A3C06` | `$EA:3C06` | BREATH_OF_FIRE_2_TEXT | 57 | 75 |  |  |  |
| `0x2A3C3F` | `$EA:3C3F` | BREATH_OF_FIRE_2_TEXT | 114 | 157 |  |  |  |
| `0x2A3CB1` | `$EA:3CB1` | BREATH_OF_FIRE_2_TEXT | 143 | 181 |  |  |  |
| `0x2A3D40` | `$EA:3D40` | BREATH_OF_FIRE_2_TEXT | 96 | 117 |  |  |  |
| `0x2A3DA0` | `$EA:3DA0` | BREATH_OF_FIRE_2_TEXT | 15 | 16 |  |  |  |
| `0x2A3DAF` | `$EA:3DAF` | BREATH_OF_FIRE_2_TEXT | 98 | 111 |  |  |  |
| `0x2A3E11` | `$EA:3E11` | BREATH_OF_FIRE_2_TEXT | 156 | 197 |  |  |  |
| `0x2A3EAD` | `$EA:3EAD` | BREATH_OF_FIRE_2_TEXT | 41 | 48 |  |  |  |
| `0x2A3ED6` | `$EA:3ED6` | BREATH_OF_FIRE_2_TEXT | 84 | 108 |  |  |  |
| `0x2A3F2A` | `$EA:3F2A` | BREATH_OF_FIRE_2_TEXT | 133 | 167 |  |  |  |
| `0x2A3FAF` | `$EA:3FAF` | BREATH_OF_FIRE_2_TEXT | 105 | 132 |  |  |  |
| `0x2A4018` | `$EA:4018` | BREATH_OF_FIRE_2_TEXT | 192 | 242 |  |  |  |
| `0x2A40D8` | `$EA:40D8` | BREATH_OF_FIRE_2_TEXT | 44 | 59 |  |  |  |
| `0x2A4104` | `$EA:4104` | BREATH_OF_FIRE_2_TEXT | 60 | 74 |  |  |  |
| `0x2A4140` | `$EA:4140` | BREATH_OF_FIRE_2_TEXT | 59 | 81 |  |  |  |
| `0x2A417B` | `$EA:417B` | BREATH_OF_FIRE_2_TEXT | 69 | 81 |  |  |  |
| `0x2A41C0` | `$EA:41C0` | BREATH_OF_FIRE_2_TEXT | 87 | 108 |  |  |  |
| `0x2A4217` | `$EA:4217` | BREATH_OF_FIRE_2_TEXT | 47 | 54 |  |  |  |
| `0x2A4246` | `$EA:4246` | BREATH_OF_FIRE_2_TEXT | 125 | 155 |  |  |  |
| `0x2A42C3` | `$EA:42C3` | BREATH_OF_FIRE_2_TEXT | 43 | 45 |  |  |  |
| `0x2A42EE` | `$EA:42EE` | BREATH_OF_FIRE_2_TEXT | 43 | 56 |  |  |  |
| `0x2A4319` | `$EA:4319` | BREATH_OF_FIRE_2_TEXT | 25 | 39 |  |  |  |
| `0x2A4332` | `$EA:4332` | BREATH_OF_FIRE_2_TEXT | 199 | 232 |  |  |  |
| `0x2A43F9` | `$EA:43F9` | BREATH_OF_FIRE_2_TEXT | 76 | 100 |  |  |  |
| `0x2A4445` | `$EA:4445` | BREATH_OF_FIRE_2_TEXT | 47 | 58 |  |  |  |
| `0x2A4474` | `$EA:4474` | BREATH_OF_FIRE_2_TEXT | 88 | 102 |  |  |  |
| `0x2A44CC` | `$EA:44CC` | BREATH_OF_FIRE_2_TEXT | 41 | 48 |  |  |  |
| `0x2A44F5` | `$EA:44F5` | BREATH_OF_FIRE_2_TEXT | 35 | 52 |  |  |  |
| `0x2A4518` | `$EA:4518` | BREATH_OF_FIRE_2_TEXT | 20 | 21 |  |  |  |
| `0x2A452C` | `$EA:452C` | BREATH_OF_FIRE_2_TEXT | 26 | 30 |  |  |  |
| `0x2A4546` | `$EA:4546` | BREATH_OF_FIRE_2_TEXT | 54 | 63 |  |  |  |
| `0x2A457C` | `$EA:457C` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2A4588` | `$EA:4588` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2A459D` | `$EA:459D` | BREATH_OF_FIRE_2_TEXT | 70 | 88 |  |  |  |
| `0x2A45E3` | `$EA:45E3` | BREATH_OF_FIRE_2_TEXT | 53 | 75 |  |  |  |
| `0x2A4618` | `$EA:4618` | BREATH_OF_FIRE_2_TEXT | 115 | 141 |  |  |  |
| `0x2A468B` | `$EA:468B` | BREATH_OF_FIRE_2_TEXT | 83 | 100 |  |  |  |
| `0x2A46DE` | `$EA:46DE` | BREATH_OF_FIRE_2_TEXT | 48 | 69 |  |  |  |
| `0x2A470E` | `$EA:470E` | BREATH_OF_FIRE_2_TEXT | 58 | 79 |  |  |  |
| `0x2A4748` | `$EA:4748` | BREATH_OF_FIRE_2_TEXT | 109 | 140 |  |  |  |
| `0x2A47B5` | `$EA:47B5` | BREATH_OF_FIRE_2_TEXT | 90 | 114 |  |  |  |
| `0x2A480F` | `$EA:480F` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2A4820` | `$EA:4820` | BREATH_OF_FIRE_2_TEXT | 73 | 85 |  |  |  |
| `0x2A4869` | `$EA:4869` | BREATH_OF_FIRE_2_TEXT | 30 | 39 |  |  |  |
| `0x2A4887` | `$EA:4887` | BREATH_OF_FIRE_2_TEXT | 73 | 94 |  |  |  |
| `0x2A48D0` | `$EA:48D0` | BREATH_OF_FIRE_2_TEXT | 144 | 184 |  |  |  |
| `0x2A4960` | `$EA:4960` | BREATH_OF_FIRE_2_TEXT | 143 | 199 |  |  |  |
| `0x2A4986` | `$EA:4986` | BREATH_OF_FIRE_2_TEXT | 105 | 147 |  |  |  |
| `0x2A49EF` | `$EA:49EF` | BREATH_OF_FIRE_2_TEXT | 60 | 71 |  |  |  |
| `0x2A4A2B` | `$EA:4A2B` | BREATH_OF_FIRE_2_TEXT | 112 | 141 |  |  |  |
| `0x2A4A9B` | `$EA:4A9B` | BREATH_OF_FIRE_2_TEXT | 157 | 191 |  |  |  |
| `0x2A4B38` | `$EA:4B38` | BREATH_OF_FIRE_2_TEXT | 35 | 48 |  |  |  |
| `0x2A4B5B` | `$EA:4B5B` | BREATH_OF_FIRE_2_TEXT | 92 | 117 |  |  |  |
| `0x2A4BB7` | `$EA:4BB7` | BREATH_OF_FIRE_2_TEXT | 14 | 15 |  |  |  |
| `0x2A4BC5` | `$EA:4BC5` | BREATH_OF_FIRE_2_TEXT | 96 | 122 |  |  |  |
| `0x2A4C25` | `$EA:4C25` | BREATH_OF_FIRE_2_TEXT | 63 | 70 |  |  |  |
| `0x2A4C64` | `$EA:4C64` | BREATH_OF_FIRE_2_TEXT | 67 | 93 |  |  |  |
| `0x2A4CA7` | `$EA:4CA7` | BREATH_OF_FIRE_2_TEXT | 216 | 264 |  |  |  |
| `0x2A4D7F` | `$EA:4D7F` | BREATH_OF_FIRE_2_TEXT | 20 | 27 |  |  |  |
| `0x2A4D93` | `$EA:4D93` | BREATH_OF_FIRE_2_TEXT | 69 | 88 |  |  |  |
| `0x2A4DD8` | `$EA:4DD8` | BREATH_OF_FIRE_2_TEXT | 47 | 58 |  |  |  |
| `0x2A4E07` | `$EA:4E07` | BREATH_OF_FIRE_2_TEXT | 44 | 55 |  |  |  |
| `0x2A4E33` | `$EA:4E33` | BREATH_OF_FIRE_2_TEXT | 72 | 92 |  |  |  |
| `0x2A4E7B` | `$EA:4E7B` | BREATH_OF_FIRE_2_TEXT | 57 | 64 |  |  |  |
| `0x2A4EB4` | `$EA:4EB4` | BREATH_OF_FIRE_2_TEXT | 71 | 80 |  |  |  |
| `0x2A4EFB` | `$EA:4EFB` | BREATH_OF_FIRE_2_TEXT | 62 | 82 |  |  |  |
| `0x2A4F39` | `$EA:4F39` | BREATH_OF_FIRE_2_TEXT | 78 | 100 |  |  |  |
| `0x2A4F87` | `$EA:4F87` | BREATH_OF_FIRE_2_TEXT | 85 | 111 |  |  |  |
| `0x2A4FDC` | `$EA:4FDC` | BREATH_OF_FIRE_2_TEXT | 46 | 60 |  |  |  |
| `0x2A500A` | `$EA:500A` | BREATH_OF_FIRE_2_TEXT | 25 | 35 |  |  |  |
| `0x2A5023` | `$EA:5023` | BREATH_OF_FIRE_2_TEXT | 107 | 134 |  |  |  |
| `0x2A508E` | `$EA:508E` | BREATH_OF_FIRE_2_TEXT | 45 | 55 |  |  |  |
| `0x2A50BB` | `$EA:50BB` | BREATH_OF_FIRE_2_TEXT | 74 | 89 |  |  |  |
| `0x2A5105` | `$EA:5105` | BREATH_OF_FIRE_2_TEXT | 45 | 53 |  |  |  |
| `0x2A5132` | `$EA:5132` | BREATH_OF_FIRE_2_TEXT | 126 | 167 |  |  |  |
| `0x2A51B0` | `$EA:51B0` | BREATH_OF_FIRE_2_TEXT | 121 | 154 |  |  |  |
| `0x2A5229` | `$EA:5229` | BREATH_OF_FIRE_2_TEXT | 166 | 223 |  |  |  |
| `0x2A52CF` | `$EA:52CF` | BREATH_OF_FIRE_2_TEXT | 141 | 178 |  |  |  |
| `0x2A535C` | `$EA:535C` | BREATH_OF_FIRE_2_TEXT | 46 | 58 |  |  |  |
| `0x2A538A` | `$EA:538A` | BREATH_OF_FIRE_2_TEXT | 112 | 139 |  |  |  |
| `0x2A5427` | `$EA:5427` | BREATH_OF_FIRE_2_TEXT | 68 | 91 |  |  |  |
| `0x2A546B` | `$EA:546B` | BREATH_OF_FIRE_2_TEXT | 55 | 67 |  |  |  |
| `0x2A54A2` | `$EA:54A2` | BREATH_OF_FIRE_2_TEXT | 70 | 91 |  |  |  |
| `0x2A54E8` | `$EA:54E8` | BREATH_OF_FIRE_2_TEXT | 92 | 119 |  |  |  |
| `0x2A5544` | `$EA:5544` | BREATH_OF_FIRE_2_TEXT | 80 | 94 |  |  |  |
| `0x2A5594` | `$EA:5594` | BREATH_OF_FIRE_2_TEXT | 65 | 87 |  |  |  |
| `0x2A55D5` | `$EA:55D5` | BREATH_OF_FIRE_2_TEXT | 57 | 76 |  |  |  |
| `0x2A560E` | `$EA:560E` | BREATH_OF_FIRE_2_TEXT | 33 | 60 |  |  |  |
| `0x2A562F` | `$EA:562F` | BREATH_OF_FIRE_2_TEXT | 137 | 179 |  |  |  |
| `0x2A56B8` | `$EA:56B8` | BREATH_OF_FIRE_2_TEXT | 33 | 50 |  |  |  |
| `0x2A56D9` | `$EA:56D9` | BREATH_OF_FIRE_2_TEXT | 131 | 164 |  |  |  |
| `0x2A575C` | `$EA:575C` | BREATH_OF_FIRE_2_TEXT | 40 | 61 |  |  |  |
| `0x2A5784` | `$EA:5784` | BREATH_OF_FIRE_2_TEXT | 197 | 246 |  |  |  |
| `0x2A5849` | `$EA:5849` | BREATH_OF_FIRE_2_TEXT | 32 | 49 |  |  |  |
| `0x2A5869` | `$EA:5869` | BREATH_OF_FIRE_2_TEXT | 116 | 150 |  |  |  |
| `0x2A58DD` | `$EA:58DD` | BREATH_OF_FIRE_2_TEXT | 27 | 44 |  |  |  |
| `0x2A58F8` | `$EA:58F8` | BREATH_OF_FIRE_2_TEXT | 97 | 120 |  |  |  |
| `0x2A5959` | `$EA:5959` | BREATH_OF_FIRE_2_TEXT | 57 | 77 |  |  |  |
| `0x2A5992` | `$EA:5992` | BREATH_OF_FIRE_2_TEXT | 49 | 57 |  |  |  |
| `0x2A59C3` | `$EA:59C3` | BREATH_OF_FIRE_2_TEXT | 60 | 82 |  |  |  |
| `0x2A59FF` | `$EA:59FF` | BREATH_OF_FIRE_2_TEXT | 35 | 56 |  |  |  |
| `0x2A5A22` | `$EA:5A22` | BREATH_OF_FIRE_2_TEXT | 58 | 85 |  |  |  |
| `0x2A5A5C` | `$EA:5A5C` | BREATH_OF_FIRE_2_TEXT | 60 | 87 |  |  |  |
| `0x2A5A98` | `$EA:5A98` | BREATH_OF_FIRE_2_TEXT | 55 | 81 |  |  |  |
| `0x2A5ACF` | `$EA:5ACF` | BREATH_OF_FIRE_2_TEXT | 60 | 77 |  |  |  |
| `0x2A5B0B` | `$EA:5B0B` | BREATH_OF_FIRE_2_TEXT | 25 | 38 |  |  |  |
| `0x2A5B24` | `$EA:5B24` | BREATH_OF_FIRE_2_TEXT | 52 | 70 |  |  |  |
| `0x2A5B58` | `$EA:5B58` | BREATH_OF_FIRE_2_TEXT | 67 | 87 |  |  |  |
| `0x2A5B9B` | `$EA:5B9B` | BREATH_OF_FIRE_2_TEXT | 24 | 29 |  |  |  |
| `0x2A5BB3` | `$EA:5BB3` | BREATH_OF_FIRE_2_TEXT | 109 | 126 |  |  |  |
| `0x2A5C20` | `$EA:5C20` | BREATH_OF_FIRE_2_TEXT | 123 | 145 |  |  |  |
| `0x2A5C9B` | `$EA:5C9B` | BREATH_OF_FIRE_2_TEXT | 62 | 76 |  |  |  |
| `0x2A5CD9` | `$EA:5CD9` | BREATH_OF_FIRE_2_TEXT | 105 | 127 |  |  |  |
| `0x2A5D42` | `$EA:5D42` | BREATH_OF_FIRE_2_TEXT | 131 | 160 |  |  |  |
| `0x2A5DC5` | `$EA:5DC5` | BREATH_OF_FIRE_2_TEXT | 145 | 192 |  |  |  |
| `0x2A5E56` | `$EA:5E56` | BREATH_OF_FIRE_2_TEXT | 115 | 146 |  |  |  |
| `0x2A5EC9` | `$EA:5EC9` | BREATH_OF_FIRE_2_TEXT | 96 | 115 |  |  |  |
| `0x2A5F29` | `$EA:5F29` | BREATH_OF_FIRE_2_TEXT | 70 | 80 |  |  |  |
| `0x2A5F6F` | `$EA:5F6F` | BREATH_OF_FIRE_2_TEXT | 204 | 280 |  |  |  |
| `0x2A603B` | `$EA:603B` | BREATH_OF_FIRE_2_TEXT | 97 | 126 |  |  |  |
| `0x2A609C` | `$EA:609C` | BREATH_OF_FIRE_2_TEXT | 45 | 60 |  |  |  |
| `0x2A60C9` | `$EA:60C9` | BREATH_OF_FIRE_2_TEXT | 91 | 114 |  |  |  |
| `0x2A6124` | `$EA:6124` | BREATH_OF_FIRE_2_TEXT | 127 | 156 |  |  |  |
| `0x2A61A3` | `$EA:61A3` | BREATH_OF_FIRE_2_TEXT | 100 | 128 |  |  |  |
| `0x2A6207` | `$EA:6207` | BREATH_OF_FIRE_2_TEXT | 28 | 47 |  |  |  |
| `0x2A6223` | `$EA:6223` | BREATH_OF_FIRE_2_TEXT | 47 | 59 |  |  |  |
| `0x2A6252` | `$EA:6252` | BREATH_OF_FIRE_2_TEXT | 53 | 67 |  |  |  |
| `0x2A6287` | `$EA:6287` | BREATH_OF_FIRE_2_TEXT | 50 | 66 |  |  |  |
| `0x2A62B9` | `$EA:62B9` | BREATH_OF_FIRE_2_TEXT | 133 | 177 |  |  |  |
| `0x2A633E` | `$EA:633E` | BREATH_OF_FIRE_2_TEXT | 201 | 249 |  |  |  |
| `0x2A6407` | `$EA:6407` | BREATH_OF_FIRE_2_TEXT | 26 | 35 |  |  |  |
| `0x2A6421` | `$EA:6421` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2A6427` | `$EA:6427` | BREATH_OF_FIRE_2_TEXT | 63 | 77 |  |  |  |
| `0x2A6466` | `$EA:6466` | BREATH_OF_FIRE_2_TEXT | 48 | 60 |  |  |  |
| `0x2A6496` | `$EA:6496` | BREATH_OF_FIRE_2_TEXT | 61 | 71 |  |  |  |
| `0x2A64D3` | `$EA:64D3` | BREATH_OF_FIRE_2_TEXT | 51 | 66 |  |  |  |
| `0x2A6506` | `$EA:6506` | BREATH_OF_FIRE_2_TEXT | 38 | 46 |  |  |  |
| `0x2A652C` | `$EA:652C` | BREATH_OF_FIRE_2_TEXT | 30 | 45 |  |  |  |
| `0x2A654A` | `$EA:654A` | BREATH_OF_FIRE_2_TEXT | 46 | 64 |  |  |  |
| `0x2A6578` | `$EA:6578` | BREATH_OF_FIRE_2_TEXT | 51 | 60 |  |  |  |
| `0x2A65AB` | `$EA:65AB` | BREATH_OF_FIRE_2_TEXT | 101 | 133 |  |  |  |
| `0x2A6610` | `$EA:6610` | BREATH_OF_FIRE_2_TEXT | 25 | 32 |  |  |  |
| `0x2A6629` | `$EA:6629` | BREATH_OF_FIRE_2_TEXT | 28 | 33 |  |  |  |
| `0x2A6645` | `$EA:6645` | BREATH_OF_FIRE_2_TEXT | 50 | 65 |  |  |  |
| `0x2A6677` | `$EA:6677` | BREATH_OF_FIRE_2_TEXT | 71 | 80 |  |  |  |
| `0x2A66BE` | `$EA:66BE` | BREATH_OF_FIRE_2_TEXT | 7 | 7 |  |  |  |
| `0x2A66C5` | `$EA:66C5` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2A66D6` | `$EA:66D6` | BREATH_OF_FIRE_2_TEXT | 79 | 94 |  |  |  |
| `0x2A6725` | `$EA:6725` | BREATH_OF_FIRE_2_TEXT | 90 | 120 |  |  |  |
| `0x2A677F` | `$EA:677F` | BREATH_OF_FIRE_2_TEXT | 69 | 90 |  |  |  |
| `0x2A67C4` | `$EA:67C4` | BREATH_OF_FIRE_2_TEXT | 60 | 76 |  |  |  |
| `0x2A6800` | `$EA:6800` | BREATH_OF_FIRE_2_TEXT | 54 | 63 |  |  |  |
| `0x2A6836` | `$EA:6836` | BREATH_OF_FIRE_2_TEXT | 60 | 77 |  |  |  |
| `0x2A6872` | `$EA:6872` | BREATH_OF_FIRE_2_TEXT | 48 | 61 |  |  |  |
| `0x2A68A2` | `$EA:68A2` | BREATH_OF_FIRE_2_TEXT | 41 | 48 |  |  |  |
| `0x2A68CB` | `$EA:68CB` | BREATH_OF_FIRE_2_TEXT | 62 | 77 |  |  |  |
| `0x2A6909` | `$EA:6909` | BREATH_OF_FIRE_2_TEXT | 94 | 118 |  |  |  |
| `0x2A6967` | `$EA:6967` | BREATH_OF_FIRE_2_TEXT | 60 | 76 |  |  |  |
| `0x2A69A3` | `$EA:69A3` | BREATH_OF_FIRE_2_TEXT | 57 | 68 |  |  |  |
| `0x2A69DC` | `$EA:69DC` | BREATH_OF_FIRE_2_TEXT | 52 | 63 |  |  |  |
| `0x2A6A10` | `$EA:6A10` | BREATH_OF_FIRE_2_TEXT | 68 | 80 |  |  |  |
| `0x2A6A54` | `$EA:6A54` | BREATH_OF_FIRE_2_TEXT | 46 | 52 |  |  |  |
| `0x2A6A82` | `$EA:6A82` | BREATH_OF_FIRE_2_TEXT | 55 | 73 |  |  |  |
| `0x2A6AB9` | `$EA:6AB9` | BREATH_OF_FIRE_2_TEXT | 70 | 89 |  |  |  |
| `0x2A6AFF` | `$EA:6AFF` | BREATH_OF_FIRE_2_TEXT | 55 | 72 |  |  |  |
| `0x2A6B36` | `$EA:6B36` | BREATH_OF_FIRE_2_TEXT | 99 | 115 |  |  |  |
| `0x2A6B99` | `$EA:6B99` | BREATH_OF_FIRE_2_TEXT | 52 | 70 |  |  |  |
| `0x2A6BCD` | `$EA:6BCD` | BREATH_OF_FIRE_2_TEXT | 7 | 7 |  |  |  |
| `0x2A6BD4` | `$EA:6BD4` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2A6BE5` | `$EA:6BE5` | BREATH_OF_FIRE_2_TEXT | 29 | 45 |  |  |  |
| `0x2A6C02` | `$EA:6C02` | BREATH_OF_FIRE_2_TEXT | 22 | 27 |  |  |  |
| `0x2A6C18` | `$EA:6C18` | BREATH_OF_FIRE_2_TEXT | 112 | 152 |  |  |  |
| `0x2A6C88` | `$EA:6C88` | BREATH_OF_FIRE_2_TEXT | 93 | 117 |  |  |  |
| `0x2A6CE5` | `$EA:6CE5` | BREATH_OF_FIRE_2_TEXT | 30 | 35 |  |  |  |
| `0x2A6D03` | `$EA:6D03` | BREATH_OF_FIRE_2_TEXT | 197 | 245 |  |  |  |
| `0x2A6DC8` | `$EA:6DC8` | BREATH_OF_FIRE_2_TEXT | 35 | 58 |  |  |  |
| `0x2A6DEB` | `$EA:6DEB` | BREATH_OF_FIRE_2_TEXT | 46 | 53 |  |  |  |
| `0x2A6E19` | `$EA:6E19` | BREATH_OF_FIRE_2_TEXT | 28 | 36 |  |  |  |
| `0x2A6E35` | `$EA:6E35` | BREATH_OF_FIRE_2_TEXT | 77 | 100 |  |  |  |
| `0x2A6E82` | `$EA:6E82` | BREATH_OF_FIRE_2_TEXT | 68 | 86 |  |  |  |
| `0x2A6EC6` | `$EA:6EC6` | BREATH_OF_FIRE_2_TEXT | 95 | 124 |  |  |  |
| `0x2A6F25` | `$EA:6F25` | BREATH_OF_FIRE_2_TEXT | 103 | 122 |  |  |  |
| `0x2A6F8C` | `$EA:6F8C` | BREATH_OF_FIRE_2_TEXT | 115 | 147 |  |  |  |
| `0x2A6FFF` | `$EA:6FFF` | BREATH_OF_FIRE_2_TEXT | 80 | 97 |  |  |  |
| `0x2A704F` | `$EA:704F` | BREATH_OF_FIRE_2_TEXT | 158 | 199 |  |  |  |
| `0x2A70ED` | `$EA:70ED` | BREATH_OF_FIRE_2_TEXT | 110 | 129 |  |  |  |
| `0x2A715B` | `$EA:715B` | BREATH_OF_FIRE_2_TEXT | 85 | 116 |  |  |  |
| `0x2A71B0` | `$EA:71B0` | BREATH_OF_FIRE_2_TEXT | 114 | 144 |  |  |  |
| `0x2A7222` | `$EA:7222` | BREATH_OF_FIRE_2_TEXT | 9 | 10 |  |  |  |
| `0x2A722B` | `$EA:722B` | BREATH_OF_FIRE_2_TEXT | 57 | 65 |  |  |  |
| `0x2A7264` | `$EA:7264` | BREATH_OF_FIRE_2_TEXT | 48 | 61 |  |  |  |
| `0x2A7294` | `$EA:7294` | BREATH_OF_FIRE_2_TEXT | 119 | 154 |  |  |  |
| `0x2A730B` | `$EA:730B` | BREATH_OF_FIRE_2_TEXT | 154 | 189 |  |  |  |
| `0x2A73A5` | `$EA:73A5` | BREATH_OF_FIRE_2_TEXT | 180 | 229 |  |  |  |
| `0x2A7459` | `$EA:7459` | BREATH_OF_FIRE_2_TEXT | 93 | 115 |  |  |  |
| `0x2A74B6` | `$EA:74B6` | BREATH_OF_FIRE_2_TEXT | 145 | 207 |  |  |  |
| `0x2A7547` | `$EA:7547` | BREATH_OF_FIRE_2_TEXT | 86 | 127 |  |  |  |
| `0x2A759D` | `$EA:759D` | BREATH_OF_FIRE_2_TEXT | 94 | 129 |  |  |  |
| `0x2A75FB` | `$EA:75FB` | BREATH_OF_FIRE_2_TEXT | 79 | 99 |  |  |  |
| `0x2A764A` | `$EA:764A` | BREATH_OF_FIRE_2_TEXT | 83 | 111 |  |  |  |
| `0x2A769D` | `$EA:769D` | BREATH_OF_FIRE_2_TEXT | 91 | 116 |  |  |  |
| `0x2A76F8` | `$EA:76F8` | BREATH_OF_FIRE_2_TEXT | 89 | 112 |  |  |  |
| `0x2A7751` | `$EA:7751` | BREATH_OF_FIRE_2_TEXT | 67 | 87 |  |  |  |
| `0x2A7794` | `$EA:7794` | BREATH_OF_FIRE_2_TEXT | 25 | 47 |  |  |  |
| `0x2A77AD` | `$EA:77AD` | BREATH_OF_FIRE_2_TEXT | 53 | 59 |  |  |  |
| `0x2A77E2` | `$EA:77E2` | BREATH_OF_FIRE_2_TEXT | 44 | 73 |  |  |  |
| `0x2A780E` | `$EA:780E` | BREATH_OF_FIRE_2_TEXT | 42 | 48 |  |  |  |
| `0x2A7838` | `$EA:7838` | BREATH_OF_FIRE_2_TEXT | 64 | 93 |  |  |  |
| `0x2A7878` | `$EA:7878` | BREATH_OF_FIRE_2_TEXT | 58 | 68 |  |  |  |
| `0x2A78B2` | `$EA:78B2` | BREATH_OF_FIRE_2_TEXT | 43 | 64 |  |  |  |
| `0x2A78DD` | `$EA:78DD` | BREATH_OF_FIRE_2_TEXT | 48 | 61 |  |  |  |
| `0x2A790D` | `$EA:790D` | BREATH_OF_FIRE_2_TEXT | 73 | 92 |  |  |  |
| `0x2A7956` | `$EA:7956` | BREATH_OF_FIRE_2_TEXT | 81 | 110 |  |  |  |
| `0x2A79A7` | `$EA:79A7` | BREATH_OF_FIRE_2_TEXT | 64 | 72 |  |  |  |
| `0x2A79E7` | `$EA:79E7` | BREATH_OF_FIRE_2_TEXT | 42 | 51 |  |  |  |
| `0x2A7A11` | `$EA:7A11` | BREATH_OF_FIRE_2_TEXT | 24 | 31 |  |  |  |
| `0x2A7A29` | `$EA:7A29` | BREATH_OF_FIRE_2_TEXT | 38 | 42 |  |  |  |
| `0x2A7A4F` | `$EA:7A4F` | BREATH_OF_FIRE_2_TEXT | 68 | 92 |  |  |  |
| `0x2A7A93` | `$EA:7A93` | BREATH_OF_FIRE_2_TEXT | 48 | 58 |  |  |  |
| `0x2A7AC3` | `$EA:7AC3` | BREATH_OF_FIRE_2_TEXT | 31 | 31 |  |  |  |
| `0x2A7AE2` | `$EA:7AE2` | BREATH_OF_FIRE_2_TEXT | 46 | 72 |  |  |  |
| `0x2A7B10` | `$EA:7B10` | BREATH_OF_FIRE_2_TEXT | 73 | 103 |  |  |  |
| `0x2A7B59` | `$EA:7B59` | BREATH_OF_FIRE_2_TEXT | 108 | 146 |  |  |  |
| `0x2A7BC5` | `$EA:7BC5` | BREATH_OF_FIRE_2_TEXT | 57 | 86 |  |  |  |
| `0x2A7BFE` | `$EA:7BFE` | BREATH_OF_FIRE_2_TEXT | 68 | 96 |  |  |  |
| `0x2A7C42` | `$EA:7C42` | BREATH_OF_FIRE_2_TEXT | 40 | 46 |  |  |  |
| `0x2A7C6A` | `$EA:7C6A` | BREATH_OF_FIRE_2_TEXT | 55 | 76 |  |  |  |
| `0x2A7CA1` | `$EA:7CA1` | BREATH_OF_FIRE_2_TEXT | 95 | 128 |  |  |  |
| `0x2A7D00` | `$EA:7D00` | BREATH_OF_FIRE_2_TEXT | 30 | 44 |  |  |  |
| `0x2A7D1E` | `$EA:7D1E` | BREATH_OF_FIRE_2_TEXT | 40 | 53 |  |  |  |
| `0x2A7D46` | `$EA:7D46` | BREATH_OF_FIRE_2_TEXT | 31 | 34 |  |  |  |
| `0x2A7D65` | `$EA:7D65` | BREATH_OF_FIRE_2_TEXT | 24 | 29 |  |  |  |
| `0x2A7D7D` | `$EA:7D7D` | BREATH_OF_FIRE_2_TEXT | 89 | 129 |  |  |  |
| `0x2A7DD6` | `$EA:7DD6` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2A7DE5` | `$EA:7DE5` | BREATH_OF_FIRE_2_TEXT | 24 | 27 |  |  |  |
| `0x2A7DFD` | `$EA:7DFD` | BREATH_OF_FIRE_2_TEXT | 42 | 54 |  |  |  |
| `0x2A7E27` | `$EA:7E27` | BREATH_OF_FIRE_2_TEXT | 28 | 34 |  |  |  |
| `0x2A7E43` | `$EA:7E43` | BREATH_OF_FIRE_2_TEXT | 65 | 77 |  |  |  |
| `0x2A7E84` | `$EA:7E84` | BREATH_OF_FIRE_2_TEXT | 45 | 53 |  |  |  |
| `0x2A7EB1` | `$EA:7EB1` | BREATH_OF_FIRE_2_TEXT | 30 | 38 |  |  |  |
| `0x2A7ECF` | `$EA:7ECF` | BREATH_OF_FIRE_2_TEXT | 56 | 72 |  |  |  |
| `0x2A7F07` | `$EA:7F07` | BREATH_OF_FIRE_2_TEXT | 62 | 77 |  |  |  |
| `0x2A7F45` | `$EA:7F45` | BREATH_OF_FIRE_2_TEXT | 66 | 83 |  |  |  |
| `0x2A7F87` | `$EA:7F87` | BREATH_OF_FIRE_2_TEXT | 75 | 100 |  |  |  |
| `0x2A7FD2` | `$EA:7FD2` | BREATH_OF_FIRE_2_TEXT | 58 | 72 |  |  |  |
| `0x2A800C` | `$EA:800C` | BREATH_OF_FIRE_2_TEXT | 34 | 44 |  |  |  |
| `0x2A802E` | `$EA:802E` | BREATH_OF_FIRE_2_TEXT | 41 | 46 |  |  |  |
| `0x2A8057` | `$EA:8057` | BREATH_OF_FIRE_2_TEXT | 57 | 67 |  |  |  |
| `0x2A8090` | `$EA:8090` | BREATH_OF_FIRE_2_TEXT | 68 | 90 |  |  |  |
| `0x2A80D4` | `$EA:80D4` | BREATH_OF_FIRE_2_TEXT | 53 | 67 |  |  |  |
| `0x2A8109` | `$EA:8109` | BREATH_OF_FIRE_2_TEXT | 42 | 51 |  |  |  |
| `0x2A8133` | `$EA:8133` | BREATH_OF_FIRE_2_TEXT | 51 | 67 |  |  |  |
| `0x2A8166` | `$EA:8166` | BREATH_OF_FIRE_2_TEXT | 29 | 46 |  |  |  |
| `0x2A8183` | `$EA:8183` | BREATH_OF_FIRE_2_TEXT | 78 | 93 |  |  |  |
| `0x2A81D1` | `$EA:81D1` | BREATH_OF_FIRE_2_TEXT | 13 | 17 |  |  |  |
| `0x2A81DE` | `$EA:81DE` | BREATH_OF_FIRE_2_TEXT | 62 | 84 |  |  |  |
| `0x2A821C` | `$EA:821C` | BREATH_OF_FIRE_2_TEXT | 84 | 105 |  |  |  |
| `0x2A8270` | `$EA:8270` | BREATH_OF_FIRE_2_TEXT | 72 | 92 |  |  |  |
| `0x2A82B8` | `$EA:82B8` | BREATH_OF_FIRE_2_TEXT | 19 | 26 |  |  |  |
| `0x2A82CB` | `$EA:82CB` | BREATH_OF_FIRE_2_TEXT | 69 | 100 |  |  |  |
| `0x2A8310` | `$EA:8310` | BREATH_OF_FIRE_2_TEXT | 50 | 60 |  |  |  |
| `0x2A8342` | `$EA:8342` | BREATH_OF_FIRE_2_TEXT | 50 | 71 |  |  |  |
| `0x2A8374` | `$EA:8374` | BREATH_OF_FIRE_2_TEXT | 32 | 47 |  |  |  |
| `0x2A8394` | `$EA:8394` | BREATH_OF_FIRE_2_TEXT | 33 | 34 |  |  |  |
| `0x2A83B5` | `$EA:83B5` | BREATH_OF_FIRE_2_TEXT | 38 | 50 |  |  |  |
| `0x2A83DB` | `$EA:83DB` | BREATH_OF_FIRE_2_TEXT | 68 | 89 |  |  |  |
| `0x2A841F` | `$EA:841F` | BREATH_OF_FIRE_2_TEXT | 116 | 152 |  |  |  |
| `0x2A8493` | `$EA:8493` | BREATH_OF_FIRE_2_TEXT | 36 | 40 |  |  |  |
| `0x2A84B7` | `$EA:84B7` | BREATH_OF_FIRE_2_TEXT | 77 | 92 |  |  |  |
| `0x2A8504` | `$EA:8504` | BREATH_OF_FIRE_2_TEXT | 88 | 107 |  |  |  |
| `0x2A855C` | `$EA:855C` | BREATH_OF_FIRE_2_TEXT | 80 | 96 |  |  |  |
| `0x2A85AC` | `$EA:85AC` | BREATH_OF_FIRE_2_TEXT | 39 | 46 |  |  |  |
| `0x2A85D3` | `$EA:85D3` | BREATH_OF_FIRE_2_TEXT | 48 | 58 |  |  |  |
| `0x2A8603` | `$EA:8603` | BREATH_OF_FIRE_2_TEXT | 56 | 70 |  |  |  |
| `0x2A863B` | `$EA:863B` | BREATH_OF_FIRE_2_TEXT | 32 | 39 |  |  |  |
| `0x2A865B` | `$EA:865B` | BREATH_OF_FIRE_2_TEXT | 43 | 55 |  |  |  |
| `0x2A8686` | `$EA:8686` | BREATH_OF_FIRE_2_TEXT | 34 | 49 |  |  |  |
| `0x2A86A8` | `$EA:86A8` | BREATH_OF_FIRE_2_TEXT | 83 | 103 |  |  |  |
| `0x2A86FB` | `$EA:86FB` | BREATH_OF_FIRE_2_TEXT | 45 | 55 |  |  |  |
| `0x2A8728` | `$EA:8728` | BREATH_OF_FIRE_2_TEXT | 30 | 35 |  |  |  |
| `0x2A8746` | `$EA:8746` | BREATH_OF_FIRE_2_TEXT | 51 | 64 |  |  |  |
| `0x2A8779` | `$EA:8779` | BREATH_OF_FIRE_2_TEXT | 46 | 54 |  |  |  |
| `0x2A87A7` | `$EA:87A7` | BREATH_OF_FIRE_2_TEXT | 9 | 9 |  |  |  |
| `0x2A87B0` | `$EA:87B0` | BREATH_OF_FIRE_2_TEXT | 48 | 57 |  |  |  |
| `0x2A87E0` | `$EA:87E0` | BREATH_OF_FIRE_2_TEXT | 52 | 65 |  |  |  |
| `0x2A8814` | `$EA:8814` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2A8827` | `$EA:8827` | BREATH_OF_FIRE_2_TEXT | 30 | 39 |  |  |  |
| `0x2A8845` | `$EA:8845` | BREATH_OF_FIRE_2_TEXT | 33 | 41 |  |  |  |
| `0x2A8866` | `$EA:8866` | BREATH_OF_FIRE_2_TEXT | 114 | 132 |  |  |  |
| `0x2A88D8` | `$EA:88D8` | BREATH_OF_FIRE_2_TEXT | 143 | 167 |  |  |  |
| `0x2A8967` | `$EA:8967` | BREATH_OF_FIRE_2_TEXT | 122 | 148 |  |  |  |
| `0x2A89E1` | `$EA:89E1` | BREATH_OF_FIRE_2_TEXT | 75 | 87 |  |  |  |
| `0x2A8A2C` | `$EA:8A2C` | BREATH_OF_FIRE_2_TEXT | 67 | 75 |  |  |  |
| `0x2A8A6F` | `$EA:8A6F` | BREATH_OF_FIRE_2_TEXT | 76 | 89 |  |  |  |
| `0x2A8ABB` | `$EA:8ABB` | BREATH_OF_FIRE_2_TEXT | 50 | 65 |  |  |  |
| `0x2A8AED` | `$EA:8AED` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2A8B01` | `$EA:8B01` | BREATH_OF_FIRE_2_TEXT | 23 | 30 |  |  |  |
| `0x2A8B18` | `$EA:8B18` | BREATH_OF_FIRE_2_TEXT | 20 | 23 |  |  |  |
| `0x2A8B2C` | `$EA:8B2C` | BREATH_OF_FIRE_2_TEXT | 34 | 44 |  |  |  |
| `0x2A8B4E` | `$EA:8B4E` | BREATH_OF_FIRE_2_TEXT | 32 | 35 |  |  |  |
| `0x2A8B6E` | `$EA:8B6E` | BREATH_OF_FIRE_2_TEXT | 46 | 58 |  |  |  |
| `0x2A8B9C` | `$EA:8B9C` | BREATH_OF_FIRE_2_TEXT | 23 | 32 |  |  |  |
| `0x2A8BB3` | `$EA:8BB3` | BREATH_OF_FIRE_2_TEXT | 42 | 54 |  |  |  |
| `0x2A8BDD` | `$EA:8BDD` | BREATH_OF_FIRE_2_TEXT | 31 | 39 |  |  |  |
| `0x2A8BFC` | `$EA:8BFC` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2A8C13` | `$EA:8C13` | BREATH_OF_FIRE_2_TEXT | 59 | 79 |  |  |  |
| `0x2A8C4E` | `$EA:8C4E` | BREATH_OF_FIRE_2_TEXT | 38 | 50 |  |  |  |
| `0x2A8C74` | `$EA:8C74` | BREATH_OF_FIRE_2_TEXT | 40 | 47 |  |  |  |
| `0x2A8C9C` | `$EA:8C9C` | BREATH_OF_FIRE_2_TEXT | 37 | 42 |  |  |  |
| `0x2A8CC1` | `$EA:8CC1` | BREATH_OF_FIRE_2_TEXT | 32 | 38 |  |  |  |
| `0x2A8CE1` | `$EA:8CE1` | BREATH_OF_FIRE_2_TEXT | 45 | 55 |  |  |  |
| `0x2A8D0E` | `$EA:8D0E` | BREATH_OF_FIRE_2_TEXT | 51 | 59 |  |  |  |
| `0x2A8D41` | `$EA:8D41` | BREATH_OF_FIRE_2_TEXT | 34 | 40 |  |  |  |
| `0x2A8D63` | `$EA:8D63` | BREATH_OF_FIRE_2_TEXT | 52 | 59 |  |  |  |
| `0x2A8D97` | `$EA:8D97` | BREATH_OF_FIRE_2_TEXT | 76 | 87 |  |  |  |
| `0x2A8DE3` | `$EA:8DE3` | BREATH_OF_FIRE_2_TEXT | 106 | 131 |  |  |  |
| `0x2A8E4D` | `$EA:8E4D` | BREATH_OF_FIRE_2_TEXT | 101 | 128 |  |  |  |
| `0x2A8EB2` | `$EA:8EB2` | BREATH_OF_FIRE_2_TEXT | 100 | 125 |  |  |  |
| `0x2A8F16` | `$EA:8F16` | BREATH_OF_FIRE_2_TEXT | 118 | 152 |  |  |  |
| `0x2A8F8C` | `$EA:8F8C` | BREATH_OF_FIRE_2_TEXT | 78 | 96 |  |  |  |
| `0x2A8FDA` | `$EA:8FDA` | BREATH_OF_FIRE_2_TEXT | 91 | 114 |  |  |  |
| `0x2A9035` | `$EA:9035` | BREATH_OF_FIRE_2_TEXT | 175 | 218 |  |  |  |
| `0x2A90E4` | `$EA:90E4` | BREATH_OF_FIRE_2_TEXT | 87 | 103 |  |  |  |
| `0x2A913B` | `$EA:913B` | BREATH_OF_FIRE_2_TEXT | 160 | 210 |  |  |  |
| `0x2A91DB` | `$EA:91DB` | BREATH_OF_FIRE_2_TEXT | 104 | 128 |  |  |  |
| `0x2A9243` | `$EA:9243` | BREATH_OF_FIRE_2_TEXT | 79 | 102 |  |  |  |
| `0x2A9292` | `$EA:9292` | BREATH_OF_FIRE_2_TEXT | 207 | 254 |  |  |  |
| `0x2A9361` | `$EA:9361` | BREATH_OF_FIRE_2_TEXT | 60 | 70 |  |  |  |
| `0x2A939D` | `$EA:939D` | BREATH_OF_FIRE_2_TEXT | 201 | 231 |  |  |  |
| `0x2A9466` | `$EA:9466` | BREATH_OF_FIRE_2_TEXT | 124 | 171 |  |  |  |
| `0x2A94E2` | `$EA:94E2` | BREATH_OF_FIRE_2_TEXT | 63 | 86 |  |  |  |
| `0x2A9521` | `$EA:9521` | BREATH_OF_FIRE_2_TEXT | 140 | 182 |  |  |  |
| `0x2A9553` | `$EA:9553` | BREATH_OF_FIRE_2_TEXT | 90 | 121 |  |  |  |
| `0x2A95AD` | `$EA:95AD` | BREATH_OF_FIRE_2_TEXT | 69 | 91 |  |  |  |
| `0x2A95F2` | `$EA:95F2` | BREATH_OF_FIRE_2_TEXT | 52 | 64 |  |  |  |
| `0x2A9626` | `$EA:9626` | BREATH_OF_FIRE_2_TEXT | 46 | 62 |  |  |  |
| `0x2A9654` | `$EA:9654` | BREATH_OF_FIRE_2_TEXT | 84 | 99 |  |  |  |
| `0x2A96A8` | `$EA:96A8` | BREATH_OF_FIRE_2_TEXT | 79 | 106 |  |  |  |
| `0x2A96F7` | `$EA:96F7` | BREATH_OF_FIRE_2_TEXT | 14 | 20 |  |  |  |
| `0x2A9705` | `$EA:9705` | BREATH_OF_FIRE_2_TEXT | 62 | 72 |  |  |  |
| `0x2A9743` | `$EA:9743` | BREATH_OF_FIRE_2_TEXT | 45 | 55 |  |  |  |
| `0x2A9770` | `$EA:9770` | BREATH_OF_FIRE_2_TEXT | 95 | 120 |  |  |  |
| `0x2A97CF` | `$EA:97CF` | BREATH_OF_FIRE_2_TEXT | 89 | 110 |  |  |  |
| `0x2A9828` | `$EA:9828` | BREATH_OF_FIRE_2_TEXT | 54 | 67 |  |  |  |
| `0x2A985E` | `$EA:985E` | BREATH_OF_FIRE_2_TEXT | 172 | 215 |  |  |  |
| `0x2A990A` | `$EA:990A` | BREATH_OF_FIRE_2_TEXT | 108 | 126 |  |  |  |
| `0x2A9976` | `$EA:9976` | BREATH_OF_FIRE_2_TEXT | 56 | 63 |  |  |  |
| `0x2A99AE` | `$EA:99AE` | BREATH_OF_FIRE_2_TEXT | 60 | 73 |  |  |  |
| `0x2A99EA` | `$EA:99EA` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2A99F0` | `$EA:99F0` | BREATH_OF_FIRE_2_TEXT | 7 | 7 |  |  |  |
| `0x2A99F7` | `$EA:99F7` | BREATH_OF_FIRE_2_TEXT | 26 | 38 |  |  |  |
| `0x2A9A11` | `$EA:9A11` | BREATH_OF_FIRE_2_TEXT | 14 | 20 |  |  |  |
| `0x2A9A1F` | `$EA:9A1F` | BREATH_OF_FIRE_2_TEXT | 12 | 14 |  |  |  |
| `0x2A9A2B` | `$EA:9A2B` | BREATH_OF_FIRE_2_TEXT | 27 | 32 |  |  |  |
| `0x2A9A46` | `$EA:9A46` | BREATH_OF_FIRE_2_TEXT | 75 | 98 |  |  |  |
| `0x2A9A91` | `$EA:9A91` | BREATH_OF_FIRE_2_TEXT | 83 | 94 |  |  |  |
| `0x2A9AE4` | `$EA:9AE4` | BREATH_OF_FIRE_2_TEXT | 29 | 43 |  |  |  |
| `0x2A9B01` | `$EA:9B01` | BREATH_OF_FIRE_2_TEXT | 38 | 49 |  |  |  |
| `0x2A9B27` | `$EA:9B27` | BREATH_OF_FIRE_2_TEXT | 94 | 111 |  |  |  |
| `0x2A9B85` | `$EA:9B85` | BREATH_OF_FIRE_2_TEXT | 110 | 133 |  |  |  |
| `0x2A9BF3` | `$EA:9BF3` | BREATH_OF_FIRE_2_TEXT | 40 | 47 |  |  |  |
| `0x2A9C1B` | `$EA:9C1B` | BREATH_OF_FIRE_2_TEXT | 11 | 13 |  |  |  |
| `0x2A9C26` | `$EA:9C26` | BREATH_OF_FIRE_2_TEXT | 25 | 32 |  |  |  |
| `0x2A9C3F` | `$EA:9C3F` | BREATH_OF_FIRE_2_TEXT | 13 | 13 |  |  |  |
| `0x2A9C4C` | `$EA:9C4C` | BREATH_OF_FIRE_2_TEXT | 57 | 76 |  |  |  |
| `0x2A9C85` | `$EA:9C85` | BREATH_OF_FIRE_2_TEXT | 101 | 129 |  |  |  |
| `0x2A9CEA` | `$EA:9CEA` | BREATH_OF_FIRE_2_TEXT | 98 | 126 |  |  |  |
| `0x2A9D4C` | `$EA:9D4C` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x2A9D66` | `$EA:9D66` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2A9D7B` | `$EA:9D7B` | BREATH_OF_FIRE_2_TEXT | 98 | 133 |  |  |  |
| `0x2A9DDD` | `$EA:9DDD` | BREATH_OF_FIRE_2_TEXT | 91 | 117 |  |  |  |
| `0x2A9E38` | `$EA:9E38` | BREATH_OF_FIRE_2_TEXT | 33 | 41 |  |  |  |
| `0x2A9E59` | `$EA:9E59` | BREATH_OF_FIRE_2_TEXT | 151 | 199 |  |  |  |
| `0x2A9EF0` | `$EA:9EF0` | BREATH_OF_FIRE_2_TEXT | 107 | 140 |  |  |  |
| `0x2A9F5B` | `$EA:9F5B` | BREATH_OF_FIRE_2_TEXT | 129 | 170 |  |  |  |
| `0x2A9FDC` | `$EA:9FDC` | BREATH_OF_FIRE_2_TEXT | 111 | 139 |  |  |  |
| `0x2AA04B` | `$EA:A04B` | BREATH_OF_FIRE_2_TEXT | 58 | 73 |  |  |  |
| `0x2AA085` | `$EA:A085` | BREATH_OF_FIRE_2_TEXT | 53 | 66 |  |  |  |
| `0x2AA0BA` | `$EA:A0BA` | BREATH_OF_FIRE_2_TEXT | 157 | 198 |  |  |  |
| `0x2AA157` | `$EA:A157` | BREATH_OF_FIRE_2_TEXT | 145 | 181 |  |  |  |
| `0x2AA1E8` | `$EA:A1E8` | BREATH_OF_FIRE_2_TEXT | 119 | 157 |  |  |  |
| `0x2AA25F` | `$EA:A25F` | BREATH_OF_FIRE_2_TEXT | 101 | 121 |  |  |  |
| `0x2AA2C4` | `$EA:A2C4` | BREATH_OF_FIRE_2_TEXT | 107 | 132 |  |  |  |
| `0x2AA32F` | `$EA:A32F` | BREATH_OF_FIRE_2_TEXT | 88 | 104 |  |  |  |
| `0x2AA387` | `$EA:A387` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2AA39C` | `$EA:A39C` | BREATH_OF_FIRE_2_TEXT | 63 | 84 |  |  |  |
| `0x2AA3DB` | `$EA:A3DB` | BREATH_OF_FIRE_2_TEXT | 66 | 85 |  |  |  |
| `0x2AA41D` | `$EA:A41D` | BREATH_OF_FIRE_2_TEXT | 44 | 61 |  |  |  |
| `0x2AA449` | `$EA:A449` | BREATH_OF_FIRE_2_TEXT | 34 | 40 |  |  |  |
| `0x2AA46B` | `$EA:A46B` | BREATH_OF_FIRE_2_TEXT | 28 | 33 |  |  |  |
| `0x2AA487` | `$EA:A487` | BREATH_OF_FIRE_2_TEXT | 74 | 95 |  |  |  |
| `0x2AA4D1` | `$EA:A4D1` | BREATH_OF_FIRE_2_TEXT | 72 | 91 |  |  |  |
| `0x2AA519` | `$EA:A519` | BREATH_OF_FIRE_2_TEXT | 73 | 87 |  |  |  |
| `0x2AA562` | `$EA:A562` | BREATH_OF_FIRE_2_TEXT | 25 | 34 |  |  |  |
| `0x2AA57B` | `$EA:A57B` | BREATH_OF_FIRE_2_TEXT | 50 | 67 |  |  |  |
| `0x2AA5AD` | `$EA:A5AD` | BREATH_OF_FIRE_2_TEXT | 47 | 63 |  |  |  |
| `0x2AA5DC` | `$EA:A5DC` | BREATH_OF_FIRE_2_TEXT | 68 | 90 |  |  |  |
| `0x2AA620` | `$EA:A620` | BREATH_OF_FIRE_2_TEXT | 73 | 87 |  |  |  |
| `0x2AA669` | `$EA:A669` | BREATH_OF_FIRE_2_TEXT | 57 | 83 |  |  |  |
| `0x2AA6A2` | `$EA:A6A2` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2AA6B3` | `$EA:A6B3` | BREATH_OF_FIRE_2_TEXT | 33 | 54 |  |  |  |
| `0x2AA6D4` | `$EA:A6D4` | BREATH_OF_FIRE_2_TEXT | 53 | 76 |  |  |  |
| `0x2AA709` | `$EA:A709` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x2AA722` | `$EA:A722` | BREATH_OF_FIRE_2_TEXT | 133 | 179 |  |  |  |
| `0x2AA7A7` | `$EA:A7A7` | BREATH_OF_FIRE_2_TEXT | 80 | 102 |  |  |  |
| `0x2AA7F7` | `$EA:A7F7` | BREATH_OF_FIRE_2_TEXT | 46 | 60 |  |  |  |
| `0x2AA825` | `$EA:A825` | BREATH_OF_FIRE_2_TEXT | 76 | 97 |  |  |  |
| `0x2AA871` | `$EA:A871` | BREATH_OF_FIRE_2_TEXT | 63 | 84 |  |  |  |
| `0x2AA8B0` | `$EA:A8B0` | BREATH_OF_FIRE_2_TEXT | 58 | 79 |  |  |  |
| `0x2AA8EA` | `$EA:A8EA` | BREATH_OF_FIRE_2_TEXT | 72 | 95 |  |  |  |
| `0x2AA932` | `$EA:A932` | BREATH_OF_FIRE_2_TEXT | 13 | 15 |  |  |  |
| `0x2AA93F` | `$EA:A93F` | BREATH_OF_FIRE_2_TEXT | 55 | 73 |  |  |  |
| `0x2AA976` | `$EA:A976` | BREATH_OF_FIRE_2_TEXT | 132 | 172 |  |  |  |
| `0x2AA9FA` | `$EA:A9FA` | BREATH_OF_FIRE_2_TEXT | 11 | 12 |  |  |  |
| `0x2AAA05` | `$EA:AA05` | BREATH_OF_FIRE_2_TEXT | 161 | 206 |  |  |  |
| `0x2AAAA6` | `$EA:AAA6` | BREATH_OF_FIRE_2_TEXT | 56 | 70 |  |  |  |
| `0x2AAADE` | `$EA:AADE` | BREATH_OF_FIRE_2_TEXT | 64 | 75 |  |  |  |
| `0x2AAB1E` | `$EA:AB1E` | BREATH_OF_FIRE_2_TEXT | 89 | 106 |  |  |  |
| `0x2AAB77` | `$EA:AB77` | BREATH_OF_FIRE_2_TEXT | 94 | 122 |  |  |  |
| `0x2AABD5` | `$EA:ABD5` | BREATH_OF_FIRE_2_TEXT | 100 | 124 |  |  |  |
| `0x2AAC39` | `$EA:AC39` | BREATH_OF_FIRE_2_TEXT | 133 | 170 |  |  |  |
| `0x2AACBE` | `$EA:ACBE` | BREATH_OF_FIRE_2_TEXT | 120 | 159 |  |  |  |
| `0x2AAD36` | `$EA:AD36` | BREATH_OF_FIRE_2_TEXT | 95 | 136 |  |  |  |
| `0x2AAD95` | `$EA:AD95` | BREATH_OF_FIRE_2_TEXT | 113 | 160 |  |  |  |
| `0x2AAE06` | `$EA:AE06` | BREATH_OF_FIRE_2_TEXT | 13 | 13 |  |  |  |
| `0x2AAE13` | `$EA:AE13` | BREATH_OF_FIRE_2_TEXT | 46 | 64 |  |  |  |
| `0x2AAE41` | `$EA:AE41` | BREATH_OF_FIRE_2_TEXT | 76 | 92 |  |  |  |
| `0x2AAE8D` | `$EA:AE8D` | BREATH_OF_FIRE_2_TEXT | 62 | 72 |  |  |  |
| `0x2AAECB` | `$EA:AECB` | BREATH_OF_FIRE_2_TEXT | 55 | 64 |  |  |  |
| `0x2AAF02` | `$EA:AF02` | BREATH_OF_FIRE_2_TEXT | 40 | 51 |  |  |  |
| `0x2AAF2A` | `$EA:AF2A` | BREATH_OF_FIRE_2_TEXT | 35 | 45 |  |  |  |
| `0x2AAF4D` | `$EA:AF4D` | BREATH_OF_FIRE_2_TEXT | 102 | 120 |  |  |  |
| `0x2AAFB3` | `$EA:AFB3` | BREATH_OF_FIRE_2_TEXT | 33 | 43 |  |  |  |
| `0x2AAFD4` | `$EA:AFD4` | BREATH_OF_FIRE_2_TEXT | 63 | 73 |  |  |  |
| `0x2AB013` | `$EA:B013` | BREATH_OF_FIRE_2_TEXT | 98 | 124 |  |  |  |
| `0x2AB075` | `$EA:B075` | BREATH_OF_FIRE_2_TEXT | 22 | 33 |  |  |  |
| `0x2AB08B` | `$EA:B08B` | BREATH_OF_FIRE_2_TEXT | 19 | 28 |  |  |  |
| `0x2AB09E` | `$EA:B09E` | BREATH_OF_FIRE_2_TEXT | 112 | 146 |  |  |  |
| `0x2AB10E` | `$EA:B10E` | BREATH_OF_FIRE_2_TEXT | 76 | 99 |  |  |  |
| `0x2AB15A` | `$EA:B15A` | BREATH_OF_FIRE_2_TEXT | 130 | 167 |  |  |  |
| `0x2AB1DC` | `$EA:B1DC` | BREATH_OF_FIRE_2_TEXT | 110 | 132 |  |  |  |
| `0x2AB24A` | `$EA:B24A` | BREATH_OF_FIRE_2_TEXT | 64 | 81 |  |  |  |
| `0x2AB28A` | `$EA:B28A` | BREATH_OF_FIRE_2_TEXT | 36 | 51 |  |  |  |
| `0x2AB2AE` | `$EA:B2AE` | BREATH_OF_FIRE_2_TEXT | 12 | 13 |  |  |  |
| `0x2AB2BA` | `$EA:B2BA` | BREATH_OF_FIRE_2_TEXT | 7 | 7 |  |  |  |
| `0x2AB2C1` | `$EA:B2C1` | BREATH_OF_FIRE_2_TEXT | 30 | 37 |  |  |  |
| `0x2AB2DF` | `$EA:B2DF` | BREATH_OF_FIRE_2_TEXT | 33 | 37 |  |  |  |
| `0x2AB300` | `$EA:B300` | BREATH_OF_FIRE_2_TEXT | 24 | 32 |  |  |  |
| `0x2AB318` | `$EA:B318` | BREATH_OF_FIRE_2_TEXT | 61 | 79 |  |  |  |
| `0x2AB355` | `$EA:B355` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x2AB36F` | `$EA:B36F` | BREATH_OF_FIRE_2_TEXT | 15 | 23 |  |  |  |
| `0x2AB37E` | `$EA:B37E` | BREATH_OF_FIRE_2_TEXT | 60 | 76 |  |  |  |
| `0x2AB3BA` | `$EA:B3BA` | BREATH_OF_FIRE_2_TEXT | 67 | 81 |  |  |  |
| `0x2AB3FD` | `$EA:B3FD` | BREATH_OF_FIRE_2_TEXT | 70 | 93 |  |  |  |
| `0x2AB443` | `$EA:B443` | BREATH_OF_FIRE_2_TEXT | 44 | 54 |  |  |  |
| `0x2AB46F` | `$EA:B46F` | BREATH_OF_FIRE_2_TEXT | 32 | 41 |  |  |  |
| `0x2AB48F` | `$EA:B48F` | BREATH_OF_FIRE_2_TEXT | 148 | 191 |  |  |  |
| `0x2AB523` | `$EA:B523` | BREATH_OF_FIRE_2_TEXT | 141 | 186 |  |  |  |
| `0x2AB5B0` | `$EA:B5B0` | BREATH_OF_FIRE_2_TEXT | 137 | 190 |  |  |  |
| `0x2AB639` | `$EA:B639` | BREATH_OF_FIRE_2_TEXT | 80 | 105 |  |  |  |
| `0x2AB689` | `$EA:B689` | BREATH_OF_FIRE_2_TEXT | 51 | 66 |  |  |  |
| `0x2AB6BC` | `$EA:B6BC` | BREATH_OF_FIRE_2_TEXT | 18 | 21 |  |  |  |
| `0x2AB6CE` | `$EA:B6CE` | BREATH_OF_FIRE_2_TEXT | 36 | 46 |  |  |  |
| `0x2AB6F2` | `$EA:B6F2` | BREATH_OF_FIRE_2_TEXT | 36 | 43 |  |  |  |
| `0x2AB716` | `$EA:B716` | BREATH_OF_FIRE_2_TEXT | 72 | 94 |  |  |  |
| `0x2AB75E` | `$EA:B75E` | BREATH_OF_FIRE_2_TEXT | 205 | 254 |  |  |  |
| `0x2AB82B` | `$EA:B82B` | BREATH_OF_FIRE_2_TEXT | 32 | 48 |  |  |  |
| `0x2AB84B` | `$EA:B84B` | BREATH_OF_FIRE_2_TEXT | 73 | 105 |  |  |  |
| `0x2AB894` | `$EA:B894` | BREATH_OF_FIRE_2_TEXT | 89 | 109 |  |  |  |
| `0x2AB8ED` | `$EA:B8ED` | BREATH_OF_FIRE_2_TEXT | 11 | 11 |  |  |  |
| `0x2AB8F8` | `$EA:B8F8` | BREATH_OF_FIRE_2_TEXT | 59 | 77 |  |  |  |
| `0x2AB933` | `$EA:B933` | BREATH_OF_FIRE_2_TEXT | 77 | 101 |  |  |  |
| `0x2AB980` | `$EA:B980` | BREATH_OF_FIRE_2_TEXT | 35 | 42 |  |  |  |
| `0x2AB9A3` | `$EA:B9A3` | BREATH_OF_FIRE_2_TEXT | 51 | 63 |  |  |  |
| `0x2AB9D6` | `$EA:B9D6` | BREATH_OF_FIRE_2_TEXT | 62 | 74 |  |  |  |
| `0x2ABA14` | `$EA:BA14` | BREATH_OF_FIRE_2_TEXT | 70 | 98 |  |  |  |
| `0x2ABA5A` | `$EA:BA5A` | BREATH_OF_FIRE_2_TEXT | 35 | 47 |  |  |  |
| `0x2ABA7D` | `$EA:BA7D` | BREATH_OF_FIRE_2_TEXT | 18 | 26 |  |  |  |
| `0x2ABA8F` | `$EA:BA8F` | BREATH_OF_FIRE_2_TEXT | 30 | 37 |  |  |  |
| `0x2ABAAD` | `$EA:BAAD` | BREATH_OF_FIRE_2_TEXT | 22 | 26 |  |  |  |
| `0x2ABAC3` | `$EA:BAC3` | BREATH_OF_FIRE_2_TEXT | 10 | 10 |  |  |  |
| `0x2ABACD` | `$EA:BACD` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x2ABAE6` | `$EA:BAE6` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2ABAFB` | `$EA:BAFB` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2ABB0B` | `$EA:BB0B` | BREATH_OF_FIRE_2_TEXT | 16 | 18 |  |  |  |
| `0x2ABB1B` | `$EA:BB1B` | BREATH_OF_FIRE_2_TEXT | 52 | 72 |  |  |  |
| `0x2ABB4F` | `$EA:BB4F` | BREATH_OF_FIRE_2_TEXT | 66 | 86 |  |  |  |
| `0x2ABB91` | `$EA:BB91` | BREATH_OF_FIRE_2_TEXT | 53 | 65 |  |  |  |
| `0x2ABBC6` | `$EA:BBC6` | BREATH_OF_FIRE_2_TEXT | 123 | 169 |  |  |  |
| `0x2ABC41` | `$EA:BC41` | BREATH_OF_FIRE_2_TEXT | 111 | 152 |  |  |  |
| `0x2ABCB0` | `$EA:BCB0` | BREATH_OF_FIRE_2_TEXT | 17 | 22 |  |  |  |
| `0x2ABCC1` | `$EA:BCC1` | BREATH_OF_FIRE_2_TEXT | 131 | 168 |  |  |  |
| `0x2ABD44` | `$EA:BD44` | BREATH_OF_FIRE_2_TEXT | 17 | 18 |  |  |  |
| `0x2ABD55` | `$EA:BD55` | BREATH_OF_FIRE_2_TEXT | 51 | 64 |  |  |  |
| `0x2ABD88` | `$EA:BD88` | BREATH_OF_FIRE_2_TEXT | 43 | 51 |  |  |  |
| `0x2ABDB3` | `$EA:BDB3` | BREATH_OF_FIRE_2_TEXT | 75 | 90 |  |  |  |
| `0x2ABDFE` | `$EA:BDFE` | BREATH_OF_FIRE_2_TEXT | 32 | 37 |  |  |  |
| `0x2ABE1E` | `$EA:BE1E` | BREATH_OF_FIRE_2_TEXT | 38 | 46 |  |  |  |
| `0x2ABE44` | `$EA:BE44` | BREATH_OF_FIRE_2_TEXT | 24 | 33 |  |  |  |
| `0x2ABE5C` | `$EA:BE5C` | BREATH_OF_FIRE_2_TEXT | 95 | 125 |  |  |  |
| `0x2ABEBB` | `$EA:BEBB` | BREATH_OF_FIRE_2_TEXT | 57 | 72 |  |  |  |
| `0x2ABEF4` | `$EA:BEF4` | BREATH_OF_FIRE_2_TEXT | 83 | 122 |  |  |  |
| `0x2ABF47` | `$EA:BF47` | BREATH_OF_FIRE_2_TEXT | 41 | 57 |  |  |  |
| `0x2ABF70` | `$EA:BF70` | BREATH_OF_FIRE_2_TEXT | 10 | 23 |  |  |  |
| `0x2ABF7A` | `$EA:BF7A` | BREATH_OF_FIRE_2_TEXT | 144 | 202 |  |  |  |
| `0x2AC00A` | `$EA:C00A` | BREATH_OF_FIRE_2_TEXT | 95 | 122 |  |  |  |
| `0x2AC069` | `$EA:C069` | BREATH_OF_FIRE_2_TEXT | 88 | 103 |  |  |  |
| `0x2AC0C1` | `$EA:C0C1` | BREATH_OF_FIRE_2_TEXT | 86 | 118 |  |  |  |
| `0x2AC117` | `$EA:C117` | BREATH_OF_FIRE_2_TEXT | 7 | 9 |  |  |  |
| `0x2AC11E` | `$EA:C11E` | BREATH_OF_FIRE_2_TEXT | 16 | 17 |  |  |  |
| `0x2AC12E` | `$EA:C12E` | BREATH_OF_FIRE_2_TEXT | 104 | 141 |  |  |  |
| `0x2AC196` | `$EA:C196` | BREATH_OF_FIRE_2_TEXT | 25 | 30 |  |  |  |
| `0x2AC1AF` | `$EA:C1AF` | BREATH_OF_FIRE_2_TEXT | 72 | 94 |  |  |  |
| `0x2AC1F7` | `$EA:C1F7` | BREATH_OF_FIRE_2_TEXT | 91 | 115 |  |  |  |
| `0x2AC252` | `$EA:C252` | BREATH_OF_FIRE_2_TEXT | 44 | 65 |  |  |  |
| `0x2AC27E` | `$EA:C27E` | BREATH_OF_FIRE_2_TEXT | 34 | 44 |  |  |  |
| `0x2AC2A0` | `$EA:C2A0` | BREATH_OF_FIRE_2_TEXT | 90 | 116 |  |  |  |
| `0x2AC2FA` | `$EA:C2FA` | BREATH_OF_FIRE_2_TEXT | 142 | 166 |  |  |  |
| `0x2AC388` | `$EA:C388` | BREATH_OF_FIRE_2_TEXT | 55 | 71 |  |  |  |
| `0x2AC3BF` | `$EA:C3BF` | BREATH_OF_FIRE_2_TEXT | 29 | 39 |  |  |  |
| `0x2AC3DC` | `$EA:C3DC` | BREATH_OF_FIRE_2_TEXT | 41 | 52 |  |  |  |
| `0x2AC405` | `$EA:C405` | BREATH_OF_FIRE_2_TEXT | 109 | 132 |  |  |  |
| `0x2AC472` | `$EA:C472` | BREATH_OF_FIRE_2_TEXT | 54 | 67 |  |  |  |
| `0x2AC4A8` | `$EA:C4A8` | BREATH_OF_FIRE_2_TEXT | 61 | 77 |  |  |  |
| `0x2AC4E5` | `$EA:C4E5` | BREATH_OF_FIRE_2_TEXT | 54 | 65 |  |  |  |
| `0x2AC51B` | `$EA:C51B` | BREATH_OF_FIRE_2_TEXT | 83 | 104 |  |  |  |
| `0x2AC56E` | `$EA:C56E` | BREATH_OF_FIRE_2_TEXT | 61 | 83 |  |  |  |
| `0x2AC5AB` | `$EA:C5AB` | BREATH_OF_FIRE_2_TEXT | 73 | 90 |  |  |  |
| `0x2AC5F4` | `$EA:C5F4` | BREATH_OF_FIRE_2_TEXT | 34 | 42 |  |  |  |
| `0x2AC616` | `$EA:C616` | BREATH_OF_FIRE_2_TEXT | 29 | 42 |  |  |  |
| `0x2AC633` | `$EA:C633` | BREATH_OF_FIRE_2_TEXT | 106 | 143 |  |  |  |
| `0x2AC69D` | `$EA:C69D` | BREATH_OF_FIRE_2_TEXT | 351 | 444 |  |  |  |
| `0x2AC7FC` | `$EA:C7FC` | BREATH_OF_FIRE_2_TEXT | 33 | 39 |  |  |  |
| `0x2AC81D` | `$EA:C81D` | BREATH_OF_FIRE_2_TEXT | 87 | 110 |  |  |  |
| `0x2AC874` | `$EA:C874` | BREATH_OF_FIRE_2_TEXT | 55 | 67 |  |  |  |
| `0x2AC8AB` | `$EA:C8AB` | BREATH_OF_FIRE_2_TEXT | 42 | 47 |  |  |  |
| `0x2AC8D5` | `$EA:C8D5` | BREATH_OF_FIRE_2_TEXT | 97 | 119 |  |  |  |
| `0x2AC936` | `$EA:C936` | BREATH_OF_FIRE_2_TEXT | 37 | 48 |  |  |  |
| `0x2AC95B` | `$EA:C95B` | BREATH_OF_FIRE_2_TEXT | 78 | 90 |  |  |  |
| `0x2AC9A9` | `$EA:C9A9` | BREATH_OF_FIRE_2_TEXT | 41 | 48 |  |  |  |
| `0x2AC9D2` | `$EA:C9D2` | BREATH_OF_FIRE_2_TEXT | 72 | 91 |  |  |  |
| `0x2ACA1A` | `$EA:CA1A` | BREATH_OF_FIRE_2_TEXT | 66 | 76 |  |  |  |
| `0x2ACA5C` | `$EA:CA5C` | BREATH_OF_FIRE_2_TEXT | 64 | 73 |  |  |  |
| `0x2ACA9C` | `$EA:CA9C` | BREATH_OF_FIRE_2_TEXT | 77 | 96 |  |  |  |
| `0x2ACAE9` | `$EA:CAE9` | BREATH_OF_FIRE_2_TEXT | 69 | 91 |  |  |  |
| `0x2ACB2E` | `$EA:CB2E` | BREATH_OF_FIRE_2_TEXT | 35 | 44 |  |  |  |
| `0x2ACB51` | `$EA:CB51` | BREATH_OF_FIRE_2_TEXT | 32 | 43 |  |  |  |
| `0x2ACB71` | `$EA:CB71` | BREATH_OF_FIRE_2_TEXT | 49 | 62 |  |  |  |
| `0x2ACBA2` | `$EA:CBA2` | BREATH_OF_FIRE_2_TEXT | 94 | 124 |  |  |  |
| `0x2ACC00` | `$EA:CC00` | BREATH_OF_FIRE_2_TEXT | 47 | 60 |  |  |  |
| `0x2ACC2F` | `$EA:CC2F` | BREATH_OF_FIRE_2_TEXT | 53 | 66 |  |  |  |
| `0x2ACC64` | `$EA:CC64` | BREATH_OF_FIRE_2_TEXT | 37 | 50 |  |  |  |
| `0x2ACC89` | `$EA:CC89` | BREATH_OF_FIRE_2_TEXT | 159 | 214 |  |  |  |
| `0x2ACD28` | `$EA:CD28` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2ACD39` | `$EA:CD39` | BREATH_OF_FIRE_2_TEXT | 78 | 96 |  |  |  |
| `0x2ACD87` | `$EA:CD87` | BREATH_OF_FIRE_2_TEXT | 110 | 131 |  |  |  |
| `0x2ACDF5` | `$EA:CDF5` | BREATH_OF_FIRE_2_TEXT | 31 | 43 |  |  |  |
| `0x2ACE14` | `$EA:CE14` | BREATH_OF_FIRE_2_TEXT | 61 | 76 |  |  |  |
| `0x2ACE51` | `$EA:CE51` | BREATH_OF_FIRE_2_TEXT | 50 | 81 |  |  |  |
| `0x2ACE83` | `$EA:CE83` | BREATH_OF_FIRE_2_TEXT | 58 | 94 |  |  |  |
| `0x2ACEBD` | `$EA:CEBD` | BREATH_OF_FIRE_2_TEXT | 37 | 46 |  |  |  |
| `0x2ACEE2` | `$EA:CEE2` | BREATH_OF_FIRE_2_TEXT | 20 | 25 |  |  |  |
| `0x2ACEF6` | `$EA:CEF6` | BREATH_OF_FIRE_2_TEXT | 33 | 44 |  |  |  |
| `0x2ACF17` | `$EA:CF17` | BREATH_OF_FIRE_2_TEXT | 89 | 110 |  |  |  |
| `0x2ACF70` | `$EA:CF70` | BREATH_OF_FIRE_2_TEXT | 48 | 57 |  |  |  |
| `0x2ACFA0` | `$EA:CFA0` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2ACFB1` | `$EA:CFB1` | BREATH_OF_FIRE_2_TEXT | 119 | 154 |  |  |  |
| `0x2AD028` | `$EA:D028` | BREATH_OF_FIRE_2_TEXT | 115 | 154 |  |  |  |
| `0x2AD09B` | `$EA:D09B` | BREATH_OF_FIRE_2_TEXT | 81 | 114 |  |  |  |
| `0x2AD0EC` | `$EA:D0EC` | BREATH_OF_FIRE_2_TEXT | 18 | 30 |  |  |  |
| `0x2AD0FE` | `$EA:D0FE` | BREATH_OF_FIRE_2_TEXT | 113 | 140 |  |  |  |
| `0x2AD16F` | `$EA:D16F` | BREATH_OF_FIRE_2_TEXT | 69 | 89 |  |  |  |
| `0x2AD1B4` | `$EA:D1B4` | BREATH_OF_FIRE_2_TEXT | 88 | 109 |  |  |  |
| `0x2AD20C` | `$EA:D20C` | BREATH_OF_FIRE_2_TEXT | 54 | 69 |  |  |  |
| `0x2AD242` | `$EA:D242` | BREATH_OF_FIRE_2_TEXT | 105 | 128 |  |  |  |
| `0x2AD2AB` | `$EA:D2AB` | BREATH_OF_FIRE_2_TEXT | 75 | 102 |  |  |  |
| `0x2AD2F6` | `$EA:D2F6` | BREATH_OF_FIRE_2_TEXT | 58 | 74 |  |  |  |
| `0x2AD330` | `$EA:D330` | BREATH_OF_FIRE_2_TEXT | 32 | 39 |  |  |  |
| `0x2AD350` | `$EA:D350` | BREATH_OF_FIRE_2_TEXT | 30 | 36 |  |  |  |
| `0x2AD36E` | `$EA:D36E` | BREATH_OF_FIRE_2_TEXT | 20 | 31 |  |  |  |
| `0x2AD382` | `$EA:D382` | BREATH_OF_FIRE_2_TEXT | 14 | 20 |  |  |  |
| `0x2AD390` | `$EA:D390` | BREATH_OF_FIRE_2_TEXT | 56 | 72 |  |  |  |
| `0x2AD3C8` | `$EA:D3C8` | BREATH_OF_FIRE_2_TEXT | 41 | 52 |  |  |  |
| `0x2AD3F1` | `$EA:D3F1` | BREATH_OF_FIRE_2_TEXT | 48 | 58 |  |  |  |
| `0x2AD421` | `$EA:D421` | BREATH_OF_FIRE_2_TEXT | 85 | 109 |  |  |  |
| `0x2AD476` | `$EA:D476` | BREATH_OF_FIRE_2_TEXT | 60 | 82 |  |  |  |
| `0x2AD4B2` | `$EA:D4B2` | BREATH_OF_FIRE_2_TEXT | 69 | 86 |  |  |  |
| `0x2AD4F7` | `$EA:D4F7` | BREATH_OF_FIRE_2_TEXT | 26 | 33 |  |  |  |
| `0x2AD511` | `$EA:D511` | BREATH_OF_FIRE_2_TEXT | 20 | 20 |  |  |  |
| `0x2AD525` | `$EA:D525` | BREATH_OF_FIRE_2_TEXT | 36 | 46 |  |  |  |
| `0x2AD549` | `$EA:D549` | BREATH_OF_FIRE_2_TEXT | 59 | 77 |  |  |  |
| `0x2AD584` | `$EA:D584` | BREATH_OF_FIRE_2_TEXT | 27 | 31 |  |  |  |
| `0x2AD59F` | `$EA:D59F` | BREATH_OF_FIRE_2_TEXT | 119 | 171 |  |  |  |
| `0x2AD5D3` | `$EA:D5D3` | BREATH_OF_FIRE_2_TEXT | 67 | 85 |  |  |  |
| `0x2AD616` | `$EA:D616` | BREATH_OF_FIRE_2_TEXT | 45 | 65 |  |  |  |
| `0x2AD643` | `$EA:D643` | BREATH_OF_FIRE_2_TEXT | 29 | 36 |  |  |  |
| `0x2AD660` | `$EA:D660` | BREATH_OF_FIRE_2_TEXT | 56 | 67 |  |  |  |
| `0x2AD698` | `$EA:D698` | BREATH_OF_FIRE_2_TEXT | 25 | 33 |  |  |  |
| `0x2AD6B1` | `$EA:D6B1` | BREATH_OF_FIRE_2_TEXT | 76 | 94 |  |  |  |
| `0x2AD6FD` | `$EA:D6FD` | BREATH_OF_FIRE_2_TEXT | 71 | 95 |  |  |  |
| `0x2AD744` | `$EA:D744` | BREATH_OF_FIRE_2_TEXT | 42 | 49 |  |  |  |
| `0x2AD76E` | `$EA:D76E` | BREATH_OF_FIRE_2_TEXT | 46 | 62 |  |  |  |
| `0x2AD79C` | `$EA:D79C` | BREATH_OF_FIRE_2_TEXT | 62 | 79 |  |  |  |
| `0x2AD7DA` | `$EA:D7DA` | BREATH_OF_FIRE_2_TEXT | 71 | 96 |  |  |  |
| `0x2AD821` | `$EA:D821` | BREATH_OF_FIRE_2_TEXT | 28 | 40 |  |  |  |
| `0x2AD83D` | `$EA:D83D` | BREATH_OF_FIRE_2_TEXT | 27 | 40 |  |  |  |
| `0x2AD858` | `$EA:D858` | BREATH_OF_FIRE_2_TEXT | 78 | 105 |  |  |  |
| `0x2AD8A6` | `$EA:D8A6` | BREATH_OF_FIRE_2_TEXT | 127 | 163 |  |  |  |
| `0x2AD925` | `$EA:D925` | BREATH_OF_FIRE_2_TEXT | 156 | 204 |  |  |  |
| `0x2AD9C1` | `$EA:D9C1` | BREATH_OF_FIRE_2_TEXT | 185 | 239 |  |  |  |
| `0x2ADA7A` | `$EA:DA7A` | BREATH_OF_FIRE_2_TEXT | 94 | 120 |  |  |  |
| `0x2ADAD8` | `$EA:DAD8` | BREATH_OF_FIRE_2_TEXT | 143 | 184 |  |  |  |
| `0x2ADB67` | `$EA:DB67` | BREATH_OF_FIRE_2_TEXT | 228 | 280 |  |  |  |
| `0x2ADC4B` | `$EA:DC4B` | BREATH_OF_FIRE_2_TEXT | 63 | 79 |  |  |  |
| `0x2ADC8A` | `$EA:DC8A` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2ADC9D` | `$EA:DC9D` | BREATH_OF_FIRE_2_TEXT | 71 | 85 |  |  |  |
| `0x2ADCE4` | `$EA:DCE4` | BREATH_OF_FIRE_2_TEXT | 77 | 97 |  |  |  |
| `0x2ADD31` | `$EA:DD31` | BREATH_OF_FIRE_2_TEXT | 76 | 98 |  |  |  |
| `0x2ADD7D` | `$EA:DD7D` | BREATH_OF_FIRE_2_TEXT | 132 | 177 |  |  |  |
| `0x2ADE01` | `$EA:DE01` | BREATH_OF_FIRE_2_TEXT | 58 | 89 |  |  |  |
| `0x2ADE3B` | `$EA:DE3B` | BREATH_OF_FIRE_2_TEXT | 124 | 151 |  |  |  |
| `0x2ADEB7` | `$EA:DEB7` | BREATH_OF_FIRE_2_TEXT | 34 | 43 |  |  |  |
| `0x2ADED9` | `$EA:DED9` | BREATH_OF_FIRE_2_TEXT | 107 | 134 |  |  |  |
| `0x2ADF44` | `$EA:DF44` | BREATH_OF_FIRE_2_TEXT | 113 | 157 |  |  |  |
| `0x2ADFB5` | `$EA:DFB5` | BREATH_OF_FIRE_2_TEXT | 42 | 53 |  |  |  |
| `0x2ADFDF` | `$EA:DFDF` | BREATH_OF_FIRE_2_TEXT | 98 | 110 |  |  |  |
| `0x2AE041` | `$EA:E041` | BREATH_OF_FIRE_2_TEXT | 64 | 75 |  |  |  |
| `0x2AE081` | `$EA:E081` | BREATH_OF_FIRE_2_TEXT | 64 | 88 |  |  |  |
| `0x2AE0C1` | `$EA:E0C1` | BREATH_OF_FIRE_2_TEXT | 253 | 319 |  |  |  |
| `0x2AE119` | `$EA:E119` | BREATH_OF_FIRE_2_TEXT | 165 | 213 |  |  |  |
| `0x2AE1BE` | `$EA:E1BE` | BREATH_OF_FIRE_2_TEXT | 133 | 182 |  |  |  |
| `0x2AE243` | `$EA:E243` | BREATH_OF_FIRE_2_TEXT | 90 | 116 |  |  |  |
| `0x2AE29D` | `$EA:E29D` | BREATH_OF_FIRE_2_TEXT | 57 | 65 |  |  |  |
| `0x2AE2D6` | `$EA:E2D6` | BREATH_OF_FIRE_2_TEXT | 48 | 60 |  |  |  |
| `0x2AE306` | `$EA:E306` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x2AE320` | `$EA:E320` | BREATH_OF_FIRE_2_TEXT | 21 | 28 |  |  |  |
| `0x2AE335` | `$EA:E335` | BREATH_OF_FIRE_2_TEXT | 49 | 63 |  |  |  |
| `0x2AE366` | `$EA:E366` | BREATH_OF_FIRE_2_TEXT | 80 | 101 |  |  |  |
| `0x2AE3B6` | `$EA:E3B6` | BREATH_OF_FIRE_2_TEXT | 81 | 107 |  |  |  |
| `0x2AE407` | `$EA:E407` | BREATH_OF_FIRE_2_TEXT | 135 | 167 |  |  |  |
| `0x2AE48E` | `$EA:E48E` | BREATH_OF_FIRE_2_TEXT | 90 | 108 |  |  |  |
| `0x2AE4E8` | `$EA:E4E8` | BREATH_OF_FIRE_2_TEXT | 51 | 62 |  |  |  |
| `0x2AE51B` | `$EA:E51B` | BREATH_OF_FIRE_2_TEXT | 202 | 273 |  |  |  |
| `0x2AE5E5` | `$EA:E5E5` | BREATH_OF_FIRE_2_TEXT | 75 | 86 |  |  |  |
| `0x2AE630` | `$EA:E630` | BREATH_OF_FIRE_2_TEXT | 91 | 111 |  |  |  |
| `0x2AE68B` | `$EA:E68B` | BREATH_OF_FIRE_2_TEXT | 99 | 118 |  |  |  |
| `0x2AE6EE` | `$EA:E6EE` | BREATH_OF_FIRE_2_TEXT | 69 | 76 |  |  |  |
| `0x2AE733` | `$EA:E733` | BREATH_OF_FIRE_2_TEXT | 70 | 82 |  |  |  |
| `0x2AE779` | `$EA:E779` | BREATH_OF_FIRE_2_TEXT | 144 | 190 |  |  |  |
| `0x2AE7CC` | `$EA:E7CC` | BREATH_OF_FIRE_2_TEXT | 61 | 80 |  |  |  |
| `0x2AE809` | `$EA:E809` | BREATH_OF_FIRE_2_TEXT | 125 | 146 |  |  |  |
| `0x2AE886` | `$EA:E886` | BREATH_OF_FIRE_2_TEXT | 35 | 44 |  |  |  |
| `0x2AE8A9` | `$EA:E8A9` | BREATH_OF_FIRE_2_TEXT | 146 | 182 |  |  |  |
| `0x2AE93B` | `$EA:E93B` | BREATH_OF_FIRE_2_TEXT | 165 | 217 |  |  |  |
| `0x2AE9E0` | `$EA:E9E0` | BREATH_OF_FIRE_2_TEXT | 84 | 121 |  |  |  |
| `0x2AEA34` | `$EA:EA34` | BREATH_OF_FIRE_2_TEXT | 43 | 61 |  |  |  |
| `0x2AEA5F` | `$EA:EA5F` | BREATH_OF_FIRE_2_TEXT | 111 | 166 |  |  |  |
| `0x2AEACE` | `$EA:EACE` | BREATH_OF_FIRE_2_TEXT | 54 | 71 |  |  |  |
| `0x2AEB04` | `$EA:EB04` | BREATH_OF_FIRE_2_TEXT | 54 | 74 |  |  |  |
| `0x2AEB3A` | `$EA:EB3A` | BREATH_OF_FIRE_2_TEXT | 99 | 130 |  |  |  |
| `0x2AEB9D` | `$EA:EB9D` | BREATH_OF_FIRE_2_TEXT | 110 | 154 |  |  |  |
| `0x2AEC0B` | `$EA:EC0B` | BREATH_OF_FIRE_2_TEXT | 48 | 59 |  |  |  |
| `0x2AEC3B` | `$EA:EC3B` | BREATH_OF_FIRE_2_TEXT | 50 | 64 |  |  |  |
| `0x2AEC6D` | `$EA:EC6D` | BREATH_OF_FIRE_2_TEXT | 128 | 169 |  |  |  |
| `0x2AECED` | `$EA:ECED` | BREATH_OF_FIRE_2_TEXT | 101 | 130 |  |  |  |
| `0x2AED52` | `$EA:ED52` | BREATH_OF_FIRE_2_TEXT | 54 | 73 |  |  |  |
| `0x2AED88` | `$EA:ED88` | BREATH_OF_FIRE_2_TEXT | 82 | 110 |  |  |  |
| `0x2AEDDA` | `$EA:EDDA` | BREATH_OF_FIRE_2_TEXT | 133 | 184 |  |  |  |
| `0x2AEE5F` | `$EA:EE5F` | BREATH_OF_FIRE_2_TEXT | 101 | 141 |  |  |  |
| `0x2AEEC4` | `$EA:EEC4` | BREATH_OF_FIRE_2_TEXT | 125 | 158 |  |  |  |
| `0x2AEF41` | `$EA:EF41` | BREATH_OF_FIRE_2_TEXT | 91 | 121 |  |  |  |
| `0x2AEF9C` | `$EA:EF9C` | BREATH_OF_FIRE_2_TEXT | 181 | 236 |  |  |  |
| `0x2AF051` | `$EA:F051` | BREATH_OF_FIRE_2_TEXT | 45 | 61 |  |  |  |
| `0x2AF07E` | `$EA:F07E` | BREATH_OF_FIRE_2_TEXT | 38 | 48 |  |  |  |
| `0x2AF0A4` | `$EA:F0A4` | BREATH_OF_FIRE_2_TEXT | 76 | 94 |  |  |  |
| `0x2AF0F0` | `$EA:F0F0` | BREATH_OF_FIRE_2_TEXT | 77 | 101 |  |  |  |
| `0x2AF13D` | `$EA:F13D` | BREATH_OF_FIRE_2_TEXT | 33 | 46 |  |  |  |
| `0x2AF15E` | `$EA:F15E` | BREATH_OF_FIRE_2_TEXT | 107 | 139 |  |  |  |
| `0x2AF1C9` | `$EA:F1C9` | BREATH_OF_FIRE_2_TEXT | 38 | 52 |  |  |  |
| `0x2AF1EF` | `$EA:F1EF` | BREATH_OF_FIRE_2_TEXT | 26 | 34 |  |  |  |
| `0x2AF209` | `$EA:F209` | BREATH_OF_FIRE_2_TEXT | 104 | 134 |  |  |  |
| `0x2AF271` | `$EA:F271` | BREATH_OF_FIRE_2_TEXT | 72 | 100 |  |  |  |
| `0x2AF2B9` | `$EA:F2B9` | BREATH_OF_FIRE_2_TEXT | 29 | 41 |  |  |  |
| `0x2AF2D6` | `$EA:F2D6` | BREATH_OF_FIRE_2_TEXT | 99 | 133 |  |  |  |
| `0x2AF339` | `$EA:F339` | BREATH_OF_FIRE_2_TEXT | 88 | 123 |  |  |  |
| `0x2AF391` | `$EA:F391` | BREATH_OF_FIRE_2_TEXT | 80 | 119 |  |  |  |
| `0x2AF3E1` | `$EA:F3E1` | BREATH_OF_FIRE_2_TEXT | 31 | 31 |  |  |  |
| `0x2AF400` | `$EA:F400` | BREATH_OF_FIRE_2_TEXT | 21 | 34 |  |  |  |
| `0x2AF415` | `$EA:F415` | BREATH_OF_FIRE_2_TEXT | 85 | 110 |  |  |  |
| `0x2AF46A` | `$EA:F46A` | BREATH_OF_FIRE_2_TEXT | 28 | 34 |  |  |  |
| `0x2AF486` | `$EA:F486` | BREATH_OF_FIRE_2_TEXT | 55 | 79 |  |  |  |
| `0x2AF4BD` | `$EA:F4BD` | BREATH_OF_FIRE_2_TEXT | 41 | 60 |  |  |  |
| `0x2AF4E6` | `$EA:F4E6` | BREATH_OF_FIRE_2_TEXT | 52 | 61 |  |  |  |
| `0x2AF51A` | `$EA:F51A` | BREATH_OF_FIRE_2_TEXT | 57 | 84 |  |  |  |
| `0x2AF553` | `$EA:F553` | BREATH_OF_FIRE_2_TEXT | 69 | 80 |  |  |  |
| `0x2AF598` | `$EA:F598` | BREATH_OF_FIRE_2_TEXT | 45 | 50 |  |  |  |
| `0x2AF5C5` | `$EA:F5C5` | BREATH_OF_FIRE_2_TEXT | 45 | 55 |  |  |  |
| `0x2AF5F2` | `$EA:F5F2` | BREATH_OF_FIRE_2_TEXT | 129 | 159 |  |  |  |
| `0x2AF673` | `$EA:F673` | BREATH_OF_FIRE_2_TEXT | 48 | 60 |  |  |  |
| `0x2AF6A3` | `$EA:F6A3` | BREATH_OF_FIRE_2_TEXT | 17 | 22 |  |  |  |
| `0x2AF6B4` | `$EA:F6B4` | BREATH_OF_FIRE_2_TEXT | 34 | 50 |  |  |  |
| `0x2AF6D6` | `$EA:F6D6` | BREATH_OF_FIRE_2_TEXT | 70 | 103 |  |  |  |
| `0x2AF71C` | `$EA:F71C` | BREATH_OF_FIRE_2_TEXT | 106 | 144 |  |  |  |
| `0x2AF786` | `$EA:F786` | BREATH_OF_FIRE_2_TEXT | 56 | 85 |  |  |  |
| `0x2AF7BE` | `$EA:F7BE` | BREATH_OF_FIRE_2_TEXT | 40 | 56 |  |  |  |
| `0x2AF7E6` | `$EA:F7E6` | BREATH_OF_FIRE_2_TEXT | 79 | 101 |  |  |  |
| `0x2AF835` | `$EA:F835` | BREATH_OF_FIRE_2_TEXT | 128 | 156 |  |  |  |
| `0x2AF8B5` | `$EA:F8B5` | BREATH_OF_FIRE_2_TEXT | 32 | 46 |  |  |  |
| `0x2AF8D5` | `$EA:F8D5` | BREATH_OF_FIRE_2_TEXT | 27 | 43 |  |  |  |
| `0x2AF8F0` | `$EA:F8F0` | BREATH_OF_FIRE_2_TEXT | 123 | 169 |  |  |  |
| `0x2AF96B` | `$EA:F96B` | BREATH_OF_FIRE_2_TEXT | 70 | 80 |  |  |  |
| `0x2AF9B1` | `$EA:F9B1` | BREATH_OF_FIRE_2_TEXT | 93 | 122 |  |  |  |
| `0x2AFA0E` | `$EA:FA0E` | BREATH_OF_FIRE_2_TEXT | 131 | 176 |  |  |  |
| `0x2AFA91` | `$EA:FA91` | BREATH_OF_FIRE_2_TEXT | 76 | 99 |  |  |  |
| `0x2AFADD` | `$EA:FADD` | BREATH_OF_FIRE_2_TEXT | 71 | 94 |  |  |  |
| `0x2AFB24` | `$EA:FB24` | BREATH_OF_FIRE_2_TEXT | 52 | 65 |  |  |  |
| `0x2AFB58` | `$EA:FB58` | BREATH_OF_FIRE_2_TEXT | 63 | 74 |  |  |  |
| `0x2AFB97` | `$EA:FB97` | BREATH_OF_FIRE_2_TEXT | 142 | 167 |  |  |  |
| `0x2AFBD4` | `$EA:FBD4` | BREATH_OF_FIRE_2_TEXT | 81 | 92 |  |  |  |
| `0x2AFC25` | `$EA:FC25` | BREATH_OF_FIRE_2_TEXT | 61 | 82 |  |  |  |
| `0x2AFC62` | `$EA:FC62` | BREATH_OF_FIRE_2_TEXT | 41 | 53 |  |  |  |
| `0x2AFC8B` | `$EA:FC8B` | BREATH_OF_FIRE_2_TEXT | 40 | 46 |  |  |  |
| `0x2AFCB3` | `$EA:FCB3` | BREATH_OF_FIRE_2_TEXT | 49 | 63 |  |  |  |
| `0x2AFCE4` | `$EA:FCE4` | BREATH_OF_FIRE_2_TEXT | 24 | 28 |  |  |  |
| `0x2AFCFC` | `$EA:FCFC` | BREATH_OF_FIRE_2_TEXT | 30 | 35 |  |  |  |
| `0x2AFD1A` | `$EA:FD1A` | BREATH_OF_FIRE_2_TEXT | 139 | 171 |  |  |  |
| `0x2AFDA5` | `$EA:FDA5` | BREATH_OF_FIRE_2_TEXT | 47 | 63 |  |  |  |
| `0x2AFDD4` | `$EA:FDD4` | BREATH_OF_FIRE_2_TEXT | 63 | 79 |  |  |  |
| `0x2AFE13` | `$EA:FE13` | BREATH_OF_FIRE_2_TEXT | 86 | 111 |  |  |  |
| `0x2AFE69` | `$EA:FE69` | BREATH_OF_FIRE_2_TEXT | 85 | 104 |  |  |  |
| `0x2AFEBE` | `$EA:FEBE` | BREATH_OF_FIRE_2_TEXT | 65 | 78 |  |  |  |
| `0x2AFEFF` | `$EA:FEFF` | BREATH_OF_FIRE_2_TEXT | 129 | 159 |  |  |  |
| `0x2AFF80` | `$EA:FF80` | BREATH_OF_FIRE_2_TEXT | 74 | 86 |  |  |  |
| `0x2B0000` | `$EB:0000` | BREATH_OF_FIRE_2_TEXT | 88 | 125 |  |  |  |
| `0x2B0058` | `$EB:0058` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2B0064` | `$EB:0064` | BREATH_OF_FIRE_2_TEXT | 88 | 104 |  |  |  |
| `0x2B00BC` | `$EB:00BC` | BREATH_OF_FIRE_2_TEXT | 133 | 175 |  |  |  |
| `0x2B0141` | `$EB:0141` | BREATH_OF_FIRE_2_TEXT | 46 | 59 |  |  |  |
| `0x2B016F` | `$EB:016F` | BREATH_OF_FIRE_2_TEXT | 31 | 35 |  |  |  |
| `0x2B018E` | `$EB:018E` | BREATH_OF_FIRE_2_TEXT | 62 | 73 |  |  |  |
| `0x2B01CC` | `$EB:01CC` | BREATH_OF_FIRE_2_TEXT | 74 | 120 |  |  |  |
| `0x2B0216` | `$EB:0216` | BREATH_OF_FIRE_2_TEXT | 42 | 53 |  |  |  |
| `0x2B0240` | `$EB:0240` | BREATH_OF_FIRE_2_TEXT | 54 | 82 |  |  |  |
| `0x2B0276` | `$EB:0276` | BREATH_OF_FIRE_2_TEXT | 64 | 84 |  |  |  |
| `0x2B02B6` | `$EB:02B6` | BREATH_OF_FIRE_2_TEXT | 69 | 91 |  |  |  |
| `0x2B02FB` | `$EB:02FB` | BREATH_OF_FIRE_2_TEXT | 51 | 72 |  |  |  |
| `0x2B032E` | `$EB:032E` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2B0341` | `$EB:0341` | BREATH_OF_FIRE_2_TEXT | 44 | 52 |  |  |  |
| `0x2B036D` | `$EB:036D` | BREATH_OF_FIRE_2_TEXT | 71 | 95 |  |  |  |
| `0x2B03B4` | `$EB:03B4` | BREATH_OF_FIRE_2_TEXT | 147 | 188 |  |  |  |
| `0x2B0447` | `$EB:0447` | BREATH_OF_FIRE_2_TEXT | 164 | 203 |  |  |  |
| `0x2B04EB` | `$EB:04EB` | BREATH_OF_FIRE_2_TEXT | 23 | 26 |  |  |  |
| `0x2B0502` | `$EB:0502` | BREATH_OF_FIRE_2_TEXT | 26 | 33 |  |  |  |
| `0x2B051C` | `$EB:051C` | BREATH_OF_FIRE_2_TEXT | 38 | 49 |  |  |  |
| `0x2B0542` | `$EB:0542` | BREATH_OF_FIRE_2_TEXT | 95 | 121 |  |  |  |
| `0x2B05A1` | `$EB:05A1` | BREATH_OF_FIRE_2_TEXT | 176 | 216 |  |  |  |
| `0x2B0651` | `$EB:0651` | BREATH_OF_FIRE_2_TEXT | 111 | 148 |  |  |  |
| `0x2B06C0` | `$EB:06C0` | BREATH_OF_FIRE_2_TEXT | 105 | 135 |  |  |  |
| `0x2B0729` | `$EB:0729` | BREATH_OF_FIRE_2_TEXT | 122 | 159 |  |  |  |
| `0x2B07A3` | `$EB:07A3` | BREATH_OF_FIRE_2_TEXT | 25 | 36 |  |  |  |
| `0x2B07BC` | `$EB:07BC` | BREATH_OF_FIRE_2_TEXT | 36 | 53 |  |  |  |
| `0x2B07E0` | `$EB:07E0` | BREATH_OF_FIRE_2_TEXT | 78 | 92 |  |  |  |
| `0x2B082E` | `$EB:082E` | BREATH_OF_FIRE_2_TEXT | 28 | 35 |  |  |  |
| `0x2B084A` | `$EB:084A` | BREATH_OF_FIRE_2_TEXT | 135 | 191 |  |  |  |
| `0x2B08D1` | `$EB:08D1` | BREATH_OF_FIRE_2_TEXT | 76 | 88 |  |  |  |
| `0x2B091D` | `$EB:091D` | BREATH_OF_FIRE_2_TEXT | 90 | 119 |  |  |  |
| `0x2B0977` | `$EB:0977` | BREATH_OF_FIRE_2_TEXT | 47 | 58 |  |  |  |
| `0x2B09A6` | `$EB:09A6` | BREATH_OF_FIRE_2_TEXT | 76 | 97 |  |  |  |
| `0x2B09F2` | `$EB:09F2` | BREATH_OF_FIRE_2_TEXT | 81 | 99 |  |  |  |
| `0x2B0A43` | `$EB:0A43` | BREATH_OF_FIRE_2_TEXT | 127 | 151 |  |  |  |
| `0x2B0AC2` | `$EB:0AC2` | BREATH_OF_FIRE_2_TEXT | 32 | 42 |  |  |  |
| `0x2B0AE2` | `$EB:0AE2` | BREATH_OF_FIRE_2_TEXT | 42 | 52 |  |  |  |
| `0x2B0B0C` | `$EB:0B0C` | BREATH_OF_FIRE_2_TEXT | 57 | 68 |  |  |  |
| `0x2B0B45` | `$EB:0B45` | BREATH_OF_FIRE_2_TEXT | 88 | 116 |  |  |  |
| `0x2B0B9D` | `$EB:0B9D` | BREATH_OF_FIRE_2_TEXT | 69 | 88 |  |  |  |
| `0x2B0BE2` | `$EB:0BE2` | BREATH_OF_FIRE_2_TEXT | 16 | 21 |  |  |  |
| `0x2B0BF2` | `$EB:0BF2` | BREATH_OF_FIRE_2_TEXT | 45 | 66 |  |  |  |
| `0x2B0C1F` | `$EB:0C1F` | BREATH_OF_FIRE_2_TEXT | 31 | 46 |  |  |  |
| `0x2B0C3E` | `$EB:0C3E` | BREATH_OF_FIRE_2_TEXT | 88 | 108 |  |  |  |
| `0x2B0C96` | `$EB:0C96` | BREATH_OF_FIRE_2_TEXT | 16 | 21 |  |  |  |
| `0x2B0CA6` | `$EB:0CA6` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2B0CBA` | `$EB:0CBA` | BREATH_OF_FIRE_2_TEXT | 127 | 166 |  |  |  |
| `0x2B0D39` | `$EB:0D39` | BREATH_OF_FIRE_2_TEXT | 98 | 132 |  |  |  |
| `0x2B0D9B` | `$EB:0D9B` | BREATH_OF_FIRE_2_TEXT | 32 | 43 |  |  |  |
| `0x2B0DBB` | `$EB:0DBB` | BREATH_OF_FIRE_2_TEXT | 243 | 319 |  |  |  |
| `0x2B0EAE` | `$EB:0EAE` | BREATH_OF_FIRE_2_TEXT | 157 | 197 |  |  |  |
| `0x2B0F4B` | `$EB:0F4B` | BREATH_OF_FIRE_2_TEXT | 199 | 259 |  |  |  |
| `0x2B1012` | `$EB:1012` | BREATH_OF_FIRE_2_TEXT | 44 | 58 |  |  |  |
| `0x2B103E` | `$EB:103E` | BREATH_OF_FIRE_2_TEXT | 96 | 138 |  |  |  |
| `0x2B109E` | `$EB:109E` | BREATH_OF_FIRE_2_TEXT | 69 | 92 |  |  |  |
| `0x2B10E3` | `$EB:10E3` | BREATH_OF_FIRE_2_TEXT | 36 | 53 |  |  |  |
| `0x2B1107` | `$EB:1107` | BREATH_OF_FIRE_2_TEXT | 66 | 88 |  |  |  |
| `0x2B1149` | `$EB:1149` | BREATH_OF_FIRE_2_TEXT | 49 | 53 |  |  |  |
| `0x2B117A` | `$EB:117A` | BREATH_OF_FIRE_2_TEXT | 43 | 54 |  |  |  |
| `0x2B11A5` | `$EB:11A5` | BREATH_OF_FIRE_2_TEXT | 65 | 84 |  |  |  |
| `0x2B11E6` | `$EB:11E6` | BREATH_OF_FIRE_2_TEXT | 62 | 74 |  |  |  |
| `0x2B1224` | `$EB:1224` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2B1235` | `$EB:1235` | BREATH_OF_FIRE_2_TEXT | 57 | 69 |  |  |  |
| `0x2B126E` | `$EB:126E` | BREATH_OF_FIRE_2_TEXT | 69 | 98 |  |  |  |
| `0x2B12B3` | `$EB:12B3` | BREATH_OF_FIRE_2_TEXT | 54 | 68 |  |  |  |
| `0x2B12E9` | `$EB:12E9` | BREATH_OF_FIRE_2_TEXT | 48 | 71 |  |  |  |
| `0x2B1319` | `$EB:1319` | BREATH_OF_FIRE_2_TEXT | 66 | 87 |  |  |  |
| `0x2B135B` | `$EB:135B` | BREATH_OF_FIRE_2_TEXT | 53 | 69 |  |  |  |
| `0x2B1390` | `$EB:1390` | BREATH_OF_FIRE_2_TEXT | 77 | 106 |  |  |  |
| `0x2B13DD` | `$EB:13DD` | BREATH_OF_FIRE_2_TEXT | 26 | 30 |  |  |  |
| `0x2B13F7` | `$EB:13F7` | BREATH_OF_FIRE_2_TEXT | 20 | 27 |  |  |  |
| `0x2B140B` | `$EB:140B` | BREATH_OF_FIRE_2_TEXT | 59 | 76 |  |  |  |
| `0x2B1446` | `$EB:1446` | BREATH_OF_FIRE_2_TEXT | 106 | 142 |  |  |  |
| `0x2B14B0` | `$EB:14B0` | BREATH_OF_FIRE_2_TEXT | 72 | 87 |  |  |  |
| `0x2B14F8` | `$EB:14F8` | BREATH_OF_FIRE_2_TEXT | 107 | 140 |  |  |  |
| `0x2B1563` | `$EB:1563` | BREATH_OF_FIRE_2_TEXT | 126 | 164 |  |  |  |
| `0x2B15E1` | `$EB:15E1` | BREATH_OF_FIRE_2_TEXT | 94 | 120 |  |  |  |
| `0x2B160E` | `$EB:160E` | BREATH_OF_FIRE_2_TEXT | 49 | 67 |  |  |  |
| `0x2B163F` | `$EB:163F` | BREATH_OF_FIRE_2_TEXT | 47 | 68 |  |  |  |
| `0x2B166E` | `$EB:166E` | BREATH_OF_FIRE_2_TEXT | 20 | 27 |  |  |  |
| `0x2B1682` | `$EB:1682` | BREATH_OF_FIRE_2_TEXT | 45 | 63 |  |  |  |
| `0x2B16AF` | `$EB:16AF` | BREATH_OF_FIRE_2_TEXT | 56 | 73 |  |  |  |
| `0x2B16E7` | `$EB:16E7` | BREATH_OF_FIRE_2_TEXT | 89 | 126 |  |  |  |
| `0x2B1740` | `$EB:1740` | BREATH_OF_FIRE_2_TEXT | 50 | 68 |  |  |  |
| `0x2B1772` | `$EB:1772` | BREATH_OF_FIRE_2_TEXT | 75 | 87 |  |  |  |
| `0x2B17BD` | `$EB:17BD` | BREATH_OF_FIRE_2_TEXT | 85 | 106 |  |  |  |
| `0x2B1812` | `$EB:1812` | BREATH_OF_FIRE_2_TEXT | 126 | 156 |  |  |  |
| `0x2B1890` | `$EB:1890` | BREATH_OF_FIRE_2_TEXT | 34 | 43 |  |  |  |
| `0x2B18B2` | `$EB:18B2` | BREATH_OF_FIRE_2_TEXT | 102 | 119 |  |  |  |
| `0x2B1918` | `$EB:1918` | BREATH_OF_FIRE_2_TEXT | 47 | 68 |  |  |  |
| `0x2B1947` | `$EB:1947` | BREATH_OF_FIRE_2_TEXT | 44 | 60 |  |  |  |
| `0x2B1973` | `$EB:1973` | BREATH_OF_FIRE_2_TEXT | 82 | 94 |  |  |  |
| `0x2B19C5` | `$EB:19C5` | BREATH_OF_FIRE_2_TEXT | 45 | 59 |  |  |  |
| `0x2B19F2` | `$EB:19F2` | BREATH_OF_FIRE_2_TEXT | 48 | 63 |  |  |  |
| `0x2B1A22` | `$EB:1A22` | BREATH_OF_FIRE_2_TEXT | 33 | 41 |  |  |  |
| `0x2B1A43` | `$EB:1A43` | BREATH_OF_FIRE_2_TEXT | 50 | 70 |  |  |  |
| `0x2B1A75` | `$EB:1A75` | BREATH_OF_FIRE_2_TEXT | 150 | 182 |  |  |  |
| `0x2B1B0B` | `$EB:1B0B` | BREATH_OF_FIRE_2_TEXT | 55 | 65 |  |  |  |
| `0x2B1B42` | `$EB:1B42` | BREATH_OF_FIRE_2_TEXT | 94 | 124 |  |  |  |
| `0x2B1BA0` | `$EB:1BA0` | BREATH_OF_FIRE_2_TEXT | 49 | 55 |  |  |  |
| `0x2B1BD1` | `$EB:1BD1` | BREATH_OF_FIRE_2_TEXT | 133 | 165 |  |  |  |
| `0x2B1C56` | `$EB:1C56` | BREATH_OF_FIRE_2_TEXT | 137 | 179 |  |  |  |
| `0x2B1CDF` | `$EB:1CDF` | BREATH_OF_FIRE_2_TEXT | 112 | 154 |  |  |  |
| `0x2B1D4F` | `$EB:1D4F` | BREATH_OF_FIRE_2_TEXT | 83 | 106 |  |  |  |
| `0x2B1DA2` | `$EB:1DA2` | BREATH_OF_FIRE_2_TEXT | 98 | 129 |  |  |  |
| `0x2B1E04` | `$EB:1E04` | BREATH_OF_FIRE_2_TEXT | 9 | 9 |  |  |  |
| `0x2B1E0D` | `$EB:1E0D` | BREATH_OF_FIRE_2_TEXT | 41 | 49 |  |  |  |
| `0x2B1E36` | `$EB:1E36` | BREATH_OF_FIRE_2_TEXT | 49 | 65 |  |  |  |
| `0x2B1E67` | `$EB:1E67` | BREATH_OF_FIRE_2_TEXT | 4 | 5 |  |  |  |
| `0x2B1E6B` | `$EB:1E6B` | BREATH_OF_FIRE_2_TEXT | 21 | 30 |  |  |  |
| `0x2B1E80` | `$EB:1E80` | BREATH_OF_FIRE_2_TEXT | 83 | 110 |  |  |  |
| `0x2B1ED3` | `$EB:1ED3` | BREATH_OF_FIRE_2_TEXT | 67 | 91 |  |  |  |
| `0x2B1F16` | `$EB:1F16` | BREATH_OF_FIRE_2_TEXT | 47 | 66 |  |  |  |
| `0x2B1F45` | `$EB:1F45` | BREATH_OF_FIRE_2_TEXT | 71 | 93 |  |  |  |
| `0x2B1F8C` | `$EB:1F8C` | BREATH_OF_FIRE_2_TEXT | 96 | 129 |  |  |  |
| `0x2B1FEC` | `$EB:1FEC` | BREATH_OF_FIRE_2_TEXT | 17 | 18 |  |  |  |
| `0x2B1FFD` | `$EB:1FFD` | BREATH_OF_FIRE_2_TEXT | 30 | 43 |  |  |  |
| `0x2B201B` | `$EB:201B` | BREATH_OF_FIRE_2_TEXT | 36 | 44 |  |  |  |
| `0x2B203F` | `$EB:203F` | BREATH_OF_FIRE_2_TEXT | 203 | 251 |  |  |  |
| `0x2B20AD` | `$EB:20AD` | BREATH_OF_FIRE_2_TEXT | 93 | 121 |  |  |  |
| `0x2B210A` | `$EB:210A` | BREATH_OF_FIRE_2_TEXT | 19 | 21 |  |  |  |
| `0x2B211D` | `$EB:211D` | BREATH_OF_FIRE_2_TEXT | 36 | 43 |  |  |  |
| `0x2B2141` | `$EB:2141` | BREATH_OF_FIRE_2_TEXT | 49 | 57 |  |  |  |
| `0x2B2172` | `$EB:2172` | BREATH_OF_FIRE_2_TEXT | 44 | 56 |  |  |  |
| `0x2B219E` | `$EB:219E` | BREATH_OF_FIRE_2_TEXT | 43 | 49 |  |  |  |
| `0x2B21C9` | `$EB:21C9` | BREATH_OF_FIRE_2_TEXT | 38 | 50 |  |  |  |
| `0x2B21EF` | `$EB:21EF` | BREATH_OF_FIRE_2_TEXT | 35 | 49 |  |  |  |
| `0x2B2212` | `$EB:2212` | BREATH_OF_FIRE_2_TEXT | 43 | 53 |  |  |  |
| `0x2B223D` | `$EB:223D` | BREATH_OF_FIRE_2_TEXT | 38 | 42 |  |  |  |
| `0x2B2263` | `$EB:2263` | BREATH_OF_FIRE_2_TEXT | 47 | 54 |  |  |  |
| `0x2B2292` | `$EB:2292` | BREATH_OF_FIRE_2_TEXT | 39 | 47 |  |  |  |
| `0x2B22B9` | `$EB:22B9` | BREATH_OF_FIRE_2_TEXT | 42 | 52 |  |  |  |
| `0x2B22E3` | `$EB:22E3` | BREATH_OF_FIRE_2_TEXT | 33 | 40 |  |  |  |
| `0x2B2304` | `$EB:2304` | BREATH_OF_FIRE_2_TEXT | 46 | 54 |  |  |  |
| `0x2B2332` | `$EB:2332` | BREATH_OF_FIRE_2_TEXT | 42 | 54 |  |  |  |
| `0x2B235C` | `$EB:235C` | BREATH_OF_FIRE_2_TEXT | 28 | 30 |  |  |  |
| `0x2B2378` | `$EB:2378` | BREATH_OF_FIRE_2_TEXT | 23 | 30 |  |  |  |
| `0x2B238F` | `$EB:238F` | BREATH_OF_FIRE_2_TEXT | 40 | 46 |  |  |  |
| `0x2B23B7` | `$EB:23B7` | BREATH_OF_FIRE_2_TEXT | 36 | 44 |  |  |  |
| `0x2B23DB` | `$EB:23DB` | BREATH_OF_FIRE_2_TEXT | 30 | 35 |  |  |  |
| `0x2B23F9` | `$EB:23F9` | BREATH_OF_FIRE_2_TEXT | 54 | 63 |  |  |  |
| `0x2B242F` | `$EB:242F` | BREATH_OF_FIRE_2_TEXT | 33 | 39 |  |  |  |
| `0x2B2450` | `$EB:2450` | BREATH_OF_FIRE_2_TEXT | 19 | 27 |  |  |  |
| `0x2B2463` | `$EB:2463` | BREATH_OF_FIRE_2_TEXT | 32 | 35 |  |  |  |
| `0x2B2483` | `$EB:2483` | BREATH_OF_FIRE_2_TEXT | 46 | 52 |  |  |  |
| `0x2B24B1` | `$EB:24B1` | BREATH_OF_FIRE_2_TEXT | 84 | 117 |  |  |  |
| `0x2B2505` | `$EB:2505` | BREATH_OF_FIRE_2_TEXT | 83 | 101 |  |  |  |
| `0x2B2558` | `$EB:2558` | BREATH_OF_FIRE_2_TEXT | 115 | 152 |  |  |  |
| `0x2B2597` | `$EB:2597` | BREATH_OF_FIRE_2_TEXT | 52 | 72 |  |  |  |
| `0x2B25CB` | `$EB:25CB` | BREATH_OF_FIRE_2_TEXT | 32 | 53 |  |  |  |
| `0x2B25EB` | `$EB:25EB` | BREATH_OF_FIRE_2_TEXT | 89 | 115 |  |  |  |
| `0x2B2644` | `$EB:2644` | BREATH_OF_FIRE_2_TEXT | 72 | 83 |  |  |  |
| `0x2B268C` | `$EB:268C` | BREATH_OF_FIRE_2_TEXT | 43 | 54 |  |  |  |
| `0x2B26B7` | `$EB:26B7` | BREATH_OF_FIRE_2_TEXT | 43 | 51 |  |  |  |
| `0x2B26E2` | `$EB:26E2` | BREATH_OF_FIRE_2_TEXT | 89 | 109 |  |  |  |
| `0x2B273B` | `$EB:273B` | BREATH_OF_FIRE_2_TEXT | 95 | 111 |  |  |  |
| `0x2B279A` | `$EB:279A` | BREATH_OF_FIRE_2_TEXT | 28 | 35 |  |  |  |
| `0x2B27B6` | `$EB:27B6` | BREATH_OF_FIRE_2_TEXT | 50 | 61 |  |  |  |
| `0x2B27E8` | `$EB:27E8` | BREATH_OF_FIRE_2_TEXT | 50 | 58 |  |  |  |
| `0x2B281A` | `$EB:281A` | BREATH_OF_FIRE_2_TEXT | 24 | 29 |  |  |  |
| `0x2B2832` | `$EB:2832` | BREATH_OF_FIRE_2_TEXT | 24 | 30 |  |  |  |
| `0x2B284A` | `$EB:284A` | BREATH_OF_FIRE_2_TEXT | 78 | 91 |  |  |  |
| `0x2B2884` | `$EB:2884` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2B2898` | `$EB:2898` | BREATH_OF_FIRE_2_TEXT | 29 | 33 |  |  |  |
| `0x2B28B5` | `$EB:28B5` | BREATH_OF_FIRE_2_TEXT | 32 | 41 |  |  |  |
| `0x2B28D5` | `$EB:28D5` | BREATH_OF_FIRE_2_TEXT | 38 | 51 |  |  |  |
| `0x2B28FB` | `$EB:28FB` | BREATH_OF_FIRE_2_TEXT | 49 | 62 |  |  |  |
| `0x2B292C` | `$EB:292C` | BREATH_OF_FIRE_2_TEXT | 41 | 52 |  |  |  |
| `0x2B2955` | `$EB:2955` | BREATH_OF_FIRE_2_TEXT | 46 | 60 |  |  |  |
| `0x2B2983` | `$EB:2983` | BREATH_OF_FIRE_2_TEXT | 47 | 58 |  |  |  |
| `0x2B29B2` | `$EB:29B2` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2B29C7` | `$EB:29C7` | BREATH_OF_FIRE_2_TEXT | 31 | 41 |  |  |  |
| `0x2B29E6` | `$EB:29E6` | BREATH_OF_FIRE_2_TEXT | 71 | 94 |  |  |  |
| `0x2B2A2D` | `$EB:2A2D` | BREATH_OF_FIRE_2_TEXT | 47 | 60 |  |  |  |
| `0x2B2A5C` | `$EB:2A5C` | BREATH_OF_FIRE_2_TEXT | 127 | 159 |  |  |  |
| `0x2B2ADB` | `$EB:2ADB` | BREATH_OF_FIRE_2_TEXT | 16 | 17 |  |  |  |
| `0x2B2AEB` | `$EB:2AEB` | BREATH_OF_FIRE_2_TEXT | 99 | 121 |  |  |  |
| `0x2B2B4E` | `$EB:2B4E` | BREATH_OF_FIRE_2_TEXT | 51 | 70 |  |  |  |
| `0x2B2B81` | `$EB:2B81` | BREATH_OF_FIRE_2_TEXT | 55 | 70 |  |  |  |
| `0x2B2BB8` | `$EB:2BB8` | BREATH_OF_FIRE_2_TEXT | 74 | 93 |  |  |  |
| `0x2B2C02` | `$EB:2C02` | BREATH_OF_FIRE_2_TEXT | 25 | 33 |  |  |  |
| `0x2B2C1B` | `$EB:2C1B` | BREATH_OF_FIRE_2_TEXT | 32 | 40 |  |  |  |
| `0x2B2C3B` | `$EB:2C3B` | BREATH_OF_FIRE_2_TEXT | 43 | 56 |  |  |  |
| `0x2B2C66` | `$EB:2C66` | BREATH_OF_FIRE_2_TEXT | 143 | 178 |  |  |  |
| `0x2B2CF5` | `$EB:2CF5` | BREATH_OF_FIRE_2_TEXT | 50 | 66 |  |  |  |
| `0x2B2D27` | `$EB:2D27` | BREATH_OF_FIRE_2_TEXT | 57 | 67 |  |  |  |
| `0x2B2D60` | `$EB:2D60` | BREATH_OF_FIRE_2_TEXT | 72 | 90 |  |  |  |
| `0x2B2DA8` | `$EB:2DA8` | BREATH_OF_FIRE_2_TEXT | 181 | 222 |  |  |  |
| `0x2B2E5D` | `$EB:2E5D` | BREATH_OF_FIRE_2_TEXT | 179 | 233 |  |  |  |
| `0x2B2F10` | `$EB:2F10` | BREATH_OF_FIRE_2_TEXT | 171 | 210 |  |  |  |
| `0x2B2FBB` | `$EB:2FBB` | BREATH_OF_FIRE_2_TEXT | 102 | 135 |  |  |  |
| `0x2B3021` | `$EB:3021` | BREATH_OF_FIRE_2_TEXT | 57 | 72 |  |  |  |
| `0x2B305A` | `$EB:305A` | BREATH_OF_FIRE_2_TEXT | 148 | 194 |  |  |  |
| `0x2B30EE` | `$EB:30EE` | BREATH_OF_FIRE_2_TEXT | 90 | 111 |  |  |  |
| `0x2B3148` | `$EB:3148` | BREATH_OF_FIRE_2_TEXT | 36 | 49 |  |  |  |
| `0x2B316C` | `$EB:316C` | BREATH_OF_FIRE_2_TEXT | 15 | 19 |  |  |  |
| `0x2B317B` | `$EB:317B` | BREATH_OF_FIRE_2_TEXT | 12 | 18 |  |  |  |
| `0x2B3187` | `$EB:3187` | BREATH_OF_FIRE_2_TEXT | 19 | 27 |  |  |  |
| `0x2B319A` | `$EB:319A` | BREATH_OF_FIRE_2_TEXT | 40 | 55 |  |  |  |
| `0x2B31C2` | `$EB:31C2` | BREATH_OF_FIRE_2_TEXT | 79 | 99 |  |  |  |
| `0x2B3211` | `$EB:3211` | BREATH_OF_FIRE_2_TEXT | 24 | 27 |  |  |  |
| `0x2B3229` | `$EB:3229` | BREATH_OF_FIRE_2_TEXT | 10 | 12 |  |  |  |
| `0x2B3233` | `$EB:3233` | BREATH_OF_FIRE_2_TEXT | 57 | 73 |  |  |  |
| `0x2B326C` | `$EB:326C` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x2B3282` | `$EB:3282` | BREATH_OF_FIRE_2_TEXT | 10 | 12 |  |  |  |
| `0x2B328C` | `$EB:328C` | BREATH_OF_FIRE_2_TEXT | 9 | 11 |  |  |  |
| `0x2B3295` | `$EB:3295` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2B32A4` | `$EB:32A4` | BREATH_OF_FIRE_2_TEXT | 9 | 12 |  |  |  |
| `0x2B32AD` | `$EB:32AD` | BREATH_OF_FIRE_2_TEXT | 63 | 81 |  |  |  |
| `0x2B32EC` | `$EB:32EC` | BREATH_OF_FIRE_2_TEXT | 23 | 34 |  |  |  |
| `0x2B3303` | `$EB:3303` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2B3318` | `$EB:3318` | BREATH_OF_FIRE_2_TEXT | 14 | 18 |  |  |  |
| `0x2B3326` | `$EB:3326` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B3337` | `$EB:3337` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x2B334E` | `$EB:334E` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x2B3368` | `$EB:3368` | BREATH_OF_FIRE_2_TEXT | 15 | 19 |  |  |  |
| `0x2B3377` | `$EB:3377` | BREATH_OF_FIRE_2_TEXT | 12 | 14 |  |  |  |
| `0x2B3383` | `$EB:3383` | BREATH_OF_FIRE_2_TEXT | 19 | 22 |  |  |  |
| `0x2B3396` | `$EB:3396` | BREATH_OF_FIRE_2_TEXT | 38 | 52 |  |  |  |
| `0x2B33BC` | `$EB:33BC` | BREATH_OF_FIRE_2_TEXT | 29 | 37 |  |  |  |
| `0x2B33D9` | `$EB:33D9` | BREATH_OF_FIRE_2_TEXT | 47 | 69 |  |  |  |
| `0x2B3408` | `$EB:3408` | BREATH_OF_FIRE_2_TEXT | 38 | 42 |  |  |  |
| `0x2B342E` | `$EB:342E` | BREATH_OF_FIRE_2_TEXT | 48 | 62 |  |  |  |
| `0x2B345E` | `$EB:345E` | BREATH_OF_FIRE_2_TEXT | 50 | 72 |  |  |  |
| `0x2B3490` | `$EB:3490` | BREATH_OF_FIRE_2_TEXT | 10 | 14 |  |  |  |
| `0x2B349A` | `$EB:349A` | BREATH_OF_FIRE_2_TEXT | 64 | 77 |  |  |  |
| `0x2B34DA` | `$EB:34DA` | BREATH_OF_FIRE_2_TEXT | 60 | 75 |  |  |  |
| `0x2B3516` | `$EB:3516` | BREATH_OF_FIRE_2_TEXT | 111 | 147 |  |  |  |
| `0x2B3585` | `$EB:3585` | BREATH_OF_FIRE_2_TEXT | 100 | 114 |  |  |  |
| `0x2B35E9` | `$EB:35E9` | BREATH_OF_FIRE_2_TEXT | 78 | 100 |  |  |  |
| `0x2B3637` | `$EB:3637` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x2B364C` | `$EB:364C` | BREATH_OF_FIRE_2_TEXT | 68 | 101 |  |  |  |
| `0x2B3690` | `$EB:3690` | BREATH_OF_FIRE_2_TEXT | 12 | 20 |  |  |  |
| `0x2B369C` | `$EB:369C` | BREATH_OF_FIRE_2_TEXT | 43 | 65 |  |  |  |
| `0x2B36C7` | `$EB:36C7` | BREATH_OF_FIRE_2_TEXT | 33 | 45 |  |  |  |
| `0x2B36E8` | `$EB:36E8` | BREATH_OF_FIRE_2_TEXT | 41 | 51 |  |  |  |
| `0x2B3711` | `$EB:3711` | BREATH_OF_FIRE_2_TEXT | 18 | 25 |  |  |  |
| `0x2B3723` | `$EB:3723` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2B3733` | `$EB:3733` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x2B374A` | `$EB:374A` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x2B3760` | `$EB:3760` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2B3773` | `$EB:3773` | BREATH_OF_FIRE_2_TEXT | 25 | 28 |  |  |  |
| `0x2B378C` | `$EB:378C` | BREATH_OF_FIRE_2_TEXT | 14 | 17 |  |  |  |
| `0x2B379A` | `$EB:379A` | BREATH_OF_FIRE_2_TEXT | 14 | 17 |  |  |  |
| `0x2B37A8` | `$EB:37A8` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2B37B7` | `$EB:37B7` | BREATH_OF_FIRE_2_TEXT | 25 | 28 |  |  |  |
| `0x2B37D0` | `$EB:37D0` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2B37E5` | `$EB:37E5` | BREATH_OF_FIRE_2_TEXT | 23 | 31 |  |  |  |
| `0x2B37FC` | `$EB:37FC` | BREATH_OF_FIRE_2_TEXT | 11 | 17 |  |  |  |
| `0x2B3807` | `$EB:3807` | BREATH_OF_FIRE_2_TEXT | 16 | 22 |  |  |  |
| `0x2B3817` | `$EB:3817` | BREATH_OF_FIRE_2_TEXT | 18 | 23 |  |  |  |
| `0x2B3829` | `$EB:3829` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2B3840` | `$EB:3840` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2B3855` | `$EB:3855` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x2B386C` | `$EB:386C` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B387D` | `$EB:387D` | BREATH_OF_FIRE_2_TEXT | 219 | 286 |  |  |  |
| `0x2B3958` | `$EB:3958` | BREATH_OF_FIRE_2_TEXT | 68 | 92 |  |  |  |
| `0x2B399C` | `$EB:399C` | BREATH_OF_FIRE_2_TEXT | 13 | 17 |  |  |  |
| `0x2B39A9` | `$EB:39A9` | BREATH_OF_FIRE_2_TEXT | 20 | 26 |  |  |  |
| `0x2B39BD` | `$EB:39BD` | BREATH_OF_FIRE_2_TEXT | 42 | 53 |  |  |  |
| `0x2B39E7` | `$EB:39E7` | BREATH_OF_FIRE_2_TEXT | 39 | 61 |  |  |  |
| `0x2B3A0E` | `$EB:3A0E` | BREATH_OF_FIRE_2_TEXT | 140 | 178 |  |  |  |
| `0x2B3A9A` | `$EB:3A9A` | BREATH_OF_FIRE_2_TEXT | 57 | 68 |  |  |  |
| `0x2B3AD3` | `$EB:3AD3` | BREATH_OF_FIRE_2_TEXT | 15 | 21 |  |  |  |
| `0x2B3AE2` | `$EB:3AE2` | BREATH_OF_FIRE_2_TEXT | 21 | 28 |  |  |  |
| `0x2B3AF7` | `$EB:3AF7` | BREATH_OF_FIRE_2_TEXT | 20 | 26 |  |  |  |
| `0x2B3B0B` | `$EB:3B0B` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2B3B25` | `$EB:3B25` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x2B3B3B` | `$EB:3B3B` | BREATH_OF_FIRE_2_TEXT | 20 | 21 |  |  |  |
| `0x2B3B4F` | `$EB:3B4F` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x2B3B65` | `$EB:3B65` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2B3B7F` | `$EB:3B7F` | BREATH_OF_FIRE_2_TEXT | 40 | 53 |  |  |  |
| `0x2B3BA7` | `$EB:3BA7` | BREATH_OF_FIRE_2_TEXT | 46 | 51 |  |  |  |
| `0x2B3BD5` | `$EB:3BD5` | BREATH_OF_FIRE_2_TEXT | 52 | 60 |  |  |  |
| `0x2B3C09` | `$EB:3C09` | BREATH_OF_FIRE_2_TEXT | 11 | 15 |  |  |  |
| `0x2B3C14` | `$EB:3C14` | BREATH_OF_FIRE_2_TEXT | 18 | 28 |  |  |  |
| `0x2B3C26` | `$EB:3C26` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x2B3C3D` | `$EB:3C3D` | BREATH_OF_FIRE_2_TEXT | 19 | 27 |  |  |  |
| `0x2B3C50` | `$EB:3C50` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2B3C60` | `$EB:3C60` | BREATH_OF_FIRE_2_TEXT | 16 | 24 |  |  |  |
| `0x2B3C70` | `$EB:3C70` | BREATH_OF_FIRE_2_TEXT | 14 | 16 |  |  |  |
| `0x2B3C7E` | `$EB:3C7E` | BREATH_OF_FIRE_2_TEXT | 13 | 16 |  |  |  |
| `0x2B3C8B` | `$EB:3C8B` | BREATH_OF_FIRE_2_TEXT | 14 | 16 |  |  |  |
| `0x2B3C99` | `$EB:3C99` | BREATH_OF_FIRE_2_TEXT | 78 | 90 |  |  |  |
| `0x2B3CA3` | `$EB:3CA3` | BREATH_OF_FIRE_2_TEXT | 68 | 80 |  |  |  |
| `0x2B3CE7` | `$EB:3CE7` | BREATH_OF_FIRE_2_TEXT | 147 | 190 |  |  |  |
| `0x2B3D7A` | `$EB:3D7A` | BREATH_OF_FIRE_2_TEXT | 112 | 138 |  |  |  |
| `0x2B3DEA` | `$EB:3DEA` | BREATH_OF_FIRE_2_TEXT | 120 | 157 |  |  |  |
| `0x2B3E62` | `$EB:3E62` | BREATH_OF_FIRE_2_TEXT | 116 | 141 |  |  |  |
| `0x2B3ED6` | `$EB:3ED6` | BREATH_OF_FIRE_2_TEXT | 134 | 171 |  |  |  |
| `0x2B3F5C` | `$EB:3F5C` | BREATH_OF_FIRE_2_TEXT | 141 | 165 |  |  |  |
| `0x2B3FE9` | `$EB:3FE9` | BREATH_OF_FIRE_2_TEXT | 101 | 131 |  |  |  |
| `0x2B404E` | `$EB:404E` | BREATH_OF_FIRE_2_TEXT | 113 | 145 |  |  |  |
| `0x2B40BF` | `$EB:40BF` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2B40CF` | `$EB:40CF` | BREATH_OF_FIRE_2_TEXT | 19 | 25 |  |  |  |
| `0x2B40E2` | `$EB:40E2` | BREATH_OF_FIRE_2_TEXT | 24 | 28 |  |  |  |
| `0x2B40FA` | `$EB:40FA` | BREATH_OF_FIRE_2_TEXT | 33 | 33 |  |  |  |
| `0x2B411B` | `$EB:411B` | BREATH_OF_FIRE_2_TEXT | 13 | 15 |  |  |  |
| `0x2B4128` | `$EB:4128` | BREATH_OF_FIRE_2_TEXT | 10 | 13 |  |  |  |
| `0x2B4132` | `$EB:4132` | BREATH_OF_FIRE_2_TEXT | 13 | 16 |  |  |  |
| `0x2B413F` | `$EB:413F` | BREATH_OF_FIRE_2_TEXT | 15 | 20 |  |  |  |
| `0x2B414E` | `$EB:414E` | BREATH_OF_FIRE_2_TEXT | 21 | 24 |  |  |  |
| `0x2B4163` | `$EB:4163` | BREATH_OF_FIRE_2_TEXT | 21 | 24 |  |  |  |
| `0x2B4178` | `$EB:4178` | BREATH_OF_FIRE_2_TEXT | 16 | 25 |  |  |  |
| `0x2B4188` | `$EB:4188` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x2B419D` | `$EB:419D` | BREATH_OF_FIRE_2_TEXT | 17 | 22 |  |  |  |
| `0x2B41AE` | `$EB:41AE` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2B41C2` | `$EB:41C2` | BREATH_OF_FIRE_2_TEXT | 21 | 24 |  |  |  |
| `0x2B41D7` | `$EB:41D7` | BREATH_OF_FIRE_2_TEXT | 20 | 23 |  |  |  |
| `0x2B41EB` | `$EB:41EB` | BREATH_OF_FIRE_2_TEXT | 20 | 23 |  |  |  |
| `0x2B41FF` | `$EB:41FF` | BREATH_OF_FIRE_2_TEXT | 22 | 27 |  |  |  |
| `0x2B4215` | `$EB:4215` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2B4226` | `$EB:4226` | BREATH_OF_FIRE_2_TEXT | 24 | 26 |  |  |  |
| `0x2B423E` | `$EB:423E` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B4251` | `$EB:4251` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2B4263` | `$EB:4263` | BREATH_OF_FIRE_2_TEXT | 21 | 21 |  |  |  |
| `0x2B4278` | `$EB:4278` | BREATH_OF_FIRE_2_TEXT | 20 | 20 |  |  |  |
| `0x2B428C` | `$EB:428C` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2B42A6` | `$EB:42A6` | BREATH_OF_FIRE_2_TEXT | 22 | 27 |  |  |  |
| `0x2B42BC` | `$EB:42BC` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2B42C8` | `$EB:42C8` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B42DB` | `$EB:42DB` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2B42ED` | `$EB:42ED` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2B42FF` | `$EB:42FF` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2B4311` | `$EB:4311` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2B4323` | `$EB:4323` | BREATH_OF_FIRE_2_TEXT | 12 | 15 |  |  |  |
| `0x2B432F` | `$EB:432F` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2B4343` | `$EB:4343` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2B4352` | `$EB:4352` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2B4364` | `$EB:4364` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2B437E` | `$EB:437E` | BREATH_OF_FIRE_2_TEXT | 16 | 17 |  |  |  |
| `0x2B438E` | `$EB:438E` | BREATH_OF_FIRE_2_TEXT | 16 | 18 |  |  |  |
| `0x2B439E` | `$EB:439E` | BREATH_OF_FIRE_2_TEXT | 24 | 27 |  |  |  |
| `0x2B43B6` | `$EB:43B6` | BREATH_OF_FIRE_2_TEXT | 13 | 14 |  |  |  |
| `0x2B43C3` | `$EB:43C3` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2B43D4` | `$EB:43D4` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B43E5` | `$EB:43E5` | BREATH_OF_FIRE_2_TEXT | 23 | 25 |  |  |  |
| `0x2B43FC` | `$EB:43FC` | BREATH_OF_FIRE_2_TEXT | 20 | 21 |  |  |  |
| `0x2B4410` | `$EB:4410` | BREATH_OF_FIRE_2_TEXT | 19 | 20 |  |  |  |
| `0x2B4423` | `$EB:4423` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2B443D` | `$EB:443D` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x2B4456` | `$EB:4456` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2B4466` | `$EB:4466` | BREATH_OF_FIRE_2_TEXT | 12 | 16 |  |  |  |
| `0x2B4472` | `$EB:4472` | BREATH_OF_FIRE_2_TEXT | 15 | 20 |  |  |  |
| `0x2B4481` | `$EB:4481` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2B4495` | `$EB:4495` | BREATH_OF_FIRE_2_TEXT | 10 | 11 |  |  |  |
| `0x2B449F` | `$EB:449F` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2B44B3` | `$EB:44B3` | BREATH_OF_FIRE_2_TEXT | 10 | 11 |  |  |  |
| `0x2B44BD` | `$EB:44BD` | BREATH_OF_FIRE_2_TEXT | 12 | 14 |  |  |  |
| `0x2B44C9` | `$EB:44C9` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B44DC` | `$EB:44DC` | BREATH_OF_FIRE_2_TEXT | 13 | 13 |  |  |  |
| `0x2B44E9` | `$EB:44E9` | BREATH_OF_FIRE_2_TEXT | 36 | 44 |  |  |  |
| `0x2B450D` | `$EB:450D` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2B4522` | `$EB:4522` | BREATH_OF_FIRE_2_TEXT | 19 | 25 |  |  |  |
| `0x2B4535` | `$EB:4535` | BREATH_OF_FIRE_2_TEXT | 17 | 26 |  |  |  |
| `0x2B4546` | `$EB:4546` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2B4559` | `$EB:4559` | BREATH_OF_FIRE_2_TEXT | 20 | 26 |  |  |  |
| `0x2B456D` | `$EB:456D` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2B457F` | `$EB:457F` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B4590` | `$EB:4590` | BREATH_OF_FIRE_2_TEXT | 14 | 19 |  |  |  |
| `0x2B459E` | `$EB:459E` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2B45B2` | `$EB:45B2` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x2B45C9` | `$EB:45C9` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2B45E0` | `$EB:45E0` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2B45F4` | `$EB:45F4` | BREATH_OF_FIRE_2_TEXT | 23 | 24 |  |  |  |
| `0x2B460B` | `$EB:460B` | BREATH_OF_FIRE_2_TEXT | 18 | 27 |  |  |  |
| `0x2B461D` | `$EB:461D` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2B462D` | `$EB:462D` | BREATH_OF_FIRE_2_TEXT | 10 | 11 |  |  |  |
| `0x2B4637` | `$EB:4637` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2B464A` | `$EB:464A` | BREATH_OF_FIRE_2_TEXT | 25 | 26 |  |  |  |
| `0x2B4663` | `$EB:4663` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2B4676` | `$EB:4676` | BREATH_OF_FIRE_2_TEXT | 19 | 27 |  |  |  |
| `0x2B4689` | `$EB:4689` | BREATH_OF_FIRE_2_TEXT | 15 | 21 |  |  |  |
| `0x2B4698` | `$EB:4698` | BREATH_OF_FIRE_2_TEXT | 15 | 19 |  |  |  |
| `0x2B46A7` | `$EB:46A7` | BREATH_OF_FIRE_2_TEXT | 14 | 20 |  |  |  |
| `0x2B46B5` | `$EB:46B5` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2B46C8` | `$EB:46C8` | BREATH_OF_FIRE_2_TEXT | 20 | 25 |  |  |  |
| `0x2B46DC` | `$EB:46DC` | BREATH_OF_FIRE_2_TEXT | 14 | 18 |  |  |  |
| `0x2B46EA` | `$EB:46EA` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2B46FE` | `$EB:46FE` | BREATH_OF_FIRE_2_TEXT | 18 | 25 |  |  |  |
| `0x2B4710` | `$EB:4710` | BREATH_OF_FIRE_2_TEXT | 11 | 14 |  |  |  |
| `0x2B471B` | `$EB:471B` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2B472C` | `$EB:472C` | BREATH_OF_FIRE_2_TEXT | 19 | 25 |  |  |  |
| `0x2B473F` | `$EB:473F` | BREATH_OF_FIRE_2_TEXT | 17 | 22 |  |  |  |
| `0x2B4750` | `$EB:4750` | BREATH_OF_FIRE_2_TEXT | 20 | 25 |  |  |  |
| `0x2B4764` | `$EB:4764` | BREATH_OF_FIRE_2_TEXT | 20 | 21 |  |  |  |
| `0x2B4778` | `$EB:4778` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x2B478D` | `$EB:478D` | BREATH_OF_FIRE_2_TEXT | 13 | 15 |  |  |  |
| `0x2B479A` | `$EB:479A` | BREATH_OF_FIRE_2_TEXT | 16 | 16 |  |  |  |
| `0x2B47AA` | `$EB:47AA` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2B47BF` | `$EB:47BF` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2B47D3` | `$EB:47D3` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2B47EA` | `$EB:47EA` | BREATH_OF_FIRE_2_TEXT | 19 | 22 |  |  |  |
| `0x2B47FD` | `$EB:47FD` | BREATH_OF_FIRE_2_TEXT | 18 | 21 |  |  |  |
| `0x2B480F` | `$EB:480F` | BREATH_OF_FIRE_2_TEXT | 25 | 29 |  |  |  |
| `0x2B4828` | `$EB:4828` | BREATH_OF_FIRE_2_TEXT | 24 | 27 |  |  |  |
| `0x2B4840` | `$EB:4840` | BREATH_OF_FIRE_2_TEXT | 13 | 17 |  |  |  |
| `0x2B484D` | `$EB:484D` | BREATH_OF_FIRE_2_TEXT | 10 | 21 |  |  |  |
| `0x2B4857` | `$EB:4857` | BREATH_OF_FIRE_2_TEXT | 18 | 24 |  |  |  |
| `0x2B4869` | `$EB:4869` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2B487E` | `$EB:487E` | BREATH_OF_FIRE_2_TEXT | 22 | 27 |  |  |  |
| `0x2B4894` | `$EB:4894` | BREATH_OF_FIRE_2_TEXT | 18 | 27 |  |  |  |
| `0x2B48A6` | `$EB:48A6` | BREATH_OF_FIRE_2_TEXT | 19 | 28 |  |  |  |
| `0x2B48B9` | `$EB:48B9` | BREATH_OF_FIRE_2_TEXT | 22 | 24 |  |  |  |
| `0x2B48CF` | `$EB:48CF` | BREATH_OF_FIRE_2_TEXT | 17 | 22 |  |  |  |
| `0x2B48E0` | `$EB:48E0` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x2B48F5` | `$EB:48F5` | BREATH_OF_FIRE_2_TEXT | 15 | 21 |  |  |  |
| `0x2B4904` | `$EB:4904` | BREATH_OF_FIRE_2_TEXT | 10 | 13 |  |  |  |
| `0x2B490E` | `$EB:490E` | BREATH_OF_FIRE_2_TEXT | 16 | 17 |  |  |  |
| `0x2B491E` | `$EB:491E` | BREATH_OF_FIRE_2_TEXT | 14 | 17 |  |  |  |
| `0x2B492C` | `$EB:492C` | BREATH_OF_FIRE_2_TEXT | 12 | 14 |  |  |  |
| `0x2B4938` | `$EB:4938` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2B4947` | `$EB:4947` | BREATH_OF_FIRE_2_TEXT | 12 | 14 |  |  |  |
| `0x2B4953` | `$EB:4953` | BREATH_OF_FIRE_2_TEXT | 18 | 23 |  |  |  |
| `0x2B4965` | `$EB:4965` | BREATH_OF_FIRE_2_TEXT | 20 | 27 |  |  |  |
| `0x2B4979` | `$EB:4979` | BREATH_OF_FIRE_2_TEXT | 24 | 26 |  |  |  |
| `0x2B4991` | `$EB:4991` | BREATH_OF_FIRE_2_TEXT | 8 | 9 |  |  |  |
| `0x2B4999` | `$EB:4999` | BREATH_OF_FIRE_2_TEXT | 7 | 7 |  |  |  |
| `0x2B49A0` | `$EB:49A0` | BREATH_OF_FIRE_2_TEXT | 31 | 34 |  |  |  |
| `0x2B49BF` | `$EB:49BF` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B49D0` | `$EB:49D0` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x2B49D2` | `$EB:49D2` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x2B49E8` | `$EB:49E8` | BREATH_OF_FIRE_2_TEXT | 24 | 28 |  |  |  |
| `0x2B4A00` | `$EB:4A00` | BREATH_OF_FIRE_2_TEXT | 19 | 19 |  |  |  |
| `0x2B4A13` | `$EB:4A13` | BREATH_OF_FIRE_2_TEXT | 17 | 27 |  |  |  |
| `0x2B4A24` | `$EB:4A24` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B4A35` | `$EB:4A35` | BREATH_OF_FIRE_2_TEXT | 19 | 22 |  |  |  |
| `0x2B4A48` | `$EB:4A48` | BREATH_OF_FIRE_2_TEXT | 34 | 41 |  |  |  |
| `0x2B4A6A` | `$EB:4A6A` | BREATH_OF_FIRE_2_TEXT | 19 | 22 |  |  |  |
| `0x2B4A7D` | `$EB:4A7D` | BREATH_OF_FIRE_2_TEXT | 15 | 15 |  |  |  |
| `0x2B4A8C` | `$EB:4A8C` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2B4AA1` | `$EB:4AA1` | BREATH_OF_FIRE_2_TEXT | 14 | 14 |  |  |  |
| `0x2B4AAF` | `$EB:4AAF` | BREATH_OF_FIRE_2_TEXT | 16 | 20 |  |  |  |
| `0x2B4ABF` | `$EB:4ABF` | BREATH_OF_FIRE_2_TEXT | 14 | 14 |  |  |  |
| `0x2B4ACD` | `$EB:4ACD` | BREATH_OF_FIRE_2_TEXT | 27 | 47 |  |  |  |
| `0x2B4AE8` | `$EB:4AE8` | BREATH_OF_FIRE_2_TEXT | 27 | 47 |  |  |  |
| `0x2B4B03` | `$EB:4B03` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B4B16` | `$EB:4B16` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B4B29` | `$EB:4B29` | BREATH_OF_FIRE_2_TEXT | 11 | 12 |  |  |  |
| `0x2B4B34` | `$EB:4B34` | BREATH_OF_FIRE_2_TEXT | 25 | 25 |  |  |  |
| `0x2B4B4D` | `$EB:4B4D` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2B4B5C` | `$EB:4B5C` | BREATH_OF_FIRE_2_TEXT | 15 | 20 |  |  |  |
| `0x2B4B6B` | `$EB:4B6B` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2B4B7D` | `$EB:4B7D` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2B4B8C` | `$EB:4B8C` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B4B9F` | `$EB:4B9F` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x2B4BB8` | `$EB:4BB8` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2B4BCF` | `$EB:4BCF` | BREATH_OF_FIRE_2_TEXT | 22 | 25 |  |  |  |
| `0x2B4BE5` | `$EB:4BE5` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2B4BFA` | `$EB:4BFA` | BREATH_OF_FIRE_2_TEXT | 22 | 29 |  |  |  |
| `0x2B4C10` | `$EB:4C10` | BREATH_OF_FIRE_2_TEXT | 7 | 7 |  |  |  |
| `0x2B4C17` | `$EB:4C17` | BREATH_OF_FIRE_2_TEXT | 19 | 29 |  |  |  |
| `0x2B4C2A` | `$EB:4C2A` | BREATH_OF_FIRE_2_TEXT | 18 | 26 |  |  |  |
| `0x2B4C3C` | `$EB:4C3C` | BREATH_OF_FIRE_2_TEXT | 20 | 29 |  |  |  |
| `0x2B4C50` | `$EB:4C50` | BREATH_OF_FIRE_2_TEXT | 17 | 27 |  |  |  |
| `0x2B4C61` | `$EB:4C61` | BREATH_OF_FIRE_2_TEXT | 16 | 16 |  |  |  |
| `0x2B4C71` | `$EB:4C71` | BREATH_OF_FIRE_2_TEXT | 27 | 47 |  |  |  |
| `0x2B4C8C` | `$EB:4C8C` | BREATH_OF_FIRE_2_TEXT | 12 | 19 |  |  |  |
| `0x2B4C98` | `$EB:4C98` | BREATH_OF_FIRE_2_TEXT | 15 | 22 |  |  |  |
| `0x2B4CA7` | `$EB:4CA7` | BREATH_OF_FIRE_2_TEXT | 17 | 25 |  |  |  |
| `0x2B4CB8` | `$EB:4CB8` | BREATH_OF_FIRE_2_TEXT | 23 | 28 |  |  |  |
| `0x2B4CCF` | `$EB:4CCF` | BREATH_OF_FIRE_2_TEXT | 24 | 29 |  |  |  |
| `0x2B4CE7` | `$EB:4CE7` | BREATH_OF_FIRE_2_TEXT | 20 | 29 |  |  |  |
| `0x2B4CFB` | `$EB:4CFB` | BREATH_OF_FIRE_2_TEXT | 21 | 29 |  |  |  |
| `0x2B4D10` | `$EB:4D10` | BREATH_OF_FIRE_2_TEXT | 14 | 19 |  |  |  |
| `0x2B4D1E` | `$EB:4D1E` | BREATH_OF_FIRE_2_TEXT | 19 | 27 |  |  |  |
| `0x2B4D31` | `$EB:4D31` | BREATH_OF_FIRE_2_TEXT | 12 | 14 |  |  |  |
| `0x2B4D3D` | `$EB:4D3D` | BREATH_OF_FIRE_2_TEXT | 21 | 29 |  |  |  |
| `0x2B4D52` | `$EB:4D52` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2B4D6C` | `$EB:4D6C` | BREATH_OF_FIRE_2_TEXT | 18 | 19 |  |  |  |
| `0x2B4D7E` | `$EB:4D7E` | BREATH_OF_FIRE_2_TEXT | 27 | 38 |  |  |  |
| `0x2B4D99` | `$EB:4D99` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x2B4DB2` | `$EB:4DB2` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B4DC3` | `$EB:4DC3` | BREATH_OF_FIRE_2_TEXT | 14 | 21 |  |  |  |
| `0x2B4DD1` | `$EB:4DD1` | BREATH_OF_FIRE_2_TEXT | 53 | 56 |  |  |  |
| `0x2B4E06` | `$EB:4E06` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2B4E18` | `$EB:4E18` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2B4E2F` | `$EB:4E2F` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2B4E43` | `$EB:4E43` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2B4E54` | `$EB:4E54` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2B4E6B` | `$EB:4E6B` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2B4E7D` | `$EB:4E7D` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B4E90` | `$EB:4E90` | BREATH_OF_FIRE_2_TEXT | 17 | 24 |  |  |  |
| `0x2B4EA1` | `$EB:4EA1` | BREATH_OF_FIRE_2_TEXT | 19 | 26 |  |  |  |
| `0x2B4EB4` | `$EB:4EB4` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2B4EC4` | `$EB:4EC4` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2B4ED7` | `$EB:4ED7` | BREATH_OF_FIRE_2_TEXT | 17 | 23 |  |  |  |
| `0x2B4EE8` | `$EB:4EE8` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2B4EFC` | `$EB:4EFC` | BREATH_OF_FIRE_2_TEXT | 21 | 23 |  |  |  |
| `0x2B4F11` | `$EB:4F11` | BREATH_OF_FIRE_2_TEXT | 22 | 23 |  |  |  |
| `0x2B4F27` | `$EB:4F27` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2B4F41` | `$EB:4F41` | BREATH_OF_FIRE_2_TEXT | 22 | 27 |  |  |  |
| `0x2B4F57` | `$EB:4F57` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x2B4F6C` | `$EB:4F6C` | BREATH_OF_FIRE_2_TEXT | 16 | 21 |  |  |  |
| `0x2B4F7C` | `$EB:4F7C` | BREATH_OF_FIRE_2_TEXT | 19 | 21 |  |  |  |
| `0x2B4F8F` | `$EB:4F8F` | BREATH_OF_FIRE_2_TEXT | 14 | 16 |  |  |  |
| `0x2B4F9D` | `$EB:4F9D` | BREATH_OF_FIRE_2_TEXT | 18 | 23 |  |  |  |
| `0x2B4FAF` | `$EB:4FAF` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2B4FC0` | `$EB:4FC0` | BREATH_OF_FIRE_2_TEXT | 14 | 15 |  |  |  |
| `0x2B4FCE` | `$EB:4FCE` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2B4FDF` | `$EB:4FDF` | BREATH_OF_FIRE_2_TEXT | 16 | 18 |  |  |  |
| `0x2B4FEF` | `$EB:4FEF` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2B4FFF` | `$EB:4FFF` | BREATH_OF_FIRE_2_TEXT | 15 | 17 |  |  |  |
| `0x2B500E` | `$EB:500E` | BREATH_OF_FIRE_2_TEXT | 19 | 25 |  |  |  |
| `0x2B5021` | `$EB:5021` | BREATH_OF_FIRE_2_TEXT | 14 | 19 |  |  |  |
| `0x2B502F` | `$EB:502F` | BREATH_OF_FIRE_2_TEXT | 18 | 21 |  |  |  |
| `0x2B5041` | `$EB:5041` | BREATH_OF_FIRE_2_TEXT | 19 | 26 |  |  |  |
| `0x2B5054` | `$EB:5054` | BREATH_OF_FIRE_2_TEXT | 15 | 20 |  |  |  |
| `0x2B5063` | `$EB:5063` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2B506F` | `$EB:506F` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2B507B` | `$EB:507B` | BREATH_OF_FIRE_2_TEXT | 9 | 11 |  |  |  |
| `0x2B5084` | `$EB:5084` | BREATH_OF_FIRE_2_TEXT | 13 | 15 |  |  |  |
| `0x2B5091` | `$EB:5091` | BREATH_OF_FIRE_2_TEXT | 24 | 27 |  |  |  |
| `0x2B50A9` | `$EB:50A9` | BREATH_OF_FIRE_2_TEXT | 17 | 23 |  |  |  |
| `0x2B50BA` | `$EB:50BA` | BREATH_OF_FIRE_2_TEXT | 18 | 21 |  |  |  |
| `0x2B50CC` | `$EB:50CC` | BREATH_OF_FIRE_2_TEXT | 19 | 22 |  |  |  |
| `0x2B50DF` | `$EB:50DF` | BREATH_OF_FIRE_2_TEXT | 54 | 73 |  |  |  |
| `0x2B5115` | `$EB:5115` | BREATH_OF_FIRE_2_TEXT | 77 | 100 |  |  |  |
| `0x2B5162` | `$EB:5162` | BREATH_OF_FIRE_2_TEXT | 129 | 178 |  |  |  |
| `0x2B51E3` | `$EB:51E3` | BREATH_OF_FIRE_2_TEXT | 111 | 137 |  |  |  |
| `0x2B5252` | `$EB:5252` | BREATH_OF_FIRE_2_TEXT | 55 | 76 |  |  |  |
| `0x2B5289` | `$EB:5289` | BREATH_OF_FIRE_2_TEXT | 63 | 71 |  |  |  |
| `0x2B52C8` | `$EB:52C8` | BREATH_OF_FIRE_2_TEXT | 85 | 127 |  |  |  |
| `0x2B531D` | `$EB:531D` | BREATH_OF_FIRE_2_TEXT | 82 | 108 |  |  |  |
| `0x2B536F` | `$EB:536F` | BREATH_OF_FIRE_2_TEXT | 63 | 92 |  |  |  |
| `0x2B53AE` | `$EB:53AE` | BREATH_OF_FIRE_2_TEXT | 102 | 126 |  |  |  |
| `0x2B5414` | `$EB:5414` | BREATH_OF_FIRE_2_TEXT | 118 | 162 |  |  |  |
| `0x2B548A` | `$EB:548A` | BREATH_OF_FIRE_2_TEXT | 110 | 148 |  |  |  |
| `0x2B54F8` | `$EB:54F8` | BREATH_OF_FIRE_2_TEXT | 134 | 167 |  |  |  |
| `0x2B557E` | `$EB:557E` | BREATH_OF_FIRE_2_TEXT | 107 | 138 |  |  |  |
| `0x2B55E9` | `$EB:55E9` | BREATH_OF_FIRE_2_TEXT | 209 | 260 |  |  |  |
| `0x2B56BA` | `$EB:56BA` | BREATH_OF_FIRE_2_TEXT | 108 | 137 |  |  |  |
| `0x2B5726` | `$EB:5726` | BREATH_OF_FIRE_2_TEXT | 64 | 91 |  |  |  |
| `0x2B5766` | `$EB:5766` | BREATH_OF_FIRE_2_TEXT | 77 | 103 |  |  |  |
| `0x2B57B3` | `$EB:57B3` | BREATH_OF_FIRE_2_TEXT | 87 | 114 |  |  |  |
| `0x2B580A` | `$EB:580A` | BREATH_OF_FIRE_2_TEXT | 40 | 44 |  |  |  |
| `0x2B5832` | `$EB:5832` | BREATH_OF_FIRE_2_TEXT | 50 | 64 |  |  |  |
| `0x2B5864` | `$EB:5864` | BREATH_OF_FIRE_2_TEXT | 106 | 137 |  |  |  |
| `0x2B58CE` | `$EB:58CE` | BREATH_OF_FIRE_2_TEXT | 111 | 136 |  |  |  |
| `0x2B593D` | `$EB:593D` | BREATH_OF_FIRE_2_TEXT | 76 | 91 |  |  |  |
| `0x2B5989` | `$EB:5989` | BREATH_OF_FIRE_2_TEXT | 170 | 212 |  |  |  |
| `0x2B5A33` | `$EB:5A33` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2B5A46` | `$EB:5A46` | BREATH_OF_FIRE_2_TEXT | 196 | 239 |  |  |  |
| `0x2B5AE6` | `$EB:5AE6` | BREATH_OF_FIRE_2_TEXT | 36 | 43 |  |  |  |
| `0x2B5B0A` | `$EB:5B0A` | BREATH_OF_FIRE_2_TEXT | 34 | 55 |  |  |  |
| `0x2B5B2C` | `$EB:5B2C` | BREATH_OF_FIRE_2_TEXT | 137 | 179 |  |  |  |
| `0x2B5BB5` | `$EB:5BB5` | BREATH_OF_FIRE_2_TEXT | 87 | 125 |  |  |  |
| `0x2B5C0C` | `$EB:5C0C` | BREATH_OF_FIRE_2_TEXT | 32 | 36 |  |  |  |
| `0x2B5C2C` | `$EB:5C2C` | BREATH_OF_FIRE_2_TEXT | 122 | 142 |  |  |  |
| `0x2B5CA6` | `$EB:5CA6` | BREATH_OF_FIRE_2_TEXT | 63 | 78 |  |  |  |
| `0x2B5CE5` | `$EB:5CE5` | BREATH_OF_FIRE_2_TEXT | 31 | 34 |  |  |  |
| `0x2B5D04` | `$EB:5D04` | BREATH_OF_FIRE_2_TEXT | 82 | 110 |  |  |  |
| `0x2B5D56` | `$EB:5D56` | BREATH_OF_FIRE_2_TEXT | 43 | 49 |  |  |  |
| `0x2B5D81` | `$EB:5D81` | BREATH_OF_FIRE_2_TEXT | 57 | 73 |  |  |  |
| `0x2B5DBA` | `$EB:5DBA` | BREATH_OF_FIRE_2_TEXT | 38 | 45 |  |  |  |
| `0x2B5DE0` | `$EB:5DE0` | BREATH_OF_FIRE_2_TEXT | 57 | 68 |  |  |  |
| `0x2B5E19` | `$EB:5E19` | BREATH_OF_FIRE_2_TEXT | 31 | 35 |  |  |  |
| `0x2B5E38` | `$EB:5E38` | BREATH_OF_FIRE_2_TEXT | 38 | 49 |  |  |  |
| `0x2B5E5E` | `$EB:5E5E` | BREATH_OF_FIRE_2_TEXT | 35 | 45 |  |  |  |
| `0x2B5E81` | `$EB:5E81` | BREATH_OF_FIRE_2_TEXT | 23 | 25 |  |  |  |
| `0x2B5E98` | `$EB:5E98` | BREATH_OF_FIRE_2_TEXT | 128 | 170 |  |  |  |
| `0x2B5F18` | `$EB:5F18` | BREATH_OF_FIRE_2_TEXT | 42 | 45 |  |  |  |
| `0x2B5F42` | `$EB:5F42` | BREATH_OF_FIRE_2_TEXT | 52 | 62 |  |  |  |
| `0x2B5F76` | `$EB:5F76` | BREATH_OF_FIRE_2_TEXT | 101 | 120 |  |  |  |
| `0x2B5FDB` | `$EB:5FDB` | BREATH_OF_FIRE_2_TEXT | 118 | 151 |  |  |  |
| `0x2B6051` | `$EB:6051` | BREATH_OF_FIRE_2_TEXT | 164 | 220 |  |  |  |
| `0x2B6075` | `$EB:6075` | BREATH_OF_FIRE_2_TEXT | 128 | 168 |  |  |  |
| `0x2B60CC` | `$EB:60CC` | BREATH_OF_FIRE_2_TEXT | 41 | 53 |  |  |  |
| `0x2B60F5` | `$EB:60F5` | BREATH_OF_FIRE_2_TEXT | 212 | 274 |  |  |  |
| `0x2B612E` | `$EB:612E` | BREATH_OF_FIRE_2_TEXT | 155 | 185 |  |  |  |
| `0x2B61C9` | `$EB:61C9` | BREATH_OF_FIRE_2_TEXT | 53 | 71 |  |  |  |
| `0x2B61FE` | `$EB:61FE` | BREATH_OF_FIRE_2_TEXT | 141 | 199 |  |  |  |
| `0x2B628B` | `$EB:628B` | BREATH_OF_FIRE_2_TEXT | 97 | 125 |  |  |  |
| `0x2B62EC` | `$EB:62EC` | BREATH_OF_FIRE_2_TEXT | 107 | 143 |  |  |  |
| `0x2B6357` | `$EB:6357` | BREATH_OF_FIRE_2_TEXT | 50 | 61 |  |  |  |
| `0x2B6389` | `$EB:6389` | BREATH_OF_FIRE_2_TEXT | 83 | 98 |  |  |  |
| `0x2B63DC` | `$EB:63DC` | BREATH_OF_FIRE_2_TEXT | 141 | 184 |  |  |  |
| `0x2B6469` | `$EB:6469` | BREATH_OF_FIRE_2_TEXT | 80 | 93 |  |  |  |
| `0x2B64B9` | `$EB:64B9` | BREATH_OF_FIRE_2_TEXT | 91 | 122 |  |  |  |
| `0x2B6514` | `$EB:6514` | BREATH_OF_FIRE_2_TEXT | 108 | 129 |  |  |  |
| `0x2B6580` | `$EB:6580` | BREATH_OF_FIRE_2_TEXT | 53 | 63 |  |  |  |
| `0x2B65B5` | `$EB:65B5` | BREATH_OF_FIRE_2_TEXT | 35 | 46 |  |  |  |
| `0x2B65D8` | `$EB:65D8` | BREATH_OF_FIRE_2_TEXT | 337 | 422 |  |  |  |
| `0x2B6729` | `$EB:6729` | BREATH_OF_FIRE_2_TEXT | 91 | 103 |  |  |  |
| `0x2B6784` | `$EB:6784` | BREATH_OF_FIRE_2_TEXT | 155 | 186 |  |  |  |
| `0x2B681F` | `$EB:681F` | BREATH_OF_FIRE_2_TEXT | 73 | 83 |  |  |  |
| `0x2B6868` | `$EB:6868` | BREATH_OF_FIRE_2_TEXT | 173 | 213 |  |  |  |
| `0x2B6915` | `$EB:6915` | BREATH_OF_FIRE_2_TEXT | 160 | 200 |  |  |  |
| `0x2B69B5` | `$EB:69B5` | BREATH_OF_FIRE_2_TEXT | 195 | 232 |  |  |  |
| `0x2B6A78` | `$EB:6A78` | BREATH_OF_FIRE_2_TEXT | 60 | 77 |  |  |  |
| `0x2B6AB4` | `$EB:6AB4` | BREATH_OF_FIRE_2_TEXT | 79 | 92 |  |  |  |
| `0x2B6B03` | `$EB:6B03` | BREATH_OF_FIRE_2_TEXT | 59 | 76 |  |  |  |
| `0x2B6B3E` | `$EB:6B3E` | BREATH_OF_FIRE_2_TEXT | 64 | 79 |  |  |  |
| `0x2B6B7E` | `$EB:6B7E` | BREATH_OF_FIRE_2_TEXT | 74 | 86 |  |  |  |
| `0x2B6BC8` | `$EB:6BC8` | BREATH_OF_FIRE_2_TEXT | 64 | 87 |  |  |  |
| `0x2B6C08` | `$EB:6C08` | BREATH_OF_FIRE_2_TEXT | 69 | 90 |  |  |  |
| `0x2B6C4D` | `$EB:6C4D` | BREATH_OF_FIRE_2_TEXT | 70 | 86 |  |  |  |
| `0x2B6C93` | `$EB:6C93` | BREATH_OF_FIRE_2_TEXT | 153 | 189 |  |  |  |
| `0x2B6D2C` | `$EB:6D2C` | BREATH_OF_FIRE_2_TEXT | 66 | 94 |  |  |  |
| `0x2B6D6E` | `$EB:6D6E` | BREATH_OF_FIRE_2_TEXT | 121 | 146 |  |  |  |
| `0x2B6DE7` | `$EB:6DE7` | BREATH_OF_FIRE_2_TEXT | 48 | 62 |  |  |  |
| `0x2B6E17` | `$EB:6E17` | BREATH_OF_FIRE_2_TEXT | 71 | 95 |  |  |  |
| `0x2B6E5E` | `$EB:6E5E` | BREATH_OF_FIRE_2_TEXT | 118 | 154 |  |  |  |
| `0x2B6ED4` | `$EB:6ED4` | BREATH_OF_FIRE_2_TEXT | 57 | 64 |  |  |  |
| `0x2B6F0D` | `$EB:6F0D` | BREATH_OF_FIRE_2_TEXT | 52 | 69 |  |  |  |
| `0x2B6F41` | `$EB:6F41` | BREATH_OF_FIRE_2_TEXT | 65 | 87 |  |  |  |
| `0x2B6F82` | `$EB:6F82` | BREATH_OF_FIRE_2_TEXT | 69 | 88 |  |  |  |
| `0x2B6FC7` | `$EB:6FC7` | BREATH_OF_FIRE_2_TEXT | 75 | 90 |  |  |  |
| `0x2B7012` | `$EB:7012` | BREATH_OF_FIRE_2_TEXT | 72 | 86 |  |  |  |
| `0x2B705A` | `$EB:705A` | BREATH_OF_FIRE_2_TEXT | 9 | 9 |  |  |  |
| `0x2B7063` | `$EB:7063` | BREATH_OF_FIRE_2_TEXT | 73 | 85 |  |  |  |
| `0x2B70AC` | `$EB:70AC` | BREATH_OF_FIRE_2_TEXT | 60 | 76 |  |  |  |
| `0x2B70E8` | `$EB:70E8` | BREATH_OF_FIRE_2_TEXT | 53 | 61 |  |  |  |
| `0x2B711D` | `$EB:711D` | BREATH_OF_FIRE_2_TEXT | 47 | 54 |  |  |  |
| `0x2B714C` | `$EB:714C` | BREATH_OF_FIRE_2_TEXT | 32 | 39 |  |  |  |
| `0x2B716C` | `$EB:716C` | BREATH_OF_FIRE_2_TEXT | 166 | 209 |  |  |  |
| `0x2B7212` | `$EB:7212` | BREATH_OF_FIRE_2_TEXT | 198 | 258 |  |  |  |
| `0x2B72D8` | `$EB:72D8` | BREATH_OF_FIRE_2_TEXT | 41 | 47 |  |  |  |
| `0x2B7301` | `$EB:7301` | BREATH_OF_FIRE_2_TEXT | 161 | 217 |  |  |  |
| `0x2B73A2` | `$EB:73A2` | BREATH_OF_FIRE_2_TEXT | 57 | 73 |  |  |  |
| `0x2B73DB` | `$EB:73DB` | BREATH_OF_FIRE_2_TEXT | 68 | 86 |  |  |  |
| `0x2B741F` | `$EB:741F` | BREATH_OF_FIRE_2_TEXT | 103 | 130 |  |  |  |
| `0x2B744B` | `$EB:744B` | BREATH_OF_FIRE_2_TEXT | 59 | 74 |  |  |  |
| `0x2B7486` | `$EB:7486` | BREATH_OF_FIRE_2_TEXT | 59 | 75 |  |  |  |
| `0x2B74C1` | `$EB:74C1` | BREATH_OF_FIRE_2_TEXT | 100 | 123 |  |  |  |
| `0x2B7525` | `$EB:7525` | BREATH_OF_FIRE_2_TEXT | 135 | 180 |  |  |  |
| `0x2B75AC` | `$EB:75AC` | BREATH_OF_FIRE_2_TEXT | 82 | 107 |  |  |  |
| `0x2B75FE` | `$EB:75FE` | BREATH_OF_FIRE_2_TEXT | 46 | 53 |  |  |  |
| `0x2B762C` | `$EB:762C` | BREATH_OF_FIRE_2_TEXT | 38 | 54 |  |  |  |
| `0x2B7652` | `$EB:7652` | BREATH_OF_FIRE_2_TEXT | 24 | 30 |  |  |  |
| `0x2B766A` | `$EB:766A` | BREATH_OF_FIRE_2_TEXT | 107 | 137 |  |  |  |
| `0x2B76D5` | `$EB:76D5` | BREATH_OF_FIRE_2_TEXT | 88 | 112 |  |  |  |
| `0x2B772D` | `$EB:772D` | BREATH_OF_FIRE_2_TEXT | 139 | 173 |  |  |  |
| `0x2B77B8` | `$EB:77B8` | BREATH_OF_FIRE_2_TEXT | 50 | 68 |  |  |  |
| `0x2B77EA` | `$EB:77EA` | BREATH_OF_FIRE_2_TEXT | 94 | 128 |  |  |  |
| `0x2B7848` | `$EB:7848` | BREATH_OF_FIRE_2_TEXT | 137 | 174 |  |  |  |
| `0x2B78D1` | `$EB:78D1` | BREATH_OF_FIRE_2_TEXT | 39 | 55 |  |  |  |
| `0x2B78F8` | `$EB:78F8` | BREATH_OF_FIRE_2_TEXT | 55 | 73 |  |  |  |
| `0x2B792F` | `$EB:792F` | BREATH_OF_FIRE_2_TEXT | 86 | 106 |  |  |  |
| `0x2B7985` | `$EB:7985` | BREATH_OF_FIRE_2_TEXT | 64 | 79 |  |  |  |
| `0x2B79C5` | `$EB:79C5` | BREATH_OF_FIRE_2_TEXT | 89 | 114 |  |  |  |
| `0x2B7A1E` | `$EB:7A1E` | BREATH_OF_FIRE_2_TEXT | 38 | 52 |  |  |  |
| `0x2B7A44` | `$EB:7A44` | BREATH_OF_FIRE_2_TEXT | 79 | 92 |  |  |  |
| `0x2B7A93` | `$EB:7A93` | BREATH_OF_FIRE_2_TEXT | 49 | 56 |  |  |  |
| `0x2B7AC4` | `$EB:7AC4` | BREATH_OF_FIRE_2_TEXT | 81 | 105 |  |  |  |
| `0x2B7B15` | `$EB:7B15` | BREATH_OF_FIRE_2_TEXT | 114 | 135 |  |  |  |
| `0x2B7B87` | `$EB:7B87` | BREATH_OF_FIRE_2_TEXT | 13 | 17 |  |  |  |
| `0x2B7B94` | `$EB:7B94` | BREATH_OF_FIRE_2_TEXT | 32 | 46 |  |  |  |
| `0x2B7BB4` | `$EB:7BB4` | BREATH_OF_FIRE_2_TEXT | 27 | 38 |  |  |  |
| `0x2B7BCF` | `$EB:7BCF` | BREATH_OF_FIRE_2_TEXT | 35 | 48 |  |  |  |
| `0x2B7BF2` | `$EB:7BF2` | BREATH_OF_FIRE_2_TEXT | 193 | 257 |  |  |  |
| `0x2B7CB3` | `$EB:7CB3` | BREATH_OF_FIRE_2_TEXT | 170 | 222 |  |  |  |
| `0x2B7D5D` | `$EB:7D5D` | BREATH_OF_FIRE_2_TEXT | 53 | 75 |  |  |  |
| `0x2B7D92` | `$EB:7D92` | BREATH_OF_FIRE_2_TEXT | 30 | 42 |  |  |  |
| `0x2B7DB0` | `$EB:7DB0` | BREATH_OF_FIRE_2_TEXT | 38 | 47 |  |  |  |
| `0x2B7DD6` | `$EB:7DD6` | BREATH_OF_FIRE_2_TEXT | 46 | 55 |  |  |  |
| `0x2B7E04` | `$EB:7E04` | BREATH_OF_FIRE_2_TEXT | 19 | 21 |  |  |  |
| `0x2B7E17` | `$EB:7E17` | BREATH_OF_FIRE_2_TEXT | 76 | 104 |  |  |  |
| `0x2B7E63` | `$EB:7E63` | BREATH_OF_FIRE_2_TEXT | 20 | 25 |  |  |  |
| `0x2B7E77` | `$EB:7E77` | BREATH_OF_FIRE_2_TEXT | 47 | 60 |  |  |  |
| `0x2B7EA6` | `$EB:7EA6` | BREATH_OF_FIRE_2_TEXT | 28 | 35 |  |  |  |
| `0x2B7EC2` | `$EB:7EC2` | BREATH_OF_FIRE_2_TEXT | 38 | 45 |  |  |  |
| `0x2B7EE8` | `$EB:7EE8` | BREATH_OF_FIRE_2_TEXT | 10 | 10 |  |  |  |
| `0x2B7EF2` | `$EB:7EF2` | BREATH_OF_FIRE_2_TEXT | 90 | 112 |  |  |  |
| `0x2B7F4C` | `$EB:7F4C` | BREATH_OF_FIRE_2_TEXT | 132 | 169 |  |  |  |
| `0x2B7FD0` | `$EB:7FD0` | BREATH_OF_FIRE_2_TEXT | 111 | 137 |  |  |  |
| `0x2B803F` | `$EB:803F` | BREATH_OF_FIRE_2_TEXT | 145 | 168 |  |  |  |
| `0x2B80D0` | `$EB:80D0` | BREATH_OF_FIRE_2_TEXT | 85 | 115 |  |  |  |
| `0x2B8125` | `$EB:8125` | BREATH_OF_FIRE_2_TEXT | 100 | 135 |  |  |  |
| `0x2B8189` | `$EB:8189` | BREATH_OF_FIRE_2_TEXT | 10 | 10 |  |  |  |
| `0x2B8193` | `$EB:8193` | BREATH_OF_FIRE_2_TEXT | 13 | 13 |  |  |  |
| `0x2B81A0` | `$EB:81A0` | BREATH_OF_FIRE_2_TEXT | 8 | 12 |  |  |  |
| `0x2B81A8` | `$EB:81A8` | BREATH_OF_FIRE_2_TEXT | 68 | 83 |  |  |  |
| `0x2B81EC` | `$EB:81EC` | BREATH_OF_FIRE_2_TEXT | 35 | 48 |  |  |  |
| `0x2B820F` | `$EB:820F` | BREATH_OF_FIRE_2_TEXT | 69 | 86 |  |  |  |
| `0x2B8254` | `$EB:8254` | BREATH_OF_FIRE_2_TEXT | 22 | 34 |  |  |  |
| `0x2B826A` | `$EB:826A` | BREATH_OF_FIRE_2_TEXT | 84 | 108 |  |  |  |
| `0x2B82BE` | `$EB:82BE` | BREATH_OF_FIRE_2_TEXT | 100 | 131 |  |  |  |
| `0x2B8322` | `$EB:8322` | BREATH_OF_FIRE_2_TEXT | 17 | 18 |  |  |  |
| `0x2B8333` | `$EB:8333` | BREATH_OF_FIRE_2_TEXT | 24 | 29 |  |  |  |
| `0x2B834B` | `$EB:834B` | BREATH_OF_FIRE_2_TEXT | 90 | 102 |  |  |  |
| `0x2B83A5` | `$EB:83A5` | BREATH_OF_FIRE_2_TEXT | 35 | 52 |  |  |  |
| `0x2B83C8` | `$EB:83C8` | BREATH_OF_FIRE_2_TEXT | 45 | 60 |  |  |  |
| `0x2B83F5` | `$EB:83F5` | BREATH_OF_FIRE_2_TEXT | 98 | 124 |  |  |  |
| `0x2B8457` | `$EB:8457` | BREATH_OF_FIRE_2_TEXT | 72 | 101 |  |  |  |
| `0x2B849F` | `$EB:849F` | BREATH_OF_FIRE_2_TEXT | 144 | 207 |  |  |  |
| `0x2B850A` | `$EB:850A` | BREATH_OF_FIRE_2_TEXT | 37 | 48 |  |  |  |
| `0x2B852F` | `$EB:852F` | BREATH_OF_FIRE_2_TEXT | 130 | 165 |  |  |  |
| `0x2B85B1` | `$EB:85B1` | BREATH_OF_FIRE_2_TEXT | 84 | 103 |  |  |  |
| `0x2B8605` | `$EB:8605` | BREATH_OF_FIRE_2_TEXT | 49 | 66 |  |  |  |
| `0x2B8636` | `$EB:8636` | BREATH_OF_FIRE_2_TEXT | 37 | 48 |  |  |  |
| `0x2B865B` | `$EB:865B` | BREATH_OF_FIRE_2_TEXT | 36 | 52 |  |  |  |
| `0x2B867F` | `$EB:867F` | BREATH_OF_FIRE_2_TEXT | 140 | 183 |  |  |  |
| `0x2B86E0` | `$EB:86E0` | BREATH_OF_FIRE_2_TEXT | 43 | 55 |  |  |  |
| `0x2B870B` | `$EB:870B` | BREATH_OF_FIRE_2_TEXT | 80 | 109 |  |  |  |
| `0x2B875B` | `$EB:875B` | BREATH_OF_FIRE_2_TEXT | 83 | 109 |  |  |  |
| `0x2B87AE` | `$EB:87AE` | BREATH_OF_FIRE_2_TEXT | 99 | 129 |  |  |  |
| `0x2B8811` | `$EB:8811` | BREATH_OF_FIRE_2_TEXT | 119 | 144 |  |  |  |
| `0x2B8888` | `$EB:8888` | BREATH_OF_FIRE_2_TEXT | 110 | 133 |  |  |  |
| `0x2B88F6` | `$EB:88F6` | BREATH_OF_FIRE_2_TEXT | 164 | 218 |  |  |  |
| `0x2B899A` | `$EB:899A` | BREATH_OF_FIRE_2_TEXT | 149 | 205 |  |  |  |
| `0x2B8A2F` | `$EB:8A2F` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2B8A43` | `$EB:8A43` | BREATH_OF_FIRE_2_TEXT | 291 | 373 |  |  |  |
| `0x2B8B3C` | `$EB:8B3C` | BREATH_OF_FIRE_2_TEXT | 42 | 56 |  |  |  |
| `0x2B8B66` | `$EB:8B66` | BREATH_OF_FIRE_2_TEXT | 325 | 385 |  |  |  |
| `0x2B8C3E` | `$EB:8C3E` | BREATH_OF_FIRE_2_TEXT | 109 | 135 |  |  |  |
| `0x2B8CAB` | `$EB:8CAB` | BREATH_OF_FIRE_2_TEXT | 59 | 78 |  |  |  |
| `0x2B8CE6` | `$EB:8CE6` | BREATH_OF_FIRE_2_TEXT | 78 | 96 |  |  |  |
| `0x2B8D34` | `$EB:8D34` | BREATH_OF_FIRE_2_TEXT | 159 | 212 |  |  |  |
| `0x2B8DD3` | `$EB:8DD3` | BREATH_OF_FIRE_2_TEXT | 133 | 160 |  |  |  |
| `0x2B8E58` | `$EB:8E58` | BREATH_OF_FIRE_2_TEXT | 148 | 195 |  |  |  |
| `0x2B8EEC` | `$EB:8EEC` | BREATH_OF_FIRE_2_TEXT | 125 | 161 |  |  |  |
| `0x2B8F69` | `$EB:8F69` | BREATH_OF_FIRE_2_TEXT | 109 | 135 |  |  |  |
| `0x2B8FD6` | `$EB:8FD6` | BREATH_OF_FIRE_2_TEXT | 123 | 154 |  |  |  |
| `0x2B9051` | `$EB:9051` | BREATH_OF_FIRE_2_TEXT | 103 | 141 |  |  |  |
| `0x2B90B8` | `$EB:90B8` | BREATH_OF_FIRE_2_TEXT | 337 | 441 |  |  |  |
| `0x2B9148` | `$EB:9148` | BREATH_OF_FIRE_2_TEXT | 193 | 253 |  |  |  |
| `0x2B9209` | `$EB:9209` | BREATH_OF_FIRE_2_TEXT | 128 | 168 |  |  |  |
| `0x2B9289` | `$EB:9289` | BREATH_OF_FIRE_2_TEXT | 123 | 164 |  |  |  |
| `0x2B9304` | `$EB:9304` | BREATH_OF_FIRE_2_TEXT | 88 | 133 |  |  |  |
| `0x2B935C` | `$EB:935C` | BREATH_OF_FIRE_2_TEXT | 219 | 290 |  |  |  |
| `0x2B9406` | `$EB:9406` | BREATH_OF_FIRE_2_TEXT | 49 | 65 |  |  |  |
| `0x2B9437` | `$EB:9437` | BREATH_OF_FIRE_2_TEXT | 352 | 457 |  |  |  |
| `0x2B94B4` | `$EB:94B4` | BREATH_OF_FIRE_2_TEXT | 227 | 295 |  |  |  |
| `0x2B954B` | `$EB:954B` | BREATH_OF_FIRE_2_TEXT | 76 | 99 |  |  |  |
| `0x2B9597` | `$EB:9597` | BREATH_OF_FIRE_2_TEXT | 60 | 72 |  |  |  |
| `0x2B95D3` | `$EB:95D3` | BREATH_OF_FIRE_2_TEXT | 41 | 53 |  |  |  |
| `0x2B95FC` | `$EB:95FC` | BREATH_OF_FIRE_2_TEXT | 74 | 92 |  |  |  |
| `0x2B9646` | `$EB:9646` | BREATH_OF_FIRE_2_TEXT | 28 | 37 |  |  |  |
| `0x2B9662` | `$EB:9662` | BREATH_OF_FIRE_2_TEXT | 58 | 63 |  |  |  |
| `0x2B969C` | `$EB:969C` | BREATH_OF_FIRE_2_TEXT | 35 | 42 |  |  |  |
| `0x2B96BF` | `$EB:96BF` | BREATH_OF_FIRE_2_TEXT | 194 | 244 |  |  |  |
| `0x2B9781` | `$EB:9781` | BREATH_OF_FIRE_2_TEXT | 71 | 91 |  |  |  |
| `0x2B97C8` | `$EB:97C8` | BREATH_OF_FIRE_2_TEXT | 90 | 113 |  |  |  |
| `0x2B9822` | `$EB:9822` | BREATH_OF_FIRE_2_TEXT | 108 | 125 |  |  |  |
| `0x2B988E` | `$EB:988E` | BREATH_OF_FIRE_2_TEXT | 121 | 155 |  |  |  |
| `0x2B9907` | `$EB:9907` | BREATH_OF_FIRE_2_TEXT | 194 | 233 |  |  |  |
| `0x2B99C9` | `$EB:99C9` | BREATH_OF_FIRE_2_TEXT | 230 | 300 |  |  |  |
| `0x2B9A54` | `$EB:9A54` | BREATH_OF_FIRE_2_TEXT | 91 | 116 |  |  |  |
| `0x2B9AAF` | `$EB:9AAF` | BREATH_OF_FIRE_2_TEXT | 69 | 109 |  |  |  |
| `0x2B9AF4` | `$EB:9AF4` | BREATH_OF_FIRE_2_TEXT | 172 | 209 |  |  |  |
| `0x2B9BA0` | `$EB:9BA0` | BREATH_OF_FIRE_2_TEXT | 145 | 186 |  |  |  |
| `0x2B9C31` | `$EB:9C31` | BREATH_OF_FIRE_2_TEXT | 54 | 60 |  |  |  |
| `0x2B9C67` | `$EB:9C67` | BREATH_OF_FIRE_2_TEXT | 194 | 244 |  |  |  |
| `0x2B9D29` | `$EB:9D29` | BREATH_OF_FIRE_2_TEXT | 66 | 84 |  |  |  |
| `0x2B9D6B` | `$EB:9D6B` | BREATH_OF_FIRE_2_TEXT | 76 | 97 |  |  |  |
| `0x2B9DB7` | `$EB:9DB7` | BREATH_OF_FIRE_2_TEXT | 88 | 123 |  |  |  |
| `0x2B9E0F` | `$EB:9E0F` | BREATH_OF_FIRE_2_TEXT | 84 | 103 |  |  |  |
| `0x2B9E63` | `$EB:9E63` | BREATH_OF_FIRE_2_TEXT | 84 | 115 |  |  |  |
| `0x2B9EB7` | `$EB:9EB7` | BREATH_OF_FIRE_2_TEXT | 123 | 153 |  |  |  |
| `0x2B9F32` | `$EB:9F32` | BREATH_OF_FIRE_2_TEXT | 89 | 108 |  |  |  |
| `0x2B9F8B` | `$EB:9F8B` | BREATH_OF_FIRE_2_TEXT | 159 | 199 |  |  |  |
| `0x2BA02A` | `$EB:A02A` | BREATH_OF_FIRE_2_TEXT | 56 | 73 |  |  |  |
| `0x2BA062` | `$EB:A062` | BREATH_OF_FIRE_2_TEXT | 84 | 117 |  |  |  |
| `0x2BA0B6` | `$EB:A0B6` | BREATH_OF_FIRE_2_TEXT | 83 | 100 |  |  |  |
| `0x2BA109` | `$EB:A109` | BREATH_OF_FIRE_2_TEXT | 89 | 116 |  |  |  |
| `0x2BA162` | `$EB:A162` | BREATH_OF_FIRE_2_TEXT | 127 | 152 |  |  |  |
| `0x2BA1E1` | `$EB:A1E1` | BREATH_OF_FIRE_2_TEXT | 182 | 232 |  |  |  |
| `0x2BA297` | `$EB:A297` | BREATH_OF_FIRE_2_TEXT | 139 | 170 |  |  |  |
| `0x2BA322` | `$EB:A322` | BREATH_OF_FIRE_2_TEXT | 131 | 161 |  |  |  |
| `0x2BA3A5` | `$EB:A3A5` | BREATH_OF_FIRE_2_TEXT | 137 | 174 |  |  |  |
| `0x2BA42E` | `$EB:A42E` | BREATH_OF_FIRE_2_TEXT | 139 | 169 |  |  |  |
| `0x2BA4B9` | `$EB:A4B9` | BREATH_OF_FIRE_2_TEXT | 95 | 116 |  |  |  |
| `0x2BA518` | `$EB:A518` | BREATH_OF_FIRE_2_TEXT | 234 | 300 |  |  |  |
| `0x2BA602` | `$EB:A602` | BREATH_OF_FIRE_2_TEXT | 55 | 64 |  |  |  |
| `0x2BA639` | `$EB:A639` | BREATH_OF_FIRE_2_TEXT | 49 | 61 |  |  |  |
| `0x2BA66A` | `$EB:A66A` | BREATH_OF_FIRE_2_TEXT | 69 | 90 |  |  |  |
| `0x2BA6AF` | `$EB:A6AF` | BREATH_OF_FIRE_2_TEXT | 40 | 49 |  |  |  |
| `0x2BA6D7` | `$EB:A6D7` | BREATH_OF_FIRE_2_TEXT | 62 | 77 |  |  |  |
| `0x2BA715` | `$EB:A715` | BREATH_OF_FIRE_2_TEXT | 36 | 42 |  |  |  |
| `0x2BA739` | `$EB:A739` | BREATH_OF_FIRE_2_TEXT | 73 | 76 |  |  |  |
| `0x2BA782` | `$EB:A782` | BREATH_OF_FIRE_2_TEXT | 71 | 81 |  |  |  |
| `0x2BA7C9` | `$EB:A7C9` | BREATH_OF_FIRE_2_TEXT | 80 | 99 |  |  |  |
| `0x2BA819` | `$EB:A819` | BREATH_OF_FIRE_2_TEXT | 126 | 169 |  |  |  |
| `0x2BA897` | `$EB:A897` | BREATH_OF_FIRE_2_TEXT | 73 | 85 |  |  |  |
| `0x2BA8E0` | `$EB:A8E0` | BREATH_OF_FIRE_2_TEXT | 81 | 94 |  |  |  |
| `0x2BA931` | `$EB:A931` | BREATH_OF_FIRE_2_TEXT | 23 | 26 |  |  |  |
| `0x2BA948` | `$EB:A948` | BREATH_OF_FIRE_2_TEXT | 68 | 78 |  |  |  |
| `0x2BA98C` | `$EB:A98C` | BREATH_OF_FIRE_2_TEXT | 53 | 62 |  |  |  |
| `0x2BA9C1` | `$EB:A9C1` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2BA9D6` | `$EB:A9D6` | BREATH_OF_FIRE_2_TEXT | 119 | 143 |  |  |  |
| `0x2BAA4D` | `$EB:AA4D` | BREATH_OF_FIRE_2_TEXT | 72 | 88 |  |  |  |
| `0x2BAA95` | `$EB:AA95` | BREATH_OF_FIRE_2_TEXT | 59 | 70 |  |  |  |
| `0x2BAAD0` | `$EB:AAD0` | BREATH_OF_FIRE_2_TEXT | 170 | 223 |  |  |  |
| `0x2BAB7A` | `$EB:AB7A` | BREATH_OF_FIRE_2_TEXT | 55 | 68 |  |  |  |
| `0x2BABB1` | `$EB:ABB1` | BREATH_OF_FIRE_2_TEXT | 48 | 62 |  |  |  |
| `0x2BABE1` | `$EB:ABE1` | BREATH_OF_FIRE_2_TEXT | 83 | 101 |  |  |  |
| `0x2BAC34` | `$EB:AC34` | BREATH_OF_FIRE_2_TEXT | 28 | 28 |  |  |  |
| `0x2BAC50` | `$EB:AC50` | BREATH_OF_FIRE_2_TEXT | 29 | 34 |  |  |  |
| `0x2BAC6D` | `$EB:AC6D` | BREATH_OF_FIRE_2_TEXT | 63 | 86 |  |  |  |
| `0x2BACAC` | `$EB:ACAC` | BREATH_OF_FIRE_2_TEXT | 24 | 25 |  |  |  |
| `0x2BACC4` | `$EB:ACC4` | BREATH_OF_FIRE_2_TEXT | 122 | 165 |  |  |  |
| `0x2BAD3E` | `$EB:AD3E` | BREATH_OF_FIRE_2_TEXT | 82 | 112 |  |  |  |
| `0x2BAD90` | `$EB:AD90` | BREATH_OF_FIRE_2_TEXT | 55 | 77 |  |  |  |
| `0x2BADC7` | `$EB:ADC7` | BREATH_OF_FIRE_2_TEXT | 14 | 16 |  |  |  |
| `0x2BADD5` | `$EB:ADD5` | BREATH_OF_FIRE_2_TEXT | 29 | 32 |  |  |  |
| `0x2BADF2` | `$EB:ADF2` | BREATH_OF_FIRE_2_TEXT | 62 | 77 |  |  |  |
| `0x2BAE30` | `$EB:AE30` | BREATH_OF_FIRE_2_TEXT | 44 | 55 |  |  |  |
| `0x2BAE5C` | `$EB:AE5C` | BREATH_OF_FIRE_2_TEXT | 55 | 77 |  |  |  |
| `0x2BAE93` | `$EB:AE93` | BREATH_OF_FIRE_2_TEXT | 37 | 44 |  |  |  |
| `0x2BAEB8` | `$EB:AEB8` | BREATH_OF_FIRE_2_TEXT | 24 | 30 |  |  |  |
| `0x2BAED0` | `$EB:AED0` | BREATH_OF_FIRE_2_TEXT | 21 | 30 |  |  |  |
| `0x2BAEE5` | `$EB:AEE5` | BREATH_OF_FIRE_2_TEXT | 67 | 85 |  |  |  |
| `0x2BAF28` | `$EB:AF28` | BREATH_OF_FIRE_2_TEXT | 63 | 85 |  |  |  |
| `0x2BAF67` | `$EB:AF67` | BREATH_OF_FIRE_2_TEXT | 9 | 9 |  |  |  |
| `0x2BAF70` | `$EB:AF70` | BREATH_OF_FIRE_2_TEXT | 15 | 17 |  |  |  |
| `0x2BAF7F` | `$EB:AF7F` | BREATH_OF_FIRE_2_TEXT | 114 | 134 |  |  |  |
| `0x2BAFF1` | `$EB:AFF1` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2BB006` | `$EB:B006` | BREATH_OF_FIRE_2_TEXT | 32 | 37 |  |  |  |
| `0x2BB026` | `$EB:B026` | BREATH_OF_FIRE_2_TEXT | 71 | 99 |  |  |  |
| `0x2BB06D` | `$EB:B06D` | BREATH_OF_FIRE_2_TEXT | 74 | 97 |  |  |  |
| `0x2BB0B7` | `$EB:B0B7` | BREATH_OF_FIRE_2_TEXT | 239 | 295 |  |  |  |
| `0x2BB142` | `$EB:B142` | BREATH_OF_FIRE_2_TEXT | 100 | 129 |  |  |  |
| `0x2BB1A6` | `$EB:B1A6` | BREATH_OF_FIRE_2_TEXT | 33 | 39 |  |  |  |
| `0x2BB1C7` | `$EB:B1C7` | BREATH_OF_FIRE_2_TEXT | 88 | 110 |  |  |  |
| `0x2BB21F` | `$EB:B21F` | BREATH_OF_FIRE_2_TEXT | 104 | 126 |  |  |  |
| `0x2BB287` | `$EB:B287` | BREATH_OF_FIRE_2_TEXT | 19 | 19 |  |  |  |
| `0x2BB29A` | `$EB:B29A` | BREATH_OF_FIRE_2_TEXT | 46 | 52 |  |  |  |
| `0x2BB2C8` | `$EB:B2C8` | BREATH_OF_FIRE_2_TEXT | 42 | 50 |  |  |  |
| `0x2BB2F2` | `$EB:B2F2` | BREATH_OF_FIRE_2_TEXT | 93 | 110 |  |  |  |
| `0x2BB34F` | `$EB:B34F` | BREATH_OF_FIRE_2_TEXT | 43 | 58 |  |  |  |
| `0x2BB37A` | `$EB:B37A` | BREATH_OF_FIRE_2_TEXT | 80 | 102 |  |  |  |
| `0x2BB3CA` | `$EB:B3CA` | BREATH_OF_FIRE_2_TEXT | 93 | 118 |  |  |  |
| `0x2BB427` | `$EB:B427` | BREATH_OF_FIRE_2_TEXT | 74 | 97 |  |  |  |
| `0x2BB471` | `$EB:B471` | BREATH_OF_FIRE_2_TEXT | 44 | 57 |  |  |  |
| `0x2BB49D` | `$EB:B49D` | BREATH_OF_FIRE_2_TEXT | 12 | 13 |  |  |  |
| `0x2BB4A9` | `$EB:B4A9` | BREATH_OF_FIRE_2_TEXT | 74 | 89 |  |  |  |
| `0x2BB4F3` | `$EB:B4F3` | BREATH_OF_FIRE_2_TEXT | 22 | 24 |  |  |  |
| `0x2BB509` | `$EB:B509` | BREATH_OF_FIRE_2_TEXT | 41 | 55 |  |  |  |
| `0x2BB532` | `$EB:B532` | BREATH_OF_FIRE_2_TEXT | 93 | 114 |  |  |  |
| `0x2BB58F` | `$EB:B58F` | BREATH_OF_FIRE_2_TEXT | 15 | 20 |  |  |  |
| `0x2BB59E` | `$EB:B59E` | BREATH_OF_FIRE_2_TEXT | 68 | 81 |  |  |  |
| `0x2BB5E2` | `$EB:B5E2` | BREATH_OF_FIRE_2_TEXT | 95 | 115 |  |  |  |
| `0x2BB641` | `$EB:B641` | BREATH_OF_FIRE_2_TEXT | 122 | 152 |  |  |  |
| `0x2BB6BB` | `$EB:B6BB` | BREATH_OF_FIRE_2_TEXT | 39 | 55 |  |  |  |
| `0x2BB6E2` | `$EB:B6E2` | BREATH_OF_FIRE_2_TEXT | 61 | 81 |  |  |  |
| `0x2BB71F` | `$EB:B71F` | BREATH_OF_FIRE_2_TEXT | 85 | 107 |  |  |  |
| `0x2BB774` | `$EB:B774` | BREATH_OF_FIRE_2_TEXT | 64 | 78 |  |  |  |
| `0x2BB7B4` | `$EB:B7B4` | BREATH_OF_FIRE_2_TEXT | 85 | 109 |  |  |  |
| `0x2BB809` | `$EB:B809` | BREATH_OF_FIRE_2_TEXT | 140 | 166 |  |  |  |
| `0x2BB895` | `$EB:B895` | BREATH_OF_FIRE_2_TEXT | 81 | 96 |  |  |  |
| `0x2BB8E6` | `$EB:B8E6` | BREATH_OF_FIRE_2_TEXT | 107 | 133 |  |  |  |
| `0x2BB951` | `$EB:B951` | BREATH_OF_FIRE_2_TEXT | 77 | 87 |  |  |  |
| `0x2BB99E` | `$EB:B99E` | BREATH_OF_FIRE_2_TEXT | 25 | 29 |  |  |  |
| `0x2BB9B7` | `$EB:B9B7` | BREATH_OF_FIRE_2_TEXT | 82 | 105 |  |  |  |
| `0x2BBA09` | `$EB:BA09` | BREATH_OF_FIRE_2_TEXT | 98 | 117 |  |  |  |
| `0x2BBA6B` | `$EB:BA6B` | BREATH_OF_FIRE_2_TEXT | 145 | 173 |  |  |  |
| `0x2BBAFC` | `$EB:BAFC` | BREATH_OF_FIRE_2_TEXT | 34 | 39 |  |  |  |
| `0x2BBB1E` | `$EB:BB1E` | BREATH_OF_FIRE_2_TEXT | 27 | 34 |  |  |  |
| `0x2BBB39` | `$EB:BB39` | BREATH_OF_FIRE_2_TEXT | 133 | 171 |  |  |  |
| `0x2BBBBE` | `$EB:BBBE` | BREATH_OF_FIRE_2_TEXT | 126 | 157 |  |  |  |
| `0x2BBC3C` | `$EB:BC3C` | BREATH_OF_FIRE_2_TEXT | 48 | 56 |  |  |  |
| `0x2BBC6C` | `$EB:BC6C` | BREATH_OF_FIRE_2_TEXT | 38 | 49 |  |  |  |
| `0x2BBC92` | `$EB:BC92` | BREATH_OF_FIRE_2_TEXT | 56 | 74 |  |  |  |
| `0x2BBCCA` | `$EB:BCCA` | BREATH_OF_FIRE_2_TEXT | 82 | 110 |  |  |  |
| `0x2BBD1C` | `$EB:BD1C` | BREATH_OF_FIRE_2_TEXT | 60 | 72 |  |  |  |
| `0x2BBD58` | `$EB:BD58` | BREATH_OF_FIRE_2_TEXT | 141 | 166 |  |  |  |
| `0x2BBDE5` | `$EB:BDE5` | BREATH_OF_FIRE_2_TEXT | 59 | 75 |  |  |  |
| `0x2BBE20` | `$EB:BE20` | BREATH_OF_FIRE_2_TEXT | 135 | 159 |  |  |  |
| `0x2BBEA7` | `$EB:BEA7` | BREATH_OF_FIRE_2_TEXT | 68 | 83 |  |  |  |
| `0x2BBEEB` | `$EB:BEEB` | BREATH_OF_FIRE_2_TEXT | 80 | 93 |  |  |  |
| `0x2BBF3B` | `$EB:BF3B` | BREATH_OF_FIRE_2_TEXT | 83 | 96 |  |  |  |
| `0x2BBF8E` | `$EB:BF8E` | BREATH_OF_FIRE_2_TEXT | 95 | 116 |  |  |  |
| `0x2BBFED` | `$EB:BFED` | BREATH_OF_FIRE_2_TEXT | 39 | 43 |  |  |  |
| `0x2BC014` | `$EB:C014` | BREATH_OF_FIRE_2_TEXT | 70 | 89 |  |  |  |
| `0x2BC05A` | `$EB:C05A` | BREATH_OF_FIRE_2_TEXT | 23 | 25 |  |  |  |
| `0x2BC071` | `$EB:C071` | BREATH_OF_FIRE_2_TEXT | 160 | 200 |  |  |  |
| `0x2BC111` | `$EB:C111` | BREATH_OF_FIRE_2_TEXT | 150 | 192 |  |  |  |
| `0x2BC1A7` | `$EB:C1A7` | BREATH_OF_FIRE_2_TEXT | 124 | 153 |  |  |  |
| `0x2BC223` | `$EB:C223` | BREATH_OF_FIRE_2_TEXT | 109 | 142 |  |  |  |
| `0x2BC290` | `$EB:C290` | BREATH_OF_FIRE_2_TEXT | 100 | 125 |  |  |  |
| `0x2BC2F4` | `$EB:C2F4` | BREATH_OF_FIRE_2_TEXT | 147 | 183 |  |  |  |
| `0x2BC387` | `$EB:C387` | BREATH_OF_FIRE_2_TEXT | 16 | 20 |  |  |  |
| `0x2BC397` | `$EB:C397` | BREATH_OF_FIRE_2_TEXT | 18 | 27 |  |  |  |
| `0x2BC3A9` | `$EB:C3A9` | BREATH_OF_FIRE_2_TEXT | 34 | 43 |  |  |  |
| `0x2BC3CB` | `$EB:C3CB` | BREATH_OF_FIRE_2_TEXT | 27 | 30 |  |  |  |
| `0x2BC3E6` | `$EB:C3E6` | BREATH_OF_FIRE_2_TEXT | 151 | 185 |  |  |  |
| `0x2BC47D` | `$EB:C47D` | BREATH_OF_FIRE_2_TEXT | 128 | 161 |  |  |  |
| `0x2BC4FD` | `$EB:C4FD` | BREATH_OF_FIRE_2_TEXT | 97 | 131 |  |  |  |
| `0x2BC55E` | `$EB:C55E` | BREATH_OF_FIRE_2_TEXT | 115 | 161 |  |  |  |
| `0x2BC5D1` | `$EB:C5D1` | BREATH_OF_FIRE_2_TEXT | 49 | 60 |  |  |  |
| `0x2BC602` | `$EB:C602` | BREATH_OF_FIRE_2_TEXT | 15 | 16 |  |  |  |
| `0x2BC611` | `$EB:C611` | BREATH_OF_FIRE_2_TEXT | 13 | 15 |  |  |  |
| `0x2BC61E` | `$EB:C61E` | BREATH_OF_FIRE_2_TEXT | 45 | 54 |  |  |  |
| `0x2BC64B` | `$EB:C64B` | BREATH_OF_FIRE_2_TEXT | 32 | 41 |  |  |  |
| `0x2BC66B` | `$EB:C66B` | BREATH_OF_FIRE_2_TEXT | 13 | 13 |  |  |  |
| `0x2BC678` | `$EB:C678` | BREATH_OF_FIRE_2_TEXT | 24 | 25 |  |  |  |
| `0x2BC690` | `$EB:C690` | BREATH_OF_FIRE_2_TEXT | 124 | 157 |  |  |  |
| `0x2BC70C` | `$EB:C70C` | BREATH_OF_FIRE_2_TEXT | 53 | 65 |  |  |  |
| `0x2BC741` | `$EB:C741` | BREATH_OF_FIRE_2_TEXT | 44 | 51 |  |  |  |
| `0x2BC76D` | `$EB:C76D` | BREATH_OF_FIRE_2_TEXT | 209 | 276 |  |  |  |
| `0x2BC83E` | `$EB:C83E` | BREATH_OF_FIRE_2_TEXT | 108 | 143 |  |  |  |
| `0x2BC8AA` | `$EB:C8AA` | BREATH_OF_FIRE_2_TEXT | 129 | 170 |  |  |  |
| `0x2BC92B` | `$EB:C92B` | BREATH_OF_FIRE_2_TEXT | 187 | 234 |  |  |  |
| `0x2BC9E6` | `$EB:C9E6` | BREATH_OF_FIRE_2_TEXT | 259 | 330 |  |  |  |
| `0x2BCAE9` | `$EB:CAE9` | BREATH_OF_FIRE_2_TEXT | 104 | 126 |  |  |  |
| `0x2BCB51` | `$EB:CB51` | BREATH_OF_FIRE_2_TEXT | 125 | 161 |  |  |  |
| `0x2BCBCE` | `$EB:CBCE` | BREATH_OF_FIRE_2_TEXT | 126 | 166 |  |  |  |
| `0x2BCC4C` | `$EB:CC4C` | BREATH_OF_FIRE_2_TEXT | 93 | 118 |  |  |  |
| `0x2BCCA9` | `$EB:CCA9` | BREATH_OF_FIRE_2_TEXT | 55 | 64 |  |  |  |
| `0x2BCCE0` | `$EB:CCE0` | BREATH_OF_FIRE_2_TEXT | 39 | 45 |  |  |  |
| `0x2BCD07` | `$EB:CD07` | BREATH_OF_FIRE_2_TEXT | 17 | 24 |  |  |  |
| `0x2BCD18` | `$EB:CD18` | BREATH_OF_FIRE_2_TEXT | 59 | 83 |  |  |  |
| `0x2BCD53` | `$EB:CD53` | BREATH_OF_FIRE_2_TEXT | 123 | 162 |  |  |  |
| `0x2BCDCE` | `$EB:CDCE` | BREATH_OF_FIRE_2_TEXT | 10 | 10 |  |  |  |
| `0x2BCDD8` | `$EB:CDD8` | BREATH_OF_FIRE_2_TEXT | 15 | 17 |  |  |  |
| `0x2BCDE7` | `$EB:CDE7` | BREATH_OF_FIRE_2_TEXT | 36 | 41 |  |  |  |
| `0x2BCE0B` | `$EB:CE0B` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2BCE17` | `$EB:CE17` | BREATH_OF_FIRE_2_TEXT | 57 | 71 |  |  |  |
| `0x2BCE50` | `$EB:CE50` | BREATH_OF_FIRE_2_TEXT | 38 | 55 |  |  |  |
| `0x2BCE76` | `$EB:CE76` | BREATH_OF_FIRE_2_TEXT | 59 | 76 |  |  |  |
| `0x2BCEB1` | `$EB:CEB1` | BREATH_OF_FIRE_2_TEXT | 33 | 36 |  |  |  |
| `0x2BCED2` | `$EB:CED2` | BREATH_OF_FIRE_2_TEXT | 36 | 40 |  |  |  |
| `0x2BCEF6` | `$EB:CEF6` | BREATH_OF_FIRE_2_TEXT | 55 | 68 |  |  |  |
| `0x2BCF6C` | `$EB:CF6C` | BREATH_OF_FIRE_2_TEXT | 37 | 44 |  |  |  |
| `0x2BCF91` | `$EB:CF91` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2BCFA4` | `$EB:CFA4` | BREATH_OF_FIRE_2_TEXT | 40 | 47 |  |  |  |
| `0x2BCFCC` | `$EB:CFCC` | BREATH_OF_FIRE_2_TEXT | 58 | 77 |  |  |  |
| `0x2BD006` | `$EB:D006` | BREATH_OF_FIRE_2_TEXT | 32 | 37 |  |  |  |
| `0x2BD026` | `$EB:D026` | BREATH_OF_FIRE_2_TEXT | 109 | 123 |  |  |  |
| `0x2BD093` | `$EB:D093` | BREATH_OF_FIRE_2_TEXT | 100 | 129 |  |  |  |
| `0x2BD0F7` | `$EB:D0F7` | BREATH_OF_FIRE_2_TEXT | 33 | 40 |  |  |  |
| `0x2BD118` | `$EB:D118` | BREATH_OF_FIRE_2_TEXT | 47 | 56 |  |  |  |
| `0x2BD147` | `$EB:D147` | BREATH_OF_FIRE_2_TEXT | 77 | 92 |  |  |  |
| `0x2BD194` | `$EB:D194` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2BD1A7` | `$EB:D1A7` | BREATH_OF_FIRE_2_TEXT | 52 | 63 |  |  |  |
| `0x2BD1DB` | `$EB:D1DB` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2BD1F0` | `$EB:D1F0` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2BD201` | `$EB:D201` | BREATH_OF_FIRE_2_TEXT | 76 | 96 |  |  |  |
| `0x2BD24D` | `$EB:D24D` | BREATH_OF_FIRE_2_TEXT | 19 | 24 |  |  |  |
| `0x2BD260` | `$EB:D260` | BREATH_OF_FIRE_2_TEXT | 21 | 23 |  |  |  |
| `0x2BD275` | `$EB:D275` | BREATH_OF_FIRE_2_TEXT | 20 | 26 |  |  |  |
| `0x2BD289` | `$EB:D289` | BREATH_OF_FIRE_2_TEXT | 67 | 80 |  |  |  |
| `0x2BD2CC` | `$EB:D2CC` | BREATH_OF_FIRE_2_TEXT | 143 | 183 |  |  |  |
| `0x2BD35B` | `$EB:D35B` | BREATH_OF_FIRE_2_TEXT | 149 | 196 |  |  |  |
| `0x2BD3F0` | `$EB:D3F0` | BREATH_OF_FIRE_2_TEXT | 53 | 72 |  |  |  |
| `0x2BD425` | `$EB:D425` | BREATH_OF_FIRE_2_TEXT | 166 | 214 |  |  |  |
| `0x2BD4CB` | `$EB:D4CB` | BREATH_OF_FIRE_2_TEXT | 112 | 146 |  |  |  |
| `0x2BD53B` | `$EB:D53B` | BREATH_OF_FIRE_2_TEXT | 78 | 93 |  |  |  |
| `0x2BD589` | `$EB:D589` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2BD595` | `$EB:D595` | BREATH_OF_FIRE_2_TEXT | 23 | 25 |  |  |  |
| `0x2BD5AC` | `$EB:D5AC` | BREATH_OF_FIRE_2_TEXT | 63 | 77 |  |  |  |
| `0x2BD5EB` | `$EB:D5EB` | BREATH_OF_FIRE_2_TEXT | 49 | 60 |  |  |  |
| `0x2BD61C` | `$EB:D61C` | BREATH_OF_FIRE_2_TEXT | 55 | 64 |  |  |  |
| `0x2BD653` | `$EB:D653` | BREATH_OF_FIRE_2_TEXT | 135 | 161 |  |  |  |
| `0x2BD6DA` | `$EB:D6DA` | BREATH_OF_FIRE_2_TEXT | 46 | 55 |  |  |  |
| `0x2BD708` | `$EB:D708` | BREATH_OF_FIRE_2_TEXT | 31 | 42 |  |  |  |
| `0x2BD727` | `$EB:D727` | BREATH_OF_FIRE_2_TEXT | 43 | 58 |  |  |  |
| `0x2BD752` | `$EB:D752` | BREATH_OF_FIRE_2_TEXT | 86 | 108 |  |  |  |
| `0x2BD7A8` | `$EB:D7A8` | BREATH_OF_FIRE_2_TEXT | 15 | 15 |  |  |  |
| `0x2BD7B7` | `$EB:D7B7` | BREATH_OF_FIRE_2_TEXT | 45 | 56 |  |  |  |
| `0x2BD7E4` | `$EB:D7E4` | BREATH_OF_FIRE_2_TEXT | 117 | 154 |  |  |  |
| `0x2BD859` | `$EB:D859` | BREATH_OF_FIRE_2_TEXT | 131 | 190 |  |  |  |
| `0x2BD8DC` | `$EB:D8DC` | BREATH_OF_FIRE_2_TEXT | 58 | 73 |  |  |  |
| `0x2BD916` | `$EB:D916` | BREATH_OF_FIRE_2_TEXT | 29 | 37 |  |  |  |
| `0x2BD933` | `$EB:D933` | BREATH_OF_FIRE_2_TEXT | 17 | 19 |  |  |  |
| `0x2BD944` | `$EB:D944` | BREATH_OF_FIRE_2_TEXT | 49 | 63 |  |  |  |
| `0x2BD975` | `$EB:D975` | BREATH_OF_FIRE_2_TEXT | 71 | 95 |  |  |  |
| `0x2BD9BC` | `$EB:D9BC` | BREATH_OF_FIRE_2_TEXT | 20 | 22 |  |  |  |
| `0x2BD9D0` | `$EB:D9D0` | BREATH_OF_FIRE_2_TEXT | 68 | 84 |  |  |  |
| `0x2BDA14` | `$EB:DA14` | BREATH_OF_FIRE_2_TEXT | 61 | 72 |  |  |  |
| `0x2BDA51` | `$EB:DA51` | BREATH_OF_FIRE_2_TEXT | 137 | 163 |  |  |  |
| `0x2BDADA` | `$EB:DADA` | BREATH_OF_FIRE_2_TEXT | 86 | 116 |  |  |  |
| `0x2BDB30` | `$EB:DB30` | BREATH_OF_FIRE_2_TEXT | 18 | 29 |  |  |  |
| `0x2BDB42` | `$EB:DB42` | BREATH_OF_FIRE_2_TEXT | 134 | 160 |  |  |  |
| `0x2BDBC8` | `$EB:DBC8` | BREATH_OF_FIRE_2_TEXT | 91 | 110 |  |  |  |
| `0x2BDC23` | `$EB:DC23` | BREATH_OF_FIRE_2_TEXT | 29 | 35 |  |  |  |
| `0x2BDC40` | `$EB:DC40` | BREATH_OF_FIRE_2_TEXT | 81 | 101 |  |  |  |
| `0x2BDC91` | `$EB:DC91` | BREATH_OF_FIRE_2_TEXT | 97 | 116 |  |  |  |
| `0x2BDCF2` | `$EB:DCF2` | BREATH_OF_FIRE_2_TEXT | 31 | 41 |  |  |  |
| `0x2BDD11` | `$EB:DD11` | BREATH_OF_FIRE_2_TEXT | 8 | 9 |  |  |  |
| `0x2BDD19` | `$EB:DD19` | BREATH_OF_FIRE_2_TEXT | 69 | 82 |  |  |  |
| `0x2BDD5E` | `$EB:DD5E` | BREATH_OF_FIRE_2_TEXT | 24 | 28 |  |  |  |
| `0x2BDD76` | `$EB:DD76` | BREATH_OF_FIRE_2_TEXT | 8 | 8 |  |  |  |
| `0x2BDD7E` | `$EB:DD7E` | BREATH_OF_FIRE_2_TEXT | 13 | 19 |  |  |  |
| `0x2BDD8B` | `$EB:DD8B` | BREATH_OF_FIRE_2_TEXT | 15 | 22 |  |  |  |
| `0x2BDD9A` | `$EB:DD9A` | BREATH_OF_FIRE_2_TEXT | 21 | 23 |  |  |  |
| `0x2BDDAF` | `$EB:DDAF` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2BDDBF` | `$EB:DDBF` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2BDDD1` | `$EB:DDD1` | BREATH_OF_FIRE_2_TEXT | 9 | 10 |  |  |  |
| `0x2BDDDA` | `$EB:DDDA` | BREATH_OF_FIRE_2_TEXT | 16 | 16 |  |  |  |
| `0x2BDDEA` | `$EB:DDEA` | BREATH_OF_FIRE_2_TEXT | 16 | 16 |  |  |  |
| `0x2BDDFA` | `$EB:DDFA` | BREATH_OF_FIRE_2_TEXT | 15 | 18 |  |  |  |
| `0x2BDE09` | `$EB:DE09` | BREATH_OF_FIRE_2_TEXT | 19 | 22 |  |  |  |
| `0x2BDE1C` | `$EB:DE1C` | BREATH_OF_FIRE_2_TEXT | 38 | 46 |  |  |  |
| `0x2BDE42` | `$EB:DE42` | BREATH_OF_FIRE_2_TEXT | 81 | 99 |  |  |  |
| `0x2BDE93` | `$EB:DE93` | BREATH_OF_FIRE_2_TEXT | 65 | 77 |  |  |  |
| `0x2BDED4` | `$EB:DED4` | BREATH_OF_FIRE_2_TEXT | 27 | 34 |  |  |  |
| `0x2BDEEF` | `$EB:DEEF` | BREATH_OF_FIRE_2_TEXT | 45 | 60 |  |  |  |
| `0x2BDF1C` | `$EB:DF1C` | BREATH_OF_FIRE_2_TEXT | 55 | 74 |  |  |  |
| `0x2BDF53` | `$EB:DF53` | BREATH_OF_FIRE_2_TEXT | 134 | 177 |  |  |  |
| `0x2BDFD9` | `$EB:DFD9` | BREATH_OF_FIRE_2_TEXT | 119 | 152 |  |  |  |
| `0x2BE050` | `$EB:E050` | BREATH_OF_FIRE_2_TEXT | 79 | 97 |  |  |  |
| `0x2BE09F` | `$EB:E09F` | BREATH_OF_FIRE_2_TEXT | 20 | 31 |  |  |  |
| `0x2BE0B3` | `$EB:E0B3` | BREATH_OF_FIRE_2_TEXT | 54 | 60 |  |  |  |
| `0x2BE0E9` | `$EB:E0E9` | BREATH_OF_FIRE_2_TEXT | 46 | 67 |  |  |  |
| `0x2BE117` | `$EB:E117` | BREATH_OF_FIRE_2_TEXT | 64 | 85 |  |  |  |
| `0x2BE157` | `$EB:E157` | BREATH_OF_FIRE_2_TEXT | 30 | 43 |  |  |  |
| `0x2BE175` | `$EB:E175` | BREATH_OF_FIRE_2_TEXT | 57 | 82 |  |  |  |
| `0x2BE1AE` | `$EB:E1AE` | BREATH_OF_FIRE_2_TEXT | 40 | 52 |  |  |  |
| `0x2BE1D6` | `$EB:E1D6` | BREATH_OF_FIRE_2_TEXT | 71 | 98 |  |  |  |
| `0x2BE21D` | `$EB:E21D` | BREATH_OF_FIRE_2_TEXT | 133 | 172 |  |  |  |
| `0x2BE2A2` | `$EB:E2A2` | BREATH_OF_FIRE_2_TEXT | 50 | 60 |  |  |  |
| `0x2BE2D4` | `$EB:E2D4` | BREATH_OF_FIRE_2_TEXT | 29 | 35 |  |  |  |
| `0x2BE2F1` | `$EB:E2F1` | BREATH_OF_FIRE_2_TEXT | 43 | 49 |  |  |  |
| `0x2BE31C` | `$EB:E31C` | BREATH_OF_FIRE_2_TEXT | 116 | 143 |  |  |  |
| `0x2BE390` | `$EB:E390` | BREATH_OF_FIRE_2_TEXT | 98 | 131 |  |  |  |
| `0x2BE3F2` | `$EB:E3F2` | BREATH_OF_FIRE_2_TEXT | 34 | 46 |  |  |  |
| `0x2BE414` | `$EB:E414` | BREATH_OF_FIRE_2_TEXT | 44 | 62 |  |  |  |
| `0x2BE440` | `$EB:E440` | BREATH_OF_FIRE_2_TEXT | 26 | 30 |  |  |  |
| `0x2BE45A` | `$EB:E45A` | BREATH_OF_FIRE_2_TEXT | 57 | 74 |  |  |  |
| `0x2BE493` | `$EB:E493` | BREATH_OF_FIRE_2_TEXT | 37 | 54 |  |  |  |
| `0x2BE4B8` | `$EB:E4B8` | BREATH_OF_FIRE_2_TEXT | 37 | 43 |  |  |  |
| `0x2BE4DD` | `$EB:E4DD` | BREATH_OF_FIRE_2_TEXT | 41 | 50 |  |  |  |
| `0x2BE506` | `$EB:E506` | BREATH_OF_FIRE_2_TEXT | 23 | 30 |  |  |  |
| `0x2BE51D` | `$EB:E51D` | BREATH_OF_FIRE_2_TEXT | 44 | 60 |  |  |  |
| `0x2BE549` | `$EB:E549` | BREATH_OF_FIRE_2_TEXT | 126 | 172 |  |  |  |
| `0x2BE5C7` | `$EB:E5C7` | BREATH_OF_FIRE_2_TEXT | 47 | 65 |  |  |  |
| `0x2BE5F6` | `$EB:E5F6` | BREATH_OF_FIRE_2_TEXT | 39 | 50 |  |  |  |
| `0x2BE61D` | `$EB:E61D` | BREATH_OF_FIRE_2_TEXT | 45 | 57 |  |  |  |
| `0x2BE64A` | `$EB:E64A` | BREATH_OF_FIRE_2_TEXT | 53 | 68 |  |  |  |
| `0x2BE67F` | `$EB:E67F` | BREATH_OF_FIRE_2_TEXT | 72 | 101 |  |  |  |
| `0x2BE6C7` | `$EB:E6C7` | BREATH_OF_FIRE_2_TEXT | 51 | 56 |  |  |  |
| `0x2BE6FA` | `$EB:E6FA` | BREATH_OF_FIRE_2_TEXT | 34 | 44 |  |  |  |
| `0x2BE71C` | `$EB:E71C` | BREATH_OF_FIRE_2_TEXT | 137 | 194 |  |  |  |
| `0x2BE7A5` | `$EB:E7A5` | BREATH_OF_FIRE_2_TEXT | 38 | 54 |  |  |  |
| `0x2BE7CB` | `$EB:E7CB` | BREATH_OF_FIRE_2_TEXT | 64 | 77 |  |  |  |
| `0x2BE80B` | `$EB:E80B` | BREATH_OF_FIRE_2_TEXT | 106 | 139 |  |  |  |
| `0x2BE875` | `$EB:E875` | BREATH_OF_FIRE_2_TEXT | 118 | 158 |  |  |  |
| `0x2BE8EB` | `$EB:E8EB` | BREATH_OF_FIRE_2_TEXT | 36 | 43 |  |  |  |
| `0x2BE90F` | `$EB:E90F` | BREATH_OF_FIRE_2_TEXT | 17 | 21 |  |  |  |
| `0x2BE920` | `$EB:E920` | BREATH_OF_FIRE_2_TEXT | 100 | 131 |  |  |  |
| `0x2BE984` | `$EB:E984` | BREATH_OF_FIRE_2_TEXT | 65 | 83 |  |  |  |
| `0x2BE9C5` | `$EB:E9C5` | BREATH_OF_FIRE_2_TEXT | 98 | 123 |  |  |  |
| `0x2BEA27` | `$EB:EA27` | BREATH_OF_FIRE_2_TEXT | 143 | 199 |  |  |  |
| `0x2BEAB6` | `$EB:EAB6` | BREATH_OF_FIRE_2_TEXT | 26 | 34 |  |  |  |
| `0x2BEAD0` | `$EB:EAD0` | BREATH_OF_FIRE_2_TEXT | 36 | 44 |  |  |  |
| `0x2BEAF4` | `$EB:EAF4` | BREATH_OF_FIRE_2_TEXT | 63 | 85 |  |  |  |
| `0x2BEB33` | `$EB:EB33` | BREATH_OF_FIRE_2_TEXT | 50 | 69 |  |  |  |
| `0x2BEB65` | `$EB:EB65` | BREATH_OF_FIRE_2_TEXT | 20 | 35 |  |  |  |
| `0x2BEB79` | `$EB:EB79` | BREATH_OF_FIRE_2_TEXT | 70 | 88 |  |  |  |
| `0x2BEBBF` | `$EB:EBBF` | BREATH_OF_FIRE_2_TEXT | 81 | 112 |  |  |  |
| `0x2BEC10` | `$EB:EC10` | BREATH_OF_FIRE_2_TEXT | 54 | 66 |  |  |  |
| `0x2BEC46` | `$EB:EC46` | BREATH_OF_FIRE_2_TEXT | 52 | 67 |  |  |  |
| `0x2BEC7A` | `$EB:EC7A` | BREATH_OF_FIRE_2_TEXT | 71 | 91 |  |  |  |
| `0x2BECC1` | `$EB:ECC1` | BREATH_OF_FIRE_2_TEXT | 116 | 159 |  |  |  |
| `0x2BED35` | `$EB:ED35` | BREATH_OF_FIRE_2_TEXT | 61 | 77 |  |  |  |
| `0x2BED72` | `$EB:ED72` | BREATH_OF_FIRE_2_TEXT | 91 | 124 |  |  |  |
| `0x2BEDCD` | `$EB:EDCD` | BREATH_OF_FIRE_2_TEXT | 33 | 44 |  |  |  |
| `0x2BEDEE` | `$EB:EDEE` | BREATH_OF_FIRE_2_TEXT | 120 | 155 |  |  |  |
| `0x2BEE66` | `$EB:EE66` | BREATH_OF_FIRE_2_TEXT | 70 | 93 |  |  |  |
| `0x2BEEAC` | `$EB:EEAC` | BREATH_OF_FIRE_2_TEXT | 103 | 125 |  |  |  |
| `0x2BEF13` | `$EB:EF13` | BREATH_OF_FIRE_2_TEXT | 66 | 76 |  |  |  |
| `0x2BEF55` | `$EB:EF55` | BREATH_OF_FIRE_2_TEXT | 107 | 139 |  |  |  |
| `0x2BEFC0` | `$EB:EFC0` | BREATH_OF_FIRE_2_TEXT | 58 | 77 |  |  |  |
| `0x2BEFFA` | `$EB:EFFA` | BREATH_OF_FIRE_2_TEXT | 67 | 91 |  |  |  |
| `0x2BF03D` | `$EB:F03D` | BREATH_OF_FIRE_2_TEXT | 125 | 164 |  |  |  |
| `0x2BF0BA` | `$EB:F0BA` | BREATH_OF_FIRE_2_TEXT | 123 | 166 |  |  |  |
| `0x2BF135` | `$EB:F135` | BREATH_OF_FIRE_2_TEXT | 55 | 64 |  |  |  |
| `0x2BF16C` | `$EB:F16C` | BREATH_OF_FIRE_2_TEXT | 26 | 30 |  |  |  |
| `0x2BF186` | `$EB:F186` | BREATH_OF_FIRE_2_TEXT | 68 | 76 |  |  |  |
| `0x2BF1CA` | `$EB:F1CA` | BREATH_OF_FIRE_2_TEXT | 149 | 178 |  |  |  |
| `0x2BF25F` | `$EB:F25F` | BREATH_OF_FIRE_2_TEXT | 59 | 71 |  |  |  |
| `0x2BF29A` | `$EB:F29A` | BREATH_OF_FIRE_2_TEXT | 100 | 136 |  |  |  |
| `0x2BF2FE` | `$EB:F2FE` | BREATH_OF_FIRE_2_TEXT | 27 | 33 |  |  |  |
| `0x2BF319` | `$EB:F319` | BREATH_OF_FIRE_2_TEXT | 22 | 26 |  |  |  |
| `0x2BF32F` | `$EB:F32F` | BREATH_OF_FIRE_2_TEXT | 100 | 130 |  |  |  |
| `0x2BF393` | `$EB:F393` | BREATH_OF_FIRE_2_TEXT | 74 | 86 |  |  |  |
| `0x2BF3DD` | `$EB:F3DD` | BREATH_OF_FIRE_2_TEXT | 85 | 111 |  |  |  |
| `0x2BF432` | `$EB:F432` | BREATH_OF_FIRE_2_TEXT | 46 | 56 |  |  |  |
| `0x2BF460` | `$EB:F460` | BREATH_OF_FIRE_2_TEXT | 50 | 64 |  |  |  |
| `0x2BF492` | `$EB:F492` | BREATH_OF_FIRE_2_TEXT | 53 | 85 |  |  |  |
| `0x2BF4C7` | `$EB:F4C7` | BREATH_OF_FIRE_2_TEXT | 25 | 36 |  |  |  |
| `0x2BF4E0` | `$EB:F4E0` | BREATH_OF_FIRE_2_TEXT | 38 | 48 |  |  |  |
| `0x2BF506` | `$EB:F506` | BREATH_OF_FIRE_2_TEXT | 158 | 214 |  |  |  |
| `0x2BF5A4` | `$EB:F5A4` | BREATH_OF_FIRE_2_TEXT | 52 | 65 |  |  |  |
| `0x2BF5D8` | `$EB:F5D8` | BREATH_OF_FIRE_2_TEXT | 34 | 37 |  |  |  |
| `0x2BF5FA` | `$EB:F5FA` | BREATH_OF_FIRE_2_TEXT | 58 | 70 |  |  |  |
| `0x2BF634` | `$EB:F634` | BREATH_OF_FIRE_2_TEXT | 150 | 190 |  |  |  |
| `0x2BF6CA` | `$EB:F6CA` | BREATH_OF_FIRE_2_TEXT | 41 | 42 |  |  |  |
| `0x2BF6F3` | `$EB:F6F3` | BREATH_OF_FIRE_2_TEXT | 35 | 43 |  |  |  |
| `0x2BF716` | `$EB:F716` | BREATH_OF_FIRE_2_TEXT | 30 | 37 |  |  |  |
| `0x2BF734` | `$EB:F734` | BREATH_OF_FIRE_2_TEXT | 16 | 18 |  |  |  |
| `0x2BF744` | `$EB:F744` | BREATH_OF_FIRE_2_TEXT | 46 | 57 |  |  |  |
| `0x2BF772` | `$EB:F772` | BREATH_OF_FIRE_2_TEXT | 105 | 123 |  |  |  |
| `0x2BF7DB` | `$EB:F7DB` | BREATH_OF_FIRE_2_TEXT | 37 | 42 |  |  |  |
| `0x2BF800` | `$EB:F800` | BREATH_OF_FIRE_2_TEXT | 42 | 53 |  |  |  |
| `0x2BF82A` | `$EB:F82A` | BREATH_OF_FIRE_2_TEXT | 49 | 62 |  |  |  |
| `0x2BF85B` | `$EB:F85B` | BREATH_OF_FIRE_2_TEXT | 50 | 56 |  |  |  |
| `0x2BF88D` | `$EB:F88D` | BREATH_OF_FIRE_2_TEXT | 53 | 56 |  |  |  |
| `0x2BF8C2` | `$EB:F8C2` | BREATH_OF_FIRE_2_TEXT | 38 | 41 |  |  |  |
| `0x2BF8E8` | `$EB:F8E8` | BREATH_OF_FIRE_2_TEXT | 42 | 44 |  |  |  |
| `0x2BF912` | `$EB:F912` | BREATH_OF_FIRE_2_TEXT | 49 | 56 |  |  |  |
| `0x2BF943` | `$EB:F943` | BREATH_OF_FIRE_2_TEXT | 49 | 56 |  |  |  |
| `0x2BF974` | `$EB:F974` | BREATH_OF_FIRE_2_TEXT | 42 | 47 |  |  |  |
| `0x2BF99E` | `$EB:F99E` | BREATH_OF_FIRE_2_TEXT | 44 | 46 |  |  |  |
| `0x2BF9CA` | `$EB:F9CA` | BREATH_OF_FIRE_2_TEXT | 51 | 55 |  |  |  |
| `0x2BF9FD` | `$EB:F9FD` | BREATH_OF_FIRE_2_TEXT | 150 | 166 |  |  |  |
| `0x2BFA93` | `$EB:FA93` | BREATH_OF_FIRE_2_TEXT | 141 | 161 |  |  |  |
| `0x2BFB20` | `$EB:FB20` | BREATH_OF_FIRE_2_TEXT | 126 | 136 |  |  |  |
| `0x2BFB9E` | `$EB:FB9E` | BREATH_OF_FIRE_2_TEXT | 151 | 167 |  |  |  |
| `0x2BFC23` | `$EB:FC23` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2BFC35` | `$EB:FC35` | BREATH_OF_FIRE_2_TEXT | 18 | 18 |  |  |  |
| `0x2BFC47` | `$EB:FC47` | BREATH_OF_FIRE_2_TEXT | 25 | 33 |  |  |  |
| `0x2BFC60` | `$EB:FC60` | BREATH_OF_FIRE_2_TEXT | 125 | 167 |  |  |  |
| `0x2BFCDD` | `$EB:FCDD` | BREATH_OF_FIRE_2_TEXT | 88 | 113 |  |  |  |
| `0x2BFD35` | `$EB:FD35` | BREATH_OF_FIRE_2_TEXT | 24 | 31 |  |  |  |
| `0x2BFD4D` | `$EB:FD4D` | BREATH_OF_FIRE_2_TEXT | 77 | 80 |  |  |  |
| `0x2BFD9A` | `$EB:FD9A` | BREATH_OF_FIRE_2_TEXT | 120 | 135 |  |  |  |
| `0x2BFE12` | `$EB:FE12` | BREATH_OF_FIRE_2_TEXT | 104 | 112 |  |  |  |
| `0x2BFE7A` | `$EB:FE7A` | BREATH_OF_FIRE_2_TEXT | 219 | 250 |  |  |  |
| `0x2BFF55` | `$EB:FF55` | BREATH_OF_FIRE_2_TEXT | 132 | 151 |  |  |  |
| `0x2C0000` | `$EC:0000` | BREATH_OF_FIRE_2_TEXT | 151 | 175 |  |  |  |
| `0x2C0097` | `$EC:0097` | BREATH_OF_FIRE_2_TEXT | 30 | 38 |  |  |  |
| `0x2C00B5` | `$EC:00B5` | BREATH_OF_FIRE_2_TEXT | 45 | 57 |  |  |  |
| `0x2C00E2` | `$EC:00E2` | BREATH_OF_FIRE_2_TEXT | 127 | 165 |  |  |  |
| `0x2C0161` | `$EC:0161` | BREATH_OF_FIRE_2_TEXT | 59 | 76 |  |  |  |
| `0x2C019C` | `$EC:019C` | BREATH_OF_FIRE_2_TEXT | 44 | 57 |  |  |  |
| `0x2C01C8` | `$EC:01C8` | BREATH_OF_FIRE_2_TEXT | 61 | 70 |  |  |  |
| `0x2C0205` | `$EC:0205` | BREATH_OF_FIRE_2_TEXT | 161 | 222 |  |  |  |
| `0x2C02A6` | `$EC:02A6` | BREATH_OF_FIRE_2_TEXT | 38 | 43 |  |  |  |
| `0x2C02CC` | `$EC:02CC` | BREATH_OF_FIRE_2_TEXT | 8 | 9 |  |  |  |
| `0x2C02D4` | `$EC:02D4` | BREATH_OF_FIRE_2_TEXT | 76 | 95 |  |  |  |
| `0x2C0320` | `$EC:0320` | BREATH_OF_FIRE_2_TEXT | 45 | 60 |  |  |  |
| `0x2C034D` | `$EC:034D` | BREATH_OF_FIRE_2_TEXT | 50 | 56 |  |  |  |
| `0x2C037F` | `$EC:037F` | BREATH_OF_FIRE_2_TEXT | 107 | 131 |  |  |  |
| `0x2C03EA` | `$EC:03EA` | BREATH_OF_FIRE_2_TEXT | 215 | 271 |  |  |  |
| `0x2C04C1` | `$EC:04C1` | BREATH_OF_FIRE_2_TEXT | 223 | 294 |  |  |  |
| `0x2C05A0` | `$EC:05A0` | BREATH_OF_FIRE_2_TEXT | 186 | 228 |  |  |  |
| `0x2C065A` | `$EC:065A` | BREATH_OF_FIRE_2_TEXT | 193 | 249 |  |  |  |
| `0x2C071B` | `$EC:071B` | BREATH_OF_FIRE_2_TEXT | 242 | 321 |  |  |  |
| `0x2C080D` | `$EC:080D` | BREATH_OF_FIRE_2_TEXT | 167 | 210 |  |  |  |
| `0x2C08B4` | `$EC:08B4` | BREATH_OF_FIRE_2_TEXT | 269 | 356 |  |  |  |
| `0x2C09C1` | `$EC:09C1` | BREATH_OF_FIRE_2_TEXT | 161 | 205 |  |  |  |
| `0x2C0A62` | `$EC:0A62` | BREATH_OF_FIRE_2_TEXT | 170 | 229 |  |  |  |
| `0x2C0B0C` | `$EC:0B0C` | BREATH_OF_FIRE_2_TEXT | 164 | 221 |  |  |  |
| `0x2C0BB0` | `$EC:0BB0` | BREATH_OF_FIRE_2_TEXT | 119 | 151 |  |  |  |
| `0x2C0C27` | `$EC:0C27` | BREATH_OF_FIRE_2_TEXT | 143 | 175 |  |  |  |
| `0x2C0CB6` | `$EC:0CB6` | BREATH_OF_FIRE_2_TEXT | 117 | 140 |  |  |  |
| `0x2C0D2B` | `$EC:0D2B` | BREATH_OF_FIRE_2_TEXT | 55 | 68 |  |  |  |
| `0x2C0D62` | `$EC:0D62` | BREATH_OF_FIRE_2_TEXT | 228 | 300 |  |  |  |
| `0x2C0E46` | `$EC:0E46` | BREATH_OF_FIRE_2_TEXT | 143 | 176 |  |  |  |
| `0x2C0ED5` | `$EC:0ED5` | BREATH_OF_FIRE_2_TEXT | 126 | 164 |  |  |  |
| `0x2C0F53` | `$EC:0F53` | BREATH_OF_FIRE_2_TEXT | 89 | 107 |  |  |  |
| `0x2C0FAC` | `$EC:0FAC` | BREATH_OF_FIRE_2_TEXT | 126 | 175 |  |  |  |
| `0x2C102A` | `$EC:102A` | BREATH_OF_FIRE_2_TEXT | 186 | 242 |  |  |  |
| `0x2C10E4` | `$EC:10E4` | BREATH_OF_FIRE_2_TEXT | 174 | 219 |  |  |  |
| `0x2C1192` | `$EC:1192` | BREATH_OF_FIRE_2_TEXT | 149 | 183 |  |  |  |
| `0x2C1227` | `$EC:1227` | BREATH_OF_FIRE_2_TEXT | 193 | 243 |  |  |  |
| `0x2C12E8` | `$EC:12E8` | BREATH_OF_FIRE_2_TEXT | 184 | 239 |  |  |  |
| `0x2C13A0` | `$EC:13A0` | BREATH_OF_FIRE_2_TEXT | 172 | 234 |  |  |  |
| `0x2C144C` | `$EC:144C` | BREATH_OF_FIRE_2_TEXT | 126 | 161 |  |  |  |
| `0x2C14CA` | `$EC:14CA` | BREATH_OF_FIRE_2_TEXT | 147 | 184 |  |  |  |
| `0x2C155D` | `$EC:155D` | BREATH_OF_FIRE_2_TEXT | 46 | 57 |  |  |  |
| `0x2C158B` | `$EC:158B` | BREATH_OF_FIRE_2_TEXT | 119 | 142 |  |  |  |
| `0x2C1602` | `$EC:1602` | BREATH_OF_FIRE_2_TEXT | 275 | 342 |  |  |  |
| `0x2C16C1` | `$EC:16C1` | BREATH_OF_FIRE_2_TEXT | 84 | 109 |  |  |  |
| `0x2C1715` | `$EC:1715` | BREATH_OF_FIRE_2_TEXT | 407 | 510 |  |  |  |
| `0x2C176E` | `$EC:176E` | BREATH_OF_FIRE_2_TEXT | 318 | 398 |  |  |  |
| `0x2C182E` | `$EC:182E` | BREATH_OF_FIRE_2_TEXT | 126 | 156 |  |  |  |
| `0x2C186A` | `$EC:186A` | BREATH_OF_FIRE_2_TEXT | 66 | 82 |  |  |  |
| `0x2C18AC` | `$EC:18AC` | BREATH_OF_FIRE_2_TEXT | 138 | 165 |  |  |  |
| `0x2C1903` | `$EC:1903` | BREATH_OF_FIRE_2_TEXT | 51 | 67 |  |  |  |
| `0x2C1936` | `$EC:1936` | BREATH_OF_FIRE_2_TEXT | 54 | 55 |  |  |  |
| `0x2C196C` | `$EC:196C` | BREATH_OF_FIRE_2_TEXT | 53 | 66 |  |  |  |
| `0x2C19A1` | `$EC:19A1` | BREATH_OF_FIRE_2_TEXT | 287 | 387 |  |  |  |
| `0x2C1A3B` | `$EC:1A3B` | BREATH_OF_FIRE_2_TEXT | 133 | 189 |  |  |  |
| `0x2C1A84` | `$EC:1A84` | BREATH_OF_FIRE_2_TEXT | 60 | 80 |  |  |  |
| `0x2C1AC0` | `$EC:1AC0` | BREATH_OF_FIRE_2_TEXT | 58 | 66 |  |  |  |
| `0x2C1AFA` | `$EC:1AFA` | BREATH_OF_FIRE_2_TEXT | 80 | 93 |  |  |  |
| `0x2C1B4A` | `$EC:1B4A` | BREATH_OF_FIRE_2_TEXT | 65 | 89 |  |  |  |
| `0x2C1B8B` | `$EC:1B8B` | BREATH_OF_FIRE_2_TEXT | 92 | 120 |  |  |  |
| `0x2C1BE7` | `$EC:1BE7` | BREATH_OF_FIRE_2_TEXT | 115 | 147 |  |  |  |
| `0x2C1C5A` | `$EC:1C5A` | BREATH_OF_FIRE_2_TEXT | 57 | 76 |  |  |  |
| `0x2C1C93` | `$EC:1C93` | BREATH_OF_FIRE_2_TEXT | 50 | 60 |  |  |  |
| `0x2C1CC5` | `$EC:1CC5` | BREATH_OF_FIRE_2_TEXT | 173 | 224 |  |  |  |
| `0x2C1D72` | `$EC:1D72` | BREATH_OF_FIRE_2_TEXT | 107 | 135 |  |  |  |
| `0x2C1DDD` | `$EC:1DDD` | BREATH_OF_FIRE_2_TEXT | 65 | 92 |  |  |  |
| `0x2C1E1E` | `$EC:1E1E` | BREATH_OF_FIRE_2_TEXT | 228 | 291 |  |  |  |
| `0x2C1EAF` | `$EC:1EAF` | BREATH_OF_FIRE_2_TEXT | 83 | 102 |  |  |  |
| `0x2C1F02` | `$EC:1F02` | BREATH_OF_FIRE_2_TEXT | 44 | 53 |  |  |  |
| `0x2C1F2E` | `$EC:1F2E` | BREATH_OF_FIRE_2_TEXT | 86 | 105 |  |  |  |
| `0x2C1F84` | `$EC:1F84` | BREATH_OF_FIRE_2_TEXT | 114 | 161 |  |  |  |
| `0x2C1FDA` | `$EC:1FDA` | BREATH_OF_FIRE_2_TEXT | 28 | 32 |  |  |  |
| `0x2C1FF6` | `$EC:1FF6` | BREATH_OF_FIRE_2_TEXT | 118 | 143 |  |  |  |
| `0x2C206C` | `$EC:206C` | BREATH_OF_FIRE_2_TEXT | 117 | 137 |  |  |  |
| `0x2C20E1` | `$EC:20E1` | BREATH_OF_FIRE_2_TEXT | 88 | 106 |  |  |  |
| `0x2C2139` | `$EC:2139` | BREATH_OF_FIRE_2_TEXT | 140 | 185 |  |  |  |
| `0x2C21A3` | `$EC:21A3` | BREATH_OF_FIRE_2_TEXT | 34 | 46 |  |  |  |
| `0x2C21C5` | `$EC:21C5` | BREATH_OF_FIRE_2_TEXT | 5 | 8 |  |  |  |
| `0x2C21CA` | `$EC:21CA` | BREATH_OF_FIRE_2_TEXT | 80 | 95 |  |  |  |
| `0x2C221A` | `$EC:221A` | BREATH_OF_FIRE_2_TEXT | 43 | 55 |  |  |  |
| `0x2C2245` | `$EC:2245` | BREATH_OF_FIRE_2_TEXT | 124 | 163 |  |  |  |
| `0x2C22A9` | `$EC:22A9` | BREATH_OF_FIRE_2_TEXT | 24 | 28 |  |  |  |
| `0x2C22C1` | `$EC:22C1` | BREATH_OF_FIRE_2_TEXT | 26 | 29 |  |  |  |
| `0x2C22DB` | `$EC:22DB` | BREATH_OF_FIRE_2_TEXT | 78 | 98 |  |  |  |
| `0x2C2329` | `$EC:2329` | BREATH_OF_FIRE_2_TEXT | 303 | 375 |  |  |  |
| `0x2C2415` | `$EC:2415` | BREATH_OF_FIRE_2_TEXT | 67 | 81 |  |  |  |
| `0x2C2458` | `$EC:2458` | BREATH_OF_FIRE_2_TEXT | 71 | 89 |  |  |  |
| `0x2C249F` | `$EC:249F` | BREATH_OF_FIRE_2_TEXT | 60 | 72 |  |  |  |
| `0x2C24DB` | `$EC:24DB` | BREATH_OF_FIRE_2_TEXT | 66 | 84 |  |  |  |
| `0x2C251D` | `$EC:251D` | BREATH_OF_FIRE_2_TEXT | 100 | 123 |  |  |  |
| `0x2C2581` | `$EC:2581` | BREATH_OF_FIRE_2_TEXT | 57 | 70 |  |  |  |
| `0x2C25BA` | `$EC:25BA` | BREATH_OF_FIRE_2_TEXT | 51 | 57 |  |  |  |
| `0x2C25ED` | `$EC:25ED` | BREATH_OF_FIRE_2_TEXT | 170 | 230 |  |  |  |
| `0x2C2676` | `$EC:2676` | BREATH_OF_FIRE_2_TEXT | 33 | 45 |  |  |  |
| `0x2C2697` | `$EC:2697` | BREATH_OF_FIRE_2_TEXT | 15 | 17 |  |  |  |
| `0x2C26A6` | `$EC:26A6` | BREATH_OF_FIRE_2_TEXT | 82 | 94 |  |  |  |
| `0x2C26F8` | `$EC:26F8` | BREATH_OF_FIRE_2_TEXT | 30 | 35 |  |  |  |
| `0x2C2716` | `$EC:2716` | BREATH_OF_FIRE_2_TEXT | 135 | 189 |  |  |  |
| `0x2C2780` | `$EC:2780` | BREATH_OF_FIRE_2_TEXT | 29 | 43 |  |  |  |
| `0x2C279D` | `$EC:279D` | BREATH_OF_FIRE_2_TEXT | 78 | 101 |  |  |  |
| `0x2C27EB` | `$EC:27EB` | BREATH_OF_FIRE_2_TEXT | 57 | 76 |  |  |  |
| `0x2C2824` | `$EC:2824` | BREATH_OF_FIRE_2_TEXT | 156 | 208 |  |  |  |
| `0x2C2883` | `$EC:2883` | BREATH_OF_FIRE_2_TEXT | 61 | 80 |  |  |  |
| `0x2C28C0` | `$EC:28C0` | BREATH_OF_FIRE_2_TEXT | 476 | 635 |  |  |  |
| `0x2C2936` | `$EC:2936` | BREATH_OF_FIRE_2_TEXT | 358 | 480 |  |  |  |
| `0x2C29E5` | `$EC:29E5` | BREATH_OF_FIRE_2_TEXT | 183 | 240 |  |  |  |
| `0x2C2A27` | `$EC:2A27` | BREATH_OF_FIRE_2_TEXT | 117 | 148 |  |  |  |
| `0x2C2A9C` | `$EC:2A9C` | BREATH_OF_FIRE_2_TEXT | 87 | 130 |  |  |  |
| `0x2C2ADE` | `$EC:2ADE` | BREATH_OF_FIRE_2_TEXT | 21 | 33 |  |  |  |
| `0x2C2AF3` | `$EC:2AF3` | BREATH_OF_FIRE_2_TEXT | 16 | 17 |  |  |  |
| `0x2C2B03` | `$EC:2B03` | BREATH_OF_FIRE_2_TEXT | 67 | 88 |  |  |  |
| `0x2C2B30` | `$EC:2B30` | BREATH_OF_FIRE_2_TEXT | 22 | 28 |  |  |  |
| `0x2C2B46` | `$EC:2B46` | BREATH_OF_FIRE_2_TEXT | 25 | 26 |  |  |  |
| `0x2C2B5F` | `$EC:2B5F` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2C2B79` | `$EC:2B79` | BREATH_OF_FIRE_2_TEXT | 38 | 44 |  |  |  |
| `0x2C2B9F` | `$EC:2B9F` | BREATH_OF_FIRE_2_TEXT | 58 | 69 |  |  |  |
| `0x2C2BD9` | `$EC:2BD9` | BREATH_OF_FIRE_2_TEXT | 178 | 237 |  |  |  |
| `0x2C2C50` | `$EC:2C50` | BREATH_OF_FIRE_2_TEXT | 59 | 70 |  |  |  |
| `0x2C2C8B` | `$EC:2C8B` | BREATH_OF_FIRE_2_TEXT | 44 | 52 |  |  |  |
| `0x2C2CB7` | `$EC:2CB7` | BREATH_OF_FIRE_2_TEXT | 112 | 161 |  |  |  |
| `0x2C2D16` | `$EC:2D16` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2C2D27` | `$EC:2D27` | BREATH_OF_FIRE_2_TEXT | 53 | 71 |  |  |  |
| `0x2C2D5C` | `$EC:2D5C` | BREATH_OF_FIRE_2_TEXT | 55 | 64 |  |  |  |
| `0x2C2D93` | `$EC:2D93` | BREATH_OF_FIRE_2_TEXT | 59 | 69 |  |  |  |
| `0x2C2DCE` | `$EC:2DCE` | BREATH_OF_FIRE_2_TEXT | 71 | 86 |  |  |  |
| `0x2C2E15` | `$EC:2E15` | BREATH_OF_FIRE_2_TEXT | 112 | 130 |  |  |  |
| `0x2C2E85` | `$EC:2E85` | BREATH_OF_FIRE_2_TEXT | 99 | 113 |  |  |  |
| `0x2C2EE8` | `$EC:2EE8` | BREATH_OF_FIRE_2_TEXT | 56 | 70 |  |  |  |
| `0x2C2F20` | `$EC:2F20` | BREATH_OF_FIRE_2_TEXT | 83 | 97 |  |  |  |
| `0x2C2F73` | `$EC:2F73` | BREATH_OF_FIRE_2_TEXT | 100 | 114 |  |  |  |
| `0x2C2FD7` | `$EC:2FD7` | BREATH_OF_FIRE_2_TEXT | 78 | 86 |  |  |  |
| `0x2C3025` | `$EC:3025` | BREATH_OF_FIRE_2_TEXT | 87 | 110 |  |  |  |
| `0x2C307C` | `$EC:307C` | BREATH_OF_FIRE_2_TEXT | 31 | 39 |  |  |  |
| `0x2C309B` | `$EC:309B` | BREATH_OF_FIRE_2_TEXT | 53 | 61 |  |  |  |
| `0x2C30D0` | `$EC:30D0` | BREATH_OF_FIRE_2_TEXT | 110 | 146 |  |  |  |
| `0x2C3127` | `$EC:3127` | BREATH_OF_FIRE_2_TEXT | 23 | 31 |  |  |  |
| `0x2C313E` | `$EC:313E` | BREATH_OF_FIRE_2_TEXT | 23 | 32 |  |  |  |
| `0x2C3155` | `$EC:3155` | BREATH_OF_FIRE_2_TEXT | 35 | 41 |  |  |  |
| `0x2C3178` | `$EC:3178` | BREATH_OF_FIRE_2_TEXT | 174 | 229 |  |  |  |
| `0x2C31F8` | `$EC:31F8` | BREATH_OF_FIRE_2_TEXT | 46 | 56 |  |  |  |
| `0x2C3226` | `$EC:3226` | BREATH_OF_FIRE_2_TEXT | 18 | 21 |  |  |  |
| `0x2C3238` | `$EC:3238` | BREATH_OF_FIRE_2_TEXT | 46 | 63 |  |  |  |
| `0x2C3266` | `$EC:3266` | BREATH_OF_FIRE_2_TEXT | 67 | 85 |  |  |  |
| `0x2C32A9` | `$EC:32A9` | BREATH_OF_FIRE_2_TEXT | 31 | 52 |  |  |  |
| `0x2C32C8` | `$EC:32C8` | BREATH_OF_FIRE_2_TEXT | 24 | 33 |  |  |  |
| `0x2C32E0` | `$EC:32E0` | BREATH_OF_FIRE_2_TEXT | 43 | 68 |  |  |  |
| `0x2C330B` | `$EC:330B` | BREATH_OF_FIRE_2_TEXT | 52 | 64 |  |  |  |
| `0x2C333F` | `$EC:333F` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2C3350` | `$EC:3350` | BREATH_OF_FIRE_2_TEXT | 53 | 63 |  |  |  |
| `0x2C3385` | `$EC:3385` | BREATH_OF_FIRE_2_TEXT | 13 | 16 |  |  |  |
| `0x2C3392` | `$EC:3392` | BREATH_OF_FIRE_2_TEXT | 14 | 16 |  |  |  |
| `0x2C33A0` | `$EC:33A0` | BREATH_OF_FIRE_2_TEXT | 65 | 85 |  |  |  |
| `0x2C33E1` | `$EC:33E1` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x2C33FB` | `$EC:33FB` | BREATH_OF_FIRE_2_TEXT | 93 | 108 |  |  |  |
| `0x2C3458` | `$EC:3458` | BREATH_OF_FIRE_2_TEXT | 41 | 55 |  |  |  |
| `0x2C3481` | `$EC:3481` | BREATH_OF_FIRE_2_TEXT | 112 | 140 |  |  |  |
| `0x2C34F1` | `$EC:34F1` | BREATH_OF_FIRE_2_TEXT | 80 | 111 |  |  |  |
| `0x2C3541` | `$EC:3541` | BREATH_OF_FIRE_2_TEXT | 45 | 60 |  |  |  |
| `0x2C356E` | `$EC:356E` | BREATH_OF_FIRE_2_TEXT | 18 | 18 |  |  |  |
| `0x2C3580` | `$EC:3580` | BREATH_OF_FIRE_2_TEXT | 76 | 93 |  |  |  |
| `0x2C35CC` | `$EC:35CC` | BREATH_OF_FIRE_2_TEXT | 90 | 115 |  |  |  |
| `0x2C3626` | `$EC:3626` | BREATH_OF_FIRE_2_TEXT | 96 | 114 |  |  |  |
| `0x2C3686` | `$EC:3686` | BREATH_OF_FIRE_2_TEXT | 65 | 81 |  |  |  |
| `0x2C36C7` | `$EC:36C7` | BREATH_OF_FIRE_2_TEXT | 49 | 62 |  |  |  |
| `0x2C36F0` | `$EC:36F0` | BREATH_OF_FIRE_2_TEXT | 8 | 8 |  |  |  |
| `0x2C36F8` | `$EC:36F8` | BREATH_OF_FIRE_2_TEXT | 72 | 101 |  |  |  |
| `0x2C3740` | `$EC:3740` | BREATH_OF_FIRE_2_TEXT | 15 | 23 |  |  |  |
| `0x2C374F` | `$EC:374F` | BREATH_OF_FIRE_2_TEXT | 68 | 77 |  |  |  |
| `0x2C3793` | `$EC:3793` | BREATH_OF_FIRE_2_TEXT | 72 | 84 |  |  |  |
| `0x2C37DB` | `$EC:37DB` | BREATH_OF_FIRE_2_TEXT | 67 | 83 |  |  |  |
| `0x2C381E` | `$EC:381E` | BREATH_OF_FIRE_2_TEXT | 33 | 53 |  |  |  |
| `0x2C383F` | `$EC:383F` | BREATH_OF_FIRE_2_TEXT | 25 | 30 |  |  |  |
| `0x2C3858` | `$EC:3858` | BREATH_OF_FIRE_2_TEXT | 101 | 128 |  |  |  |
| `0x2C38BD` | `$EC:38BD` | BREATH_OF_FIRE_2_TEXT | 78 | 88 |  |  |  |
| `0x2C390B` | `$EC:390B` | BREATH_OF_FIRE_2_TEXT | 138 | 175 |  |  |  |
| `0x2C3995` | `$EC:3995` | BREATH_OF_FIRE_2_TEXT | 45 | 52 |  |  |  |
| `0x2C39C2` | `$EC:39C2` | BREATH_OF_FIRE_2_TEXT | 19 | 25 |  |  |  |
| `0x2C39D5` | `$EC:39D5` | BREATH_OF_FIRE_2_TEXT | 81 | 94 |  |  |  |
| `0x2C3A26` | `$EC:3A26` | BREATH_OF_FIRE_2_TEXT | 28 | 33 |  |  |  |
| `0x2C3A42` | `$EC:3A42` | BREATH_OF_FIRE_2_TEXT | 28 | 33 |  |  |  |
| `0x2C3A5E` | `$EC:3A5E` | BREATH_OF_FIRE_2_TEXT | 28 | 36 |  |  |  |
| `0x2C3A7A` | `$EC:3A7A` | BREATH_OF_FIRE_2_TEXT | 30 | 39 |  |  |  |
| `0x2C3A98` | `$EC:3A98` | BREATH_OF_FIRE_2_TEXT | 61 | 75 |  |  |  |
| `0x2C3AD5` | `$EC:3AD5` | BREATH_OF_FIRE_2_TEXT | 38 | 44 |  |  |  |
| `0x2C3AFB` | `$EC:3AFB` | BREATH_OF_FIRE_2_TEXT | 39 | 40 |  |  |  |
| `0x2C3B22` | `$EC:3B22` | BREATH_OF_FIRE_2_TEXT | 24 | 33 |  |  |  |
| `0x2C3B3A` | `$EC:3B3A` | BREATH_OF_FIRE_2_TEXT | 70 | 99 |  |  |  |
| `0x2C3B80` | `$EC:3B80` | BREATH_OF_FIRE_2_TEXT | 39 | 44 |  |  |  |
| `0x2C3BA7` | `$EC:3BA7` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2C3BAD` | `$EC:3BAD` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2C3BB3` | `$EC:3BB3` | BREATH_OF_FIRE_2_TEXT | 72 | 103 |  |  |  |
| `0x2C3BFB` | `$EC:3BFB` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2C3C07` | `$EC:3C07` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2C3C0D` | `$EC:3C0D` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2C3C1E` | `$EC:3C1E` | BREATH_OF_FIRE_2_TEXT | 21 | 22 |  |  |  |
| `0x2C3C33` | `$EC:3C33` | BREATH_OF_FIRE_2_TEXT | 39 | 45 |  |  |  |
| `0x2C3C5A` | `$EC:3C5A` | BREATH_OF_FIRE_2_TEXT | 5 | 5 |  |  |  |
| `0x2C3C5F` | `$EC:3C5F` | BREATH_OF_FIRE_2_TEXT | 6 | 7 |  |  |  |
| `0x2C3C65` | `$EC:3C65` | BREATH_OF_FIRE_2_TEXT | 85 | 115 |  |  |  |
| `0x2C3CBA` | `$EC:3CBA` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2C3CD4` | `$EC:3CD4` | BREATH_OF_FIRE_2_TEXT | 45 | 55 |  |  |  |
| `0x2C3D01` | `$EC:3D01` | BREATH_OF_FIRE_2_TEXT | 84 | 107 |  |  |  |
| `0x2C3D55` | `$EC:3D55` | BREATH_OF_FIRE_2_TEXT | 78 | 109 |  |  |  |
| `0x2C3DA3` | `$EC:3DA3` | BREATH_OF_FIRE_2_TEXT | 207 | 257 |  |  |  |
| `0x2C3E72` | `$EC:3E72` | BREATH_OF_FIRE_2_TEXT | 99 | 137 |  |  |  |
| `0x2C3ED5` | `$EC:3ED5` | BREATH_OF_FIRE_2_TEXT | 11 | 11 |  |  |  |
| `0x2C3EE0` | `$EC:3EE0` | BREATH_OF_FIRE_2_TEXT | 68 | 86 |  |  |  |
| `0x2C3F24` | `$EC:3F24` | BREATH_OF_FIRE_2_TEXT | 20 | 24 |  |  |  |
| `0x2C3F38` | `$EC:3F38` | BREATH_OF_FIRE_2_TEXT | 27 | 33 |  |  |  |
| `0x2C3F53` | `$EC:3F53` | BREATH_OF_FIRE_2_TEXT | 152 | 200 |  |  |  |
| `0x2C3FEB` | `$EC:3FEB` | BREATH_OF_FIRE_2_TEXT | 169 | 207 |  |  |  |
| `0x2C4055` | `$EC:4055` | BREATH_OF_FIRE_2_TEXT | 63 | 82 |  |  |  |
| `0x2C4094` | `$EC:4094` | BREATH_OF_FIRE_2_TEXT | 18 | 19 |  |  |  |
| `0x2C40A6` | `$EC:40A6` | BREATH_OF_FIRE_2_TEXT | 30 | 39 |  |  |  |
| `0x2C40C4` | `$EC:40C4` | BREATH_OF_FIRE_2_TEXT | 47 | 63 |  |  |  |
| `0x2C40F3` | `$EC:40F3` | BREATH_OF_FIRE_2_TEXT | 80 | 104 |  |  |  |
| `0x2C4143` | `$EC:4143` | BREATH_OF_FIRE_2_TEXT | 62 | 87 |  |  |  |
| `0x2C4181` | `$EC:4181` | BREATH_OF_FIRE_2_TEXT | 16 | 19 |  |  |  |
| `0x2C4191` | `$EC:4191` | BREATH_OF_FIRE_2_TEXT | 34 | 39 |  |  |  |
| `0x2C41B3` | `$EC:41B3` | BREATH_OF_FIRE_2_TEXT | 58 | 82 |  |  |  |
| `0x2C41ED` | `$EC:41ED` | BREATH_OF_FIRE_2_TEXT | 16 | 21 |  |  |  |
| `0x2C41FD` | `$EC:41FD` | BREATH_OF_FIRE_2_TEXT | 43 | 51 |  |  |  |
| `0x2C4228` | `$EC:4228` | BREATH_OF_FIRE_2_TEXT | 36 | 47 |  |  |  |
| `0x2C424C` | `$EC:424C` | BREATH_OF_FIRE_2_TEXT | 13 | 13 |  |  |  |
| `0x2C4259` | `$EC:4259` | BREATH_OF_FIRE_2_TEXT | 121 | 144 |  |  |  |
| `0x2C42D2` | `$EC:42D2` | BREATH_OF_FIRE_2_TEXT | 98 | 121 |  |  |  |
| `0x2C4334` | `$EC:4334` | BREATH_OF_FIRE_2_TEXT | 126 | 148 |  |  |  |
| `0x2C43B2` | `$EC:43B2` | BREATH_OF_FIRE_2_TEXT | 40 | 56 |  |  |  |
| `0x2C43DA` | `$EC:43DA` | BREATH_OF_FIRE_2_TEXT | 47 | 62 |  |  |  |
| `0x2C4409` | `$EC:4409` | BREATH_OF_FIRE_2_TEXT | 165 | 201 |  |  |  |
| `0x2C44AE` | `$EC:44AE` | BREATH_OF_FIRE_2_TEXT | 92 | 119 |  |  |  |
| `0x2C44BE` | `$EC:44BE` | BREATH_OF_FIRE_2_TEXT | 76 | 97 |  |  |  |
| `0x2C450A` | `$EC:450A` | BREATH_OF_FIRE_2_TEXT | 51 | 70 |  |  |  |
| `0x2C453D` | `$EC:453D` | BREATH_OF_FIRE_2_TEXT | 379 | 487 |  |  |  |
| `0x2C45C2` | `$EC:45C2` | BREATH_OF_FIRE_2_TEXT | 246 | 330 |  |  |  |
| `0x2C4693` | `$EC:4693` | BREATH_OF_FIRE_2_TEXT | 37 | 53 |  |  |  |
| `0x2C46B8` | `$EC:46B8` | BREATH_OF_FIRE_2_TEXT | 52 | 56 |  |  |  |
| `0x2C46EC` | `$EC:46EC` | BREATH_OF_FIRE_2_TEXT | 71 | 94 |  |  |  |
| `0x2C4733` | `$EC:4733` | BREATH_OF_FIRE_2_TEXT | 59 | 73 |  |  |  |
| `0x2C476E` | `$EC:476E` | BREATH_OF_FIRE_2_TEXT | 33 | 36 |  |  |  |
| `0x2C478F` | `$EC:478F` | BREATH_OF_FIRE_2_TEXT | 88 | 108 |  |  |  |
| `0x2C47E7` | `$EC:47E7` | BREATH_OF_FIRE_2_TEXT | 54 | 68 |  |  |  |
| `0x2C481D` | `$EC:481D` | BREATH_OF_FIRE_2_TEXT | 38 | 47 |  |  |  |
| `0x2C4843` | `$EC:4843` | BREATH_OF_FIRE_2_TEXT | 172 | 206 |  |  |  |
| `0x2C48A7` | `$EC:48A7` | BREATH_OF_FIRE_2_TEXT | 72 | 88 |  |  |  |
| `0x2C48EF` | `$EC:48EF` | BREATH_OF_FIRE_2_TEXT | 75 | 95 |  |  |  |
| `0x2C493A` | `$EC:493A` | BREATH_OF_FIRE_2_TEXT | 45 | 61 |  |  |  |
| `0x2C4967` | `$EC:4967` | BREATH_OF_FIRE_2_TEXT | 55 | 74 |  |  |  |
| `0x2C499E` | `$EC:499E` | BREATH_OF_FIRE_2_TEXT | 190 | 251 |  |  |  |
| `0x2C49FB` | `$EC:49FB` | BREATH_OF_FIRE_2_TEXT | 97 | 126 |  |  |  |
| `0x2C4A5C` | `$EC:4A5C` | BREATH_OF_FIRE_2_TEXT | 87 | 108 |  |  |  |
| `0x2C4AB3` | `$EC:4AB3` | BREATH_OF_FIRE_2_TEXT | 18 | 21 |  |  |  |
| `0x2C4AC5` | `$EC:4AC5` | BREATH_OF_FIRE_2_TEXT | 59 | 65 |  |  |  |
| `0x2C4B00` | `$EC:4B00` | BREATH_OF_FIRE_2_TEXT | 97 | 130 |  |  |  |
| `0x2C4B61` | `$EC:4B61` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2C4B73` | `$EC:4B73` | BREATH_OF_FIRE_2_TEXT | 105 | 136 |  |  |  |
| `0x2C4BDC` | `$EC:4BDC` | BREATH_OF_FIRE_2_TEXT | 62 | 70 |  |  |  |
| `0x2C4C1A` | `$EC:4C1A` | BREATH_OF_FIRE_2_TEXT | 56 | 76 |  |  |  |
| `0x2C4C52` | `$EC:4C52` | BREATH_OF_FIRE_2_TEXT | 30 | 39 |  |  |  |
| `0x2C4C70` | `$EC:4C70` | BREATH_OF_FIRE_2_TEXT | 60 | 80 |  |  |  |
| `0x2C4CAC` | `$EC:4CAC` | BREATH_OF_FIRE_2_TEXT | 84 | 99 |  |  |  |
| `0x2C4D00` | `$EC:4D00` | BREATH_OF_FIRE_2_TEXT | 50 | 65 |  |  |  |
| `0x2C4D32` | `$EC:4D32` | BREATH_OF_FIRE_2_TEXT | 40 | 46 |  |  |  |
| `0x2C4D5A` | `$EC:4D5A` | BREATH_OF_FIRE_2_TEXT | 61 | 84 |  |  |  |
| `0x2C4D97` | `$EC:4D97` | BREATH_OF_FIRE_2_TEXT | 97 | 116 |  |  |  |
| `0x2C4DF8` | `$EC:4DF8` | BREATH_OF_FIRE_2_TEXT | 67 | 81 |  |  |  |
| `0x2C4E3B` | `$EC:4E3B` | BREATH_OF_FIRE_2_TEXT | 57 | 68 |  |  |  |
| `0x2C4E74` | `$EC:4E74` | BREATH_OF_FIRE_2_TEXT | 57 | 73 |  |  |  |
| `0x2C4EAD` | `$EC:4EAD` | BREATH_OF_FIRE_2_TEXT | 16 | 16 |  |  |  |
| `0x2C4EBD` | `$EC:4EBD` | BREATH_OF_FIRE_2_TEXT | 58 | 76 |  |  |  |
| `0x2C4EF7` | `$EC:4EF7` | BREATH_OF_FIRE_2_TEXT | 24 | 27 |  |  |  |
| `0x2C4F0F` | `$EC:4F0F` | BREATH_OF_FIRE_2_TEXT | 59 | 78 |  |  |  |
| `0x2C4F4A` | `$EC:4F4A` | BREATH_OF_FIRE_2_TEXT | 19 | 20 |  |  |  |
| `0x2C4F5D` | `$EC:4F5D` | BREATH_OF_FIRE_2_TEXT | 136 | 174 |  |  |  |
| `0x2C4FE5` | `$EC:4FE5` | BREATH_OF_FIRE_2_TEXT | 89 | 108 |  |  |  |
| `0x2C503E` | `$EC:503E` | BREATH_OF_FIRE_2_TEXT | 44 | 52 |  |  |  |
| `0x2C506A` | `$EC:506A` | BREATH_OF_FIRE_2_TEXT | 99 | 126 |  |  |  |
| `0x2C50CD` | `$EC:50CD` | BREATH_OF_FIRE_2_TEXT | 127 | 161 |  |  |  |
| `0x2C514C` | `$EC:514C` | BREATH_OF_FIRE_2_TEXT | 30 | 36 |  |  |  |
| `0x2C516A` | `$EC:516A` | BREATH_OF_FIRE_2_TEXT | 73 | 102 |  |  |  |
| `0x2C51B3` | `$EC:51B3` | BREATH_OF_FIRE_2_TEXT | 78 | 96 |  |  |  |
| `0x2C5201` | `$EC:5201` | BREATH_OF_FIRE_2_TEXT | 110 | 134 |  |  |  |
| `0x2C526F` | `$EC:526F` | BREATH_OF_FIRE_2_TEXT | 65 | 75 |  |  |  |
| `0x2C52B0` | `$EC:52B0` | BREATH_OF_FIRE_2_TEXT | 40 | 46 |  |  |  |
| `0x2C52D8` | `$EC:52D8` | BREATH_OF_FIRE_2_TEXT | 42 | 48 |  |  |  |
| `0x2C5302` | `$EC:5302` | BREATH_OF_FIRE_2_TEXT | 25 | 28 |  |  |  |
| `0x2C531B` | `$EC:531B` | BREATH_OF_FIRE_2_TEXT | 27 | 30 |  |  |  |
| `0x2C5336` | `$EC:5336` | BREATH_OF_FIRE_2_TEXT | 52 | 73 |  |  |  |
| `0x2C536A` | `$EC:536A` | BREATH_OF_FIRE_2_TEXT | 209 | 259 |  |  |  |
| `0x2C543B` | `$EC:543B` | BREATH_OF_FIRE_2_TEXT | 369 | 476 |  |  |  |
| `0x2C54EF` | `$EC:54EF` | BREATH_OF_FIRE_2_TEXT | 189 | 248 |  |  |  |
| `0x2C5598` | `$EC:5598` | BREATH_OF_FIRE_2_TEXT | 20 | 23 |  |  |  |
| `0x2C55AC` | `$EC:55AC` | BREATH_OF_FIRE_2_TEXT | 64 | 79 |  |  |  |
| `0x2C55EC` | `$EC:55EC` | BREATH_OF_FIRE_2_TEXT | 79 | 92 |  |  |  |
| `0x2C563B` | `$EC:563B` | BREATH_OF_FIRE_2_TEXT | 49 | 66 |  |  |  |
| `0x2C566C` | `$EC:566C` | BREATH_OF_FIRE_2_TEXT | 58 | 76 |  |  |  |
| `0x2C56A6` | `$EC:56A6` | BREATH_OF_FIRE_2_TEXT | 74 | 96 |  |  |  |
| `0x2C56F0` | `$EC:56F0` | BREATH_OF_FIRE_2_TEXT | 46 | 61 |  |  |  |
| `0x2C571E` | `$EC:571E` | BREATH_OF_FIRE_2_TEXT | 61 | 77 |  |  |  |
| `0x2C575B` | `$EC:575B` | BREATH_OF_FIRE_2_TEXT | 73 | 90 |  |  |  |
| `0x2C57A4` | `$EC:57A4` | BREATH_OF_FIRE_2_TEXT | 45 | 51 |  |  |  |
| `0x2C57D1` | `$EC:57D1` | BREATH_OF_FIRE_2_TEXT | 79 | 104 |  |  |  |
| `0x2C5820` | `$EC:5820` | BREATH_OF_FIRE_2_TEXT | 80 | 93 |  |  |  |
| `0x2C5870` | `$EC:5870` | BREATH_OF_FIRE_2_TEXT | 84 | 105 |  |  |  |
| `0x2C58C4` | `$EC:58C4` | BREATH_OF_FIRE_2_TEXT | 70 | 87 |  |  |  |
| `0x2C590A` | `$EC:590A` | BREATH_OF_FIRE_2_TEXT | 75 | 89 |  |  |  |
| `0x2C5955` | `$EC:5955` | BREATH_OF_FIRE_2_TEXT | 63 | 76 |  |  |  |
| `0x2C5994` | `$EC:5994` | BREATH_OF_FIRE_2_TEXT | 26 | 33 |  |  |  |
| `0x2C59AE` | `$EC:59AE` | BREATH_OF_FIRE_2_TEXT | 59 | 76 |  |  |  |
| `0x2C59E9` | `$EC:59E9` | BREATH_OF_FIRE_2_TEXT | 71 | 90 |  |  |  |
| `0x2C5A30` | `$EC:5A30` | BREATH_OF_FIRE_2_TEXT | 66 | 81 |  |  |  |
| `0x2C5A72` | `$EC:5A72` | BREATH_OF_FIRE_2_TEXT | 91 | 110 |  |  |  |
| `0x2C5ACD` | `$EC:5ACD` | BREATH_OF_FIRE_2_TEXT | 81 | 108 |  |  |  |
| `0x2C5B1E` | `$EC:5B1E` | BREATH_OF_FIRE_2_TEXT | 84 | 115 |  |  |  |
| `0x2C5B72` | `$EC:5B72` | BREATH_OF_FIRE_2_TEXT | 79 | 104 |  |  |  |
| `0x2C5BC1` | `$EC:5BC1` | BREATH_OF_FIRE_2_TEXT | 69 | 85 |  |  |  |
| `0x2C5C06` | `$EC:5C06` | BREATH_OF_FIRE_2_TEXT | 58 | 81 |  |  |  |
| `0x2C5C40` | `$EC:5C40` | BREATH_OF_FIRE_2_TEXT | 48 | 62 |  |  |  |
| `0x2C5C70` | `$EC:5C70` | BREATH_OF_FIRE_2_TEXT | 59 | 87 |  |  |  |
| `0x2C5CAB` | `$EC:5CAB` | BREATH_OF_FIRE_2_TEXT | 95 | 121 |  |  |  |
| `0x2C5D0A` | `$EC:5D0A` | BREATH_OF_FIRE_2_TEXT | 82 | 106 |  |  |  |
| `0x2C5D5C` | `$EC:5D5C` | BREATH_OF_FIRE_2_TEXT | 86 | 109 |  |  |  |
| `0x2C5DB2` | `$EC:5DB2` | BREATH_OF_FIRE_2_TEXT | 51 | 66 |  |  |  |
| `0x2C5DE5` | `$EC:5DE5` | BREATH_OF_FIRE_2_TEXT | 94 | 126 |  |  |  |
| `0x2C5E43` | `$EC:5E43` | BREATH_OF_FIRE_2_TEXT | 58 | 81 |  |  |  |
| `0x2C5E7D` | `$EC:5E7D` | BREATH_OF_FIRE_2_TEXT | 48 | 60 |  |  |  |
| `0x2C5EAD` | `$EC:5EAD` | BREATH_OF_FIRE_2_TEXT | 89 | 115 |  |  |  |
| `0x2C5F06` | `$EC:5F06` | BREATH_OF_FIRE_2_TEXT | 20 | 26 |  |  |  |
| `0x2C5F1A` | `$EC:5F1A` | BREATH_OF_FIRE_2_TEXT | 55 | 66 |  |  |  |
| `0x2C5F51` | `$EC:5F51` | BREATH_OF_FIRE_2_TEXT | 131 | 177 |  |  |  |
| `0x2C5FD4` | `$EC:5FD4` | BREATH_OF_FIRE_2_TEXT | 75 | 104 |  |  |  |
| `0x2C601F` | `$EC:601F` | BREATH_OF_FIRE_2_TEXT | 76 | 103 |  |  |  |
| `0x2C606B` | `$EC:606B` | BREATH_OF_FIRE_2_TEXT | 53 | 68 |  |  |  |
| `0x2C60A0` | `$EC:60A0` | BREATH_OF_FIRE_2_TEXT | 75 | 98 |  |  |  |
| `0x2C60EB` | `$EC:60EB` | BREATH_OF_FIRE_2_TEXT | 73 | 89 |  |  |  |
| `0x2C6134` | `$EC:6134` | BREATH_OF_FIRE_2_TEXT | 28 | 35 |  |  |  |
| `0x2C6150` | `$EC:6150` | BREATH_OF_FIRE_2_TEXT | 83 | 112 |  |  |  |
| `0x2C61A3` | `$EC:61A3` | BREATH_OF_FIRE_2_TEXT | 72 | 85 |  |  |  |
| `0x2C61EB` | `$EC:61EB` | BREATH_OF_FIRE_2_TEXT | 62 | 86 |  |  |  |
| `0x2C6229` | `$EC:6229` | BREATH_OF_FIRE_2_TEXT | 35 | 47 |  |  |  |
| `0x2C624C` | `$EC:624C` | BREATH_OF_FIRE_2_TEXT | 45 | 63 |  |  |  |
| `0x2C6279` | `$EC:6279` | BREATH_OF_FIRE_2_TEXT | 74 | 94 |  |  |  |
| `0x2C62C3` | `$EC:62C3` | BREATH_OF_FIRE_2_TEXT | 41 | 56 |  |  |  |
| `0x2C62EC` | `$EC:62EC` | BREATH_OF_FIRE_2_TEXT | 72 | 95 |  |  |  |
| `0x2C6334` | `$EC:6334` | BREATH_OF_FIRE_2_TEXT | 66 | 84 |  |  |  |
| `0x2C6376` | `$EC:6376` | BREATH_OF_FIRE_2_TEXT | 24 | 30 |  |  |  |
| `0x2C638E` | `$EC:638E` | BREATH_OF_FIRE_2_TEXT | 43 | 54 |  |  |  |
| `0x2C63B9` | `$EC:63B9` | BREATH_OF_FIRE_2_TEXT | 80 | 110 |  |  |  |
| `0x2C6409` | `$EC:6409` | BREATH_OF_FIRE_2_TEXT | 70 | 89 |  |  |  |
| `0x2C644F` | `$EC:644F` | BREATH_OF_FIRE_2_TEXT | 64 | 84 |  |  |  |
| `0x2C648F` | `$EC:648F` | BREATH_OF_FIRE_2_TEXT | 52 | 69 |  |  |  |
| `0x2C64C3` | `$EC:64C3` | BREATH_OF_FIRE_2_TEXT | 79 | 90 |  |  |  |
| `0x2C6512` | `$EC:6512` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2C6523` | `$EC:6523` | BREATH_OF_FIRE_2_TEXT | 71 | 83 |  |  |  |
| `0x2C656A` | `$EC:656A` | BREATH_OF_FIRE_2_TEXT | 80 | 111 |  |  |  |
| `0x2C65BA` | `$EC:65BA` | BREATH_OF_FIRE_2_TEXT | 64 | 79 |  |  |  |
| `0x2C65FA` | `$EC:65FA` | BREATH_OF_FIRE_2_TEXT | 71 | 90 |  |  |  |
| `0x2C6641` | `$EC:6641` | BREATH_OF_FIRE_2_TEXT | 63 | 79 |  |  |  |
| `0x2C6680` | `$EC:6680` | BREATH_OF_FIRE_2_TEXT | 56 | 68 |  |  |  |
| `0x2C66B8` | `$EC:66B8` | BREATH_OF_FIRE_2_TEXT | 76 | 102 |  |  |  |
| `0x2C6704` | `$EC:6704` | BREATH_OF_FIRE_2_TEXT | 76 | 89 |  |  |  |
| `0x2C6750` | `$EC:6750` | BREATH_OF_FIRE_2_TEXT | 151 | 192 |  |  |  |
| `0x2C67E7` | `$EC:67E7` | BREATH_OF_FIRE_2_TEXT | 65 | 82 |  |  |  |
| `0x2C6828` | `$EC:6828` | BREATH_OF_FIRE_2_TEXT | 89 | 137 |  |  |  |
| `0x2C6881` | `$EC:6881` | BREATH_OF_FIRE_2_TEXT | 91 | 119 |  |  |  |
| `0x2C68DC` | `$EC:68DC` | BREATH_OF_FIRE_2_TEXT | 21 | 24 |  |  |  |
| `0x2C68F1` | `$EC:68F1` | BREATH_OF_FIRE_2_TEXT | 22 | 29 |  |  |  |
| `0x2C6907` | `$EC:6907` | BREATH_OF_FIRE_2_TEXT | 47 | 57 |  |  |  |
| `0x2C6936` | `$EC:6936` | BREATH_OF_FIRE_2_TEXT | 67 | 90 |  |  |  |
| `0x2C6979` | `$EC:6979` | BREATH_OF_FIRE_2_TEXT | 91 | 123 |  |  |  |
| `0x2C69D4` | `$EC:69D4` | BREATH_OF_FIRE_2_TEXT | 66 | 86 |  |  |  |
| `0x2C6A16` | `$EC:6A16` | BREATH_OF_FIRE_2_TEXT | 46 | 62 |  |  |  |
| `0x2C6A44` | `$EC:6A44` | BREATH_OF_FIRE_2_TEXT | 80 | 100 |  |  |  |
| `0x2C6A94` | `$EC:6A94` | BREATH_OF_FIRE_2_TEXT | 126 | 152 |  |  |  |
| `0x2C6B12` | `$EC:6B12` | BREATH_OF_FIRE_2_TEXT | 147 | 204 |  |  |  |
| `0x2C6BA5` | `$EC:6BA5` | BREATH_OF_FIRE_2_TEXT | 136 | 169 |  |  |  |
| `0x2C6C2D` | `$EC:6C2D` | BREATH_OF_FIRE_2_TEXT | 31 | 42 |  |  |  |
| `0x2C6C4C` | `$EC:6C4C` | BREATH_OF_FIRE_2_TEXT | 30 | 39 |  |  |  |
| `0x2C6C6A` | `$EC:6C6A` | BREATH_OF_FIRE_2_TEXT | 49 | 64 |  |  |  |
| `0x2C6C9B` | `$EC:6C9B` | BREATH_OF_FIRE_2_TEXT | 60 | 79 |  |  |  |
| `0x2C6CD7` | `$EC:6CD7` | BREATH_OF_FIRE_2_TEXT | 217 | 272 |  |  |  |
| `0x2C6DB0` | `$EC:6DB0` | BREATH_OF_FIRE_2_TEXT | 57 | 67 |  |  |  |
| `0x2C6DE9` | `$EC:6DE9` | BREATH_OF_FIRE_2_TEXT | 85 | 105 |  |  |  |
| `0x2C6E3E` | `$EC:6E3E` | BREATH_OF_FIRE_2_TEXT | 103 | 128 |  |  |  |
| `0x2C6EA5` | `$EC:6EA5` | BREATH_OF_FIRE_2_TEXT | 113 | 138 |  |  |  |
| `0x2C6F16` | `$EC:6F16` | BREATH_OF_FIRE_2_TEXT | 23 | 25 |  |  |  |
| `0x2C6F2D` | `$EC:6F2D` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2C6F3F` | `$EC:6F3F` | BREATH_OF_FIRE_2_TEXT | 19 | 20 |  |  |  |
| `0x2C6F52` | `$EC:6F52` | BREATH_OF_FIRE_2_TEXT | 20 | 27 |  |  |  |
| `0x2C6F66` | `$EC:6F66` | BREATH_OF_FIRE_2_TEXT | 25 | 26 |  |  |  |
| `0x2C6F7F` | `$EC:6F7F` | BREATH_OF_FIRE_2_TEXT | 25 | 29 |  |  |  |
| `0x2C6F98` | `$EC:6F98` | BREATH_OF_FIRE_2_TEXT | 26 | 32 |  |  |  |
| `0x2C6FB2` | `$EC:6FB2` | BREATH_OF_FIRE_2_TEXT | 18 | 20 |  |  |  |
| `0x2C6FC4` | `$EC:6FC4` | BREATH_OF_FIRE_2_TEXT | 64 | 82 |  |  |  |
| `0x2C7004` | `$EC:7004` | BREATH_OF_FIRE_2_TEXT | 67 | 85 |  |  |  |
| `0x2C7047` | `$EC:7047` | BREATH_OF_FIRE_2_TEXT | 52 | 60 |  |  |  |
| `0x2C707B` | `$EC:707B` | BREATH_OF_FIRE_2_TEXT | 91 | 110 |  |  |  |
| `0x2C70D6` | `$EC:70D6` | BREATH_OF_FIRE_2_TEXT | 35 | 40 |  |  |  |
| `0x2C70F9` | `$EC:70F9` | BREATH_OF_FIRE_2_TEXT | 46 | 55 |  |  |  |
| `0x2C7127` | `$EC:7127` | BREATH_OF_FIRE_2_TEXT | 76 | 98 |  |  |  |
| `0x2C7173` | `$EC:7173` | BREATH_OF_FIRE_2_TEXT | 43 | 66 |  |  |  |
| `0x2C719E` | `$EC:719E` | BREATH_OF_FIRE_2_TEXT | 65 | 94 |  |  |  |
| `0x2C71DF` | `$EC:71DF` | BREATH_OF_FIRE_2_TEXT | 101 | 136 |  |  |  |
| `0x2C7244` | `$EC:7244` | BREATH_OF_FIRE_2_TEXT | 101 | 139 |  |  |  |
| `0x2C72A9` | `$EC:72A9` | BREATH_OF_FIRE_2_TEXT | 90 | 116 |  |  |  |
| `0x2C7303` | `$EC:7303` | BREATH_OF_FIRE_2_TEXT | 110 | 137 |  |  |  |
| `0x2C7371` | `$EC:7371` | BREATH_OF_FIRE_2_TEXT | 83 | 98 |  |  |  |
| `0x2C73C4` | `$EC:73C4` | BREATH_OF_FIRE_2_TEXT | 35 | 44 |  |  |  |
| `0x2C73E7` | `$EC:73E7` | BREATH_OF_FIRE_2_TEXT | 26 | 30 |  |  |  |
| `0x2C7401` | `$EC:7401` | BREATH_OF_FIRE_2_TEXT | 42 | 48 |  |  |  |
| `0x2C742B` | `$EC:742B` | BREATH_OF_FIRE_2_TEXT | 36 | 39 |  |  |  |
| `0x2C744F` | `$EC:744F` | BREATH_OF_FIRE_2_TEXT | 26 | 28 |  |  |  |
| `0x2C7469` | `$EC:7469` | BREATH_OF_FIRE_2_TEXT | 40 | 47 |  |  |  |
| `0x2C7491` | `$EC:7491` | BREATH_OF_FIRE_2_TEXT | 47 | 57 |  |  |  |
| `0x2C74C0` | `$EC:74C0` | BREATH_OF_FIRE_2_TEXT | 46 | 61 |  |  |  |
| `0x2C74EE` | `$EC:74EE` | BREATH_OF_FIRE_2_TEXT | 95 | 131 |  |  |  |
| `0x2C754D` | `$EC:754D` | BREATH_OF_FIRE_2_TEXT | 59 | 76 |  |  |  |
| `0x2C7588` | `$EC:7588` | BREATH_OF_FIRE_2_TEXT | 60 | 79 |  |  |  |
| `0x2C75C4` | `$EC:75C4` | BREATH_OF_FIRE_2_TEXT | 53 | 70 |  |  |  |
| `0x2C75F9` | `$EC:75F9` | BREATH_OF_FIRE_2_TEXT | 49 | 59 |  |  |  |
| `0x2C762A` | `$EC:762A` | BREATH_OF_FIRE_2_TEXT | 46 | 58 |  |  |  |
| `0x2C7658` | `$EC:7658` | BREATH_OF_FIRE_2_TEXT | 75 | 93 |  |  |  |
| `0x2C76A3` | `$EC:76A3` | BREATH_OF_FIRE_2_TEXT | 79 | 107 |  |  |  |
| `0x2C76F2` | `$EC:76F2` | BREATH_OF_FIRE_2_TEXT | 166 | 214 |  |  |  |
| `0x2C7798` | `$EC:7798` | BREATH_OF_FIRE_2_TEXT | 76 | 95 |  |  |  |
| `0x2C77E4` | `$EC:77E4` | BREATH_OF_FIRE_2_TEXT | 128 | 157 |  |  |  |
| `0x2C7864` | `$EC:7864` | BREATH_OF_FIRE_2_TEXT | 53 | 55 |  |  |  |
| `0x2C7899` | `$EC:7899` | BREATH_OF_FIRE_2_TEXT | 154 | 185 |  |  |  |
| `0x2C7933` | `$EC:7933` | BREATH_OF_FIRE_2_TEXT | 139 | 177 |  |  |  |
| `0x2C79BE` | `$EC:79BE` | BREATH_OF_FIRE_2_TEXT | 109 | 145 |  |  |  |
| `0x2C7A2B` | `$EC:7A2B` | BREATH_OF_FIRE_2_TEXT | 125 | 157 |  |  |  |
| `0x2C7AA8` | `$EC:7AA8` | BREATH_OF_FIRE_2_TEXT | 161 | 205 |  |  |  |
| `0x2C7B49` | `$EC:7B49` | BREATH_OF_FIRE_2_TEXT | 54 | 65 |  |  |  |
| `0x2C7B7F` | `$EC:7B7F` | BREATH_OF_FIRE_2_TEXT | 121 | 167 |  |  |  |
| `0x2C7BF8` | `$EC:7BF8` | BREATH_OF_FIRE_2_TEXT | 279 | 345 |  |  |  |
| `0x2C7CCC` | `$EC:7CCC` | BREATH_OF_FIRE_2_TEXT | 67 | 76 |  |  |  |
| `0x2C7D0F` | `$EC:7D0F` | BREATH_OF_FIRE_2_TEXT | 23 | 29 |  |  |  |
| `0x2C7D26` | `$EC:7D26` | BREATH_OF_FIRE_2_TEXT | 87 | 113 |  |  |  |
| `0x2C7D7D` | `$EC:7D7D` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2C7D83` | `$EC:7D83` | BREATH_OF_FIRE_2_TEXT | 30 | 30 |  |  |  |
| `0x2C7D9B` | `$EC:7D9B` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2C7DA1` | `$EC:7DA1` | BREATH_OF_FIRE_2_TEXT | 5 | 5 |  |  |  |
| `0x2C7DA6` | `$EC:7DA6` | BREATH_OF_FIRE_2_TEXT | 16 | 21 |  |  |  |
| `0x2C7DB6` | `$EC:7DB6` | BREATH_OF_FIRE_2_TEXT | 58 | 78 |  |  |  |
| `0x2C7DD7` | `$EC:7DD7` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x2C7DF0` | `$EC:7DF0` | BREATH_OF_FIRE_2_TEXT | 12 | 17 |  |  |  |
| `0x2C7DFC` | `$EC:7DFC` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2C7E08` | `$EC:7E08` | BREATH_OF_FIRE_2_TEXT | 6 | 6 |  |  |  |
| `0x2C7E0E` | `$EC:7E0E` | BREATH_OF_FIRE_2_TEXT | 28 | 31 |  |  |  |
| `0x2C7E2A` | `$EC:7E2A` | BREATH_OF_FIRE_2_TEXT | 31 | 40 |  |  |  |
| `0x2C7E49` | `$EC:7E49` | BREATH_OF_FIRE_2_TEXT | 31 | 33 |  |  |  |
| `0x2C7E68` | `$EC:7E68` | BREATH_OF_FIRE_2_TEXT | 18 | 19 |  |  |  |
| `0x2C7E7A` | `$EC:7E7A` | BREATH_OF_FIRE_2_TEXT | 27 | 39 |  |  |  |
| `0x2C7E95` | `$EC:7E95` | BREATH_OF_FIRE_2_TEXT | 42 | 48 |  |  |  |
| `0x2C7EBF` | `$EC:7EBF` | BREATH_OF_FIRE_2_TEXT | 32 | 35 |  |  |  |
| `0x2C7EDF` | `$EC:7EDF` | BREATH_OF_FIRE_2_TEXT | 12 | 12 |  |  |  |
| `0x2C7EEB` | `$EC:7EEB` | BREATH_OF_FIRE_2_TEXT | 25 | 27 |  |  |  |
| `0x2C7F04` | `$EC:7F04` | BREATH_OF_FIRE_2_TEXT | 21 | 23 |  |  |  |
| `0x2C7F19` | `$EC:7F19` | BREATH_OF_FIRE_2_TEXT | 14 | 14 |  |  |  |
| `0x2C7F27` | `$EC:7F27` | BREATH_OF_FIRE_2_TEXT | 114 | 146 |  |  |  |
| `0x2C7F99` | `$EC:7F99` | BREATH_OF_FIRE_2_TEXT | 66 | 78 |  |  |  |
| `0x2C7FDB` | `$EC:7FDB` | BREATH_OF_FIRE_2_TEXT | 106 | 140 |  |  |  |
| `0x2C8045` | `$EC:8045` | BREATH_OF_FIRE_2_TEXT | 62 | 80 |  |  |  |
| `0x2C8083` | `$EC:8083` | BREATH_OF_FIRE_2_TEXT | 94 | 118 |  |  |  |
| `0x2C80E1` | `$EC:80E1` | BREATH_OF_FIRE_2_TEXT | 100 | 122 |  |  |  |
| `0x2C8145` | `$EC:8145` | BREATH_OF_FIRE_2_TEXT | 55 | 74 |  |  |  |
| `0x2C817C` | `$EC:817C` | BREATH_OF_FIRE_2_TEXT | 28 | 32 |  |  |  |
| `0x2C8198` | `$EC:8198` | BREATH_OF_FIRE_2_TEXT | 72 | 96 |  |  |  |
| `0x2C81E0` | `$EC:81E0` | BREATH_OF_FIRE_2_TEXT | 86 | 119 |  |  |  |
| `0x2C8236` | `$EC:8236` | BREATH_OF_FIRE_2_TEXT | 50 | 70 |  |  |  |
| `0x2C8268` | `$EC:8268` | BREATH_OF_FIRE_2_TEXT | 54 | 68 |  |  |  |
| `0x2C829E` | `$EC:829E` | BREATH_OF_FIRE_2_TEXT | 41 | 54 |  |  |  |
| `0x2C82C7` | `$EC:82C7` | BREATH_OF_FIRE_2_TEXT | 56 | 69 |  |  |  |
| `0x2C82FF` | `$EC:82FF` | BREATH_OF_FIRE_2_TEXT | 96 | 119 |  |  |  |
| `0x2C835F` | `$EC:835F` | BREATH_OF_FIRE_2_TEXT | 90 | 109 |  |  |  |
| `0x2C83B9` | `$EC:83B9` | BREATH_OF_FIRE_2_TEXT | 64 | 74 |  |  |  |
| `0x2C83F9` | `$EC:83F9` | BREATH_OF_FIRE_2_TEXT | 74 | 90 |  |  |  |
| `0x2C8443` | `$EC:8443` | BREATH_OF_FIRE_2_TEXT | 139 | 176 |  |  |  |
| `0x2C84CE` | `$EC:84CE` | BREATH_OF_FIRE_2_TEXT | 80 | 95 |  |  |  |
| `0x2C851E` | `$EC:851E` | BREATH_OF_FIRE_2_TEXT | 91 | 118 |  |  |  |
| `0x2C8579` | `$EC:8579` | BREATH_OF_FIRE_2_TEXT | 116 | 143 |  |  |  |
| `0x2C85ED` | `$EC:85ED` | BREATH_OF_FIRE_2_TEXT | 34 | 55 |  |  |  |
| `0x2C860F` | `$EC:860F` | BREATH_OF_FIRE_2_TEXT | 109 | 130 |  |  |  |
| `0x2C867C` | `$EC:867C` | BREATH_OF_FIRE_2_TEXT | 60 | 73 |  |  |  |
| `0x2C86B8` | `$EC:86B8` | BREATH_OF_FIRE_2_TEXT | 75 | 97 |  |  |  |
| `0x2C8703` | `$EC:8703` | BREATH_OF_FIRE_2_TEXT | 85 | 109 |  |  |  |
| `0x2C8758` | `$EC:8758` | BREATH_OF_FIRE_2_TEXT | 88 | 116 |  |  |  |
| `0x2C87B0` | `$EC:87B0` | BREATH_OF_FIRE_2_TEXT | 103 | 138 |  |  |  |
| `0x2C8817` | `$EC:8817` | BREATH_OF_FIRE_2_TEXT | 89 | 114 |  |  |  |
| `0x2C8870` | `$EC:8870` | BREATH_OF_FIRE_2_TEXT | 81 | 100 |  |  |  |
| `0x2C88C1` | `$EC:88C1` | BREATH_OF_FIRE_2_TEXT | 56 | 67 |  |  |  |
| `0x2C88F9` | `$EC:88F9` | BREATH_OF_FIRE_2_TEXT | 132 | 168 |  |  |  |
| `0x2C897D` | `$EC:897D` | BREATH_OF_FIRE_2_TEXT | 106 | 139 |  |  |  |
| `0x2C89E7` | `$EC:89E7` | BREATH_OF_FIRE_2_TEXT | 81 | 97 |  |  |  |
| `0x2C8A38` | `$EC:8A38` | BREATH_OF_FIRE_2_TEXT | 109 | 130 |  |  |  |
| `0x2C8AA5` | `$EC:8AA5` | BREATH_OF_FIRE_2_TEXT | 61 | 76 |  |  |  |
| `0x2C8AE2` | `$EC:8AE2` | BREATH_OF_FIRE_2_TEXT | 46 | 57 |  |  |  |
| `0x2C8B10` | `$EC:8B10` | BREATH_OF_FIRE_2_TEXT | 109 | 143 |  |  |  |
| `0x2C8B7D` | `$EC:8B7D` | BREATH_OF_FIRE_2_TEXT | 132 | 164 |  |  |  |
| `0x2C8C01` | `$EC:8C01` | BREATH_OF_FIRE_2_TEXT | 129 | 158 |  |  |  |
| `0x2C8C82` | `$EC:8C82` | BREATH_OF_FIRE_2_TEXT | 65 | 89 |  |  |  |
| `0x2C8CC3` | `$EC:8CC3` | BREATH_OF_FIRE_2_TEXT | 72 | 95 |  |  |  |
| `0x2C8D0B` | `$EC:8D0B` | BREATH_OF_FIRE_2_TEXT | 21 | 27 |  |  |  |
| `0x2C8D20` | `$EC:8D20` | BREATH_OF_FIRE_2_TEXT | 62 | 82 |  |  |  |
| `0x2C8D5E` | `$EC:8D5E` | BREATH_OF_FIRE_2_TEXT | 61 | 77 |  |  |  |
| `0x2C8D9B` | `$EC:8D9B` | BREATH_OF_FIRE_2_TEXT | 73 | 88 |  |  |  |
| `0x2C8DE4` | `$EC:8DE4` | BREATH_OF_FIRE_2_TEXT | 37 | 48 |  |  |  |
| `0x2C8E09` | `$EC:8E09` | BREATH_OF_FIRE_2_TEXT | 53 | 63 |  |  |  |
| `0x2C8E3E` | `$EC:8E3E` | BREATH_OF_FIRE_2_TEXT | 19 | 20 |  |  |  |
| `0x2C8E51` | `$EC:8E51` | BREATH_OF_FIRE_2_TEXT | 69 | 80 |  |  |  |
| `0x2C8E96` | `$EC:8E96` | BREATH_OF_FIRE_2_TEXT | 64 | 70 |  |  |  |
| `0x2C8ED6` | `$EC:8ED6` | BREATH_OF_FIRE_2_TEXT | 86 | 103 |  |  |  |
| `0x2C8F2C` | `$EC:8F2C` | BREATH_OF_FIRE_2_TEXT | 68 | 78 |  |  |  |
| `0x2C8F70` | `$EC:8F70` | BREATH_OF_FIRE_2_TEXT | 34 | 45 |  |  |  |
| `0x2C8F92` | `$EC:8F92` | BREATH_OF_FIRE_2_TEXT | 90 | 116 |  |  |  |
| `0x2C8FEC` | `$EC:8FEC` | BREATH_OF_FIRE_2_TEXT | 68 | 77 |  |  |  |
| `0x2C9030` | `$EC:9030` | BREATH_OF_FIRE_2_TEXT | 83 | 109 |  |  |  |
| `0x2C9083` | `$EC:9083` | BREATH_OF_FIRE_2_TEXT | 79 | 105 |  |  |  |
| `0x2C90D2` | `$EC:90D2` | BREATH_OF_FIRE_2_TEXT | 71 | 86 |  |  |  |
| `0x2C9119` | `$EC:9119` | BREATH_OF_FIRE_2_TEXT | 132 | 169 |  |  |  |
| `0x2C919D` | `$EC:919D` | BREATH_OF_FIRE_2_TEXT | 51 | 72 |  |  |  |
| `0x2C91D0` | `$EC:91D0` | BREATH_OF_FIRE_2_TEXT | 72 | 83 |  |  |  |
| `0x2C9218` | `$EC:9218` | BREATH_OF_FIRE_2_TEXT | 18 | 26 |  |  |  |
| `0x2C922A` | `$EC:922A` | BREATH_OF_FIRE_2_TEXT | 17 | 17 |  |  |  |
| `0x2C923B` | `$EC:923B` | BREATH_OF_FIRE_2_TEXT | 38 | 43 |  |  |  |
| `0x2C9261` | `$EC:9261` | BREATH_OF_FIRE_2_TEXT | 117 | 155 |  |  |  |
| `0x2C92D6` | `$EC:92D6` | BREATH_OF_FIRE_2_TEXT | 175 | 226 |  |  |  |
| `0x2C9385` | `$EC:9385` | BREATH_OF_FIRE_2_TEXT | 88 | 117 |  |  |  |
| `0x2C93DD` | `$EC:93DD` | BREATH_OF_FIRE_2_TEXT | 120 | 152 |  |  |  |
| `0x2C9455` | `$EC:9455` | BREATH_OF_FIRE_2_TEXT | 46 | 56 |  |  |  |
| `0x2C9483` | `$EC:9483` | BREATH_OF_FIRE_2_TEXT | 42 | 51 |  |  |  |
| `0x2C94AD` | `$EC:94AD` | BREATH_OF_FIRE_2_TEXT | 51 | 57 |  |  |  |
| `0x2C94E0` | `$EC:94E0` | BREATH_OF_FIRE_2_TEXT | 33 | 38 |  |  |  |
| `0x2C9501` | `$EC:9501` | BREATH_OF_FIRE_2_TEXT | 38 | 45 |  |  |  |
| `0x2C9527` | `$EC:9527` | BREATH_OF_FIRE_2_TEXT | 23 | 27 |  |  |  |
| `0x2C953E` | `$EC:953E` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2C9553` | `$EC:9553` | BREATH_OF_FIRE_2_TEXT | 19 | 23 |  |  |  |
| `0x2C9566` | `$EC:9566` | BREATH_OF_FIRE_2_TEXT | 21 | 26 |  |  |  |
| `0x2C957B` | `$EC:957B` | BREATH_OF_FIRE_2_TEXT | 16 | 20 |  |  |  |
| `0x2C958B` | `$EC:958B` | BREATH_OF_FIRE_2_TEXT | 44 | 53 |  |  |  |
| `0x2C95B7` | `$EC:95B7` | BREATH_OF_FIRE_2_TEXT | 50 | 67 |  |  |  |
| `0x2C95E9` | `$EC:95E9` | BREATH_OF_FIRE_2_TEXT | 67 | 90 |  |  |  |
| `0x2C962C` | `$EC:962C` | BREATH_OF_FIRE_2_TEXT | 75 | 96 |  |  |  |
| `0x2C9677` | `$EC:9677` | BREATH_OF_FIRE_2_TEXT | 75 | 94 |  |  |  |
| `0x2C96C2` | `$EC:96C2` | BREATH_OF_FIRE_2_TEXT | 65 | 94 |  |  |  |
| `0x2C9703` | `$EC:9703` | BREATH_OF_FIRE_2_TEXT | 56 | 66 |  |  |  |
| `0x2C973B` | `$EC:973B` | BREATH_OF_FIRE_2_TEXT | 77 | 96 |  |  |  |
| `0x2C9788` | `$EC:9788` | BREATH_OF_FIRE_2_TEXT | 2 | 2 |  |  |  |
| `0x2C97BF` | `$EC:97BF` | BREATH_OF_FIRE_2_TEXT | 43 | 52 |  |  |  |
| `0x2C97EA` | `$EC:97EA` | BREATH_OF_FIRE_2_TEXT | 75 | 107 |  |  |  |
| `0x2C9835` | `$EC:9835` | BREATH_OF_FIRE_2_TEXT | 114 | 147 |  |  |  |
| `0x2C98A7` | `$EC:98A7` | BREATH_OF_FIRE_2_TEXT | 61 | 73 |  |  |  |
| `0x2C98E4` | `$EC:98E4` | BREATH_OF_FIRE_2_TEXT | 224 | 293 |  |  |  |
| `0x2C990C` | `$EC:990C` | BREATH_OF_FIRE_2_TEXT | 184 | 235 |  |  |  |
| `0x2C99C4` | `$EC:99C4` | BREATH_OF_FIRE_2_TEXT | 18 | 22 |  |  |  |
| `0x2C99D6` | `$EC:99D6` | BREATH_OF_FIRE_2_TEXT | 38 | 49 |  |  |  |
| `0x2C99FC` | `$EC:99FC` | BREATH_OF_FIRE_2_TEXT | 35 | 47 |  |  |  |
| `0x2C9A1F` | `$EC:9A1F` | BREATH_OF_FIRE_2_TEXT | 46 | 56 |  |  |  |
| `0x2C9A4D` | `$EC:9A4D` | BREATH_OF_FIRE_2_TEXT | 83 | 102 |  |  |  |
| `0x2C9AA0` | `$EC:9AA0` | BREATH_OF_FIRE_2_TEXT | 17 | 20 |  |  |  |
| `0x2C9AB1` | `$EC:9AB1` | BREATH_OF_FIRE_2_TEXT | 88 | 109 |  |  |  |
| `0x2C9B09` | `$EC:9B09` | BREATH_OF_FIRE_2_TEXT | 90 | 104 |  |  |  |
| `0x2C9B63` | `$EC:9B63` | BREATH_OF_FIRE_2_TEXT | 39 | 61 |  |  |  |
| `0x2C9B8A` | `$EC:9B8A` | BREATH_OF_FIRE_2_TEXT | 88 | 102 |  |  |  |
| `0x2C9BE2` | `$EC:9BE2` | BREATH_OF_FIRE_2_TEXT | 57 | 72 |  |  |  |
| `0x2C9C1B` | `$EC:9C1B` | BREATH_OF_FIRE_2_TEXT | 60 | 82 |  |  |  |
| `0x2C9C57` | `$EC:9C57` | BREATH_OF_FIRE_2_TEXT | 72 | 86 |  |  |  |
| `0x2C9C9F` | `$EC:9C9F` | BREATH_OF_FIRE_2_TEXT | 77 | 95 |  |  |  |
| `0x2C9CEC` | `$EC:9CEC` | BREATH_OF_FIRE_2_TEXT | 64 | 80 |  |  |  |
| `0x2C9D2C` | `$EC:9D2C` | BREATH_OF_FIRE_2_TEXT | 113 | 151 |  |  |  |
| `0x2C9D9D` | `$EC:9D9D` | BREATH_OF_FIRE_2_TEXT | 87 | 109 |  |  |  |
| `0x2C9DF4` | `$EC:9DF4` | BREATH_OF_FIRE_2_TEXT | 33 | 41 |  |  |  |
| `0x2C9E15` | `$EC:9E15` | BREATH_OF_FIRE_2_TEXT | 91 | 117 |  |  |  |
| `0x2C9E70` | `$EC:9E70` | BREATH_OF_FIRE_2_TEXT | 106 | 136 |  |  |  |
| `0x2C9EDA` | `$EC:9EDA` | BREATH_OF_FIRE_2_TEXT | 72 | 83 |  |  |  |
| `0x2C9F22` | `$EC:9F22` | BREATH_OF_FIRE_2_TEXT | 98 | 119 |  |  |  |
| `0x2C9F84` | `$EC:9F84` | BREATH_OF_FIRE_2_TEXT | 58 | 74 |  |  |  |
| `0x2C9FBE` | `$EC:9FBE` | BREATH_OF_FIRE_2_TEXT | 118 | 161 |  |  |  |
| `0x2CA034` | `$EC:A034` | BREATH_OF_FIRE_2_TEXT | 105 | 133 |  |  |  |
| `0x2CA09D` | `$EC:A09D` | BREATH_OF_FIRE_2_TEXT | 10 | 14 |  |  |  |
| `0x2CA0A7` | `$EC:A0A7` | BREATH_OF_FIRE_2_TEXT | 61 | 81 |  |  |  |
| `0x2CA0E4` | `$EC:A0E4` | BREATH_OF_FIRE_2_TEXT | 56 | 63 |  |  |  |
| `0x2CA11C` | `$EC:A11C` | BREATH_OF_FIRE_2_TEXT | 37 | 48 |  |  |  |
| `0x2CA141` | `$EC:A141` | BREATH_OF_FIRE_2_TEXT | 33 | 36 |  |  |  |
| `0x2CA162` | `$EC:A162` | BREATH_OF_FIRE_2_TEXT | 34 | 45 |  |  |  |
| `0x2CA184` | `$EC:A184` | BREATH_OF_FIRE_2_TEXT | 75 | 99 |  |  |  |
| `0x2CA1CF` | `$EC:A1CF` | BREATH_OF_FIRE_2_TEXT | 70 | 93 |  |  |  |
| `0x2CA215` | `$EC:A215` | BREATH_OF_FIRE_2_TEXT | 26 | 37 |  |  |  |
| `0x2CA22F` | `$EC:A22F` | BREATH_OF_FIRE_2_TEXT | 21 | 23 |  |  |  |
| `0x2CA244` | `$EC:A244` | BREATH_OF_FIRE_2_TEXT | 71 | 85 |  |  |  |
| `0x2CA28B` | `$EC:A28B` | BREATH_OF_FIRE_2_TEXT | 96 | 118 |  |  |  |
| `0x2CA2EB` | `$EC:A2EB` | BREATH_OF_FIRE_2_TEXT | 81 | 96 |  |  |  |
| `0x2CA33C` | `$EC:A33C` | BREATH_OF_FIRE_2_TEXT | 74 | 93 |  |  |  |
| `0x2CA386` | `$EC:A386` | BREATH_OF_FIRE_2_TEXT | 102 | 125 |  |  |  |
| `0x2CA3EC` | `$EC:A3EC` | BREATH_OF_FIRE_2_TEXT | 21 | 25 |  |  |  |
| `0x2CA401` | `$EC:A401` | BREATH_OF_FIRE_2_TEXT | 81 | 108 |  |  |  |
| `0x2CA452` | `$EC:A452` | BREATH_OF_FIRE_2_TEXT | 64 | 75 |  |  |  |
| `0x2CA492` | `$EC:A492` | BREATH_OF_FIRE_2_TEXT | 42 | 50 |  |  |  |
| `0x2CA4BC` | `$EC:A4BC` | BREATH_OF_FIRE_2_TEXT | 59 | 72 |  |  |  |
| `0x2CA4F7` | `$EC:A4F7` | BREATH_OF_FIRE_2_TEXT | 75 | 93 |  |  |  |
| `0x2CA542` | `$EC:A542` | BREATH_OF_FIRE_2_TEXT | 68 | 82 |  |  |  |
| `0x2CA586` | `$EC:A586` | BREATH_OF_FIRE_2_TEXT | 79 | 100 |  |  |  |
| `0x2CA5D5` | `$EC:A5D5` | BREATH_OF_FIRE_2_TEXT | 46 | 60 |  |  |  |
| `0x2CA603` | `$EC:A603` | BREATH_OF_FIRE_2_TEXT | 137 | 167 |  |  |  |
| `0x2CA68C` | `$EC:A68C` | BREATH_OF_FIRE_2_TEXT | 74 | 94 |  |  |  |
| `0x2CA6D6` | `$EC:A6D6` | BREATH_OF_FIRE_2_TEXT | 79 | 103 |  |  |  |
| `0x2CA725` | `$EC:A725` | BREATH_OF_FIRE_2_TEXT | 111 | 151 |  |  |  |
| `0x2CA794` | `$EC:A794` | BREATH_OF_FIRE_2_TEXT | 84 | 106 |  |  |  |
| `0x2CA7E8` | `$EC:A7E8` | BREATH_OF_FIRE_2_TEXT | 90 | 123 |  |  |  |
| `0x2CA842` | `$EC:A842` | BREATH_OF_FIRE_2_TEXT | 141 | 177 |  |  |  |
| `0x2CA8CF` | `$EC:A8CF` | BREATH_OF_FIRE_2_TEXT | 101 | 142 |  |  |  |
| `0x2CA934` | `$EC:A934` | BREATH_OF_FIRE_2_TEXT | 84 | 109 |  |  |  |
| `0x2CA988` | `$EC:A988` | BREATH_OF_FIRE_2_TEXT | 49 | 65 |  |  |  |
| `0x2CA9B9` | `$EC:A9B9` | BREATH_OF_FIRE_2_TEXT | 11 | 13 |  |  |  |
| `0x2CA9C4` | `$EC:A9C4` | BREATH_OF_FIRE_2_TEXT | 120 | 160 |  |  |  |
| `0x2CAA3C` | `$EC:AA3C` | BREATH_OF_FIRE_2_TEXT | 61 | 75 |  |  |  |
| `0x2CAA79` | `$EC:AA79` | BREATH_OF_FIRE_2_TEXT | 106 | 151 |  |  |  |
| `0x2CAAD9` | `$EC:AAD9` | BREATH_OF_FIRE_2_TEXT | 10 | 12 |  |  |  |
| `0x2CAAE3` | `$EC:AAE3` | BREATH_OF_FIRE_2_TEXT | 58 | 77 |  |  |  |
| `0x2CAB1D` | `$EC:AB1D` | BREATH_OF_FIRE_2_TEXT | 9 | 10 |  |  |  |
| `0x2CAB26` | `$EC:AB26` | BREATH_OF_FIRE_2_TEXT | 66 | 82 |  |  |  |
| `0x2CAB68` | `$EC:AB68` | BREATH_OF_FIRE_2_TEXT | 25 | 40 |  |  |  |
| `0x2CAB81` | `$EC:AB81` | BREATH_OF_FIRE_2_TEXT | 39 | 61 |  |  |  |
| `0x2CABA8` | `$EC:ABA8` | BREATH_OF_FIRE_2_TEXT | 49 | 60 |  |  |  |
| `0x2CABD9` | `$EC:ABD9` | BREATH_OF_FIRE_2_TEXT | 79 | 102 |  |  |  |
| `0x2CAC28` | `$EC:AC28` | BREATH_OF_FIRE_2_TEXT | 93 | 114 |  |  |  |
| `0x2CAC85` | `$EC:AC85` | BREATH_OF_FIRE_2_TEXT | 60 | 78 |  |  |  |
| `0x2CACC1` | `$EC:ACC1` | BREATH_OF_FIRE_2_TEXT | 76 | 99 |  |  |  |
| `0x2CAD0D` | `$EC:AD0D` | BREATH_OF_FIRE_2_TEXT | 29 | 39 |  |  |  |
| `0x2CAD2A` | `$EC:AD2A` | BREATH_OF_FIRE_2_TEXT | 52 | 75 |  |  |  |
| `0x2CAD5E` | `$EC:AD5E` | BREATH_OF_FIRE_2_TEXT | 27 | 32 |  |  |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
00DC98   297  1056   092C41   468  1664   092E15   477  1696   093766   738  2624
093A48  1431  5088   093FDF  3168 11264   094FB1  2268  8064   09588D   963  3424
095C50   459  1632   0A2589  5913 21024   0A3CC8  2529  8992   0A46A9  2601  9248
0A5101  2394  8512   0A5A5B  1755  6240   0A615C  1917  6816   0A68D9  3735 13280
0A778B  2007  7136   0A7F7E  1863  6624   0A86E1  1989  7072   0A8ECC  1413  5024
0A9451  1260  4480   0A9963  2322  8256   0AA287   828  2944   0AA5DE  1791  6368
0AACF9  4077 14496   0ABD1E  2745  9760   0AC7D7   882  3136   0ACB6F  2259  8032
0AD442  1674  5952   0ADAF2  2367  8416   0AE431  2718  9664   0AEEEB  3690 13120
0AFD70  2682  9536   0B0805  1944  6912   0B0FC2   864  3072   0B1322  1125  4000
0B17BF   828  2944   0B1AFB  1332  4736   0B204A  5859 20832   0B3749  5004 17792
0B4AFA  3708 13184   0B5976  1332  4736   0B5EC5  6732 23936   0B7D5B  4599 16352
0B939C  4599 16352   0BA5AE  6714 23872   0BD270  6678 23744   17AA46   504  1792
1A43C3   315  1120   221993   342  1216   229C40   270   960
```
