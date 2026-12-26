# SimCity (France)

Compressed data found in the ROM described below, the French version.

| ROM | |
|---|---|
| Size | 524288 bytes (0x80000), no copier header |
| CRC-32 | `5D026339` |
| SHA-1 | `af13de6ddf7d33a2d29e9d1b40cec58823edcf42` |
| Mapping | LoROM |
| Listed in "Blocks" below | 81 blocks, 254077 bytes (48 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_LZ5` | 4 | `$00:90D3` | 81 | 254077 | 571033 | tiles, tilemaps, maps |
| `SC_SNES_BRR` | 114 | sound chip | 11 | 6120 | 21760 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- The blocks follow one another without a gap, from `0x03C9A3` to `0x07AA20`.
- The routine reads its source address in `$0009`-`$000B` and its destination, in bank `$7E` from `$8000`, in `$000E`. Low, high and bank bytes of the pointers are in separate tables, for instance `$03:CE92`, `$03:CE9B` and `$03:CEA4`, so no 3-byte table was found.

## Not covered

- Data before `0x03C9A3` and after `0x07AA20` was not studied.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | Tiles? |
|---|---|---|---:|---:|---|
| `0x03C9A3` | `$87:C9A3` | LZ5 | 176 | 512 |  |
| `0x03CA53` | `$87:CA53` | LZ5 | 7076 | 12288 | 4bpp |
| `0x03E5F7` | `$87:E5F7` | LZ5 | 24403 | 32768 | 4bpp |
| `0x04454A` | `$88:C54A` | LZ5 | 7073 | 16384 |  |
| `0x0460EB` | `$88:E0EB` | LZ5 | 1790 | 8192 | 4bpp |
| `0x0467E9` | `$88:E7E9` | LZ5 | 8969 | 16384 | 4bpp |
| `0x048AF2` | `$89:8AF2` | LZ5 | 7877 | 16384 |  |
| `0x04A9B7` | `$89:A9B7` | LZ5 | 7242 | 16384 | 4bpp |
| `0x04C601` | `$89:C601` | LZ5 | 5977 | 10240 |  |
| `0x04DD5A` | `$89:DD5A` | LZ5 | 5489 | 8192 | 4bpp |
| `0x04F2CB` | `$89:F2CB` | LZ5 | 5672 | 8192 | 4bpp |
| `0x0508F3` | `$8A:88F3` | LZ5 | 3455 | 8192 | 4bpp |
| `0x051672` | `$8A:9672` | LZ5 | 3276 | 8192 | 4bpp |
| `0x05233E` | `$8A:A33E` | LZ5 | 2287 | 8192 | 4bpp |
| `0x052C2D` | `$8A:AC2D` | LZ5 | 8226 | 12288 | 4bpp |
| `0x054C4F` | `$8A:CC4F` | LZ5 | 111 | 512 |  |
| `0x054CBE` | `$8A:CCBE` | LZ5 | 3772 | 4608 | 4bpp |
| `0x055B7A` | `$8A:DB7A` | LZ5 | 10580 | 32768 | 4bpp |
| `0x0584CE` | `$8B:84CE` | LZ5 | 1238 | 6144 | 4bpp |
| `0x0589A4` | `$8B:89A4` | LZ5 | 2649 | 16384 | 4bpp |
| `0x0593FD` | `$8B:93FD` | LZ5 | 2916 | 5632 | 4bpp |
| `0x059F61` | `$8B:9F61` | LZ5 | 519 | 4096 |  |
| `0x05A168` | `$8B:A168` | LZ5 | 576 | 4096 |  |
| `0x05A3A8` | `$8B:A3A8` | LZ5 | 1337 | 8192 |  |
| `0x05A8E1` | `$8B:A8E1` | LZ5 | 1383 | 6144 |  |
| `0x05AE48` | `$8B:AE48` | LZ5 | 1177 | 8192 |  |
| `0x05B2E1` | `$8B:B2E1` | LZ5 | 1633 | 4096 |  |
| `0x05B942` | `$8B:B942` | LZ5 | 445 | 2048 |  |
| `0x05BAFF` | `$8B:BAFF` | LZ5 | 544 | 2048 |  |
| `0x05BD1F` | `$8B:BD1F` | LZ5 | 541 | 2048 |  |
| `0x05BF3C` | `$8B:BF3C` | LZ5 | 541 | 2048 |  |
| `0x05C159` | `$8B:C159` | LZ5 | 491 | 2048 |  |
| `0x05C344` | `$8B:C344` | LZ5 | 1722 | 8192 |  |
| `0x05C9FE` | `$8B:C9FE` | LZ5 | 639 | 6144 |  |
| `0x05CC7D` | `$8B:CC7D` | LZ5 | 428 | 2048 |  |
| `0x05CE29` | `$8B:CE29` | LZ5 | 574 | 2048 | 4bpp |
| `0x05D067` | `$8B:D067` | LZ5 | 486 | 2048 |  |
| `0x05D24D` | `$8B:D24D` | LZ5 | 164 | 2048 |  |
| `0x05D2F1` | `$8B:D2F1` | LZ5 | 673 | 2048 |  |
| `0x05D592` | `$8B:D592` | LZ5 | 354 | 2048 |  |
| `0x05D6F4` | `$8B:D6F4` | LZ5 | 1251 | 8192 |  |
| `0x05DBD7` | `$8B:DBD7` | LZ5 | 1268 | 8192 |  |
| `0x05E0CB` | `$8B:E0CB` | LZ5 | 1367 | 8192 |  |
| `0x05E622` | `$8B:E622` | LZ5 | 1413 | 8192 |  |
| `0x05EBA7` | `$8B:EBA7` | LZ5 | 1605 | 8192 |  |
| `0x05F1EC` | `$8B:F1EC` | LZ5 | 1681 | 8192 |  |
| `0x05F87D` | `$8B:F87D` | LZ5 | 904 | 4096 |  |
| `0x05FC05` | `$8B:FC05` | LZ5 | 551 | 4096 |  |
| `0x05FE2C` | `$8B:FE2C` | LZ5 | 662 | 4096 |  |
| `0x0600C2` | `$8C:80C2` | LZ5 | 626 | 4096 |  |
| `0x060334` | `$8C:8334` | LZ5 | 579 | 4096 |  |
| `0x060577` | `$8C:8577` | LZ5 | 582 | 4096 |  |
| `0x0607BD` | `$8C:87BD` | LZ5 | 593 | 4096 |  |
| `0x060A0E` | `$8C:8A0E` | LZ5 | 519 | 4096 |  |
| `0x060C15` | `$8C:8C15` | LZ5 | 591 | 4096 |  |
| `0x060E64` | `$8C:8E64` | LZ5 | 592 | 4096 |  |
| `0x0610B4` | `$8C:90B4` | LZ5 | 432 | 4096 |  |
| `0x061264` | `$8C:9264` | LZ5 | 356 | 4096 |  |
| `0x0613C8` | `$8C:93C8` | LZ5 | 370 | 4096 |  |
| `0x06153A` | `$8C:953A` | LZ5 | 302 | 4096 |  |
| `0x061668` | `$8C:9668` | LZ5 | 473 | 2048 |  |
| `0x061841` | `$8C:9841` | LZ5 | 31 | 2048 |  |
| `0x061860` | `$8C:9860` | LZ5 | 256 | 512 |  |
| `0x061960` | `$8C:9960` | LZ5 | 364 | 512 | 4bpp |
| `0x061ACC` | `$8C:9ACC` | LZ5 | 170 | 512 |  |
| `0x061B76` | `$8C:9B76` | LZ5 | 98 | 256 |  |
| `0x061BD8` | `$8C:9BD8` | LZ5 | 91 | 256 |  |
| `0x061C33` | `$8C:9C33` | LZ5 | 85 | 256 |  |
| `0x061C88` | `$8C:9C88` | LZ5 | 216 | 512 | 4bpp |
| `0x061D60` | `$8C:9D60` | LZ5 | 79 | 384 |  |
| `0x061DAF` | `$8C:9DAF` | LZ5 | 6593 | 9726 |  |
| `0x063770` | `$8C:B770` | LZ5 | 7354 | 10326 |  |
| `0x06542A` | `$8C:D42A` | LZ5 | 7529 | 13062 |  |
| `0x067193` | `$8C:F193` | LZ5 | 7779 | 12956 |  |
| `0x068FF6` | `$8D:8FF6` | LZ5 | 7605 | 10068 |  |
| `0x06ADAB` | `$8D:ADAB` | LZ5 | 6756 | 9518 |  |
| `0x06C80F` | `$8D:C80F` | LZ5 | 4494 | 8030 |  |
| `0x06D99D` | `$8D:D99D` | LZ5 | 1564 | 3868 |  |
| `0x06DFB9` | `$8D:DFB9` | LZ5 | 1611 | 2814 |  |
| `0x06E604` | `$8D:E604` | LZ5 | 27334 | 32768 |  |
| `0x0750CA` | `$8E:D0CA` | LZ5 | 22870 | 23593 |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
01304E   378  1344   072E07  1044  3712   0739EC   639  2272   074175   522  1856
075107   531  1888   075327  1035  3680   075B1D   279   992   07661B   369  1312
07863F   450  1600   078802   351  1248   0789A2   522  1856
```
