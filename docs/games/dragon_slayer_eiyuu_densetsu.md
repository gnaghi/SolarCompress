# Dragon Slayer - Eiyuu Densetsu (Japan)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `70BBA233` |
| SHA-1 | `2fbc7d0b48f6017d4a2d65b3c37032ad708a6255` |
| Mapping | LoROM |
| Listed in "Blocks" below | 284 blocks, 69517 bytes (7 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_DRAGON_SLAYER` | 105 | `$80:F1B5` | 284 | 69517 | 318248 | maps: tiles, then attributes, in pairs |
| `SC_SNES_BRR` | 114 | sound chip | 7 | 10557 | 37536 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Table `$8F:EC58`: pairs of 3-byte pointers, one pair per map. Its first two pointers lead to raw data and are not listed.
- Values are 9 bits wide, returned here as 16-bit words.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x07EC5E` | `$8F:EC5E` | 3 | 284 | 284 |

## Not covered

- The data near `0x0A0000` is not compressed; its purpose is not known.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x06FE00` | `$8D:FE00` | DRAGON_SLAYER | 71 | 576 |  | `0x07EC64` |
| `0x06FE47` | `$8D:FE47` | DRAGON_SLAYER | 188 | 2048 |  | `0x07EC70` |
| `0x06FF04` | `$8D:FF04` | DRAGON_SLAYER | 40 | 324 |  | `0x07EC76` |
| `0x06FF2C` | `$8D:FF2C` | DRAGON_SLAYER | 101 | 1408 |  | `0x07EC7C` |
| `0x06FF92` | `$8D:FF92` | DRAGON_SLAYER | 22 | 198 |  | `0x07EC8E` |
| `0x06FFA8` | `$8D:FFA8` | DRAGON_SLAYER | 24 | 198 |  | `0x07EC94` |
| `0x06FFC0` | `$8D:FFC0` | DRAGON_SLAYER | 61 | 704 |  | `0x07ECA0` |
| `0x07EFB2` | `$8F:EFB2` | DRAGON_SLAYER | 21 | 198 |  | `0x07EC88` |
| `0x09A3FC` | `$93:A3FC` | DRAGON_SLAYER | 246 | 2048 |  | `0x07EC5E` |
| `0x09A4F2` | `$93:A4F2` | DRAGON_SLAYER | 322 | 2048 |  | `0x07EC6A` |
| `0x09A634` | `$93:A634` | DRAGON_SLAYER | 137 | 1408 |  | `0x07EC82` |
| `0x09A6BD` | `$93:A6BD` | DRAGON_SLAYER | 338 | 1536 |  | `0x07EC9A` |
| `0x09A80F` | `$93:A80F` | DRAGON_SLAYER | 135 | 324 |  | `0x07EC79` |
| `0x0A758F` | `$94:F58F` | DRAGON_SLAYER | 241 | 2048 |  | `0x07ECA6` |
| `0x0A7680` | `$94:F680` | DRAGON_SLAYER | 240 | 2048 |  | `0x07ECAC` |
| `0x0A7770` | `$94:F770` | DRAGON_SLAYER | 238 | 2048 |  | `0x07ECB2` |
| `0x0A785E` | `$94:F85E` | DRAGON_SLAYER | 51 | 198 |  | `0x07ECB8` |
| `0x0A7891` | `$94:F891` | DRAGON_SLAYER | 120 | 1280 |  | `0x07ECBE` |
| `0x0A7909` | `$94:F909` | DRAGON_SLAYER | 50 | 198 |  | `0x07ECC4` |
| `0x0A793B` | `$94:F93B` | DRAGON_SLAYER | 220 | 2048 |  | `0x07ECCA` |
| `0x0A7A17` | `$94:FA17` | DRAGON_SLAYER | 218 | 1792 |  | `0x07ECD0` |
| `0x0A7AF1` | `$94:FAF1` | DRAGON_SLAYER | 37 | 432 |  | `0x07ECD6` |
| `0x0A7B16` | `$94:FB16` | DRAGON_SLAYER | 47 | 198 |  | `0x07ECDC` |
| `0x0A7B45` | `$94:FB45` | DRAGON_SLAYER | 55 | 512 |  | `0x07ECE2` |
| `0x0A7B7D` | `$94:FB7D` | DRAGON_SLAYER | 50 | 480 |  | `0x07ECE8` |
| `0x0A7BAF` | `$94:FBAF` | DRAGON_SLAYER | 52 | 480 |  | `0x07ECEE` |
| `0x0A7BE3` | `$94:FBE3` | DRAGON_SLAYER | 47 | 480 |  | `0x07ECF4` |
| `0x0A7C12` | `$94:FC12` | DRAGON_SLAYER | 315 | 2048 |  | `0x07ECFA` |
| `0x0A7D4E` | `$94:FD4E` | DRAGON_SLAYER | 281 | 2048 |  | `0x07ED00` |
| `0x0A7E67` | `$94:FE67` | DRAGON_SLAYER | 76 | 672 |  | `0x07ED06` |
| `0x0A7EB3` | `$94:FEB3` | DRAGON_SLAYER | 89 | 768 |  | `0x07ED0C` |
| `0x0A7F0C` | `$94:FF0C` | DRAGON_SLAYER | 183 | 1920 |  | `0x07ED12` |
| `0x0A8000` | `$95:8000` | DRAGON_SLAYER | 677 | 2048 |  | `0x07EC61` |
| `0x0A82A5` | `$95:82A5` | DRAGON_SLAYER | 245 | 576 |  | `0x07EC67` |
| `0x0A839A` | `$95:839A` | DRAGON_SLAYER | 763 | 2048 |  | `0x07EC6D` |
| `0x0A8695` | `$95:8695` | DRAGON_SLAYER | 748 | 2048 |  | `0x07EC73` |
| `0x0A8981` | `$95:8981` | DRAGON_SLAYER | 387 | 1408 |  | `0x07EC7F` |
| `0x0A8B04` | `$95:8B04` | DRAGON_SLAYER | 472 | 1408 |  | `0x07EC85` |
| `0x0A8CDD` | `$95:8CDD` | DRAGON_SLAYER | 55 | 198 |  | `0x07EC8B` |
| `0x0A8D14` | `$95:8D14` | DRAGON_SLAYER | 65 | 198 |  | `0x07EC91` |
| `0x0A8D55` | `$95:8D55` | DRAGON_SLAYER | 70 | 198 |  | `0x07EC97` |
| `0x0A8D9B` | `$95:8D9B` | DRAGON_SLAYER | 530 | 1536 |  | `0x07EC9D` |
| `0x0A8FAD` | `$95:8FAD` | DRAGON_SLAYER | 145 | 704 |  | `0x07ECA3` |
| `0x0A903E` | `$95:903E` | DRAGON_SLAYER | 797 | 2048 |  | `0x07ECA9` |
| `0x0A935B` | `$95:935B` | DRAGON_SLAYER | 634 | 2048 |  | `0x07ECAF` |
| `0x0A95D6` | `$95:95D6` | DRAGON_SLAYER | 606 | 2048 |  | `0x07ECB5` |
| `0x0A9834` | `$95:9834` | DRAGON_SLAYER | 77 | 198 |  | `0x07ECBB` |
| `0x0A9881` | `$95:9881` | DRAGON_SLAYER | 392 | 1280 |  | `0x07ECC1` |
| `0x0A9A09` | `$95:9A09` | DRAGON_SLAYER | 74 | 198 |  | `0x07ECC7` |
| `0x0A9A53` | `$95:9A53` | DRAGON_SLAYER | 630 | 2048 |  | `0x07ECCD` |
| `0x0A9CC9` | `$95:9CC9` | DRAGON_SLAYER | 657 | 1792 |  | `0x07ECD3` |
| `0x0A9F5A` | `$95:9F5A` | DRAGON_SLAYER | 108 | 432 |  | `0x07ECD9` |
| `0x0A9FC6` | `$95:9FC6` | DRAGON_SLAYER | 69 | 198 |  | `0x07ECDF` |
| `0x0AA00B` | `$95:A00B` | DRAGON_SLAYER | 189 | 512 |  | `0x07ECE5` |
| `0x0AA0C8` | `$95:A0C8` | DRAGON_SLAYER | 177 | 480 |  | `0x07ECEB` |
| `0x0AA179` | `$95:A179` | DRAGON_SLAYER | 176 | 480 |  | `0x07ECF1` |
| `0x0AA229` | `$95:A229` | DRAGON_SLAYER | 162 | 480 |  | `0x07ECF7` |
| `0x0AA2CB` | `$95:A2CB` | DRAGON_SLAYER | 756 | 2048 |  | `0x07ECFD` |
| `0x0AA5BF` | `$95:A5BF` | DRAGON_SLAYER | 707 | 2048 |  | `0x07ED03` |
| `0x0AA882` | `$95:A882` | DRAGON_SLAYER | 155 | 672 |  | `0x07ED09` |
| `0x0AA91D` | `$95:A91D` | DRAGON_SLAYER | 251 | 768 |  | `0x07ED0F` |
| `0x0AAA18` | `$95:AA18` | DRAGON_SLAYER | 512 | 1920 |  | `0x07ED15` |
| `0x0AAC18` | `$95:AC18` | DRAGON_SLAYER | 310 | 1560 |  | `0x07ED1B` |
| `0x0AAD4F` | `$95:AD4F` | DRAGON_SLAYER | 78 | 198 |  | `0x07ED21` |
| `0x0AAD9D` | `$95:AD9D` | DRAGON_SLAYER | 108 | 442 |  | `0x07ED27` |
| `0x0AAE09` | `$95:AE09` | DRAGON_SLAYER | 211 | 1080 |  | `0x07ED2D` |
| `0x0AAEDC` | `$95:AEDC` | DRAGON_SLAYER | 198 | 896 |  | `0x07ED33` |
| `0x0AAFA2` | `$95:AFA2` | DRAGON_SLAYER | 694 | 2048 |  | `0x07ED39` |
| `0x0AB258` | `$95:B258` | DRAGON_SLAYER | 525 | 2048 |  | `0x07ED3F` |
| `0x0AB466` | `$95:B466` | DRAGON_SLAYER | 755 | 2048 |  | `0x07ED45` |
| `0x0AB759` | `$95:B759` | DRAGON_SLAYER | 77 | 198 |  | `0x07ED4B` |
| `0x0AB7A6` | `$95:B7A6` | DRAGON_SLAYER | 103 | 234 |  | `0x07ED51` |
| `0x0AB80D` | `$95:B80D` | DRAGON_SLAYER | 78 | 198 |  | `0x07ED57` |
| `0x0AB85B` | `$95:B85B` | DRAGON_SLAYER | 749 | 2048 |  | `0x07ED5D` |
| `0x0ABB48` | `$95:BB48` | DRAGON_SLAYER | 369 | 1344 |  | `0x07ED63` |
| `0x0ABCB9` | `$95:BCB9` | DRAGON_SLAYER | 705 | 2048 |  | `0x07ED69` |
| `0x0ABF7A` | `$95:BF7A` | DRAGON_SLAYER | 622 | 2048 |  | `0x07ED6F` |
| `0x0AC1E8` | `$95:C1E8` | DRAGON_SLAYER | 726 | 2048 |  | `0x07ED75` |
| `0x0AC4BE` | `$95:C4BE` | DRAGON_SLAYER | 545 | 1728 |  | `0x07ED7B` |
| `0x0AC6DF` | `$95:C6DF` | DRAGON_SLAYER | 220 | 1088 |  | `0x07ED81` |
| `0x0AC7BB` | `$95:C7BB` | DRAGON_SLAYER | 726 | 2048 |  | `0x07ED87` |
| `0x0ACA91` | `$95:CA91` | DRAGON_SLAYER | 608 | 1408 |  | `0x07ED8D` |
| `0x0ACCF1` | `$95:CCF1` | DRAGON_SLAYER | 209 | 576 |  | `0x07ED93` |
| `0x0ACDC3` | `$95:CDC3` | DRAGON_SLAYER | 367 | 1024 |  | `0x07ED99` |
| `0x0ACF32` | `$95:CF32` | DRAGON_SLAYER | 68 | 198 |  | `0x07ED9F` |
| `0x0ACF76` | `$95:CF76` | DRAGON_SLAYER | 395 | 1024 |  | `0x07EDA5` |
| `0x0AD101` | `$95:D101` | DRAGON_SLAYER | 186 | 640 |  | `0x07EDAB` |
| `0x0AD1BB` | `$95:D1BB` | DRAGON_SLAYER | 251 | 640 |  | `0x07EDB1` |
| `0x0AD2B6` | `$95:D2B6` | DRAGON_SLAYER | 284 | 1024 |  | `0x07EDB7` |
| `0x0AD3D2` | `$95:D3D2` | DRAGON_SLAYER | 127 | 396 |  | `0x07EDBD` |
| `0x0AD451` | `$95:D451` | DRAGON_SLAYER | 843 | 2048 |  | `0x07EDC3` |
| `0x0AD79C` | `$95:D79C` | DRAGON_SLAYER | 609 | 2048 |  | `0x07EDC9` |
| `0x0AD9FD` | `$95:D9FD` | DRAGON_SLAYER | 363 | 1024 |  | `0x07EDCF` |
| `0x0ADB68` | `$95:DB68` | DRAGON_SLAYER | 382 | 1088 |  | `0x07EDD5` |
| `0x0ADCE6` | `$95:DCE6` | DRAGON_SLAYER | 199 | 512 |  | `0x07EDDB` |
| `0x0ADDAE` | `$95:DDAE` | DRAGON_SLAYER | 160 | 480 |  | `0x07EDE1` |
| `0x0ADE4F` | `$95:DE4F` | DRAGON_SLAYER | 166 | 480 |  | `0x07EDE7` |
| `0x0ADEF5` | `$95:DEF5` | DRAGON_SLAYER | 188 | 480 |  | `0x07EDED` |
| `0x0ADFB1` | `$95:DFB1` | DRAGON_SLAYER | 719 | 2048 |  | `0x07EDF3` |
| `0x0AE280` | `$95:E280` | DRAGON_SLAYER | 709 | 2048 |  | `0x07EDF9` |
| `0x0AE545` | `$95:E545` | DRAGON_SLAYER | 159 | 760 |  | `0x07EDFF` |
| `0x0AE5E4` | `$95:E5E4` | DRAGON_SLAYER | 87 | 364 |  | `0x07EE05` |
| `0x0AE63B` | `$95:E63B` | DRAGON_SLAYER | 595 | 2048 |  | `0x07EE0B` |
| `0x0AE88E` | `$95:E88E` | DRAGON_SLAYER | 678 | 2048 |  | `0x07EE11` |
| `0x0AEB34` | `$95:EB34` | DRAGON_SLAYER | 580 | 2048 |  | `0x07EE17` |
| `0x0AED78` | `$95:ED78` | DRAGON_SLAYER | 657 | 2048 |  | `0x07EE1D` |
| `0x0AF00A` | `$95:F00A` | DRAGON_SLAYER | 659 | 2048 |  | `0x07EE23` |
| `0x0AF29D` | `$95:F29D` | DRAGON_SLAYER | 514 | 1408 |  | `0x07EE29` |
| `0x0AF49F` | `$95:F49F` | DRAGON_SLAYER | 573 | 2048 |  | `0x07EE2F` |
| `0x0AF6DD` | `$95:F6DD` | DRAGON_SLAYER | 458 | 1344 |  | `0x07EE35` |
| `0x0AF8A7` | `$95:F8A7` | DRAGON_SLAYER | 155 | 418 |  | `0x07EE3B` |
| `0x0AF942` | `$95:F942` | DRAGON_SLAYER | 80 | 242 |  | `0x07EE41` |
| `0x0AF992` | `$95:F992` | DRAGON_SLAYER | 218 | 640 |  | `0x07EE47` |
| `0x0AFA6C` | `$95:FA6C` | DRAGON_SLAYER | 204 | 598 |  | `0x07EE4D` |
| `0x0AFB38` | `$95:FB38` | DRAGON_SLAYER | 91 | 330 |  | `0x07EE53` |
| `0x0AFB93` | `$95:FB93` | DRAGON_SLAYER | 794 | 2048 |  | `0x07EE59` |
| `0x0AFEAD` | `$95:FEAD` | DRAGON_SLAYER | 140 | 1560 |  | `0x07ED18` |
| `0x0B0000` | `$96:8000` | DRAGON_SLAYER | 48 | 198 |  | `0x07ED1E` |
| `0x0B0030` | `$96:8030` | DRAGON_SLAYER | 49 | 442 |  | `0x07ED24` |
| `0x0B0061` | `$96:8061` | DRAGON_SLAYER | 202 | 1080 |  | `0x07ED2A` |
| `0x0B012C` | `$96:812C` | DRAGON_SLAYER | 101 | 896 |  | `0x07ED30` |
| `0x0B0191` | `$96:8191` | DRAGON_SLAYER | 194 | 2048 |  | `0x07ED36` |
| `0x0B0253` | `$96:8253` | DRAGON_SLAYER | 195 | 2048 |  | `0x07ED3C` |
| `0x0B0316` | `$96:8316` | DRAGON_SLAYER | 348 | 2048 |  | `0x07ED42` |
| `0x0B0472` | `$96:8472` | DRAGON_SLAYER | 50 | 198 |  | `0x07ED48` |
| `0x0B04A4` | `$96:84A4` | DRAGON_SLAYER | 79 | 234 |  | `0x07ED4E` |
| `0x0B04F3` | `$96:84F3` | DRAGON_SLAYER | 50 | 198 |  | `0x07ED54` |
| `0x0B0525` | `$96:8525` | DRAGON_SLAYER | 243 | 2048 |  | `0x07ED5A` |
| `0x0B0618` | `$96:8618` | DRAGON_SLAYER | 105 | 1344 |  | `0x07ED60` |
| `0x0B0681` | `$96:8681` | DRAGON_SLAYER | 326 | 2048 |  | `0x07ED66` |
| `0x0B07C7` | `$96:87C7` | DRAGON_SLAYER | 223 | 2048 |  | `0x07ED6C` |
| `0x0B08A6` | `$96:88A6` | DRAGON_SLAYER | 214 | 2048 |  | `0x07ED72` |
| `0x0B097C` | `$96:897C` | DRAGON_SLAYER | 186 | 1728 |  | `0x07ED78` |
| `0x0B0A36` | `$96:8A36` | DRAGON_SLAYER | 77 | 1088 |  | `0x07ED7E` |
| `0x0B0A84` | `$96:8A84` | DRAGON_SLAYER | 360 | 2048 |  | `0x07ED84` |
| `0x0B0BED` | `$96:8BED` | DRAGON_SLAYER | 175 | 1408 |  | `0x07ED8A` |
| `0x0B0C9D` | `$96:8C9D` | DRAGON_SLAYER | 61 | 576 |  | `0x07ED90` |
| `0x0B0CDA` | `$96:8CDA` | DRAGON_SLAYER | 102 | 1024 |  | `0x07ED96` |
| `0x0B0D40` | `$96:8D40` | DRAGON_SLAYER | 26 | 198 |  | `0x07ED9C` |
| `0x0B0D5A` | `$96:8D5A` | DRAGON_SLAYER | 90 | 1024 |  | `0x07EDA2` |
| `0x0B0DB4` | `$96:8DB4` | DRAGON_SLAYER | 58 | 640 |  | `0x07EDA8` |
| `0x0B0DEE` | `$96:8DEE` | DRAGON_SLAYER | 57 | 640 |  | `0x07EDAE` |
| `0x0B0E27` | `$96:8E27` | DRAGON_SLAYER | 90 | 1024 |  | `0x07EDB4` |
| `0x0B0E81` | `$96:8E81` | DRAGON_SLAYER | 45 | 396 |  | `0x07EDBA` |
| `0x0B0EAF` | `$96:8EAF` | DRAGON_SLAYER | 251 | 2048 |  | `0x07EDC0` |
| `0x0B0FAA` | `$96:8FAA` | DRAGON_SLAYER | 405 | 2048 |  | `0x07EDC6` |
| `0x0B113F` | `$96:913F` | DRAGON_SLAYER | 227 | 1024 |  | `0x07EDCC` |
| `0x0B1222` | `$96:9222` | DRAGON_SLAYER | 185 | 1088 |  | `0x07EDD2` |
| `0x0B12DB` | `$96:92DB` | DRAGON_SLAYER | 55 | 512 |  | `0x07EDD8` |
| `0x0B1312` | `$96:9312` | DRAGON_SLAYER | 47 | 480 |  | `0x07EDDE` |
| `0x0B1341` | `$96:9341` | DRAGON_SLAYER | 47 | 480 |  | `0x07EDE4` |
| `0x0B1370` | `$96:9370` | DRAGON_SLAYER | 48 | 480 |  | `0x07EDEA` |
| `0x0B13A0` | `$96:93A0` | DRAGON_SLAYER | 284 | 2048 |  | `0x07EDF0` |
| `0x0B14BC` | `$96:94BC` | DRAGON_SLAYER | 265 | 2048 |  | `0x07EDF6` |
| `0x0B15C5` | `$96:95C5` | DRAGON_SLAYER | 72 | 760 |  | `0x07EDFC` |
| `0x0B160D` | `$96:960D` | DRAGON_SLAYER | 42 | 364 |  | `0x07EE02` |
| `0x0B1637` | `$96:9637` | DRAGON_SLAYER | 234 | 2048 |  | `0x07EE08` |
| `0x0B1721` | `$96:9721` | DRAGON_SLAYER | 261 | 2048 |  | `0x07EE0E` |
| `0x0B1826` | `$96:9826` | DRAGON_SLAYER | 224 | 2048 |  | `0x07EE14` |
| `0x0B1906` | `$96:9906` | DRAGON_SLAYER | 213 | 2048 |  | `0x07EE1A` |
| `0x0B19DB` | `$96:99DB` | DRAGON_SLAYER | 238 | 2048 |  | `0x07EE20` |
| `0x0B1AC9` | `$96:9AC9` | DRAGON_SLAYER | 176 | 1408 |  | `0x07EE26` |
| `0x0B1B79` | `$96:9B79` | DRAGON_SLAYER | 195 | 2048 |  | `0x07EE2C` |
| `0x0B1C3C` | `$96:9C3C` | DRAGON_SLAYER | 123 | 1344 |  | `0x07EE32` |
| `0x0B1CB7` | `$96:9CB7` | DRAGON_SLAYER | 46 | 418 |  | `0x07EE38` |
| `0x0B1CE5` | `$96:9CE5` | DRAGON_SLAYER | 26 | 242 |  | `0x07EE3E` |
| `0x0B1CFF` | `$96:9CFF` | DRAGON_SLAYER | 60 | 640 |  | `0x07EE44` |
| `0x0B1D3B` | `$96:9D3B` | DRAGON_SLAYER | 58 | 598 |  | `0x07EE4A` |
| `0x0B1D75` | `$96:9D75` | DRAGON_SLAYER | 32 | 330 |  | `0x07EE50` |
| `0x0B1D95` | `$96:9D95` | DRAGON_SLAYER | 403 | 2048 |  | `0x07EE56` |
| `0x0B1F28` | `$96:9F28` | DRAGON_SLAYER | 187 | 2048 |  | `0x07EE5C` |
| `0x0B1FE3` | `$96:9FE3` | DRAGON_SLAYER | 48 | 512 |  | `0x07EE62` |
| `0x0B2014` | `$96:A014` | DRAGON_SLAYER | 54 | 512 |  | `0x07EE68` |
| `0x0B204B` | `$96:A04B` | DRAGON_SLAYER | 47 | 512 |  | `0x07EE6E` |
| `0x0B207A` | `$96:A07A` | DRAGON_SLAYER | 28 | 264 |  | `0x07EE74` |
| `0x0B2096` | `$96:A096` | DRAGON_SLAYER | 155 | 2048 |  | `0x07EE7A` |
| `0x0B2132` | `$96:A132` | DRAGON_SLAYER | 214 | 2048 |  | `0x07EE80` |
| `0x0B2208` | `$96:A208` | DRAGON_SLAYER | 230 | 2048 |  | `0x07EE86` |
| `0x0B22EE` | `$96:A2EE` | DRAGON_SLAYER | 236 | 2048 |  | `0x07EE8C` |
| `0x0B23DA` | `$96:A3DA` | DRAGON_SLAYER | 201 | 2048 |  | `0x07EE92` |
| `0x0B24A3` | `$96:A4A3` | DRAGON_SLAYER | 57 | 768 |  | `0x07EE98` |
| `0x0B24DD` | `$96:A4DD` | DRAGON_SLAYER | 62 | 704 |  | `0x07EE9E` |
| `0x0B251B` | `$96:A51B` | DRAGON_SLAYER | 21 | 240 |  | `0x07EEA4` |
| `0x0B2530` | `$96:A530` | DRAGON_SLAYER | 198 | 2048 |  | `0x07EEAA` |
| `0x0B25F6` | `$96:A5F6` | DRAGON_SLAYER | 48 | 600 |  | `0x07EEB0` |
| `0x0B2627` | `$96:A627` | DRAGON_SLAYER | 106 | 1088 |  | `0x07EEB6` |
| `0x0B2692` | `$96:A692` | DRAGON_SLAYER | 93 | 1024 |  | `0x07EEBC` |
| `0x0B26EF` | `$96:A6EF` | DRAGON_SLAYER | 100 | 1024 |  | `0x07EEC2` |
| `0x0B2753` | `$96:A753` | DRAGON_SLAYER | 107 | 1024 |  | `0x07EEC8` |
| `0x0B27BF` | `$96:A7BF` | DRAGON_SLAYER | 43 | 380 |  | `0x07EECE` |
| `0x0B27EA` | `$96:A7EA` | DRAGON_SLAYER | 70 | 840 |  | `0x07EED4` |
| `0x0B2830` | `$96:A830` | DRAGON_SLAYER | 38 | 330 |  | `0x07EEDA` |
| `0x0B2856` | `$96:A856` | DRAGON_SLAYER | 144 | 1536 |  | `0x07EEE0` |
| `0x0B28E7` | `$96:A8E7` | DRAGON_SLAYER | 154 | 1728 |  | `0x07EEE6` |
| `0x0B2981` | `$96:A981` | DRAGON_SLAYER | 81 | 960 |  | `0x07EEEC` |
| `0x0B29D2` | `$96:A9D2` | DRAGON_SLAYER | 178 | 2048 |  | `0x07EEF2` |
| `0x0B2A84` | `$96:AA84` | DRAGON_SLAYER | 66 | 594 |  | `0x07EEF8` |
| `0x0B2AC6` | `$96:AAC6` | DRAGON_SLAYER | 135 | 1408 |  | `0x07EEFE` |
| `0x0B2B4D` | `$96:AB4D` | DRAGON_SLAYER | 68 | 864 |  | `0x07EF04` |
| `0x0B2B91` | `$96:AB91` | DRAGON_SLAYER | 54 | 576 |  | `0x07EF0A` |
| `0x0B2BC8` | `$96:ABC8` | DRAGON_SLAYER | 65 | 704 |  | `0x07EF10` |
| `0x0B2C09` | `$96:AC09` | DRAGON_SLAYER | 186 | 2048 |  | `0x07EF16` |
| `0x0B2CC4` | `$96:ACC4` | DRAGON_SLAYER | 174 | 2048 |  | `0x07EF1C` |
| `0x0B2D72` | `$96:AD72` | DRAGON_SLAYER | 158 | 2048 |  | `0x07EF22` |
| `0x0B2E11` | `$96:AE11` | DRAGON_SLAYER | 112 | 1344 |  | `0x07EF28` |
| `0x0B2E81` | `$96:AE81` | DRAGON_SLAYER | 66 | 704 |  | `0x07EF2E` |
| `0x0B2EC3` | `$96:AEC3` | DRAGON_SLAYER | 23 | 242 |  | `0x07EF34` |
| `0x0B2EDA` | `$96:AEDA` | DRAGON_SLAYER | 23 | 242 |  | `0x07EF3A` |
| `0x0B2EF1` | `$96:AEF1` | DRAGON_SLAYER | 183 | 2048 |  | `0x07EF40` |
| `0x0B2FA8` | `$96:AFA8` | DRAGON_SLAYER | 119 | 1152 |  | `0x07EF46` |
| `0x0B3020` | `$96:B020` | DRAGON_SLAYER | 90 | 896 |  | `0x07EF4C` |
| `0x0B307B` | `$96:B07B` | DRAGON_SLAYER | 176 | 2048 |  | `0x07EF52` |
| `0x0B312B` | `$96:B12B` | DRAGON_SLAYER | 200 | 2048 |  | `0x07EF58` |
| `0x0B31F4` | `$96:B1F4` | DRAGON_SLAYER | 22 | 198 |  | `0x07EF5E` |
| `0x0B320A` | `$96:B20A` | DRAGON_SLAYER | 22 | 198 |  | `0x07EF64` |
| `0x0B3220` | `$96:B220` | DRAGON_SLAYER | 22 | 198 |  | `0x07EF6A` |
| `0x0B3236` | `$96:B236` | DRAGON_SLAYER | 26 | 216 |  | `0x07EF70` |
| `0x0B3250` | `$96:B250` | DRAGON_SLAYER | 64 | 510 |  | `0x07EF76` |
| `0x0B3290` | `$96:B290` | DRAGON_SLAYER | 34 | 320 |  | `0x07EF7C` |
| `0x0B32B2` | `$96:B2B2` | DRAGON_SLAYER | 34 | 340 |  | `0x07EF82` |
| `0x0B32D4` | `$96:B2D4` | DRAGON_SLAYER | 102 | 850 |  | `0x07EF88` |
| `0x0B333A` | `$96:B33A` | DRAGON_SLAYER | 26 | 242 |  | `0x07EF8E` |
| `0x0B3354` | `$96:B354` | DRAGON_SLAYER | 256 | 2048 |  | `0x07EF94` |
| `0x0B3455` | `$96:B455` | DRAGON_SLAYER | 90 | 1024 |  | `0x07EF9A` |
| `0x0B34AF` | `$96:B4AF` | DRAGON_SLAYER | 57 | 640 |  | `0x07EFA0` |
| `0x0B34E8` | `$96:B4E8` | DRAGON_SLAYER | 90 | 1024 |  | `0x07EFA6` |
| `0x0B3542` | `$96:B542` | DRAGON_SLAYER | 38 | 504 |  | `0x07EFAC` |
| `0x0B3568` | `$96:B568` | DRAGON_SLAYER | 689 | 2048 |  | `0x07EE5F` |
| `0x0B3819` | `$96:B819` | DRAGON_SLAYER | 217 | 512 |  | `0x07EE65` |
| `0x0B38F3` | `$96:B8F3` | DRAGON_SLAYER | 221 | 512 |  | `0x07EE6B` |
| `0x0B39D1` | `$96:B9D1` | DRAGON_SLAYER | 218 | 512 |  | `0x07EE71` |
| `0x0B3AAB` | `$96:BAAB` | DRAGON_SLAYER | 74 | 264 |  | `0x07EE77` |
| `0x0B3AF5` | `$96:BAF5` | DRAGON_SLAYER | 626 | 2048 |  | `0x07EE7D` |
| `0x0B3D67` | `$96:BD67` | DRAGON_SLAYER | 507 | 2048 |  | `0x07EE83` |
| `0x0B3F62` | `$96:BF62` | DRAGON_SLAYER | 810 | 2048 |  | `0x07EE89` |
| `0x0B428C` | `$96:C28C` | DRAGON_SLAYER | 854 | 2048 |  | `0x07EE8F` |
| `0x0B45E3` | `$96:C5E3` | DRAGON_SLAYER | 598 | 2048 |  | `0x07EE95` |
| `0x0B4839` | `$96:C839` | DRAGON_SLAYER | 180 | 768 |  | `0x07EE9B` |
| `0x0B48ED` | `$96:C8ED` | DRAGON_SLAYER | 191 | 704 |  | `0x07EEA1` |
| `0x0B49AC` | `$96:C9AC` | DRAGON_SLAYER | 72 | 240 |  | `0x07EEA7` |
| `0x0B49F4` | `$96:C9F4` | DRAGON_SLAYER | 600 | 2048 |  | `0x07EEAD` |
| `0x0B4C4D` | `$96:CC4D` | DRAGON_SLAYER | 238 | 600 |  | `0x07EEB3` |
| `0x0B4D3B` | `$96:CD3B` | DRAGON_SLAYER | 369 | 1088 |  | `0x07EEB9` |
| `0x0B4EAD` | `$96:CEAD` | DRAGON_SLAYER | 355 | 1024 |  | `0x07EEBF` |
| `0x0B5010` | `$96:D010` | DRAGON_SLAYER | 378 | 1024 |  | `0x07EEC5` |
| `0x0B518A` | `$96:D18A` | DRAGON_SLAYER | 328 | 1024 |  | `0x07EECB` |
| `0x0B52D2` | `$96:D2D2` | DRAGON_SLAYER | 154 | 380 |  | `0x07EED1` |
| `0x0B536C` | `$96:D36C` | DRAGON_SLAYER | 198 | 840 |  | `0x07EED7` |
| `0x0B5432` | `$96:D432` | DRAGON_SLAYER | 132 | 330 |  | `0x07EEDD` |
| `0x0B54B6` | `$96:D4B6` | DRAGON_SLAYER | 487 | 1536 |  | `0x07EEE3` |
| `0x0B569E` | `$96:D69E` | DRAGON_SLAYER | 593 | 1728 |  | `0x07EEE9` |
| `0x0B58EF` | `$96:D8EF` | DRAGON_SLAYER | 203 | 960 |  | `0x07EEEF` |
| `0x0B59BB` | `$96:D9BB` | DRAGON_SLAYER | 476 | 2048 |  | `0x07EEF5` |
| `0x0B5B97` | `$96:DB97` | DRAGON_SLAYER | 131 | 594 |  | `0x07EEFB` |
| `0x0B5C1A` | `$96:DC1A` | DRAGON_SLAYER | 371 | 1408 |  | `0x07EF01` |
| `0x0B5D8D` | `$96:DD8D` | DRAGON_SLAYER | 134 | 864 |  | `0x07EF07` |
| `0x0B5E13` | `$96:DE13` | DRAGON_SLAYER | 157 | 576 |  | `0x07EF0D` |
| `0x0B5EB0` | `$96:DEB0` | DRAGON_SLAYER | 251 | 704 |  | `0x07EF13` |
| `0x0B5FAB` | `$96:DFAB` | DRAGON_SLAYER | 679 | 2048 |  | `0x07EF19` |
| `0x0B6253` | `$96:E253` | DRAGON_SLAYER | 741 | 2048 |  | `0x07EF1F` |
| `0x0B6538` | `$96:E538` | DRAGON_SLAYER | 662 | 2048 |  | `0x07EF25` |
| `0x0B67CE` | `$96:E7CE` | DRAGON_SLAYER | 474 | 1344 |  | `0x07EF2B` |
| `0x0B69A9` | `$96:E9A9` | DRAGON_SLAYER | 248 | 704 |  | `0x07EF31` |
| `0x0B6AA1` | `$96:EAA1` | DRAGON_SLAYER | 47 | 242 |  | `0x07EF37` |
| `0x0B6AD0` | `$96:EAD0` | DRAGON_SLAYER | 47 | 242 |  | `0x07EF3D` |
| `0x0B6AFF` | `$96:EAFF` | DRAGON_SLAYER | 720 | 2048 |  | `0x07EF43` |
| `0x0B6DD0` | `$96:EDD0` | DRAGON_SLAYER | 331 | 1152 |  | `0x07EF49` |
| `0x0B6F1B` | `$96:EF1B` | DRAGON_SLAYER | 315 | 896 |  | `0x07EF4F` |
| `0x0B7056` | `$96:F056` | DRAGON_SLAYER | 612 | 2048 |  | `0x07EF55` |
| `0x0B72BB` | `$96:F2BB` | DRAGON_SLAYER | 704 | 2048 |  | `0x07EF5B` |
| `0x0B757C` | `$96:F57C` | DRAGON_SLAYER | 50 | 198 |  | `0x07EF61` |
| `0x0B75AE` | `$96:F5AE` | DRAGON_SLAYER | 50 | 198 |  | `0x07EF67` |
| `0x0B75E0` | `$96:F5E0` | DRAGON_SLAYER | 50 | 198 |  | `0x07EF6D` |
| `0x0B7612` | `$96:F612` | DRAGON_SLAYER | 67 | 216 |  | `0x07EF73` |
| `0x0B7656` | `$96:F656` | DRAGON_SLAYER | 180 | 510 |  | `0x07EF79` |
| `0x0B770A` | `$96:F70A` | DRAGON_SLAYER | 97 | 320 |  | `0x07EF7F` |
| `0x0B776B` | `$96:F76B` | DRAGON_SLAYER | 102 | 340 |  | `0x07EF85` |
| `0x0B77D1` | `$96:F7D1` | DRAGON_SLAYER | 296 | 850 |  | `0x07EF8B` |
| `0x0B78F9` | `$96:F8F9` | DRAGON_SLAYER | 55 | 242 |  | `0x07EF91` |
| `0x0B7930` | `$96:F930` | DRAGON_SLAYER | 665 | 2048 |  | `0x07EF97` |
| `0x0B7BC9` | `$96:FBC9` | DRAGON_SLAYER | 353 | 1024 |  | `0x07EF9D` |
| `0x0B7D2A` | `$96:FD2A` | DRAGON_SLAYER | 239 | 640 |  | `0x07EFA3` |
| `0x0B7E19` | `$96:FE19` | DRAGON_SLAYER | 271 | 1024 |  | `0x07EFA9` |
| `0x0B7F29` | `$96:FF29` | DRAGON_SLAYER | 122 | 504 |  | `0x07EFAF` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
028B5B   468  1664   028E22   783  2784   0291DC   819  2912   02950F  2898 10304
02A061   306  1088   02A193  1971  7008   02A946  3312 11776
```
