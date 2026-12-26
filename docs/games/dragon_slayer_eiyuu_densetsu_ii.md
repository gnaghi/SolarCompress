# Dragon Slayer - Eiyuu Densetsu II (Japan)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1572864 bytes (0x180000), no copier header |
| CRC-32 | `F409C139` |
| SHA-1 | `680539d0a7699adcf06eb0b1ba541603d3aa02e9` |
| Mapping | HiROM |
| Listed in "Blocks" below | 249 blocks, 183618 bytes (12 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_DORAEMON` | 151 | `$C0:09F2` | 249 | 183618 | 456437 | all kinds of files; each block is an LHA archive with its header |
| `SC_SNES_BRR` | 114 | sound chip | 14 | 28161 | 100128 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x00083A` | `$C0:083A` | 3 | 35 | 33 |
| `0x1006A8` | `$D0:06A8` | 3 | 187 | 172 |
| `0x1714D9` | `$D7:14D9` | 9 | 4 | 4 |
| `0x171503` | `$D7:1503` | 3 | 29 | 11 |

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x0D4E37` | `$CD:4E37` | DORAEMON | 3821 | 8192 | 4bpp | `0x171533` |
| `0x0D5D25` | `$CD:5D25` | DORAEMON | 4134 | 8192 | 4bpp | `0x17153C` |
| `0x0D6D4C` | `$CD:6D4C` | DORAEMON | 4370 | 8192 | 4bpp | `0x171545` |
| `0x0DEC75` | `$CD:EC75` | DORAEMON | 489 | 1024 |  | `0x1006AB` |
| `0x0DEE5F` | `$CD:EE5F` | DORAEMON | 181 | 341 |  | `0x1006AE` |
| `0x0DEF15` | `$CD:EF15` | DORAEMON | 451 | 1024 |  | `0x1006B1` |
| `0x0DF0D9` | `$CD:F0D9` | DORAEMON | 523 | 1184 |  | `0x1006B4` |
| `0x0DF2E5` | `$CD:F2E5` | DORAEMON | 140 | 270 |  | `0x1006B7` |
| `0x0EED00` | `$CE:ED00` | DORAEMON | 4838 | 8192 | 4bpp | `0x17152A` |
| `0x0F720A` | `$CF:720A` | DORAEMON | 4204 | 8192 | 4bpp | `0x17154E` |
| `0x0F8277` | `$CF:8277` | DORAEMON | 2574 | 8192 | 4bpp | `0x171557` |
| `0x10097B` | `$D0:097B` | DORAEMON | 6522 | 24576 |  | `0x1006A8` |
| `0x1022F6` | `$D0:22F6` | DORAEMON | 4302 | 16384 |  |  |
| `0x1033C5` | `$D0:33C5` | DORAEMON | 235 | 704 |  | `0x1006BA` |
| `0x1034B1` | `$D0:34B1` | DORAEMON | 213 | 440 |  | `0x1006BD` |
| `0x103587` | `$D0:3587` | DORAEMON | 105 | 99 |  | `0x1006C0` |
| `0x1035F1` | `$D0:35F1` | DORAEMON | 92 | 156 |  | `0x1006C3` |
| `0x10364E` | `$D0:364E` | DORAEMON | 100 | 90 |  | `0x1006C6` |
| `0x1036B3` | `$D0:36B3` | DORAEMON | 343 | 768 |  | `0x1006C9` |
| `0x10380B` | `$D0:380B` | DORAEMON | 533 | 1024 |  | `0x1006CC` |
| `0x103A21` | `$D0:3A21` | DORAEMON | 470 | 1184 |  | `0x1006CF` |
| `0x103BF8` | `$D0:3BF8` | DORAEMON | 450 | 1024 |  | `0x1006D2` |
| `0x103DBB` | `$D0:3DBB` | DORAEMON | 435 | 1024 |  | `0x1006D5` |
| `0x103F6F` | `$D0:3F6F` | DORAEMON | 360 | 1024 |  | `0x1006D8` |
| `0x1040D8` | `$D0:40D8` | DORAEMON | 402 | 896 |  | `0x1006DB` |
| `0x10426B` | `$D0:426B` | DORAEMON | 425 | 1184 |  | `0x1006DE` |
| `0x104415` | `$D0:4415` | DORAEMON | 495 | 1184 |  | `0x1006E1` |
| `0x104605` | `$D0:4605` | DORAEMON | 153 | 357 |  | `0x1006E4` |
| `0x10469F` | `$D0:469F` | DORAEMON | 151 | 330 |  | `0x1006E7` |
| `0x104737` | `$D0:4737` | DORAEMON | 317 | 1024 |  | `0x1006EA` |
| `0x104875` | `$D0:4875` | DORAEMON | 275 | 1024 |  | `0x1006ED` |
| `0x104989` | `$D0:4989` | DORAEMON | 298 | 700 |  | `0x1006F0` |
| `0x104AB4` | `$D0:4AB4` | DORAEMON | 192 | 448 |  | `0x1006F3` |
| `0x104B75` | `$D0:4B75` | DORAEMON | 395 | 1024 |  | `0x1006F6` |
| `0x104D01` | `$D0:4D01` | DORAEMON | 421 | 1024 |  | `0x1006F9` |
| `0x104EA7` | `$D0:4EA7` | DORAEMON | 579 | 1184 |  | `0x1006FC` |
| `0x1050EB` | `$D0:50EB` | DORAEMON | 510 | 1024 |  | `0x1006FF` |
| `0x1052EA` | `$D0:52EA` | DORAEMON | 177 | 272 |  | `0x100702` |
| `0x10539C` | `$D0:539C` | DORAEMON | 220 | 336 |  | `0x100705` |
| `0x105479` | `$D0:5479` | DORAEMON | 278 | 480 |  | `0x100708` |
| `0x105590` | `$D0:5590` | DORAEMON | 274 | 512 |  | `0x10070B` |
| `0x1056A3` | `$D0:56A3` | DORAEMON | 255 | 544 | 4bpp | `0x10070E` |
| `0x1057A3` | `$D0:57A3` | DORAEMON | 143 | 209 |  | `0x100711` |
| `0x105833` | `$D0:5833` | DORAEMON | 290 | 576 |  | `0x100714` |
| `0x105956` | `$D0:5956` | DORAEMON | 324 | 768 |  | `0x100717` |
| `0x105A9B` | `$D0:5A9B` | DORAEMON | 469 | 1184 |  | `0x10071A` |
| `0x105C71` | `$D0:5C71` | DORAEMON | 365 | 1024 |  | `0x10071D` |
| `0x105DDF` | `$D0:5DDF` | DORAEMON | 197 | 336 |  | `0x100720` |
| `0x105EA5` | `$D0:5EA5` | DORAEMON | 368 | 1024 |  | `0x100723` |
| `0x106016` | `$D0:6016` | DORAEMON | 214 | 775 |  | `0x100726` |
| `0x1060ED` | `$D0:60ED` | DORAEMON | 150 | 399 |  | `0x100729` |
| `0x106184` | `$D0:6184` | DORAEMON | 91 | 248 |  | `0x10072C` |
| `0x1061E0` | `$D0:61E0` | DORAEMON | 265 | 783 |  | `0x10072F` |
| `0x1062EA` | `$D0:62EA` | DORAEMON | 96 | 150 |  | `0x100732` |
| `0x10634B` | `$D0:634B` | DORAEMON | 277 | 512 |  | `0x100735` |
| `0x106461` | `$D0:6461` | DORAEMON | 265 | 512 |  | `0x100738` |
| `0x10656B` | `$D0:656B` | DORAEMON | 414 | 1024 |  | `0x10073B` |
| `0x10670A` | `$D0:670A` | DORAEMON | 383 | 1024 |  | `0x10073E` |
| `0x10688A` | `$D0:688A` | DORAEMON | 253 | 512 |  | `0x100741` |
| `0x106988` | `$D0:6988` | DORAEMON | 307 | 592 |  | `0x100744` |
| `0x106ABC` | `$D0:6ABC` | DORAEMON | 480 | 1024 |  | `0x100747` |
| `0x106C9D` | `$D0:6C9D` | DORAEMON | 407 | 1024 |  | `0x10074A` |
| `0x106E35` | `$D0:6E35` | DORAEMON | 442 | 1024 |  | `0x10074D` |
| `0x106FF0` | `$D0:6FF0` | DORAEMON | 396 | 1024 |  | `0x100750` |
| `0x10717D` | `$D0:717D` | DORAEMON | 503 | 1184 |  | `0x100753` |
| `0x107375` | `$D0:7375` | DORAEMON | 225 | 768 |  | `0x100756` |
| `0x107457` | `$D0:7457` | DORAEMON | 307 | 672 |  | `0x100759` |
| `0x10758B` | `$D0:758B` | DORAEMON | 123 | 198 |  | `0x10075C` |
| `0x107607` | `$D0:7607` | DORAEMON | 96 | 100 |  | `0x10075F` |
| `0x107668` | `$D0:7668` | DORAEMON | 182 | 864 |  | `0x100762` |
| `0x10771F` | `$D0:771F` | DORAEMON | 192 | 864 |  | `0x100765` |
| `0x1077E0` | `$D0:77E0` | DORAEMON | 123 | 240 |  | `0x100768` |
| `0x10785C` | `$D0:785C` | DORAEMON | 490 | 1024 |  | `0x10076B` |
| `0x107A47` | `$D0:7A47` | DORAEMON | 518 | 1024 |  | `0x10076E` |
| `0x107C4E` | `$D0:7C4E` | DORAEMON | 125 | 150 |  | `0x100771` |
| `0x107CCC` | `$D0:7CCC` | DORAEMON | 209 | 319 |  | `0x100774` |
| `0x107D9E` | `$D0:7D9E` | DORAEMON | 505 | 1024 |  | `0x100777` |
| `0x107F98` | `$D0:7F98` | DORAEMON | 513 | 1024 |  | `0x10077A` |
| `0x10819A` | `$D0:819A` | DORAEMON | 484 | 1024 |  | `0x10077D` |
| `0x10837F` | `$D0:837F` | DORAEMON | 285 | 1024 |  | `0x100780` |
| `0x10849D` | `$D0:849D` | DORAEMON | 164 | 352 |  | `0x100783` |
| `0x108542` | `$D0:8542` | DORAEMON | 187 | 576 |  | `0x100786` |
| `0x1085FE` | `$D0:85FE` | DORAEMON | 163 | 289 |  | `0x100789` |
| `0x1086A2` | `$D0:86A2` | DORAEMON | 217 | 576 |  | `0x10078C` |
| `0x10877C` | `$D0:877C` | DORAEMON | 196 | 416 |  | `0x10078F` |
| `0x108841` | `$D0:8841` | DORAEMON | 429 | 814 |  | `0x100792` |
| `0x1089EF` | `$D0:89EF` | DORAEMON | 693 | 1184 |  | `0x100795` |
| `0x108CA5` | `$D0:8CA5` | DORAEMON | 541 | 1024 |  | `0x100798` |
| `0x108EC3` | `$D0:8EC3` | DORAEMON | 220 | 1024 |  | `0x10079B` |
| `0x108FA0` | `$D0:8FA0` | DORAEMON | 578 | 1184 |  | `0x10079E` |
| `0x1091E3` | `$D0:91E3` | DORAEMON | 543 | 1024 |  | `0x1007A1` |
| `0x109403` | `$D0:9403` | DORAEMON | 377 | 1024 |  | `0x1007A4` |
| `0x10957D` | `$D0:957D` | DORAEMON | 110 | 220 |  | `0x1007A7` |
| `0x1095EC` | `$D0:95EC` | DORAEMON | 397 | 1024 |  | `0x1007AA` |
| `0x10977A` | `$D0:977A` | DORAEMON | 239 | 512 | 4bpp | `0x1007AD` |
| `0x10986A` | `$D0:986A` | DORAEMON | 333 | 1024 |  | `0x1007B0` |
| `0x1099B8` | `$D0:99B8` | DORAEMON | 76 | 72 |  | `0x1007B3` |
| `0x109A05` | `$D0:9A05` | DORAEMON | 152 | 300 |  | `0x1007B6` |
| `0x109A9E` | `$D0:9A9E` | DORAEMON | 224 | 512 | 4bpp | `0x1007B9` |
| `0x109B7F` | `$D0:9B7F` | DORAEMON | 100 | 100 |  | `0x1007BC` |
| `0x109BE4` | `$D0:9BE4` | DORAEMON | 153 | 253 |  | `0x1007BF` |
| `0x109C7E` | `$D0:9C7E` | DORAEMON | 272 | 672 |  | `0x1007C2` |
| `0x109D8F` | `$D0:9D8F` | DORAEMON | 101 | 100 |  | `0x1007C5` |
| `0x109DF5` | `$D0:9DF5` | DORAEMON | 145 | 210 |  | `0x1007C8` |
| `0x109E87` | `$D0:9E87` | DORAEMON | 227 | 576 |  | `0x1007CB` |
| `0x109F6B` | `$D0:9F6B` | DORAEMON | 85 | 100 |  | `0x1007CE` |
| `0x109FC1` | `$D0:9FC1` | DORAEMON | 94 | 96 |  | `0x1007D1`, `0x100858` |
| `0x10A020` | `$D0:A020` | DORAEMON | 352 | 1024 |  | `0x1007D4` |
| `0x10A181` | `$D0:A181` | DORAEMON | 366 | 1024 |  | `0x1007D7` |
| `0x10A2F0` | `$D0:A2F0` | DORAEMON | 103 | 108 |  | `0x1007DA` |
| `0x10A358` | `$D0:A358` | DORAEMON | 184 | 374 |  | `0x1007DD` |
| `0x10A411` | `$D0:A411` | DORAEMON | 111 | 135 |  | `0x1007E0` |
| `0x10A481` | `$D0:A481` | DORAEMON | 373 | 1024 |  | `0x1007E3` |
| `0x10A5F7` | `$D0:A5F7` | DORAEMON | 326 | 1024 |  | `0x1007E6` |
| `0x10A73E` | `$D0:A73E` | DORAEMON | 619 | 1024 |  | `0x1007E9`, `0x1007EC` +1 |
| `0x10A9AA` | `$D0:A9AA` | DORAEMON | 175 | 195 |  | `0x1007F2`, `0x1007FE` |
| `0x10AA5A` | `$D0:AA5A` | DORAEMON | 178 | 210 |  | `0x1007F5` |
| `0x10AB0D` | `$D0:AB0D` | DORAEMON | 150 | 221 |  | `0x1007F8`, `0x1007FB` |
| `0x10ABA4` | `$D0:ABA4` | DORAEMON | 362 | 576 |  | `0x100801` |
| `0x10AD0F` | `$D0:AD0F` | DORAEMON | 429 | 1024 |  | `0x100804` |
| `0x10AEBD` | `$D0:AEBD` | DORAEMON | 117 | 150 |  | `0x100807` |
| `0x10AF33` | `$D0:AF33` | DORAEMON | 338 | 768 |  | `0x10080A` |
| `0x10B086` | `$D0:B086` | DORAEMON | 200 | 345 |  | `0x10080D` |
| `0x10B14F` | `$D0:B14F` | DORAEMON | 108 | 144 |  | `0x100810` |
| `0x10B1BC` | `$D0:B1BC` | DORAEMON | 213 | 340 |  | `0x100813` |
| `0x10B292` | `$D0:B292` | DORAEMON | 284 | 544 |  | `0x100816` |
| `0x10B3AF` | `$D0:B3AF` | DORAEMON | 252 | 544 | 4bpp | `0x100819` |
| `0x10B4AC` | `$D0:B4AC` | DORAEMON | 447 | 1024 |  | `0x10081C` |
| `0x10B66C` | `$D0:B66C` | DORAEMON | 389 | 672 |  | `0x10081F` |
| `0x10B7F2` | `$D0:B7F2` | DORAEMON | 90 | 104 |  | `0x100822` |
| `0x10B84D` | `$D0:B84D` | DORAEMON | 248 | 484 |  | `0x100825` |
| `0x10B946` | `$D0:B946` | DORAEMON | 105 | 100 |  | `0x100828`, `0x10083A` +1 |
| `0x10B9B0` | `$D0:B9B0` | DORAEMON | 151 | 242 |  | `0x10082B`, `0x100834` +3 |
| `0x10BA48` | `$D0:BA48` | DORAEMON | 102 | 100 |  | `0x10082E`, `0x100840` +1 |
| `0x10BAAF` | `$D0:BAAF` | DORAEMON | 98 | 100 |  | `0x100831`, `0x100843` |
| `0x10BB12` | `$D0:BB12` | DORAEMON | 105 | 100 |  | `0x100837`, `0x100849` |
| `0x10BB7C` | `$D0:BB7C` | DORAEMON | 217 | 512 |  | `0x100855` |
| `0x10BC56` | `$D0:BC56` | DORAEMON | 452 | 1024 |  | `0x10085B` |
| `0x10BE1B` | `$D0:BE1B` | DORAEMON | 419 | 1024 |  | `0x10085E` |
| `0x10BFBF` | `$D0:BFBF` | DORAEMON | 92 | 72 |  | `0x100861` |
| `0x10C01C` | `$D0:C01C` | DORAEMON | 76 | 64 |  | `0x100864` |
| `0x10C069` | `$D0:C069` | DORAEMON | 127 | 240 |  | `0x100867` |
| `0x10C0E9` | `$D0:C0E9` | DORAEMON | 353 | 1024 |  | `0x10086A` |
| `0x10C24B` | `$D0:C24B` | DORAEMON | 115 | 150 |  | `0x10086D` |
| `0x10C2BF` | `$D0:C2BF` | DORAEMON | 162 | 324 |  | `0x100870` |
| `0x10C362` | `$D0:C362` | DORAEMON | 160 | 512 |  | `0x100873` |
| `0x10C403` | `$D0:C403` | DORAEMON | 164 | 352 |  | `0x100876` |
| `0x10C4A8` | `$D0:C4A8` | DORAEMON | 220 | 512 | 3bpp | `0x100879` |
| `0x10C585` | `$D0:C585` | DORAEMON | 331 | 704 |  | `0x10087C` |
| `0x10C6D1` | `$D0:C6D1` | DORAEMON | 260 | 544 | 4bpp | `0x10087F` |
| `0x10C7D6` | `$D0:C7D6` | DORAEMON | 86 | 128 |  | `0x100882` |
| `0x10C82D` | `$D0:C82D` | DORAEMON | 74 | 56 |  | `0x100885` |
| `0x10C878` | `$D0:C878` | DORAEMON | 156 | 288 |  | `0x100888` |
| `0x10C915` | `$D0:C915` | DORAEMON | 108 | 110 |  | `0x10088B` |
| `0x10C982` | `$D0:C982` | DORAEMON | 133 | 198 |  | `0x10088E` |
| `0x10CA08` | `$D0:CA08` | DORAEMON | 109 | 182 |  | `0x100891` |
| `0x10CA76` | `$D0:CA76` | DORAEMON | 524 | 864 |  | `0x100894` |
| `0x10CC83` | `$D0:CC83` | DORAEMON | 431 | 1024 |  | `0x100897` |
| `0x10CE33` | `$D0:CE33` | DORAEMON | 232 | 416 |  | `0x10089A` |
| `0x10CF1C` | `$D0:CF1C` | DORAEMON | 399 | 1024 |  | `0x10089D` |
| `0x10D0AC` | `$D0:D0AC` | DORAEMON | 163 | 209 |  | `0x1008A0` |
| `0x10D150` | `$D0:D150` | DORAEMON | 238 | 928 |  | `0x1008A3` |
| `0x10D23F` | `$D0:D23F` | DORAEMON | 174 | 315 |  | `0x1008A6` |
| `0x10D2EE` | `$D0:D2EE` | DORAEMON | 132 | 144 |  | `0x1008A9` |
| `0x10D373` | `$D0:D373` | DORAEMON | 156 | 308 |  | `0x1008AC` |
| `0x10D410` | `$D0:D410` | DORAEMON | 174 | 432 |  | `0x1008AF` |
| `0x10D4BF` | `$D0:D4BF` | DORAEMON | 173 | 396 |  | `0x1008B2` |
| `0x10D56D` | `$D0:D56D` | DORAEMON | 218 | 460 |  | `0x1008B5` |
| `0x10D648` | `$D0:D648` | DORAEMON | 178 | 462 |  | `0x1008B8` |
| `0x10D6FB` | `$D0:D6FB` | DORAEMON | 51 | 66 |  | `0x1008BB` |
| `0x10D72F` | `$D0:D72F` | DORAEMON | 96 | 100 |  | `0x1008BE` |
| `0x10D790` | `$D0:D790` | DORAEMON | 107 | 130 |  | `0x1008C1` |
| `0x10D7FC` | `$D0:D7FC` | DORAEMON | 241 | 704 |  | `0x1008C4` |
| `0x10D8EE` | `$D0:D8EE` | DORAEMON | 83 | 56 |  | `0x1008C7` |
| `0x10D942` | `$D0:D942` | DORAEMON | 83 | 72 |  | `0x1008CA` |
| `0x10D996` | `$D0:D996` | DORAEMON | 83 | 84 |  | `0x1008CD` |
| `0x10D9EA` | `$D0:D9EA` | DORAEMON | 85 | 110 |  | `0x1008D0` |
| `0x10DA40` | `$D0:DA40` | DORAEMON | 84 | 56 |  | `0x1008D3` |
| `0x10DA95` | `$D0:DA95` | DORAEMON | 78 | 64 |  | `0x1008D6` |
| `0x13AE07` | `$D3:AE07` | DORAEMON | 1071 | 1824 | 3bpp |  |
| `0x13B237` | `$D3:B237` | DORAEMON | 655 | 1176 |  |  |
| `0x13B4C7` | `$D3:B4C7` | DORAEMON | 1140 | 1752 |  |  |
| `0x13B93C` | `$D3:B93C` | DORAEMON | 1041 | 1200 |  |  |
| `0x13BD4E` | `$D3:BD4E` | DORAEMON | 953 | 1104 | 3bpp |  |
| `0x13C108` | `$D3:C108` | DORAEMON | 2141 | 3168 | 3bpp |  |
| `0x13C966` | `$D3:C966` | DORAEMON | 1060 | 1560 | 3bpp |  |
| `0x13CD8B` | `$D3:CD8B` | DORAEMON | 983 | 1272 |  |  |
| `0x13DC23` | `$D3:DC23` | DORAEMON | 273 | 2048 |  |  |
| `0x13DD35` | `$D3:DD35` | DORAEMON | 238 | 2048 |  |  |
| `0x13DE24` | `$D3:DE24` | DORAEMON | 230 | 2048 |  |  |
| `0x13DF0B` | `$D3:DF0B` | DORAEMON | 197 | 2048 |  |  |
| `0x13DFD1` | `$D3:DFD1` | DORAEMON | 243 | 2048 |  |  |
| `0x13E0C5` | `$D3:E0C5` | DORAEMON | 224 | 2048 |  |  |
| `0x13E1A6` | `$D3:E1A6` | DORAEMON | 274 | 2048 |  |  |
| `0x13E2B9` | `$D3:E2B9` | DORAEMON | 339 | 2048 |  |  |
| `0x13E40D` | `$D3:E40D` | DORAEMON | 89 | 2048 |  |  |
| `0x13E467` | `$D3:E467` | DORAEMON | 259 | 2048 | 4bpp |  |
| `0x13E56B` | `$D3:E56B` | DORAEMON | 321 | 2048 | 4bpp |  |
| `0x13E6AD` | `$D3:E6AD` | DORAEMON | 96 | 2048 | 4bpp |  |
| `0x13E70E` | `$D3:E70E` | DORAEMON | 109 | 2048 |  |  |
| `0x13E77C` | `$D3:E77C` | DORAEMON | 228 | 2048 | 4bpp |  |
| `0x13E861` | `$D3:E861` | DORAEMON | 362 | 2048 |  |  |
| `0x13E9CC` | `$D3:E9CC` | DORAEMON | 157 | 2048 |  |  |
| `0x140004` | `$D4:0004` | DORAEMON | 4831 | 32768 | 4bpp |  |
| `0x1412E4` | `$D4:12E4` | DORAEMON | 5108 | 32768 | 4bpp |  |
| `0x160000` | `$D6:0000` | DORAEMON | 1146 | 2045 |  | `0x00083A`, `0x00083D` |
| `0x16047B` | `$D6:047B` | DORAEMON | 4029 | 8239 |  | `0x000840` |
| `0x161439` | `$D6:1439` | DORAEMON | 1257 | 2331 |  | `0x000843` |
| `0x161923` | `$D6:1923` | DORAEMON | 495 | 1169 |  | `0x000846` |
| `0x161B13` | `$D6:1B13` | DORAEMON | 760 | 1394 |  | `0x000849` |
| `0x161E0C` | `$D6:1E0C` | DORAEMON | 1041 | 2078 |  | `0x00084C` |
| `0x16221E` | `$D6:221E` | DORAEMON | 545 | 975 |  | `0x00084F` |
| `0x162440` | `$D6:2440` | DORAEMON | 476 | 806 |  | `0x000852` |
| `0x16261D` | `$D6:261D` | DORAEMON | 570 | 959 |  | `0x000855` |
| `0x162858` | `$D6:2858` | DORAEMON | 959 | 1983 |  | `0x000858` |
| `0x162C18` | `$D6:2C18` | DORAEMON | 1153 | 2126 |  | `0x00085B` |
| `0x16309A` | `$D6:309A` | DORAEMON | 1039 | 2151 |  | `0x00085E` |
| `0x1634AA` | `$D6:34AA` | DORAEMON | 1406 | 2605 |  | `0x000861` |
| `0x163A29` | `$D6:3A29` | DORAEMON | 376 | 535 |  | `0x000864` |
| `0x163BA2` | `$D6:3BA2` | DORAEMON | 846 | 1871 |  | `0x000867` |
| `0x163EF1` | `$D6:3EF1` | DORAEMON | 1318 | 2461 |  | `0x00086A` |
| `0x164418` | `$D6:4418` | DORAEMON | 1047 | 2319 |  | `0x00086D` |
| `0x164830` | `$D6:4830` | DORAEMON | 1230 | 3103 |  | `0x000870` |
| `0x164CFF` | `$D6:4CFF` | DORAEMON | 434 | 641 | 4bpp | `0x000873` |
| `0x164EB2` | `$D6:4EB2` | DORAEMON | 314 | 439 |  | `0x000876` |
| `0x164FED` | `$D6:4FED` | DORAEMON | 405 | 559 |  | `0x000879` |
| `0x165183` | `$D6:5183` | DORAEMON | 452 | 620 |  | `0x00087C` |
| `0x165348` | `$D6:5348` | DORAEMON | 516 | 640 |  | `0x00087F` |
| `0x16554D` | `$D6:554D` | DORAEMON | 670 | 1236 |  | `0x000882` |
| `0x1657EC` | `$D6:57EC` | DORAEMON | 800 | 1347 |  | `0x000885` |
| `0x165B0D` | `$D6:5B0D` | DORAEMON | 908 | 1451 |  | `0x000888` |
| `0x165E9A` | `$D6:5E9A` | DORAEMON | 1546 | 3377 |  | `0x00088B` |
| `0x1664A5` | `$D6:64A5` | DORAEMON | 687 | 1330 |  | `0x00088E` |
| `0x166755` | `$D6:6755` | DORAEMON | 875 | 1550 |  | `0x000891` |
| `0x166AC1` | `$D6:6AC1` | DORAEMON | 170 | 158 |  | `0x000894` |
| `0x166B6C` | `$D6:6B6C` | DORAEMON | 4577 | 9187 |  | `0x000897` |
| `0x167D4E` | `$D6:7D4E` | DORAEMON | 1069 | 1802 |  | `0x00089A` |
| `0x16817C` | `$D6:817C` | DORAEMON | 84 | 50 |  | `0x00089D`, `0x0008A0` |
| `0x172A5A` | `$D7:2A5A` | DORAEMON | 565 | 2048 |  | `0x171503` |
| `0x173890` | `$D7:3890` | DORAEMON | 5138 | 8192 | 4bpp | `0x1714D9` |
| `0x174CA3` | `$D7:4CA3` | DORAEMON | 4676 | 8192 | 4bpp | `0x1714E2` |
| `0x175EE8` | `$D7:5EE8` | DORAEMON | 4984 | 8192 | 4bpp | `0x1714EB` |
| `0x177261` | `$D7:7261` | DORAEMON | 4606 | 8192 | 4bpp | `0x1714F4` |
| `0x178460` | `$D7:8460` | DORAEMON | 11313 | 25600 | 4bpp | `0x171506` |
| `0x17B092` | `$D7:B092` | DORAEMON | 3382 | 8192 | 4bpp | `0x17150F` |
| `0x17BDC9` | `$D7:BDC9` | DORAEMON | 4399 | 8192 | 4bpp | `0x171518` |
| `0x17CEF9` | `$D7:CEF9` | DORAEMON | 4468 | 8192 | 4bpp | `0x171521` |
| `0x17E607` | `$D7:E607` | DORAEMON | 440 | 2048 |  |  |
| `0x17E8C0` | `$D7:E8C0` | DORAEMON | 4659 | 6784 | 4bpp |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
152CC6   576  2048   152F57   297  1056   1530F5  3393 12064   153E36   774  2752
15413C  4860 17280   155438  2457  8736   155DD1  2268  8064   1566AD  1908  6784
156F5C  2169  7712   1577D5  1341  4768   157D12  1404  4992   15828E  2475  8800
1598EA  1737  6176   159FB3  2502  8896
```
