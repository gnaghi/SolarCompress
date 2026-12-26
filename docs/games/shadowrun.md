# Shadowrun (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `2AF15F10` |
| SHA-1 | `154557c548ed0d1f5abf271470193a1f9d8f9ce3` |
| Mapping | LoROM |
| Listed in "Blocks" below | 237 blocks, 129004 bytes (12 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_SHADOWRUN` | 207 | `$80:9E9B` | 237 | 129004 | 295606 | tiles, tilemaps, portraits, font and text of the introduction |
| `SC_SHADOWRUN_TEXT` | 120 | `$80:FE69` | 1606 | 43002 | 77454 | all texts: [separate list](shadowrun_texts.md) |
| `SC_SNES_BRR` | 114 | sound chip | 58 | 51840 | 184320 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Compression

Sizes in bytes, for all the data of the game. The decompressors of the game read both results.

| Data | In the game | This library |
|---|---:|---:|
| 237 blocks in `SC_SHADOWRUN` | 129004 | 126834 |
| Tree and 1608 texts | 44422 | 40896 |

- `SC_SHADOWRUN`: no smaller result exists in this format. It was checked block by block with another program, which tries every sequence of
  commands.
- Texts: `SolarPackShadowrunTexts` makes a new tree for all the texts, then places them so that a text often starts in the last byte of
  another. `SC_SHADOWRUN_TEXT` compresses one text with the tree of the game. The pointers to the texts must then be changed:
  [the example](../../examples/games/shadowrun/texts.c) gives the former and the new value of each one.

## Where the addresses come from

- `$80:F2A0` decompresses to bank `$7E`, `$80:F2A4` to bank `$7F`: A = address, Y = bank, X = destination.
- Screens are loaded by small scripts read by `$81:EC16`; their command 3 names a block, its destination in video memory and its size.
- Portraits of the conversations: 37 blocks of 2048 bytes (64 x 64 pixels, 4 planes), from `0x03FB12` to `0x04C1AA`. Each is named by a 33-byte header: a 3-byte pointer, then 15 colours.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x00D85C` | `$81:D85C` | 6 | 5 | 5 |
| `0x00F6F7` | `$81:F6F7` | 3 | 25 | 9 |
| `0x050008` | `$8A:8008` | 9 | 4 | 4 |
| `0x05F9E3` | `$8B:F9E3` | 3 | 165 | 165 |

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x007F98` | `$80:FF98` | SHADOWRUN | 21 | 80 |  |  |
| `0x00F2BD` | `$81:F2BD` | SHADOWRUN | 464 | 638 |  |  |
| `0x00F5CE` | `$81:F5CE` | SHADOWRUN | 273 | 351 |  |  |
| `0x00F803` | `$81:F803` | SHADOWRUN | 181 | 256 |  |  |
| `0x00F8B8` | `$81:F8B8` | SHADOWRUN | 594 | 1312 |  | `0x050023` |
| `0x00FB0A` | `$81:FB0A` | SHADOWRUN | 316 | 1920 |  | `0x05001A` |
| `0x00FC46` | `$81:FC46` | SHADOWRUN | 618 | 16384 | 4bpp |  |
| `0x00FEF0` | `$81:FEF0` | SHADOWRUN | 24 | 2048 |  |  |
| `0x00FF08` | `$81:FF08` | SHADOWRUN | 18 | 64 |  |  |
| `0x00FFE2` | `$81:FFE2` | SHADOWRUN | 16 | 11 |  | `0x05FA67` |
| `0x0258DD` | `$84:D8DD` | SHADOWRUN | 533 | 2048 |  | `0x00D874` |
| `0x025AF2` | `$84:DAF2` | SHADOWRUN | 5662 | 6816 | 4bpp |  |
| `0x027110` | `$84:F110` | SHADOWRUN | 220 | 2048 |  | `0x00F700` |
| `0x0271EC` | `$84:F1EC` | SHADOWRUN | 22 | 2048 |  | `0x00F709` |
| `0x027202` | `$84:F202` | SHADOWRUN | 79 | 2048 |  | `0x00D85C` |
| `0x027251` | `$84:F251` | SHADOWRUN | 66 | 2048 |  | `0x00D862` |
| `0x027293` | `$84:F293` | SHADOWRUN | 387 | 2048 |  | `0x00D868` |
| `0x027416` | `$84:F416` | SHADOWRUN | 293 | 2048 |  | `0x00D86E` |
| `0x02753B` | `$84:F53B` | SHADOWRUN | 337 | 2048 |  | `0x00F736` |
| `0x02768C` | `$84:F68C` | SHADOWRUN | 329 | 2048 |  | `0x00F73F` |
| `0x0277D5` | `$84:F7D5` | SHADOWRUN | 531 | 1072 | 4bpp | `0x00F72D` |
| `0x0279E8` | `$84:F9E8` | SHADOWRUN | 803 | 6144 | 4bpp |  |
| `0x02ECC0` | `$85:ECC0` | SHADOWRUN | 2777 | 16384 | 4bpp | `0x00F6F7` |
| `0x02F7D9` | `$85:F7D9` | SHADOWRUN | 212 | 2048 |  |  |
| `0x02F8AD` | `$85:F8AD` | SHADOWRUN | 840 | 1312 | 4bpp |  |
| `0x02FD38` | `$85:FD38` | SHADOWRUN | 126 | 320 |  |  |
| `0x035CD7` | `$86:DCD7` | SHADOWRUN | 410 | 2048 |  | `0x00F712` |
| `0x035E71` | `$86:DE71` | SHADOWRUN | 409 | 2048 |  | `0x00F71B` |
| `0x03600A` | `$86:E00A` | SHADOWRUN | 6695 | 9696 | 4bpp | `0x00F724` |
| `0x03FB12` | `$87:FB12` | SHADOWRUN | 1186 | 2048 | 4bpp |  |
| `0x0405D8` | `$88:85D8` | SHADOWRUN | 1643 | 2048 | 4bpp |  |
| `0x040C43` | `$88:8C43` | SHADOWRUN | 1623 | 2048 | 4bpp |  |
| `0x04129A` | `$88:929A` | SHADOWRUN | 1596 | 2048 | 4bpp |  |
| `0x0418D6` | `$88:98D6` | SHADOWRUN | 1574 | 2048 | 4bpp |  |
| `0x041EFC` | `$88:9EFC` | SHADOWRUN | 1571 | 2048 | 4bpp |  |
| `0x04251F` | `$88:A51F` | SHADOWRUN | 1527 | 2048 | 4bpp |  |
| `0x042B16` | `$88:AB16` | SHADOWRUN | 1518 | 2048 | 4bpp |  |
| `0x043104` | `$88:B104` | SHADOWRUN | 1516 | 2048 | 4bpp |  |
| `0x0436F0` | `$88:B6F0` | SHADOWRUN | 1516 | 2048 | 4bpp |  |
| `0x043CDC` | `$88:BCDC` | SHADOWRUN | 1509 | 2048 | 4bpp |  |
| `0x0442C1` | `$88:C2C1` | SHADOWRUN | 1501 | 2048 | 4bpp |  |
| `0x04489E` | `$88:C89E` | SHADOWRUN | 1491 | 2048 | 4bpp |  |
| `0x044E71` | `$88:CE71` | SHADOWRUN | 1486 | 2048 | 4bpp |  |
| `0x04543F` | `$88:D43F` | SHADOWRUN | 1482 | 2048 | 4bpp |  |
| `0x045A09` | `$88:DA09` | SHADOWRUN | 1462 | 2048 | 4bpp |  |
| `0x045FBF` | `$88:DFBF` | SHADOWRUN | 1458 | 2048 | 4bpp |  |
| `0x046571` | `$88:E571` | SHADOWRUN | 1451 | 2048 | 4bpp |  |
| `0x046B1C` | `$88:EB1C` | SHADOWRUN | 1416 | 2048 | 4bpp |  |
| `0x0470A4` | `$88:F0A4` | SHADOWRUN | 1412 | 2048 | 4bpp |  |
| `0x047628` | `$88:F628` | SHADOWRUN | 1373 | 2048 | 4bpp |  |
| `0x047B85` | `$88:FB85` | SHADOWRUN | 1118 | 2048 | 4bpp |  |
| `0x048000` | `$89:8000` | SHADOWRUN | 1329 | 2048 | 4bpp |  |
| `0x048531` | `$89:8531` | SHADOWRUN | 1309 | 2048 | 4bpp |  |
| `0x048A4E` | `$89:8A4E` | SHADOWRUN | 1298 | 2048 | 4bpp |  |
| `0x048F60` | `$89:8F60` | SHADOWRUN | 1289 | 2048 | 4bpp |  |
| `0x049469` | `$89:9469` | SHADOWRUN | 1275 | 2048 | 4bpp |  |
| `0x049964` | `$89:9964` | SHADOWRUN | 1266 | 2048 | 4bpp |  |
| `0x049E56` | `$89:9E56` | SHADOWRUN | 1155 | 2048 | 4bpp |  |
| `0x04A2D9` | `$89:A2D9` | SHADOWRUN | 1155 | 2048 | 4bpp |  |
| `0x04A75C` | `$89:A75C` | SHADOWRUN | 1151 | 2048 | 4bpp |  |
| `0x04ABDB` | `$89:ABDB` | SHADOWRUN | 1148 | 2048 | 4bpp |  |
| `0x04B057` | `$89:B057` | SHADOWRUN | 953 | 2048 | 4bpp |  |
| `0x04B410` | `$89:B410` | SHADOWRUN | 922 | 2048 | 4bpp |  |
| `0x04B7AA` | `$89:B7AA` | SHADOWRUN | 872 | 2048 | 4bpp |  |
| `0x04BB12` | `$89:BB12` | SHADOWRUN | 862 | 2048 | 4bpp |  |
| `0x04BE70` | `$89:BE70` | SHADOWRUN | 826 | 2048 | 4bpp |  |
| `0x04CFD8` | `$89:CFD8` | SHADOWRUN | 4214 | 16384 | 4bpp |  |
| `0x04E14E` | `$89:E14E` | SHADOWRUN | 2557 | 32768 |  |  |
| `0x04EB4B` | `$89:EB4B` | SHADOWRUN | 208 | 2048 |  |  |
| `0x04EC1B` | `$89:EC1B` | SHADOWRUN | 11 | 2048 |  |  |
| `0x04F956` | `$89:F956` | SHADOWRUN | 903 | 1446 | 4bpp | `0x05FB69` |
| `0x04FCDD` | `$89:FCDD` | SHADOWRUN | 800 | 1211 | 4bpp | `0x05FB66` |
| `0x050131` | `$8A:8131` | SHADOWRUN | 1643 | 1920 | 4bpp | `0x050011` |
| `0x05079C` | `$8A:879C` | SHADOWRUN | 162 | 1920 |  | `0x050008` |
| `0x0547B2` | `$8A:C7B2` | SHADOWRUN | 966 | 1346 | 4bpp | `0x05FAB5` |
| `0x054B78` | `$8A:CB78` | SHADOWRUN | 806 | 1084 |  | `0x05F9FE` |
| `0x054E9E` | `$8A:CE9E` | SHADOWRUN | 733 | 1050 | 4bpp | `0x05FA8E` |
| `0x05517B` | `$8A:D17B` | SHADOWRUN | 588 | 1001 | 4bpp | `0x05FB9C` |
| `0x0553C7` | `$8A:D3C7` | SHADOWRUN | 589 | 1001 | 4bpp | `0x05FB99` |
| `0x055614` | `$8A:D614` | SHADOWRUN | 658 | 1001 | 4bpp | `0x05FB6C` |
| `0x0558A6` | `$8A:D8A6` | SHADOWRUN | 666 | 991 | 4bpp | `0x05FAB8` |
| `0x055B40` | `$8A:DB40` | SHADOWRUN | 624 | 986 | 4bpp | `0x05FB60` |
| `0x055DB0` | `$8A:DDB0` | SHADOWRUN | 626 | 941 |  | `0x05FB9F` |
| `0x056022` | `$8A:E022` | SHADOWRUN | 534 | 911 | 4bpp | `0x05FB93` |
| `0x056238` | `$8A:E238` | SHADOWRUN | 559 | 871 | 4bpp | `0x05FA07` |
| `0x056467` | `$8A:E467` | SHADOWRUN | 614 | 855 | 4bpp | `0x05FA46` |
| `0x0566CD` | `$8A:E6CD` | SHADOWRUN | 494 | 836 | 4bpp | `0x05FB96` |
| `0x0568BB` | `$8A:E8BB` | SHADOWRUN | 487 | 836 | 4bpp | `0x05FADC` |
| `0x056AA2` | `$8A:EAA2` | SHADOWRUN | 535 | 826 | 4bpp | `0x05FA7F` |
| `0x056CB9` | `$8A:ECB9` | SHADOWRUN | 543 | 821 | 4bpp | `0x05FB5D` |
| `0x056ED8` | `$8A:EED8` | SHADOWRUN | 489 | 751 | 4bpp | `0x05FA64` |
| `0x0570C1` | `$8A:F0C1` | SHADOWRUN | 453 | 731 | 4bpp | `0x05FBCC` |
| `0x057286` | `$8A:F286` | SHADOWRUN | 499 | 728 | 4bpp | `0x05FB18` |
| `0x057479` | `$8A:F479` | SHADOWRUN | 417 | 721 | 4bpp | `0x05FACD` |
| `0x05761A` | `$8A:F61A` | SHADOWRUN | 529 | 715 |  | `0x05FA01` |
| `0x05782B` | `$8A:F82B` | SHADOWRUN | 467 | 705 |  | `0x05FA8B` |
| `0x0579FE` | `$8A:F9FE` | SHADOWRUN | 499 | 700 | 4bpp | `0x05FB15` |
| `0x057BF1` | `$8A:FBF1` | SHADOWRUN | 442 | 696 | 4bpp | `0x05FBA2` |
| `0x057DAB` | `$8A:FDAB` | SHADOWRUN | 432 | 691 | 4bpp | `0x05FABE` |
| `0x057F5B` | `$8A:FF5B` | SHADOWRUN | 160 | 231 |  | `0x05FB75` |
| `0x058000` | `$8B:8000` | SHADOWRUN | 419 | 691 | 4bpp | `0x05FABB` |
| `0x0581A3` | `$8B:81A3` | SHADOWRUN | 507 | 688 |  | `0x05FA4C` |
| `0x05839E` | `$8B:839E` | SHADOWRUN | 409 | 687 | 4bpp | `0x05FA13` |
| `0x058537` | `$8B:8537` | SHADOWRUN | 444 | 676 |  | `0x05FA76` |
| `0x0586F3` | `$8B:86F3` | SHADOWRUN | 446 | 671 |  | `0x05FBC9` |
| `0x0588B1` | `$8B:88B1` | SHADOWRUN | 447 | 661 | 4bpp | `0x05FAD9` |
| `0x058A70` | `$8B:8A70` | SHADOWRUN | 413 | 641 | 4bpp | `0x05FB8D` |
| `0x058C0D` | `$8B:8C0D` | SHADOWRUN | 422 | 641 | 4bpp | `0x05FB87` |
| `0x058DB3` | `$8B:8DB3` | SHADOWRUN | 473 | 641 | 4bpp | `0x05FA58` |
| `0x058F8C` | `$8B:8F8C` | SHADOWRUN | 439 | 636 | 4bpp | `0x05FB48` |
| `0x059143` | `$8B:9143` | SHADOWRUN | 393 | 636 | 4bpp | `0x05FAC1` |
| `0x0592CC` | `$8B:92CC` | SHADOWRUN | 462 | 630 |  | `0x05FAA3` |
| `0x05949A` | `$8B:949A` | SHADOWRUN | 396 | 626 | 4bpp | `0x05FAC4` |
| `0x059626` | `$8B:9626` | SHADOWRUN | 360 | 624 | 4bpp | `0x05FA19` |
| `0x05978E` | `$8B:978E` | SHADOWRUN | 398 | 621 | 4bpp | `0x05FAC7` |
| `0x05991C` | `$8B:991C` | SHADOWRUN | 448 | 621 | 4bpp | `0x05FA3D` |
| `0x059ADC` | `$8B:9ADC` | SHADOWRUN | 378 | 611 | 4bpp | `0x05FA7C` |
| `0x059C56` | `$8B:9C56` | SHADOWRUN | 374 | 601 | 4bpp | `0x05FB42` |
| `0x059DCC` | `$8B:9DCC` | SHADOWRUN | 460 | 600 | 4bpp | `0x05FA31` |
| `0x059F98` | `$8B:9F98` | SHADOWRUN | 385 | 596 | 4bpp | `0x05FBC6` |
| `0x05A119` | `$8B:A119` | SHADOWRUN | 350 | 591 | 4bpp | `0x05FB3F` |
| `0x05A277` | `$8B:A277` | SHADOWRUN | 378 | 586 | 4bpp | `0x05FBC0` |
| `0x05A3F1` | `$8B:A3F1` | SHADOWRUN | 356 | 586 | 4bpp | `0x05FB33` |
| `0x05A555` | `$8B:A555` | SHADOWRUN | 381 | 576 |  | `0x05FA4F` |
| `0x05A6D2` | `$8B:A6D2` | SHADOWRUN | 363 | 561 | 4bpp | `0x05FB84` |
| `0x05A83D` | `$8B:A83D` | SHADOWRUN | 333 | 557 | 4bpp | `0x05FA16` |
| `0x05A98A` | `$8B:A98A` | SHADOWRUN | 411 | 550 | 4bpp | `0x05FA6A` |
| `0x05AB25` | `$8B:AB25` | SHADOWRUN | 376 | 545 | 4bpp | `0x05FA49` |
| `0x05AC9D` | `$8B:AC9D` | SHADOWRUN | 383 | 541 | 4bpp | `0x05FA88` |
| `0x05AE1C` | `$8B:AE1C` | SHADOWRUN | 409 | 541 |  | `0x05FA3A` |
| `0x05AFB5` | `$8B:AFB5` | SHADOWRUN | 362 | 539 |  | `0x05FA40` |
| `0x05B11F` | `$8B:B11F` | SHADOWRUN | 339 | 536 | 4bpp | `0x05FA52` |
| `0x05B272` | `$8B:B272` | SHADOWRUN | 351 | 531 | 4bpp | `0x05FA1C` |
| `0x05B3D1` | `$8B:B3D1` | SHADOWRUN | 357 | 516 | 4bpp | `0x05FB1B` |
| `0x05B536` | `$8B:B536` | SHADOWRUN | 396 | 500 |  | `0x05F9FB` |
| `0x05B6C2` | `$8B:B6C2` | SHADOWRUN | 330 | 496 |  | `0x05FB36` |
| `0x05B80C` | `$8B:B80C` | SHADOWRUN | 329 | 486 |  | `0x05FB3C` |
| `0x05B955` | `$8B:B955` | SHADOWRUN | 296 | 486 |  | `0x05FA91` |
| `0x05BA7D` | `$8B:BA7D` | SHADOWRUN | 318 | 471 |  | `0x05FAD6` |
| `0x05BBBB` | `$8B:BBBB` | SHADOWRUN | 279 | 471 |  | `0x05FA43` |
| `0x05BCD2` | `$8B:BCD2` | SHADOWRUN | 303 | 456 |  | `0x05FBC3` |
| `0x05BE01` | `$8B:BE01` | SHADOWRUN | 324 | 455 |  | `0x05FA82` |
| `0x05BF45` | `$8B:BF45` | SHADOWRUN | 359 | 446 |  | `0x05FAE5` |
| `0x05C0AC` | `$8B:C0AC` | SHADOWRUN | 314 | 446 |  | `0x05FA55` |
| `0x05C1E6` | `$8B:C1E6` | SHADOWRUN | 297 | 441 |  | `0x05FBA8` |
| `0x05C30F` | `$8B:C30F` | SHADOWRUN | 271 | 436 |  | `0x05FB45` |
| `0x05C41E` | `$8B:C41E` | SHADOWRUN | 275 | 421 |  | `0x05FB90` |
| `0x05C531` | `$8B:C531` | SHADOWRUN | 270 | 416 |  | `0x05FB57` |
| `0x05C63F` | `$8B:C63F` | SHADOWRUN | 283 | 386 |  | `0x05FA1F` |
| `0x05C75A` | `$8B:C75A` | SHADOWRUN | 227 | 371 |  | `0x05FBAB` |
| `0x05C83D` | `$8B:C83D` | SHADOWRUN | 230 | 361 |  | `0x05FB63` |
| `0x05C923` | `$8B:C923` | SHADOWRUN | 249 | 361 |  | `0x05FB54` |
| `0x05CA1C` | `$8B:CA1C` | SHADOWRUN | 208 | 356 |  | `0x05FBB1` |
| `0x05CAEC` | `$8B:CAEC` | SHADOWRUN | 273 | 351 |  | `0x05FA97` |
| `0x05CBFD` | `$8B:CBFD` | SHADOWRUN | 269 | 351 |  | `0x05FA37` |
| `0x05CD0A` | `$8B:CD0A` | SHADOWRUN | 226 | 346 |  | `0x05F9EC` |
| `0x05CDEC` | `$8B:CDEC` | SHADOWRUN | 233 | 341 |  | `0x05FBA5` |
| `0x05CED5` | `$8B:CED5` | SHADOWRUN | 252 | 341 |  | `0x05FAA6` |
| `0x05CFD1` | `$8B:CFD1` | SHADOWRUN | 234 | 336 |  | `0x05FA2E` |
| `0x05D0BB` | `$8B:D0BB` | SHADOWRUN | 231 | 336 |  | `0x05F9E6` |
| `0x05D1A2` | `$8B:D1A2` | SHADOWRUN | 199 | 331 |  | `0x05FBCF` |
| `0x05D269` | `$8B:D269` | SHADOWRUN | 244 | 331 |  | `0x05FA73` |
| `0x05D35D` | `$8B:D35D` | SHADOWRUN | 215 | 331 |  | `0x05F9EF` |
| `0x05D434` | `$8B:D434` | SHADOWRUN | 203 | 326 |  | `0x05FB7B` |
| `0x05D4FF` | `$8B:D4FF` | SHADOWRUN | 205 | 326 |  | `0x05F9F8` |
| `0x05D5CC` | `$8B:D5CC` | SHADOWRUN | 212 | 326 |  | `0x05F9E9` |
| `0x05D6A0` | `$8B:D6A0` | SHADOWRUN | 212 | 321 |  | `0x05F9F2` |
| `0x05D774` | `$8B:D774` | SHADOWRUN | 201 | 316 |  | `0x05FBBA` |
| `0x05D83D` | `$8B:D83D` | SHADOWRUN | 217 | 316 |  | `0x05FAAC` |
| `0x05D916` | `$8B:D916` | SHADOWRUN | 198 | 306 |  | `0x05FBBD` |
| `0x05D9DC` | `$8B:D9DC` | SHADOWRUN | 191 | 301 |  | `0x05F9E3` |
| `0x05DA9B` | `$8B:DA9B` | SHADOWRUN | 203 | 291 |  | `0x05FB8A` |
| `0x05DB66` | `$8B:DB66` | SHADOWRUN | 196 | 281 |  | `0x05FA25` |
| `0x05DC2A` | `$8B:DC2A` | SHADOWRUN | 223 | 271 |  | `0x05FB0C` |
| `0x05DD09` | `$8B:DD09` | SHADOWRUN | 210 | 271 |  | `0x05FA9A` |
| `0x05DDDB` | `$8B:DDDB` | SHADOWRUN | 186 | 271 |  | `0x05FA28` |
| `0x05DE95` | `$8B:DE95` | SHADOWRUN | 205 | 263 |  | `0x05FB12` |
| `0x05DF62` | `$8B:DF62` | SHADOWRUN | 199 | 261 |  | `0x05FA2B` |
| `0x05E029` | `$8B:E029` | SHADOWRUN | 202 | 256 |  | `0x05FA04` |
| `0x05E0F3` | `$8B:E0F3` | SHADOWRUN | 199 | 246 |  | `0x05FB0F` |
| `0x05E1BA` | `$8B:E1BA` | SHADOWRUN | 182 | 241 |  | `0x05FAA0` |
| `0x05E270` | `$8B:E270` | SHADOWRUN | 176 | 236 |  | `0x05FA61` |
| `0x05E320` | `$8B:E320` | SHADOWRUN | 170 | 231 |  | `0x05FB5A` |
| `0x05E3CA` | `$8B:E3CA` | SHADOWRUN | 155 | 226 |  | `0x05FAAF` |
| `0x05E465` | `$8B:E465` | SHADOWRUN | 175 | 225 |  | `0x05F9F5` |
| `0x05E514` | `$8B:E514` | SHADOWRUN | 172 | 221 |  | `0x05FAA9` |
| `0x05E5C0` | `$8B:E5C0` | SHADOWRUN | 182 | 219 |  | `0x05FAFD` |
| `0x05E676` | `$8B:E676` | SHADOWRUN | 147 | 216 |  | `0x05FBB7` |
| `0x05E709` | `$8B:E709` | SHADOWRUN | 141 | 211 |  | `0x05FBAE` |
| `0x05E796` | `$8B:E796` | SHADOWRUN | 144 | 211 |  | `0x05FB6F` |
| `0x05E826` | `$8B:E826` | SHADOWRUN | 145 | 196 |  | `0x05FB03` |
| `0x05E8B7` | `$8B:E8B7` | SHADOWRUN | 134 | 196 |  | `0x05FAFA` |
| `0x05E93D` | `$8B:E93D` | SHADOWRUN | 133 | 196 |  | `0x05FA10` |
| `0x05E9C2` | `$8B:E9C2` | SHADOWRUN | 126 | 186 |  | `0x05FB78` |
| `0x05EA40` | `$8B:EA40` | SHADOWRUN | 152 | 186 |  | `0x05FB1E` |
| `0x05EAD8` | `$8B:EAD8` | SHADOWRUN | 130 | 176 |  | `0x05FBB4` |
| `0x05EB5A` | `$8B:EB5A` | SHADOWRUN | 130 | 176 |  | `0x05FB7E` |
| `0x05EBDC` | `$8B:EBDC` | SHADOWRUN | 141 | 176 |  | `0x05FB27` |
| `0x05EC69` | `$8B:EC69` | SHADOWRUN | 144 | 175 |  | `0x05FA85` |
| `0x05ECF9` | `$8B:ECF9` | SHADOWRUN | 125 | 166 |  | `0x05FB09` |
| `0x05ED76` | `$8B:ED76` | SHADOWRUN | 135 | 166 |  | `0x05FA0A` |
| `0x05EDFD` | `$8B:EDFD` | SHADOWRUN | 109 | 161 |  | `0x05FACA` |
| `0x05EE6A` | `$8B:EE6A` | SHADOWRUN | 102 | 156 |  | `0x05FAF7` |
| `0x05EED0` | `$8B:EED0` | SHADOWRUN | 106 | 151 |  | `0x05FB72` |
| `0x05EF3A` | `$8B:EF3A` | SHADOWRUN | 119 | 151 |  | `0x05FB2A` |
| `0x05EFB1` | `$8B:EFB1` | SHADOWRUN | 100 | 146 |  | `0x05FB51` |
| `0x05F015` | `$8B:F015` | SHADOWRUN | 123 | 146 |  | `0x05FA5E` |
| `0x05F090` | `$8B:F090` | SHADOWRUN | 99 | 141 |  | `0x05FB4B` |
| `0x05F0F3` | `$8B:F0F3` | SHADOWRUN | 127 | 141 |  | `0x05FA79` |
| `0x05F172` | `$8B:F172` | SHADOWRUN | 118 | 131 |  | `0x05FB21` |
| `0x05F1E8` | `$8B:F1E8` | SHADOWRUN | 92 | 126 |  | `0x05FAB2` |
| `0x05F244` | `$8B:F244` | SHADOWRUN | 103 | 121 |  | `0x05FB24` |
| `0x05F2AB` | `$8B:F2AB` | SHADOWRUN | 98 | 121 |  | `0x05FADF` |
| `0x05F30D` | `$8B:F30D` | SHADOWRUN | 91 | 121 |  | `0x05FA5B` |
| `0x05F368` | `$8B:F368` | SHADOWRUN | 87 | 111 |  | `0x05FB81` |
| `0x05F3BF` | `$8B:F3BF` | SHADOWRUN | 81 | 106 |  | `0x05FAE2` |
| `0x05F410` | `$8B:F410` | SHADOWRUN | 90 | 106 |  | `0x05FA34` |
| `0x05F46A` | `$8B:F46A` | SHADOWRUN | 81 | 105 |  | `0x05FA22` |
| `0x05F4BB` | `$8B:F4BB` | SHADOWRUN | 82 | 101 |  | `0x05FB4E` |
| `0x05F50D` | `$8B:F50D` | SHADOWRUN | 76 | 101 |  | `0x05FAF1` |
| `0x05F559` | `$8B:F559` | SHADOWRUN | 76 | 101 |  | `0x05FAD3` |
| `0x05F5A5` | `$8B:F5A5` | SHADOWRUN | 78 | 101 |  | `0x05FAD0` |
| `0x05F5F3` | `$8B:F5F3` | SHADOWRUN | 89 | 101 |  | `0x05FA6D` |
| `0x05F64C` | `$8B:F64C` | SHADOWRUN | 80 | 96 |  | `0x05FA70` |
| `0x05F69C` | `$8B:F69C` | SHADOWRUN | 80 | 91 |  | `0x05FB06` |
| `0x05F6EC` | `$8B:F6EC` | SHADOWRUN | 80 | 91 |  | `0x05FB00` |
| `0x05F73C` | `$8B:F73C` | SHADOWRUN | 78 | 91 |  | `0x05FA94` |
| `0x05F78A` | `$8B:F78A` | SHADOWRUN | 77 | 89 |  | `0x05FAEB` |
| `0x05F7D7` | `$8B:F7D7` | SHADOWRUN | 74 | 86 |  | `0x05FAF4` |
| `0x05F821` | `$8B:F821` | SHADOWRUN | 70 | 86 |  | `0x05FAEE` |
| `0x05F867` | `$8B:F867` | SHADOWRUN | 75 | 86 |  | `0x05FAE8` |
| `0x05F8B2` | `$8B:F8B2` | SHADOWRUN | 79 | 81 |  | `0x05FB2D` |
| `0x05F901` | `$8B:F901` | SHADOWRUN | 66 | 71 |  | `0x05FB30` |
| `0x05F943` | `$8B:F943` | SHADOWRUN | 60 | 56 |  | `0x05FB39` |
| `0x05F97F` | `$8B:F97F` | SHADOWRUN | 55 | 56 |  | `0x05FA0D` |
| `0x05F9B6` | `$8B:F9B6` | SHADOWRUN | 45 | 41 |  | `0x05FA9D` |
| `0x05FBD2` | `$8B:FBD2` | SHADOWRUN | 399 | 3515 |  |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
0672E2   324  1152   0674CE   378  1344   0695AA   351  1248   069A69   711  2528
078C7C   279   992   090D64   351  1248   09C38B   324  1152   09CF81   270   960
09D31F   504  1792   0A7860   405  1440   0A7AF7   369  1312   0A827E   279   992
0A8FF8   306  1088   0A9607   270   960   0A9765   315  1120   0AA8E1   342  1216
0B0404   279   992   0B0788   306  1088   0B4636   315  1120   0B7D19   657  2336
0BAB7E  3330 11840   0BC567  1314  4672   0BE4E0  1233  4384   0BF78B  2160  7680
0C3A18   540  1920   0C40A2  1476  5248   0C69A1   666  2368   0C6C8C  2232  7936
0C7544  2196  7808   0C7DEA   486  1728   0CCAA9   765  2720   0CD4FF  1836  6528
0CDFF7   837  2976   0CE33C  1809  6432   0CEA4D  1773  6304   0CF14C  1737  6176
0CFB51   900  3200   0D2D64  1647  5856   0D3583  1125  4000   0D3A8A  1332  4736
0D3FD0  1440  5120   0D4918   441  1568   0D4AD1  1359  4832   0D505F  1287  4576
0D5A76  1287  4576   0D5F86  1215  4320   0D6445  1188  4224   0D6B44   567  2016
0D6D7B  1143  4064   0D7309   855  3040   0D7CB1   342  1216   0FE491   810  2880
0FE7F1   747  2656   0FEAE5   783  2784   0FEFDA   306  1088   0FF115   639  2272
0FF7A7   369  1312   0FF933   333  1184
```
