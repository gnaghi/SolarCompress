# Secret of Mana (France)

Compressed data found in the ROM described below, the French version.

| ROM | |
|---|---|
| Size | 2097152 bytes (0x200000), no copier header |
| CRC-32 | `6BE4CA95` |
| SHA-1 | `d5601be19de691e58edd55194e10496c77e464e5` |
| Mapping | HiROM |
| Listed in "Blocks" below | 890 blocks, 420843 bytes (20 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_SECRET_OF_MANA_PIECE` | 110 | `$C0:CC9D` | 821 | 231262 | 1126359 | map pieces |
| `SC_SECRET_OF_MANA_TILES` | 106 | `$C2:24F1` | 35 | 128226 | 196096 | tiles |
| `SC_SECRET_OF_MANA_MAP` | 107 | `$C2:A069` | 33 | 56931 | 101376 | tables of 16x16 blocks |
| `SC_LZ7` | 6 | `$C1:4C30` | 1 | 14448 | 22242 | title screen |
| `SC_SNES_BRR` | 114 | sound chip | 35 | 102006 | 362688 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Tiles: table `$D0:BC52`. Tables of 16x16 blocks: table `$CB:4000`, 33 entries.
- `SC_SECRET_OF_MANA_TILES` stores no size: use the `Format2` value given below.
- Map pieces: 1023 words at `$CD:0006`, from piece 1; some entries are empty and some share a piece. The words at `$CD:0000`, `$CD:0002` and `$CD:0004` are the first piece of banks `$CE`, `$CF` and `$CC`; the first ones are in bank `$CD`.
- Maps: 16-bit pointers from `$C8:7000` to a header (tileset, palette, table of blocks, ...), and from `$C8:5000` to the list of pieces.
- Map piece `0x0D5465`: two cells differ from what the game shows, see [FORMATS.md](../FORMATS.md).

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x0B401E` | `$CB:401E` | 3 | 23 | 21 |

## Not covered

- Map tiles are not compressed: 2, 3 or 4 planes, listed from `$CC:E270`.
- Data near `0x12E800`: not identified. `0x081000` holds palettes. `0x1CE800` is the title screen, in `SC_LZ7`.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x077C00` | `$C7:7C00` | LZ7 | 14448 | 22242 |  |  |  |
| `0x08F000` | `$C8:F000` | SECRET_OF_MANA_MAP | 1966 | 3072 |  |  | `0x0B405A` |
| `0x08F7AE` | `$C8:F7AE` | SECRET_OF_MANA_MAP | 1832 | 3072 |  |  | `0x0B405D` |
| `0x08FED6` | `$C8:FED6` | SECRET_OF_MANA_MAP | 1122 | 3072 |  |  | `0x0B4060` |
| `0x0B4080` | `$CB:4080` | SECRET_OF_MANA_MAP | 1921 | 3072 |  |  |  |
| `0x0B4801` | `$CB:4801` | SECRET_OF_MANA_MAP | 1910 | 3072 |  |  |  |
| `0x0B4F77` | `$CB:4F77` | SECRET_OF_MANA_MAP | 2003 | 3072 |  |  |  |
| `0x0B574A` | `$CB:574A` | SECRET_OF_MANA_MAP | 1341 | 3072 |  |  |  |
| `0x0B5C87` | `$CB:5C87` | SECRET_OF_MANA_MAP | 1755 | 3072 |  |  |  |
| `0x0B6362` | `$CB:6362` | SECRET_OF_MANA_MAP | 1893 | 3072 |  |  |  |
| `0x0B6AC7` | `$CB:6AC7` | SECRET_OF_MANA_MAP | 1361 | 3072 |  |  |  |
| `0x0B7018` | `$CB:7018` | SECRET_OF_MANA_MAP | 1138 | 3072 |  |  |  |
| `0x0B748A` | `$CB:748A` | SECRET_OF_MANA_MAP | 2152 | 3072 |  |  |  |
| `0x0B7CF2` | `$CB:7CF2` | SECRET_OF_MANA_MAP | 2152 | 3072 |  |  |  |
| `0x0B855A` | `$CB:855A` | SECRET_OF_MANA_MAP | 2049 | 3072 |  |  | `0x0B401E` |
| `0x0B8D5B` | `$CB:8D5B` | SECRET_OF_MANA_MAP | 1354 | 3072 |  |  | `0x0B4021` |
| `0x0B92A5` | `$CB:92A5` | SECRET_OF_MANA_MAP | 1016 | 3072 |  |  | `0x0B4024` |
| `0x0B969D` | `$CB:969D` | SECRET_OF_MANA_MAP | 2023 | 3072 |  |  | `0x0B4027` |
| `0x0B9E84` | `$CB:9E84` | SECRET_OF_MANA_MAP | 2090 | 3072 |  |  | `0x0B402A` |
| `0x0BA6AE` | `$CB:A6AE` | SECRET_OF_MANA_MAP | 2073 | 3072 |  |  | `0x0B402D` |
| `0x0BAEC7` | `$CB:AEC7` | SECRET_OF_MANA_MAP | 1939 | 3072 |  |  | `0x0B4030` |
| `0x0BB65A` | `$CB:B65A` | SECRET_OF_MANA_MAP | 2052 | 3072 |  |  | `0x0B4033` |
| `0x0BBE5E` | `$CB:BE5E` | SECRET_OF_MANA_MAP | 1882 | 3072 |  |  | `0x0B4036` |
| `0x0BC5B8` | `$CB:C5B8` | SECRET_OF_MANA_MAP | 1878 | 3072 |  |  | `0x0B4039` |
| `0x0BCD0E` | `$CB:CD0E` | SECRET_OF_MANA_MAP | 1686 | 3072 |  |  | `0x0B403C` |
| `0x0BD3A4` | `$CB:D3A4` | SECRET_OF_MANA_MAP | 1376 | 3072 |  |  | `0x0B403F` |
| `0x0BD904` | `$CB:D904` | SECRET_OF_MANA_MAP | 2007 | 3072 |  |  | `0x0B4042` |
| `0x0BE0DB` | `$CB:E0DB` | SECRET_OF_MANA_MAP | 1844 | 3072 |  |  | `0x0B4045` |
| `0x0BE80F` | `$CB:E80F` | SECRET_OF_MANA_MAP | 2154 | 3072 |  |  | `0x0B4048` |
| `0x0BF079` | `$CB:F079` | SECRET_OF_MANA_MAP | 1608 | 3072 |  |  | `0x0B404B` |
| `0x0BF6C1` | `$CB:F6C1` | SECRET_OF_MANA_MAP | 1393 | 3072 |  |  | `0x0B404E` |
| `0x0BFC32` | `$CB:FC32` | SECRET_OF_MANA_MAP | 1696 | 3072 |  |  | `0x0B4051` |
| `0x0C02D2` | `$CC:02D2` | SECRET_OF_MANA_MAP | 1553 | 3072 |  |  |  |
| `0x0C08E3` | `$CC:08E3` | SECRET_OF_MANA_MAP | 712 | 3072 |  |  |  |
| `0x0C0C00` | `$CC:0C00` | SECRET_OF_MANA_PIECE | 129 | 674 |  |  |  |
| `0x0C0C81` | `$CC:0C81` | SECRET_OF_MANA_PIECE | 245 | 674 |  |  |  |
| `0x0C0D76` | `$CC:0D76` | SECRET_OF_MANA_PIECE | 474 | 6954 |  |  |  |
| `0x0C0F50` | `$CC:0F50` | SECRET_OF_MANA_PIECE | 1241 | 6954 |  |  |  |
| `0x0C1429` | `$CC:1429` | SECRET_OF_MANA_PIECE | 199 | 2648 |  |  |  |
| `0x0C14F0` | `$CC:14F0` | SECRET_OF_MANA_PIECE | 395 | 2648 |  |  |  |
| `0x0C167B` | `$CC:167B` | SECRET_OF_MANA_PIECE | 115 | 715 |  |  |  |
| `0x0C16EE` | `$CC:16EE` | SECRET_OF_MANA_PIECE | 193 | 715 |  |  |  |
| `0x0C17AF` | `$CC:17AF` | SECRET_OF_MANA_PIECE | 163 | 1602 |  |  |  |
| `0x0C1852` | `$CC:1852` | SECRET_OF_MANA_PIECE | 382 | 1298 |  |  |  |
| `0x0C19D0` | `$CC:19D0` | SECRET_OF_MANA_PIECE | 163 | 902 |  |  |  |
| `0x0C1A73` | `$CC:1A73` | SECRET_OF_MANA_PIECE | 151 | 902 |  |  |  |
| `0x0C1B0A` | `$CC:1B0A` | SECRET_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x0C1B14` | `$CC:1B14` | SECRET_OF_MANA_PIECE | 19 | 27 |  |  |  |
| `0x0C1B27` | `$CC:1B27` | SECRET_OF_MANA_PIECE | 23 | 27 |  |  |  |
| `0x0C1B3E` | `$CC:1B3E` | SECRET_OF_MANA_PIECE | 57 | 65 |  |  |  |
| `0x0C1B77` | `$CC:1B77` | SECRET_OF_MANA_PIECE | 54 | 57 |  |  |  |
| `0x0C1BAD` | `$CC:1BAD` | SECRET_OF_MANA_PIECE | 74 | 101 |  |  |  |
| `0x0C1BF7` | `$CC:1BF7` | SECRET_OF_MANA_PIECE | 41 | 58 |  |  |  |
| `0x0C1C20` | `$CC:1C20` | SECRET_OF_MANA_PIECE | 26 | 30 |  |  |  |
| `0x0C1C3A` | `$CC:1C3A` | SECRET_OF_MANA_PIECE | 16 | 17 |  |  |  |
| `0x0C1C4A` | `$CC:1C4A` | SECRET_OF_MANA_PIECE | 78 | 92 |  |  |  |
| `0x0C1C98` | `$CC:1C98` | SECRET_OF_MANA_PIECE | 5 | 29 |  |  |  |
| `0x0C1C9D` | `$CC:1C9D` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0C1CA3` | `$CC:1CA3` | SECRET_OF_MANA_PIECE | 342 | 2002 |  |  |  |
| `0x0C1DF9` | `$CC:1DF9` | SECRET_OF_MANA_PIECE | 362 | 2002 |  |  |  |
| `0x0C1F63` | `$CC:1F63` | SECRET_OF_MANA_PIECE | 149 | 2002 |  |  |  |
| `0x0C1FF8` | `$CC:1FF8` | SECRET_OF_MANA_PIECE | 407 | 1602 |  |  |  |
| `0x0C218F` | `$CC:218F` | SECRET_OF_MANA_PIECE | 145 | 1602 |  |  |  |
| `0x0C2220` | `$CC:2220` | SECRET_OF_MANA_PIECE | 486 | 1602 |  |  |  |
| `0x0C2406` | `$CC:2406` | SECRET_OF_MANA_PIECE | 183 | 1602 |  |  |  |
| `0x0C24BD` | `$CC:24BD` | SECRET_OF_MANA_PIECE | 558 | 2502 |  |  |  |
| `0x0C26EB` | `$CC:26EB` | SECRET_OF_MANA_PIECE | 209 | 2502 |  |  |  |
| `0x0C27BC` | `$CC:27BC` | SECRET_OF_MANA_PIECE | 355 | 2502 |  |  |  |
| `0x0C291F` | `$CC:291F` | SECRET_OF_MANA_PIECE | 161 | 2502 |  |  |  |
| `0x0C29C0` | `$CC:29C0` | SECRET_OF_MANA_PIECE | 392 | 2002 |  |  |  |
| `0x0C2B48` | `$CC:2B48` | SECRET_OF_MANA_PIECE | 151 | 2002 |  |  |  |
| `0x0C2BDF` | `$CC:2BDF` | SECRET_OF_MANA_PIECE | 44 | 50 |  |  |  |
| `0x0C2C0B` | `$CC:2C0B` | SECRET_OF_MANA_PIECE | 7 | 10 |  |  |  |
| `0x0C2C12` | `$CC:2C12` | SECRET_OF_MANA_PIECE | 22 | 27 |  |  |  |
| `0x0C2C28` | `$CC:2C28` | SECRET_OF_MANA_PIECE | 57 | 65 |  |  |  |
| `0x0C2C61` | `$CC:2C61` | SECRET_OF_MANA_PIECE | 26 | 34 |  |  |  |
| `0x0C2C7B` | `$CC:2C7B` | SECRET_OF_MANA_PIECE | 39 | 86 |  |  |  |
| `0x0C2CA2` | `$CC:2CA2` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0C2CAA` | `$CC:2CAA` | SECRET_OF_MANA_PIECE | 26 | 26 |  |  |  |
| `0x0C2CC4` | `$CC:2CC4` | SECRET_OF_MANA_PIECE | 56 | 65 |  |  |  |
| `0x0C2CFC` | `$CC:2CFC` | SECRET_OF_MANA_PIECE | 62 | 83 |  |  |  |
| `0x0C2D3A` | `$CC:2D3A` | SECRET_OF_MANA_PIECE | 199 | 1298 |  |  |  |
| `0x0C2E01` | `$CC:2E01` | SECRET_OF_MANA_PIECE | 117 | 1298 |  |  |  |
| `0x0C2E76` | `$CC:2E76` | SECRET_OF_MANA_PIECE | 394 | 1298 |  |  |  |
| `0x0C3000` | `$CC:3000` | SECRET_OF_MANA_PIECE | 190 | 1298 |  |  |  |
| `0x0C30BE` | `$CC:30BE` | SECRET_OF_MANA_PIECE | 283 | 1298 |  |  |  |
| `0x0C31D9` | `$CC:31D9` | SECRET_OF_MANA_PIECE | 143 | 1298 |  |  |  |
| `0x0C3268` | `$CC:3268` | SECRET_OF_MANA_PIECE | 36 | 42 |  |  |  |
| `0x0C328C` | `$CC:328C` | SECRET_OF_MANA_PIECE | 154 | 200 |  |  |  |
| `0x0C3326` | `$CC:3326` | SECRET_OF_MANA_PIECE | 102 | 123 |  |  |  |
| `0x0C338C` | `$CC:338C` | SECRET_OF_MANA_PIECE | 34 | 156 |  |  |  |
| `0x0C33AE` | `$CC:33AE` | SECRET_OF_MANA_PIECE | 11 | 11 |  |  |  |
| `0x0C33B9` | `$CC:33B9` | SECRET_OF_MANA_PIECE | 11 | 14 |  |  |  |
| `0x0C33C4` | `$CC:33C4` | SECRET_OF_MANA_PIECE | 1454 | 3502 |  |  |  |
| `0x0C3972` | `$CC:3972` | SECRET_OF_MANA_PIECE | 765 | 3502 |  |  |  |
| `0x0C3C6F` | `$CC:3C6F` | SECRET_OF_MANA_PIECE | 168 | 1282 |  |  |  |
| `0x0C3D17` | `$CC:3D17` | SECRET_OF_MANA_PIECE | 87 | 1282 |  |  |  |
| `0x0C3D6E` | `$CC:3D6E` | SECRET_OF_MANA_PIECE | 266 | 1226 |  |  |  |
| `0x0C3E78` | `$CC:3E78` | SECRET_OF_MANA_PIECE | 355 | 1226 |  |  |  |
| `0x0C3FDB` | `$CC:3FDB` | SECRET_OF_MANA_PIECE | 343 | 2002 |  |  |  |
| `0x0C4132` | `$CC:4132` | SECRET_OF_MANA_PIECE | 123 | 2002 |  |  |  |
| `0x0C41AD` | `$CC:41AD` | SECRET_OF_MANA_PIECE | 12 | 12 |  |  |  |
| `0x0C41B9` | `$CC:41B9` | SECRET_OF_MANA_PIECE | 3723 | 8202 |  |  |  |
| `0x0C5044` | `$CC:5044` | SECRET_OF_MANA_PIECE | 3317 | 8002 |  |  |  |
| `0x0C5D39` | `$CC:5D39` | SECRET_OF_MANA_PIECE | 24 | 32 |  |  |  |
| `0x0C5D51` | `$CC:5D51` | SECRET_OF_MANA_PIECE | 1722 | 6146 |  |  |  |
| `0x0C640B` | `$CC:640B` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0C6410` | `$CC:6410` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0C6418` | `$CC:6418` | SECRET_OF_MANA_PIECE | 420 | 1218 |  |  |  |
| `0x0C65BC` | `$CC:65BC` | SECRET_OF_MANA_PIECE | 194 | 1218 |  |  |  |
| `0x0C667E` | `$CC:667E` | SECRET_OF_MANA_PIECE | 426 | 1802 |  |  |  |
| `0x0C6828` | `$CC:6828` | SECRET_OF_MANA_PIECE | 44 | 1802 |  |  |  |
| `0x0C6854` | `$CC:6854` | SECRET_OF_MANA_PIECE | 430 | 938 |  |  |  |
| `0x0C6A02` | `$CC:6A02` | SECRET_OF_MANA_PIECE | 408 | 1056 |  |  |  |
| `0x0C6B9A` | `$CC:6B9A` | SECRET_OF_MANA_PIECE | 296 | 872 |  |  |  |
| `0x0C6CC2` | `$CC:6CC2` | SECRET_OF_MANA_PIECE | 1267 | 4098 |  |  |  |
| `0x0C71B5` | `$CC:71B5` | SECRET_OF_MANA_PIECE | 954 | 4098 |  |  |  |
| `0x0C756F` | `$CC:756F` | SECRET_OF_MANA_PIECE | 1493 | 8962 |  |  |  |
| `0x0C7B44` | `$CC:7B44` | SECRET_OF_MANA_PIECE | 1299 | 8962 |  |  |  |
| `0x0C8057` | `$CC:8057` | SECRET_OF_MANA_PIECE | 22 | 22 |  |  |  |
| `0x0C806D` | `$CC:806D` | SECRET_OF_MANA_PIECE | 24 | 26 |  |  |  |
| `0x0C8085` | `$CC:8085` | SECRET_OF_MANA_PIECE | 7 | 12 |  |  |  |
| `0x0C808C` | `$CC:808C` | SECRET_OF_MANA_PIECE | 7 | 12 |  |  |  |
| `0x0C8093` | `$CC:8093` | SECRET_OF_MANA_PIECE | 28 | 38 |  |  |  |
| `0x0C80AF` | `$CC:80AF` | SECRET_OF_MANA_PIECE | 37 | 50 |  |  |  |
| `0x0C80D4` | `$CC:80D4` | SECRET_OF_MANA_PIECE | 456 | 3050 |  |  |  |
| `0x0C829C` | `$CC:829C` | SECRET_OF_MANA_PIECE | 74 | 3050 |  |  |  |
| `0x0C82E6` | `$CC:82E6` | SECRET_OF_MANA_PIECE | 130 | 486 |  |  |  |
| `0x0C8368` | `$CC:8368` | SECRET_OF_MANA_PIECE | 39 | 442 |  |  |  |
| `0x0C838F` | `$CC:838F` | SECRET_OF_MANA_PIECE | 150 | 478 |  |  |  |
| `0x0C8425` | `$CC:8425` | SECRET_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x0C8429` | `$CC:8429` | SECRET_OF_MANA_PIECE | 349 | 4902 |  |  |  |
| `0x0C8586` | `$CC:8586` | SECRET_OF_MANA_PIECE | 132 | 4902 |  |  |  |
| `0x0C860A` | `$CC:860A` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0C860F` | `$CC:860F` | SECRET_OF_MANA_PIECE | 69 | 110 |  |  |  |
| `0x0C8654` | `$CC:8654` | SECRET_OF_MANA_PIECE | 144 | 1026 |  |  |  |
| `0x0C86E4` | `$CC:86E4` | SECRET_OF_MANA_PIECE | 309 | 1026 |  |  |  |
| `0x0C8819` | `$CC:8819` | SECRET_OF_MANA_PIECE | 54 | 117 |  |  |  |
| `0x0C884F` | `$CC:884F` | SECRET_OF_MANA_PIECE | 165 | 650 |  |  |  |
| `0x0C88F4` | `$CC:88F4` | SECRET_OF_MANA_PIECE | 535 | 1362 |  |  |  |
| `0x0C8B0B` | `$CC:8B0B` | SECRET_OF_MANA_PIECE | 232 | 1362 |  |  |  |
| `0x0C8BF3` | `$CC:8BF3` | SECRET_OF_MANA_PIECE | 506 | 1442 |  |  |  |
| `0x0C8DED` | `$CC:8DED` | SECRET_OF_MANA_PIECE | 336 | 530 |  |  |  |
| `0x0C8F3D` | `$CC:8F3D` | SECRET_OF_MANA_PIECE | 99 | 6146 |  |  |  |
| `0x0C8FA0` | `$CC:8FA0` | SECRET_OF_MANA_PIECE | 338 | 1586 |  |  |  |
| `0x0C90F2` | `$CC:90F2` | SECRET_OF_MANA_PIECE | 511 | 1586 |  |  |  |
| `0x0CF000` | `$CC:F000` | SECRET_OF_MANA_PIECE | 563 | 932 |  |  |  |
| `0x0CF233` | `$CC:F233` | SECRET_OF_MANA_PIECE | 202 | 546 |  |  |  |
| `0x0CF2FD` | `$CC:F2FD` | SECRET_OF_MANA_PIECE | 51 | 546 |  |  |  |
| `0x0CF330` | `$CC:F330` | SECRET_OF_MANA_PIECE | 737 | 2602 |  |  |  |
| `0x0CF611` | `$CC:F611` | SECRET_OF_MANA_PIECE | 774 | 2602 |  |  |  |
| `0x0CF917` | `$CC:F917` | SECRET_OF_MANA_PIECE | 497 | 578 |  |  |  |
| `0x0CFB08` | `$CC:FB08` | SECRET_OF_MANA_PIECE | 154 | 578 |  |  |  |
| `0x0D0804` | `$CD:0804` | SECRET_OF_MANA_PIECE | 7 | 226 |  |  |  |
| `0x0D080B` | `$CD:080B` | SECRET_OF_MANA_PIECE | 81 | 482 |  |  |  |
| `0x0D085C` | `$CD:085C` | SECRET_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x0D0864` | `$CD:0864` | SECRET_OF_MANA_PIECE | 595 | 1162 |  |  |  |
| `0x0D0AB7` | `$CD:0AB7` | SECRET_OF_MANA_PIECE | 475 | 1162 |  |  |  |
| `0x0D0C92` | `$CD:0C92` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0D0C97` | `$CD:0C97` | SECRET_OF_MANA_PIECE | 1320 | 4594 |  |  |  |
| `0x0D11BF` | `$CD:11BF` | SECRET_OF_MANA_PIECE | 1082 | 4594 |  |  |  |
| `0x0D15F9` | `$CD:15F9` | SECRET_OF_MANA_PIECE | 1190 | 4610 |  |  |  |
| `0x0D1A9F` | `$CD:1A9F` | SECRET_OF_MANA_PIECE | 855 | 4610 |  |  |  |
| `0x0D1DF6` | `$CD:1DF6` | SECRET_OF_MANA_PIECE | 901 | 1922 |  |  |  |
| `0x0D217B` | `$CD:217B` | SECRET_OF_MANA_PIECE | 599 | 1922 |  |  |  |
| `0x0D23D2` | `$CD:23D2` | SECRET_OF_MANA_PIECE | 4 | 8 |  |  |  |
| `0x0D23D6` | `$CD:23D6` | SECRET_OF_MANA_PIECE | 828 | 2706 |  |  |  |
| `0x0D2712` | `$CD:2712` | SECRET_OF_MANA_PIECE | 950 | 2706 |  |  |  |
| `0x0D2AC8` | `$CD:2AC8` | SECRET_OF_MANA_PIECE | 347 | 2562 |  |  |  |
| `0x0D2C23` | `$CD:2C23` | SECRET_OF_MANA_PIECE | 606 | 2562 |  |  |  |
| `0x0D2E81` | `$CD:2E81` | SECRET_OF_MANA_PIECE | 118 | 770 |  |  |  |
| `0x0D2EF7` | `$CD:2EF7` | SECRET_OF_MANA_PIECE | 181 | 770 |  |  |  |
| `0x0D2FAC` | `$CD:2FAC` | SECRET_OF_MANA_PIECE | 424 | 902 |  |  |  |
| `0x0D3154` | `$CD:3154` | SECRET_OF_MANA_PIECE | 46 | 902 |  |  |  |
| `0x0D3182` | `$CD:3182` | SECRET_OF_MANA_PIECE | 2904 | 8122 |  |  |  |
| `0x0D3CDA` | `$CD:3CDA` | SECRET_OF_MANA_PIECE | 3183 | 8122 |  |  |  |
| `0x0D4949` | `$CD:4949` | SECRET_OF_MANA_PIECE | 358 | 2114 |  |  |  |
| `0x0D4AAF` | `$CD:4AAF` | SECRET_OF_MANA_PIECE | 358 | 2114 |  |  |  |
| `0x0D4C15` | `$CD:4C15` | SECRET_OF_MANA_PIECE | 229 | 578 |  |  |  |
| `0x0D4CFA` | `$CD:4CFA` | SECRET_OF_MANA_PIECE | 76 | 578 |  |  |  |
| `0x0D4D46` | `$CD:4D46` | SECRET_OF_MANA_PIECE | 401 | 1922 |  |  |  |
| `0x0D4ED7` | `$CD:4ED7` | SECRET_OF_MANA_PIECE | 532 | 1922 |  |  |  |
| `0x0D50EB` | `$CD:50EB` | SECRET_OF_MANA_PIECE | 281 | 730 |  |  |  |
| `0x0D5204` | `$CD:5204` | SECRET_OF_MANA_PIECE | 223 | 730 |  |  |  |
| `0x0D52E3` | `$CD:52E3` | SECRET_OF_MANA_PIECE | 17 | 22 |  |  |  |
| `0x0D52F4` | `$CD:52F4` | SECRET_OF_MANA_PIECE | 13 | 20 |  |  |  |
| `0x0D5301` | `$CD:5301` | SECRET_OF_MANA_PIECE | 13 | 20 |  |  |  |
| `0x0D530E` | `$CD:530E` | SECRET_OF_MANA_PIECE | 189 | 898 |  |  |  |
| `0x0D53CB` | `$CD:53CB` | SECRET_OF_MANA_PIECE | 154 | 898 |  |  |  |
| `0x0D5465` | `$CD:5465` | SECRET_OF_MANA_PIECE | 641 | 2882 |  |  |  |
| `0x0D56E6` | `$CD:56E6` | SECRET_OF_MANA_PIECE | 711 | 2882 |  |  |  |
| `0x0D59AD` | `$CD:59AD` | SECRET_OF_MANA_PIECE | 306 | 1122 |  |  |  |
| `0x0D5ADF` | `$CD:5ADF` | SECRET_OF_MANA_PIECE | 140 | 1122 |  |  |  |
| `0x0D5B6B` | `$CD:5B6B` | SECRET_OF_MANA_PIECE | 812 | 3842 |  |  |  |
| `0x0D5E97` | `$CD:5E97` | SECRET_OF_MANA_PIECE | 757 | 3842 |  |  |  |
| `0x0D618C` | `$CD:618C` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0D6192` | `$CD:6192` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0D619A` | `$CD:619A` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0D61A2` | `$CD:61A2` | SECRET_OF_MANA_PIECE | 221 | 902 |  |  |  |
| `0x0D627F` | `$CD:627F` | SECRET_OF_MANA_PIECE | 85 | 902 |  |  |  |
| `0x0D62D4` | `$CD:62D4` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0D62DC` | `$CD:62DC` | SECRET_OF_MANA_PIECE | 10 | 11 |  |  |  |
| `0x0D62E6` | `$CD:62E6` | SECRET_OF_MANA_PIECE | 254 | 1602 |  |  |  |
| `0x0D63E4` | `$CD:63E4` | SECRET_OF_MANA_PIECE | 91 | 1602 |  |  |  |
| `0x0D643F` | `$CD:643F` | SECRET_OF_MANA_PIECE | 358 | 2002 |  |  |  |
| `0x0D65A5` | `$CD:65A5` | SECRET_OF_MANA_PIECE | 217 | 2002 |  |  |  |
| `0x0D667E` | `$CD:667E` | SECRET_OF_MANA_PIECE | 1536 | 4610 |  |  |  |
| `0x0D6C7E` | `$CD:6C7E` | SECRET_OF_MANA_PIECE | 1662 | 4610 |  |  |  |
| `0x0D72FC` | `$CD:72FC` | SECRET_OF_MANA_PIECE | 181 | 1346 |  |  |  |
| `0x0D73B1` | `$CD:73B1` | SECRET_OF_MANA_PIECE | 326 | 1346 |  |  |  |
| `0x0D74F7` | `$CD:74F7` | SECRET_OF_MANA_PIECE | 529 | 7362 |  |  |  |
| `0x0D7708` | `$CD:7708` | SECRET_OF_MANA_PIECE | 991 | 7362 |  |  |  |
| `0x0D7AE7` | `$CD:7AE7` | SECRET_OF_MANA_PIECE | 932 | 2690 |  |  |  |
| `0x0D7E8B` | `$CD:7E8B` | SECRET_OF_MANA_PIECE | 553 | 2690 |  |  |  |
| `0x0D80B4` | `$CD:80B4` | SECRET_OF_MANA_PIECE | 747 | 4178 |  |  |  |
| `0x0D839F` | `$CD:839F` | SECRET_OF_MANA_PIECE | 400 | 4178 |  |  |  |
| `0x0D852F` | `$CD:852F` | SECRET_OF_MANA_PIECE | 442 | 1507 |  |  |  |
| `0x0D86E9` | `$CD:86E9` | SECRET_OF_MANA_PIECE | 185 | 1507 |  |  |  |
| `0x0D87A2` | `$CD:87A2` | SECRET_OF_MANA_PIECE | 96 | 477 |  |  |  |
| `0x0D8802` | `$CD:8802` | SECRET_OF_MANA_PIECE | 48 | 477 |  |  |  |
| `0x0D8832` | `$CD:8832` | SECRET_OF_MANA_PIECE | 143 | 746 |  |  |  |
| `0x0D88C1` | `$CD:88C1` | SECRET_OF_MANA_PIECE | 97 | 746 |  |  |  |
| `0x0D8922` | `$CD:8922` | SECRET_OF_MANA_PIECE | 37 | 50 |  |  |  |
| `0x0D8947` | `$CD:8947` | SECRET_OF_MANA_PIECE | 15 | 50 |  |  |  |
| `0x0D8956` | `$CD:8956` | SECRET_OF_MANA_PIECE | 4 | 8 |  |  |  |
| `0x0D895A` | `$CD:895A` | SECRET_OF_MANA_PIECE | 2478 | 9986 |  |  |  |
| `0x0D9308` | `$CD:9308` | SECRET_OF_MANA_PIECE | 2779 | 9986 |  |  |  |
| `0x0D9DE3` | `$CD:9DE3` | SECRET_OF_MANA_PIECE | 3830 | 9218 |  |  |  |
| `0x0DACD9` | `$CD:ACD9` | SECRET_OF_MANA_PIECE | 2294 | 9218 |  |  |  |
| `0x0DB5CF` | `$CD:B5CF` | SECRET_OF_MANA_PIECE | 634 | 1922 |  |  |  |
| `0x0DB849` | `$CD:B849` | SECRET_OF_MANA_PIECE | 663 | 1922 |  |  |  |
| `0x0DBAE0` | `$CD:BAE0` | SECRET_OF_MANA_PIECE | 318 | 3074 |  |  |  |
| `0x0DBC1E` | `$CD:BC1E` | SECRET_OF_MANA_PIECE | 522 | 3074 |  |  |  |
| `0x0DBE28` | `$CD:BE28` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0DBE36` | `$CD:BE36` | SECRET_OF_MANA_PIECE | 1093 | 4002 |  |  |  |
| `0x0DC27B` | `$CD:C27B` | SECRET_OF_MANA_PIECE | 165 | 4002 |  |  |  |
| `0x0DC320` | `$CD:C320` | SECRET_OF_MANA_PIECE | 1298 | 3802 |  |  |  |
| `0x0DC832` | `$CD:C832` | SECRET_OF_MANA_PIECE | 131 | 3802 |  |  |  |
| `0x0DC8B5` | `$CD:C8B5` | SECRET_OF_MANA_PIECE | 196 | 278 |  |  |  |
| `0x0DC979` | `$CD:C979` | SECRET_OF_MANA_PIECE | 79 | 278 |  |  |  |
| `0x0DC9C8` | `$CD:C9C8` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0DC9D0` | `$CD:C9D0` | SECRET_OF_MANA_PIECE | 22 | 22 |  |  |  |
| `0x0DC9E6` | `$CD:C9E6` | SECRET_OF_MANA_PIECE | 8 | 44 |  |  |  |
| `0x0DC9EE` | `$CD:C9EE` | SECRET_OF_MANA_PIECE | 16 | 20 |  |  |  |
| `0x0DC9FE` | `$CD:C9FE` | SECRET_OF_MANA_PIECE | 18 | 20 |  |  |  |
| `0x0DCA10` | `$CD:CA10` | SECRET_OF_MANA_PIECE | 19 | 20 |  |  |  |
| `0x0DCA23` | `$CD:CA23` | SECRET_OF_MANA_PIECE | 1267 | 6002 |  |  |  |
| `0x0DCF16` | `$CD:CF16` | SECRET_OF_MANA_PIECE | 272 | 6002 |  |  |  |
| `0x0DD026` | `$CD:D026` | SECRET_OF_MANA_PIECE | 12 | 20 |  |  |  |
| `0x0DD032` | `$CD:D032` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0DD03A` | `$CD:D03A` | SECRET_OF_MANA_PIECE | 7 | 8 |  |  |  |
| `0x0DD041` | `$CD:D041` | SECRET_OF_MANA_PIECE | 4 | 8 |  |  |  |
| `0x0DD045` | `$CD:D045` | SECRET_OF_MANA_PIECE | 12 | 17 |  |  |  |
| `0x0DD051` | `$CD:D051` | SECRET_OF_MANA_PIECE | 9 | 20 |  |  |  |
| `0x0DD05A` | `$CD:D05A` | SECRET_OF_MANA_PIECE | 1241 | 4002 |  |  |  |
| `0x0DD533` | `$CD:D533` | SECRET_OF_MANA_PIECE | 138 | 4002 |  |  |  |
| `0x0DD5BD` | `$CD:D5BD` | SECRET_OF_MANA_PIECE | 111 | 602 |  |  |  |
| `0x0DD62C` | `$CD:D62C` | SECRET_OF_MANA_PIECE | 183 | 288 |  |  |  |
| `0x0DD6E3` | `$CD:D6E3` | SECRET_OF_MANA_PIECE | 15 | 16 |  |  |  |
| `0x0DD6F2` | `$CD:D6F2` | SECRET_OF_MANA_PIECE | 374 | 1602 |  |  |  |
| `0x0DD868` | `$CD:D868` | SECRET_OF_MANA_PIECE | 75 | 1602 |  |  |  |
| `0x0DD8B3` | `$CD:D8B3` | SECRET_OF_MANA_PIECE | 132 | 902 |  |  |  |
| `0x0DD937` | `$CD:D937` | SECRET_OF_MANA_PIECE | 71 | 902 |  |  |  |
| `0x0DD97E` | `$CD:D97E` | SECRET_OF_MANA_PIECE | 243 | 1202 |  |  |  |
| `0x0DDA71` | `$CD:DA71` | SECRET_OF_MANA_PIECE | 71 | 1202 |  |  |  |
| `0x0DDAB8` | `$CD:DAB8` | SECRET_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x0DDAC2` | `$CD:DAC2` | SECRET_OF_MANA_PIECE | 16 | 23 |  |  |  |
| `0x0DDAD2` | `$CD:DAD2` | SECRET_OF_MANA_PIECE | 247 | 962 |  |  |  |
| `0x0DDBC9` | `$CD:DBC9` | SECRET_OF_MANA_PIECE | 100 | 962 |  |  |  |
| `0x0DDC2D` | `$CD:DC2D` | SECRET_OF_MANA_PIECE | 6 | 8 |  |  |  |
| `0x0DDC33` | `$CD:DC33` | SECRET_OF_MANA_PIECE | 202 | 902 |  |  |  |
| `0x0DDCFD` | `$CD:DCFD` | SECRET_OF_MANA_PIECE | 47 | 902 |  |  |  |
| `0x0DDD2C` | `$CD:DD2C` | SECRET_OF_MANA_PIECE | 459 | 1602 |  |  |  |
| `0x0DDEF7` | `$CD:DEF7` | SECRET_OF_MANA_PIECE | 47 | 90 |  |  |  |
| `0x0DDF26` | `$CD:DF26` | SECRET_OF_MANA_PIECE | 38 | 90 |  |  |  |
| `0x0DDF4C` | `$CD:DF4C` | SECRET_OF_MANA_PIECE | 235 | 902 |  |  |  |
| `0x0DE037` | `$CD:E037` | SECRET_OF_MANA_PIECE | 33 | 902 |  |  |  |
| `0x0DE058` | `$CD:E058` | SECRET_OF_MANA_PIECE | 686 | 2306 |  |  |  |
| `0x0DE306` | `$CD:E306` | SECRET_OF_MANA_PIECE | 533 | 2306 |  |  |  |
| `0x0DE51B` | `$CD:E51B` | SECRET_OF_MANA_PIECE | 727 | 2306 |  |  |  |
| `0x0DE7F2` | `$CD:E7F2` | SECRET_OF_MANA_PIECE | 469 | 2306 |  |  |  |
| `0x0DE9C7` | `$CD:E9C7` | SECRET_OF_MANA_PIECE | 321 | 1666 |  |  |  |
| `0x0DEB08` | `$CD:EB08` | SECRET_OF_MANA_PIECE | 275 | 1666 |  |  |  |
| `0x0DEC1B` | `$CD:EC1B` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0DEC29` | `$CD:EC29` | SECRET_OF_MANA_PIECE | 9 | 14 |  |  |  |
| `0x0DEC32` | `$CD:EC32` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0DEC40` | `$CD:EC40` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0DEC48` | `$CD:EC48` | SECRET_OF_MANA_PIECE | 20 | 26 |  |  |  |
| `0x0DEC5C` | `$CD:EC5C` | SECRET_OF_MANA_PIECE | 67 | 4098 |  |  |  |
| `0x0DEC9F` | `$CD:EC9F` | SECRET_OF_MANA_PIECE | 14 | 26 |  |  |  |
| `0x0DECAD` | `$CD:ECAD` | SECRET_OF_MANA_PIECE | 20 | 26 |  |  |  |
| `0x0DECC1` | `$CD:ECC1` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0DECC6` | `$CD:ECC6` | SECRET_OF_MANA_PIECE | 354 | 2002 |  |  |  |
| `0x0DEE28` | `$CD:EE28` | SECRET_OF_MANA_PIECE | 59 | 2002 |  |  |  |
| `0x0DEE63` | `$CD:EE63` | SECRET_OF_MANA_PIECE | 313 | 1602 |  |  |  |
| `0x0DEF9C` | `$CD:EF9C` | SECRET_OF_MANA_PIECE | 47 | 1602 |  |  |  |
| `0x0DEFCB` | `$CD:EFCB` | SECRET_OF_MANA_PIECE | 382 | 1602 |  |  |  |
| `0x0DF149` | `$CD:F149` | SECRET_OF_MANA_PIECE | 45 | 1602 |  |  |  |
| `0x0DF176` | `$CD:F176` | SECRET_OF_MANA_PIECE | 38 | 50 |  |  |  |
| `0x0DF19C` | `$CD:F19C` | SECRET_OF_MANA_PIECE | 36 | 50 |  |  |  |
| `0x0DF1C0` | `$CD:F1C0` | SECRET_OF_MANA_PIECE | 31 | 50 |  |  |  |
| `0x0DF1DF` | `$CD:F1DF` | SECRET_OF_MANA_PIECE | 42 | 156 |  |  |  |
| `0x0DF209` | `$CD:F209` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0DF217` | `$CD:F217` | SECRET_OF_MANA_PIECE | 615 | 1730 |  |  |  |
| `0x0DF47E` | `$CD:F47E` | SECRET_OF_MANA_PIECE | 515 | 1730 |  |  |  |
| `0x0DF681` | `$CD:F681` | SECRET_OF_MANA_PIECE | 36 | 42 |  |  |  |
| `0x0DF6A5` | `$CD:F6A5` | SECRET_OF_MANA_PIECE | 38 | 42 |  |  |  |
| `0x0DF6CB` | `$CD:F6CB` | SECRET_OF_MANA_PIECE | 29 | 42 |  |  |  |
| `0x0DF6E8` | `$CD:F6E8` | SECRET_OF_MANA_PIECE | 236 | 1026 |  |  |  |
| `0x0DF7D4` | `$CD:F7D4` | SECRET_OF_MANA_PIECE | 460 | 1026 |  |  |  |
| `0x0DF9A0` | `$CD:F9A0` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0DF9A6` | `$CD:F9A6` | SECRET_OF_MANA_PIECE | 713 | 2306 |  |  |  |
| `0x0DFC6F` | `$CD:FC6F` | SECRET_OF_MANA_PIECE | 683 | 2306 |  |  |  |
| `0x0DFF1A` | `$CD:FF1A` | SECRET_OF_MANA_PIECE | 815 | 2306 |  |  |  |
| `0x0E0249` | `$CE:0249` | SECRET_OF_MANA_PIECE | 845 | 2306 |  |  |  |
| `0x0E0596` | `$CE:0596` | SECRET_OF_MANA_PIECE | 1319 | 2306 |  |  |  |
| `0x0E0ABD` | `$CE:0ABD` | SECRET_OF_MANA_PIECE | 1097 | 2690 |  |  |  |
| `0x0E0F06` | `$CE:0F06` | SECRET_OF_MANA_PIECE | 524 | 2690 |  |  |  |
| `0x0E1112` | `$CE:1112` | SECRET_OF_MANA_PIECE | 197 | 802 |  |  |  |
| `0x0E11D7` | `$CE:11D7` | SECRET_OF_MANA_PIECE | 68 | 802 |  |  |  |
| `0x0E121B` | `$CE:121B` | SECRET_OF_MANA_PIECE | 6 | 12 |  |  |  |
| `0x0E1221` | `$CE:1221` | SECRET_OF_MANA_PIECE | 8 | 12 |  |  |  |
| `0x0E1229` | `$CE:1229` | SECRET_OF_MANA_PIECE | 119 | 578 |  |  |  |
| `0x0E12A0` | `$CE:12A0` | SECRET_OF_MANA_PIECE | 45 | 578 |  |  |  |
| `0x0E12CD` | `$CE:12CD` | SECRET_OF_MANA_PIECE | 113 | 578 |  |  |  |
| `0x0E133E` | `$CE:133E` | SECRET_OF_MANA_PIECE | 46 | 578 |  |  |  |
| `0x0E136C` | `$CE:136C` | SECRET_OF_MANA_PIECE | 20 | 27 |  |  |  |
| `0x0E1380` | `$CE:1380` | SECRET_OF_MANA_PIECE | 10 | 27 |  |  |  |
| `0x0E138A` | `$CE:138A` | SECRET_OF_MANA_PIECE | 286 | 1026 |  |  |  |
| `0x0E14A8` | `$CE:14A8` | SECRET_OF_MANA_PIECE | 82 | 1026 |  |  |  |
| `0x0E14FA` | `$CE:14FA` | SECRET_OF_MANA_PIECE | 67 | 354 |  |  |  |
| `0x0E153D` | `$CE:153D` | SECRET_OF_MANA_PIECE | 22 | 354 |  |  |  |
| `0x0E1553` | `$CE:1553` | SECRET_OF_MANA_PIECE | 268 | 1026 |  |  |  |
| `0x0E165F` | `$CE:165F` | SECRET_OF_MANA_PIECE | 99 | 1026 |  |  |  |
| `0x0E16C2` | `$CE:16C2` | SECRET_OF_MANA_PIECE | 8 | 32 |  |  |  |
| `0x0E16CA` | `$CE:16CA` | SECRET_OF_MANA_PIECE | 168 | 898 |  |  |  |
| `0x0E1772` | `$CE:1772` | SECRET_OF_MANA_PIECE | 86 | 898 |  |  |  |
| `0x0E17C8` | `$CE:17C8` | SECRET_OF_MANA_PIECE | 230 | 1154 |  |  |  |
| `0x0E18AE` | `$CE:18AE` | SECRET_OF_MANA_PIECE | 110 | 1154 |  |  |  |
| `0x0E191C` | `$CE:191C` | SECRET_OF_MANA_PIECE | 232 | 1026 |  |  |  |
| `0x0E1A04` | `$CE:1A04` | SECRET_OF_MANA_PIECE | 124 | 1026 |  |  |  |
| `0x0E1A80` | `$CE:1A80` | SECRET_OF_MANA_PIECE | 19 | 28 |  |  |  |
| `0x0E1A93` | `$CE:1A93` | SECRET_OF_MANA_PIECE | 21 | 28 |  |  |  |
| `0x0E1AA8` | `$CE:1AA8` | SECRET_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x0E1ABA` | `$CE:1ABA` | SECRET_OF_MANA_PIECE | 18 | 26 |  |  |  |
| `0x0E1ACC` | `$CE:1ACC` | SECRET_OF_MANA_PIECE | 16 | 22 |  |  |  |
| `0x0E1ADC` | `$CE:1ADC` | SECRET_OF_MANA_PIECE | 18 | 24 |  |  |  |
| `0x0E1AEE` | `$CE:1AEE` | SECRET_OF_MANA_PIECE | 237 | 914 |  |  |  |
| `0x0E1BDB` | `$CE:1BDB` | SECRET_OF_MANA_PIECE | 166 | 914 |  |  |  |
| `0x0E1C81` | `$CE:1C81` | SECRET_OF_MANA_PIECE | 8 | 18 |  |  |  |
| `0x0E1C89` | `$CE:1C89` | SECRET_OF_MANA_PIECE | 8 | 18 |  |  |  |
| `0x0E1C91` | `$CE:1C91` | SECRET_OF_MANA_PIECE | 7 | 18 |  |  |  |
| `0x0E1C98` | `$CE:1C98` | SECRET_OF_MANA_PIECE | 182 | 886 |  |  |  |
| `0x0E1D4E` | `$CE:1D4E` | SECRET_OF_MANA_PIECE | 155 | 886 |  |  |  |
| `0x0E1DE9` | `$CE:1DE9` | SECRET_OF_MANA_PIECE | 40 | 51 |  |  |  |
| `0x0E1E11` | `$CE:1E11` | SECRET_OF_MANA_PIECE | 7 | 8 |  |  |  |
| `0x0E1E18` | `$CE:1E18` | SECRET_OF_MANA_PIECE | 6 | 8 |  |  |  |
| `0x0E1E1E` | `$CE:1E1E` | SECRET_OF_MANA_PIECE | 15 | 20 |  |  |  |
| `0x0E1E2D` | `$CE:1E2D` | SECRET_OF_MANA_PIECE | 13 | 20 |  |  |  |
| `0x0E1E3A` | `$CE:1E3A` | SECRET_OF_MANA_PIECE | 10 | 20 |  |  |  |
| `0x0E1E44` | `$CE:1E44` | SECRET_OF_MANA_PIECE | 589 | 1676 |  |  |  |
| `0x0E2091` | `$CE:2091` | SECRET_OF_MANA_PIECE | 512 | 1676 |  |  |  |
| `0x0E2291` | `$CE:2291` | SECRET_OF_MANA_PIECE | 96 | 2114 |  |  |  |
| `0x0E22F1` | `$CE:22F1` | SECRET_OF_MANA_PIECE | 455 | 2114 |  |  |  |
| `0x0E24B8` | `$CE:24B8` | SECRET_OF_MANA_PIECE | 465 | 902 |  |  |  |
| `0x0E2689` | `$CE:2689` | SECRET_OF_MANA_PIECE | 280 | 4098 |  |  |  |
| `0x0E27A1` | `$CE:27A1` | SECRET_OF_MANA_PIECE | 117 | 366 |  |  |  |
| `0x0E2816` | `$CE:2816` | SECRET_OF_MANA_PIECE | 99 | 392 |  |  |  |
| `0x0E2879` | `$CE:2879` | SECRET_OF_MANA_PIECE | 300 | 4098 |  |  |  |
| `0x0E29A5` | `$CE:29A5` | SECRET_OF_MANA_PIECE | 378 | 2298 |  |  |  |
| `0x0E2B1F` | `$CE:2B1F` | SECRET_OF_MANA_PIECE | 4 | 10 |  |  |  |
| `0x0E2B23` | `$CE:2B23` | SECRET_OF_MANA_PIECE | 106 | 146 |  |  |  |
| `0x0E2B8D` | `$CE:2B8D` | SECRET_OF_MANA_PIECE | 118 | 662 |  |  |  |
| `0x0E2C03` | `$CE:2C03` | SECRET_OF_MANA_PIECE | 102 | 192 |  |  |  |
| `0x0E2C69` | `$CE:2C69` | SECRET_OF_MANA_PIECE | 131 | 722 |  |  |  |
| `0x0E2CEC` | `$CE:2CEC` | SECRET_OF_MANA_PIECE | 69 | 170 |  |  |  |
| `0x0E2D31` | `$CE:2D31` | SECRET_OF_MANA_PIECE | 21 | 32 |  |  |  |
| `0x0E2D46` | `$CE:2D46` | SECRET_OF_MANA_PIECE | 33 | 62 |  |  |  |
| `0x0E2D67` | `$CE:2D67` | SECRET_OF_MANA_PIECE | 23 | 52 |  |  |  |
| `0x0E2D7E` | `$CE:2D7E` | SECRET_OF_MANA_PIECE | 66 | 114 |  |  |  |
| `0x0E2DC0` | `$CE:2DC0` | SECRET_OF_MANA_PIECE | 67 | 170 |  |  |  |
| `0x0E2E03` | `$CE:2E03` | SECRET_OF_MANA_PIECE | 30 | 38 |  |  |  |
| `0x0E2E21` | `$CE:2E21` | SECRET_OF_MANA_PIECE | 229 | 14402 |  |  |  |
| `0x0E2F06` | `$CE:2F06` | SECRET_OF_MANA_PIECE | 12 | 12 |  |  |  |
| `0x0E2F12` | `$CE:2F12` | SECRET_OF_MANA_PIECE | 12 | 12 |  |  |  |
| `0x0E2F1E` | `$CE:2F1E` | SECRET_OF_MANA_PIECE | 12 | 12 |  |  |  |
| `0x0E2F2A` | `$CE:2F2A` | SECRET_OF_MANA_PIECE | 15 | 16 |  |  |  |
| `0x0E2F39` | `$CE:2F39` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0E2F41` | `$CE:2F41` | SECRET_OF_MANA_PIECE | 12 | 12 |  |  |  |
| `0x0E2F4D` | `$CE:2F4D` | SECRET_OF_MANA_PIECE | 13 | 17 |  |  |  |
| `0x0E2F5A` | `$CE:2F5A` | SECRET_OF_MANA_PIECE | 9 | 11 |  |  |  |
| `0x0E2F63` | `$CE:2F63` | SECRET_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x0E2F6D` | `$CE:2F6D` | SECRET_OF_MANA_PIECE | 10 | 14 |  |  |  |
| `0x0E2F77` | `$CE:2F77` | SECRET_OF_MANA_PIECE | 10 | 14 |  |  |  |
| `0x0E2F81` | `$CE:2F81` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0E2F87` | `$CE:2F87` | SECRET_OF_MANA_PIECE | 419 | 1282 |  |  |  |
| `0x0E312A` | `$CE:312A` | SECRET_OF_MANA_PIECE | 266 | 1282 |  |  |  |
| `0x0E3234` | `$CE:3234` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0E323C` | `$CE:323C` | SECRET_OF_MANA_PIECE | 417 | 1602 |  |  |  |
| `0x0E33DD` | `$CE:33DD` | SECRET_OF_MANA_PIECE | 249 | 1602 |  |  |  |
| `0x0E34D6` | `$CE:34D6` | SECRET_OF_MANA_PIECE | 90 | 386 |  |  |  |
| `0x0E3530` | `$CE:3530` | SECRET_OF_MANA_PIECE | 49 | 386 |  |  |  |
| `0x0E3561` | `$CE:3561` | SECRET_OF_MANA_PIECE | 274 | 1666 |  |  |  |
| `0x0E3673` | `$CE:3673` | SECRET_OF_MANA_PIECE | 168 | 1666 |  |  |  |
| `0x0E371B` | `$CE:371B` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0E3721` | `$CE:3721` | SECRET_OF_MANA_PIECE | 64 | 177 |  |  |  |
| `0x0E3761` | `$CE:3761` | SECRET_OF_MANA_PIECE | 103 | 182 |  |  |  |
| `0x0E37C8` | `$CE:37C8` | SECRET_OF_MANA_PIECE | 73 | 142 |  |  |  |
| `0x0E3811` | `$CE:3811` | SECRET_OF_MANA_PIECE | 53 | 194 |  |  |  |
| `0x0E3846` | `$CE:3846` | SECRET_OF_MANA_PIECE | 62 | 119 |  |  |  |
| `0x0E3884` | `$CE:3884` | SECRET_OF_MANA_PIECE | 64 | 170 |  |  |  |
| `0x0E38C4` | `$CE:38C4` | SECRET_OF_MANA_PIECE | 10 | 11 |  |  |  |
| `0x0E38CE` | `$CE:38CE` | SECRET_OF_MANA_PIECE | 67 | 90 |  |  |  |
| `0x0E3911` | `$CE:3911` | SECRET_OF_MANA_PIECE | 72 | 145 |  |  |  |
| `0x0E3959` | `$CE:3959` | SECRET_OF_MANA_PIECE | 115 | 210 |  |  |  |
| `0x0E39CC` | `$CE:39CC` | SECRET_OF_MANA_PIECE | 93 | 194 |  |  |  |
| `0x0E3A29` | `$CE:3A29` | SECRET_OF_MANA_PIECE | 155 | 258 |  |  |  |
| `0x0E3AC4` | `$CE:3AC4` | SECRET_OF_MANA_PIECE | 90 | 158 |  |  |  |
| `0x0E3B1E` | `$CE:3B1E` | SECRET_OF_MANA_PIECE | 34 | 142 |  |  |  |
| `0x0E3B40` | `$CE:3B40` | SECRET_OF_MANA_PIECE | 69 | 128 |  |  |  |
| `0x0E3B85` | `$CE:3B85` | SECRET_OF_MANA_PIECE | 87 | 182 |  |  |  |
| `0x0E3BDC` | `$CE:3BDC` | SECRET_OF_MANA_PIECE | 31 | 50 |  |  |  |
| `0x0E3BFB` | `$CE:3BFB` | SECRET_OF_MANA_PIECE | 84 | 132 |  |  |  |
| `0x0E3C4F` | `$CE:3C4F` | SECRET_OF_MANA_PIECE | 148 | 258 |  |  |  |
| `0x0E3CE3` | `$CE:3CE3` | SECRET_OF_MANA_PIECE | 632 | 2690 |  |  |  |
| `0x0E3F5B` | `$CE:3F5B` | SECRET_OF_MANA_PIECE | 755 | 2690 |  |  |  |
| `0x0E424E` | `$CE:424E` | SECRET_OF_MANA_PIECE | 1041 | 3458 |  |  |  |
| `0x0E465F` | `$CE:465F` | SECRET_OF_MANA_PIECE | 1169 | 3458 |  |  |  |
| `0x0E4AF0` | `$CE:4AF0` | SECRET_OF_MANA_PIECE | 227 | 1250 |  |  |  |
| `0x0E4BD3` | `$CE:4BD3` | SECRET_OF_MANA_PIECE | 69 | 106 |  |  |  |
| `0x0E4C18` | `$CE:4C18` | SECRET_OF_MANA_PIECE | 48 | 66 |  |  |  |
| `0x0E4C48` | `$CE:4C48` | SECRET_OF_MANA_PIECE | 44 | 74 |  |  |  |
| `0x0E4C74` | `$CE:4C74` | SECRET_OF_MANA_PIECE | 186 | 287 |  |  |  |
| `0x0E4D2E` | `$CE:4D2E` | SECRET_OF_MANA_PIECE | 93 | 184 |  |  |  |
| `0x0E4D8B` | `$CE:4D8B` | SECRET_OF_MANA_PIECE | 184 | 1202 |  |  |  |
| `0x0E4E43` | `$CE:4E43` | SECRET_OF_MANA_PIECE | 82 | 119 |  |  |  |
| `0x0E4E95` | `$CE:4E95` | SECRET_OF_MANA_PIECE | 57 | 110 |  |  |  |
| `0x0E4ECE` | `$CE:4ECE` | SECRET_OF_MANA_PIECE | 46 | 56 |  |  |  |
| `0x0E4EFC` | `$CE:4EFC` | SECRET_OF_MANA_PIECE | 121 | 262 |  |  |  |
| `0x0E4F75` | `$CE:4F75` | SECRET_OF_MANA_PIECE | 93 | 158 |  |  |  |
| `0x0E4FD2` | `$CE:4FD2` | SECRET_OF_MANA_PIECE | 99 | 134 |  |  |  |
| `0x0E5035` | `$CE:5035` | SECRET_OF_MANA_PIECE | 552 | 2498 |  |  |  |
| `0x0E525D` | `$CE:525D` | SECRET_OF_MANA_PIECE | 734 | 2498 |  |  |  |
| `0x0E553B` | `$CE:553B` | SECRET_OF_MANA_PIECE | 280 | 902 |  |  |  |
| `0x0E5653` | `$CE:5653` | SECRET_OF_MANA_PIECE | 310 | 902 |  |  |  |
| `0x0E5789` | `$CE:5789` | SECRET_OF_MANA_PIECE | 15 | 32 |  |  |  |
| `0x0E5798` | `$CE:5798` | SECRET_OF_MANA_PIECE | 15 | 27 |  |  |  |
| `0x0E57A7` | `$CE:57A7` | SECRET_OF_MANA_PIECE | 7 | 37 |  |  |  |
| `0x0E57AE` | `$CE:57AE` | SECRET_OF_MANA_PIECE | 14 | 37 |  |  |  |
| `0x0E57BC` | `$CE:57BC` | SECRET_OF_MANA_PIECE | 346 | 1766 |  |  |  |
| `0x0E5916` | `$CE:5916` | SECRET_OF_MANA_PIECE | 278 | 1766 |  |  |  |
| `0x0E5A2C` | `$CE:5A2C` | SECRET_OF_MANA_PIECE | 572 | 1602 |  |  |  |
| `0x0E5C68` | `$CE:5C68` | SECRET_OF_MANA_PIECE | 285 | 1602 |  |  |  |
| `0x0E5D85` | `$CE:5D85` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0E5D8D` | `$CE:5D8D` | SECRET_OF_MANA_PIECE | 1209 | 4902 |  |  |  |
| `0x0E6246` | `$CE:6246` | SECRET_OF_MANA_PIECE | 105 | 4902 |  |  |  |
| `0x0E62AF` | `$CE:62AF` | SECRET_OF_MANA_PIECE | 1137 | 3602 |  |  |  |
| `0x0E6720` | `$CE:6720` | SECRET_OF_MANA_PIECE | 92 | 3602 |  |  |  |
| `0x0E677C` | `$CE:677C` | SECRET_OF_MANA_PIECE | 18 | 20 |  |  |  |
| `0x0E678E` | `$CE:678E` | SECRET_OF_MANA_PIECE | 12 | 20 |  |  |  |
| `0x0E679A` | `$CE:679A` | SECRET_OF_MANA_PIECE | 9 | 20 |  |  |  |
| `0x0E67A3` | `$CE:67A3` | SECRET_OF_MANA_PIECE | 29 | 32 |  |  |  |
| `0x0E67C0` | `$CE:67C0` | SECRET_OF_MANA_PIECE | 214 | 370 |  |  |  |
| `0x0E6896` | `$CE:6896` | SECRET_OF_MANA_PIECE | 58 | 232 |  |  |  |
| `0x0E68D0` | `$CE:68D0` | SECRET_OF_MANA_PIECE | 849 | 2502 |  |  |  |
| `0x0E6C21` | `$CE:6C21` | SECRET_OF_MANA_PIECE | 140 | 2502 |  |  |  |
| `0x0E6CAD` | `$CE:6CAD` | SECRET_OF_MANA_PIECE | 230 | 902 |  |  |  |
| `0x0E6D93` | `$CE:6D93` | SECRET_OF_MANA_PIECE | 29 | 902 |  |  |  |
| `0x0E6DB0` | `$CE:6DB0` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0E6DB6` | `$CE:6DB6` | SECRET_OF_MANA_PIECE | 776 | 2502 |  |  |  |
| `0x0E70BE` | `$CE:70BE` | SECRET_OF_MANA_PIECE | 75 | 2502 |  |  |  |
| `0x0E7109` | `$CE:7109` | SECRET_OF_MANA_PIECE | 46 | 83 |  |  |  |
| `0x0E7137` | `$CE:7137` | SECRET_OF_MANA_PIECE | 218 | 427 |  |  |  |
| `0x0E7211` | `$CE:7211` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0E721F` | `$CE:721F` | SECRET_OF_MANA_PIECE | 35 | 79 |  |  |  |
| `0x0E7242` | `$CE:7242` | SECRET_OF_MANA_PIECE | 31 | 37 |  |  |  |
| `0x0E7261` | `$CE:7261` | SECRET_OF_MANA_PIECE | 29 | 30 |  |  |  |
| `0x0E727E` | `$CE:727E` | SECRET_OF_MANA_PIECE | 18 | 18 |  |  |  |
| `0x0E7290` | `$CE:7290` | SECRET_OF_MANA_PIECE | 19 | 22 |  |  |  |
| `0x0E72A3` | `$CE:72A3` | SECRET_OF_MANA_PIECE | 47 | 79 |  |  |  |
| `0x0E72D2` | `$CE:72D2` | SECRET_OF_MANA_PIECE | 53 | 79 |  |  |  |
| `0x0E7307` | `$CE:7307` | SECRET_OF_MANA_PIECE | 22 | 44 |  |  |  |
| `0x0E731D` | `$CE:731D` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0E732B` | `$CE:732B` | SECRET_OF_MANA_PIECE | 43 | 128 |  |  |  |
| `0x0E7356` | `$CE:7356` | SECRET_OF_MANA_PIECE | 398 | 2306 |  |  |  |
| `0x0E74E4` | `$CE:74E4` | SECRET_OF_MANA_PIECE | 734 | 2306 |  |  |  |
| `0x0E77C2` | `$CE:77C2` | SECRET_OF_MANA_PIECE | 23 | 32 |  |  |  |
| `0x0E77D9` | `$CE:77D9` | SECRET_OF_MANA_PIECE | 32 | 51 |  |  |  |
| `0x0E77F9` | `$CE:77F9` | SECRET_OF_MANA_PIECE | 29 | 37 |  |  |  |
| `0x0E7816` | `$CE:7816` | SECRET_OF_MANA_PIECE | 607 | 2306 |  |  |  |
| `0x0E7A75` | `$CE:7A75` | SECRET_OF_MANA_PIECE | 734 | 2306 |  |  |  |
| `0x0E7D53` | `$CE:7D53` | SECRET_OF_MANA_PIECE | 10 | 258 |  |  |  |
| `0x0E7D5D` | `$CE:7D5D` | SECRET_OF_MANA_PIECE | 1592 | 2522 |  |  |  |
| `0x0E8395` | `$CE:8395` | SECRET_OF_MANA_PIECE | 427 | 1186 |  |  |  |
| `0x0E8540` | `$CE:8540` | SECRET_OF_MANA_PIECE | 865 | 2882 |  |  |  |
| `0x0E88A1` | `$CE:88A1` | SECRET_OF_MANA_PIECE | 876 | 4034 |  |  |  |
| `0x0E8C0D` | `$CE:8C0D` | SECRET_OF_MANA_PIECE | 551 | 674 |  |  |  |
| `0x0E8E34` | `$CE:8E34` | SECRET_OF_MANA_PIECE | 106 | 807 |  |  |  |
| `0x0E8E9E` | `$CE:8E9E` | SECRET_OF_MANA_PIECE | 176 | 807 |  |  |  |
| `0x0E8F4E` | `$CE:8F4E` | SECRET_OF_MANA_PIECE | 116 | 722 |  |  |  |
| `0x0E8FC2` | `$CE:8FC2` | SECRET_OF_MANA_PIECE | 214 | 722 |  |  |  |
| `0x0E9098` | `$CE:9098` | SECRET_OF_MANA_PIECE | 81 | 462 |  |  |  |
| `0x0E90E9` | `$CE:90E9` | SECRET_OF_MANA_PIECE | 119 | 462 |  |  |  |
| `0x0E9160` | `$CE:9160` | SECRET_OF_MANA_PIECE | 91 | 506 |  |  |  |
| `0x0E91BB` | `$CE:91BB` | SECRET_OF_MANA_PIECE | 128 | 506 |  |  |  |
| `0x0E923B` | `$CE:923B` | SECRET_OF_MANA_PIECE | 625 | 3922 |  |  |  |
| `0x0E94AC` | `$CE:94AC` | SECRET_OF_MANA_PIECE | 1150 | 3922 |  |  |  |
| `0x0E992A` | `$CE:992A` | SECRET_OF_MANA_PIECE | 91 | 123 |  |  |  |
| `0x0E9985` | `$CE:9985` | SECRET_OF_MANA_PIECE | 53 | 112 |  |  |  |
| `0x0E99BA` | `$CE:99BA` | SECRET_OF_MANA_PIECE | 609 | 4482 |  |  |  |
| `0x0E9C1B` | `$CE:9C1B` | SECRET_OF_MANA_PIECE | 574 | 4482 |  |  |  |
| `0x0E9E59` | `$CE:9E59` | SECRET_OF_MANA_PIECE | 193 | 1052 |  |  |  |
| `0x0E9F1A` | `$CE:9F1A` | SECRET_OF_MANA_PIECE | 81 | 1052 |  |  |  |
| `0x0E9F6B` | `$CE:9F6B` | SECRET_OF_MANA_PIECE | 300 | 1112 |  |  |  |
| `0x0EA097` | `$CE:A097` | SECRET_OF_MANA_PIECE | 111 | 1112 |  |  |  |
| `0x0EA106` | `$CE:A106` | SECRET_OF_MANA_PIECE | 213 | 902 |  |  |  |
| `0x0EA1DB` | `$CE:A1DB` | SECRET_OF_MANA_PIECE | 108 | 902 |  |  |  |
| `0x0EA247` | `$CE:A247` | SECRET_OF_MANA_PIECE | 400 | 1482 |  |  |  |
| `0x0EA3D7` | `$CE:A3D7` | SECRET_OF_MANA_PIECE | 108 | 1482 |  |  |  |
| `0x0EA443` | `$CE:A443` | SECRET_OF_MANA_PIECE | 657 | 3202 |  |  |  |
| `0x0EA6D4` | `$CE:A6D4` | SECRET_OF_MANA_PIECE | 364 | 3202 |  |  |  |
| `0x0EA840` | `$CE:A840` | SECRET_OF_MANA_PIECE | 194 | 1202 |  |  |  |
| `0x0EA902` | `$CE:A902` | SECRET_OF_MANA_PIECE | 143 | 1202 |  |  |  |
| `0x0EA991` | `$CE:A991` | SECRET_OF_MANA_PIECE | 414 | 1922 |  |  |  |
| `0x0EAB2F` | `$CE:AB2F` | SECRET_OF_MANA_PIECE | 209 | 1922 |  |  |  |
| `0x0EAC00` | `$CE:AC00` | SECRET_OF_MANA_PIECE | 457 | 2306 |  |  |  |
| `0x0EADC9` | `$CE:ADC9` | SECRET_OF_MANA_PIECE | 186 | 2306 |  |  |  |
| `0x0EAE83` | `$CE:AE83` | SECRET_OF_MANA_PIECE | 188 | 1602 |  |  |  |
| `0x0EAF3F` | `$CE:AF3F` | SECRET_OF_MANA_PIECE | 119 | 1602 |  |  |  |
| `0x0EAFB6` | `$CE:AFB6` | SECRET_OF_MANA_PIECE | 77 | 134 |  |  |  |
| `0x0EB003` | `$CE:B003` | SECRET_OF_MANA_PIECE | 56 | 134 |  |  |  |
| `0x0EB03B` | `$CE:B03B` | SECRET_OF_MANA_PIECE | 288 | 902 |  |  |  |
| `0x0EB15B` | `$CE:B15B` | SECRET_OF_MANA_PIECE | 36 | 74 |  |  |  |
| `0x0EB17F` | `$CE:B17F` | SECRET_OF_MANA_PIECE | 66 | 110 |  |  |  |
| `0x0EB1C1` | `$CE:B1C1` | SECRET_OF_MANA_PIECE | 58 | 92 |  |  |  |
| `0x0EB1FB` | `$CE:B1FB` | SECRET_OF_MANA_PIECE | 21 | 74 |  |  |  |
| `0x0EB210` | `$CE:B210` | SECRET_OF_MANA_PIECE | 27 | 110 |  |  |  |
| `0x0EB22B` | `$CE:B22B` | SECRET_OF_MANA_PIECE | 26 | 92 |  |  |  |
| `0x0EB245` | `$CE:B245` | SECRET_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x0EB24F` | `$CE:B24F` | SECRET_OF_MANA_PIECE | 75 | 86 |  |  |  |
| `0x0EB29A` | `$CE:B29A` | SECRET_OF_MANA_PIECE | 44 | 44 |  |  |  |
| `0x0EB2C6` | `$CE:B2C6` | SECRET_OF_MANA_PIECE | 319 | 1026 |  |  |  |
| `0x0EB405` | `$CE:B405` | SECRET_OF_MANA_PIECE | 163 | 1026 |  |  |  |
| `0x0EB4A8` | `$CE:B4A8` | SECRET_OF_MANA_PIECE | 11 | 18 |  |  |  |
| `0x0EB4B3` | `$CE:B4B3` | SECRET_OF_MANA_PIECE | 45 | 112 |  |  |  |
| `0x0EB4E0` | `$CE:B4E0` | SECRET_OF_MANA_PIECE | 52 | 100 |  |  |  |
| `0x0EB514` | `$CE:B514` | SECRET_OF_MANA_PIECE | 19 | 50 |  |  |  |
| `0x0EB527` | `$CE:B527` | SECRET_OF_MANA_PIECE | 15 | 20 |  |  |  |
| `0x0EB536` | `$CE:B536` | SECRET_OF_MANA_PIECE | 5 | 8 |  |  |  |
| `0x0EB53B` | `$CE:B53B` | SECRET_OF_MANA_PIECE | 7 | 10 |  |  |  |
| `0x0EB542` | `$CE:B542` | SECRET_OF_MANA_PIECE | 7 | 10 |  |  |  |
| `0x0EB549` | `$CE:B549` | SECRET_OF_MANA_PIECE | 54 | 146 |  |  |  |
| `0x0EB57F` | `$CE:B57F` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0EB584` | `$CE:B584` | SECRET_OF_MANA_PIECE | 468 | 1538 |  |  |  |
| `0x0EB758` | `$CE:B758` | SECRET_OF_MANA_PIECE | 34 | 38 |  |  |  |
| `0x0EB77A` | `$CE:B77A` | SECRET_OF_MANA_PIECE | 32 | 38 |  |  |  |
| `0x0EB79A` | `$CE:B79A` | SECRET_OF_MANA_PIECE | 22 | 130 |  |  |  |
| `0x0EB7B0` | `$CE:B7B0` | SECRET_OF_MANA_PIECE | 6 | 8 |  |  |  |
| `0x0EB7B6` | `$CE:B7B6` | SECRET_OF_MANA_PIECE | 175 | 1538 |  |  |  |
| `0x0EB865` | `$CE:B865` | SECRET_OF_MANA_PIECE | 994 | 3074 |  |  |  |
| `0x0EBC47` | `$CE:BC47` | SECRET_OF_MANA_PIECE | 563 | 3074 |  |  |  |
| `0x0EBE7A` | `$CE:BE7A` | SECRET_OF_MANA_PIECE | 895 | 3074 |  |  |  |
| `0x0EC1F9` | `$CE:C1F9` | SECRET_OF_MANA_PIECE | 385 | 3074 |  |  |  |
| `0x0EC37A` | `$CE:C37A` | SECRET_OF_MANA_PIECE | 44 | 56 |  |  |  |
| `0x0EC3A6` | `$CE:C3A6` | SECRET_OF_MANA_PIECE | 36 | 56 |  |  |  |
| `0x0EC3CA` | `$CE:C3CA` | SECRET_OF_MANA_PIECE | 724 | 2690 |  |  |  |
| `0x0EC69E` | `$CE:C69E` | SECRET_OF_MANA_PIECE | 836 | 2690 |  |  |  |
| `0x0EC9E2` | `$CE:C9E2` | SECRET_OF_MANA_PIECE | 273 | 2306 |  |  |  |
| `0x0ECAF3` | `$CE:CAF3` | SECRET_OF_MANA_PIECE | 549 | 2306 |  |  |  |
| `0x0ECD18` | `$CE:CD18` | SECRET_OF_MANA_PIECE | 315 | 1802 |  |  |  |
| `0x0ECE53` | `$CE:CE53` | SECRET_OF_MANA_PIECE | 630 | 1802 |  |  |  |
| `0x0ED0C9` | `$CE:D0C9` | SECRET_OF_MANA_PIECE | 112 | 786 |  |  |  |
| `0x0ED139` | `$CE:D139` | SECRET_OF_MANA_PIECE | 184 | 786 |  |  |  |
| `0x0ED1F1` | `$CE:D1F1` | SECRET_OF_MANA_PIECE | 68 | 578 |  |  |  |
| `0x0ED235` | `$CE:D235` | SECRET_OF_MANA_PIECE | 386 | 1242 |  |  |  |
| `0x0ED3B7` | `$CE:D3B7` | SECRET_OF_MANA_PIECE | 107 | 1242 |  |  |  |
| `0x0ED422` | `$CE:D422` | SECRET_OF_MANA_PIECE | 421 | 1602 |  |  |  |
| `0x0ED5C7` | `$CE:D5C7` | SECRET_OF_MANA_PIECE | 154 | 1602 |  |  |  |
| `0x0ED661` | `$CE:D661` | SECRET_OF_MANA_PIECE | 19 | 26 |  |  |  |
| `0x0ED674` | `$CE:D674` | SECRET_OF_MANA_PIECE | 9 | 26 |  |  |  |
| `0x0ED67D` | `$CE:D67D` | SECRET_OF_MANA_PIECE | 19 | 26 |  |  |  |
| `0x0ED690` | `$CE:D690` | SECRET_OF_MANA_PIECE | 5 | 26 |  |  |  |
| `0x0ED695` | `$CE:D695` | SECRET_OF_MANA_PIECE | 126 | 482 |  |  |  |
| `0x0ED713` | `$CE:D713` | SECRET_OF_MANA_PIECE | 44 | 482 |  |  |  |
| `0x0ED73F` | `$CE:D73F` | SECRET_OF_MANA_PIECE | 67 | 100 |  |  |  |
| `0x0ED782` | `$CE:D782` | SECRET_OF_MANA_PIECE | 22 | 86 |  |  |  |
| `0x0ED798` | `$CE:D798` | SECRET_OF_MANA_PIECE | 175 | 1026 |  |  |  |
| `0x0ED847` | `$CE:D847` | SECRET_OF_MANA_PIECE | 56 | 1026 |  |  |  |
| `0x0ED87F` | `$CE:D87F` | SECRET_OF_MANA_PIECE | 15 | 18 |  |  |  |
| `0x0ED88E` | `$CE:D88E` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0ED894` | `$CE:D894` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0ED89A` | `$CE:D89A` | SECRET_OF_MANA_PIECE | 6 | 8 |  |  |  |
| `0x0ED8A0` | `$CE:D8A0` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0ED8A8` | `$CE:D8A8` | SECRET_OF_MANA_PIECE | 17 | 20 |  |  |  |
| `0x0ED8B9` | `$CE:D8B9` | SECRET_OF_MANA_PIECE | 253 | 1026 |  |  |  |
| `0x0ED9B6` | `$CE:D9B6` | SECRET_OF_MANA_PIECE | 122 | 1026 |  |  |  |
| `0x0EDA30` | `$CE:DA30` | SECRET_OF_MANA_PIECE | 490 | 1602 |  |  |  |
| `0x0EDC1A` | `$CE:DC1A` | SECRET_OF_MANA_PIECE | 194 | 1602 |  |  |  |
| `0x0EDCDC` | `$CE:DCDC` | SECRET_OF_MANA_PIECE | 140 | 674 |  |  |  |
| `0x0EDD68` | `$CE:DD68` | SECRET_OF_MANA_PIECE | 73 | 674 |  |  |  |
| `0x0EDDB1` | `$CE:DDB1` | SECRET_OF_MANA_PIECE | 319 | 1282 |  |  |  |
| `0x0EDEF0` | `$CE:DEF0` | SECRET_OF_MANA_PIECE | 135 | 1282 |  |  |  |
| `0x0EDF77` | `$CE:DF77` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0EDF7C` | `$CE:DF7C` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0EDF81` | `$CE:DF81` | SECRET_OF_MANA_PIECE | 6 | 11 |  |  |  |
| `0x0EDF87` | `$CE:DF87` | SECRET_OF_MANA_PIECE | 31 | 42 |  |  |  |
| `0x0EDFA6` | `$CE:DFA6` | SECRET_OF_MANA_PIECE | 13 | 42 |  |  |  |
| `0x0EDFB3` | `$CE:DFB3` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0EDFB8` | `$CE:DFB8` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0EDFBD` | `$CE:DFBD` | SECRET_OF_MANA_PIECE | 4 | 4 |  |  |  |
| `0x0EDFC1` | `$CE:DFC1` | SECRET_OF_MANA_PIECE | 1334 | 3502 |  |  |  |
| `0x0EE4F7` | `$CE:E4F7` | SECRET_OF_MANA_PIECE | 428 | 3502 |  |  |  |
| `0x0EE6A3` | `$CE:E6A3` | SECRET_OF_MANA_PIECE | 241 | 1202 |  |  |  |
| `0x0EE794` | `$CE:E794` | SECRET_OF_MANA_PIECE | 64 | 1202 |  |  |  |
| `0x0EE7D4` | `$CE:E7D4` | SECRET_OF_MANA_PIECE | 242 | 902 |  |  |  |
| `0x0EE8C6` | `$CE:E8C6` | SECRET_OF_MANA_PIECE | 82 | 902 |  |  |  |
| `0x0EE918` | `$CE:E918` | SECRET_OF_MANA_PIECE | 205 | 2402 |  |  |  |
| `0x0EE9E5` | `$CE:E9E5` | SECRET_OF_MANA_PIECE | 110 | 2402 |  |  |  |
| `0x0EEA53` | `$CE:EA53` | SECRET_OF_MANA_PIECE | 137 | 602 |  |  |  |
| `0x0EEADC` | `$CE:EADC` | SECRET_OF_MANA_PIECE | 51 | 602 |  |  |  |
| `0x0EEB0F` | `$CE:EB0F` | SECRET_OF_MANA_PIECE | 220 | 1202 |  |  |  |
| `0x0EEBEB` | `$CE:EBEB` | SECRET_OF_MANA_PIECE | 99 | 1202 |  |  |  |
| `0x0EEC4E` | `$CE:EC4E` | SECRET_OF_MANA_PIECE | 171 | 1202 |  |  |  |
| `0x0EECF9` | `$CE:ECF9` | SECRET_OF_MANA_PIECE | 109 | 1202 |  |  |  |
| `0x0EED66` | `$CE:ED66` | SECRET_OF_MANA_PIECE | 170 | 1250 |  |  |  |
| `0x0EEE10` | `$CE:EE10` | SECRET_OF_MANA_PIECE | 355 | 1250 |  |  |  |
| `0x0EEF73` | `$CE:EF73` | SECRET_OF_MANA_PIECE | 529 | 2818 |  |  |  |
| `0x0EF184` | `$CE:F184` | SECRET_OF_MANA_PIECE | 210 | 2818 |  |  |  |
| `0x0EF256` | `$CE:F256` | SECRET_OF_MANA_PIECE | 161 | 1202 |  |  |  |
| `0x0EF2F7` | `$CE:F2F7` | SECRET_OF_MANA_PIECE | 65 | 1202 |  |  |  |
| `0x0EF338` | `$CE:F338` | SECRET_OF_MANA_PIECE | 98 | 232 |  |  |  |
| `0x0EF39A` | `$CE:F39A` | SECRET_OF_MANA_PIECE | 67 | 4098 |  |  |  |
| `0x0EF3DD` | `$CE:F3DD` | SECRET_OF_MANA_PIECE | 424 | 4098 |  |  |  |
| `0x0EF585` | `$CE:F585` | SECRET_OF_MANA_PIECE | 74 | 402 |  |  |  |
| `0x0EF5CF` | `$CE:F5CF` | SECRET_OF_MANA_PIECE | 81 | 548 |  |  |  |
| `0x0EF620` | `$CE:F620` | SECRET_OF_MANA_PIECE | 159 | 548 |  |  |  |
| `0x0EF6BF` | `$CE:F6BF` | SECRET_OF_MANA_PIECE | 7 | 10 |  |  |  |
| `0x0EF6C6` | `$CE:F6C6` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0EF6CC` | `$CE:F6CC` | SECRET_OF_MANA_PIECE | 938 | 4098 |  |  |  |
| `0x0EFA76` | `$CE:FA76` | SECRET_OF_MANA_PIECE | 590 | 2050 |  |  |  |
| `0x0EFCC4` | `$CE:FCC4` | SECRET_OF_MANA_PIECE | 94 | 255 |  |  |  |
| `0x0EFD22` | `$CE:FD22` | SECRET_OF_MANA_PIECE | 59 | 170 |  |  |  |
| `0x0EFD5D` | `$CE:FD5D` | SECRET_OF_MANA_PIECE | 60 | 3586 |  |  |  |
| `0x0EFD99` | `$CE:FD99` | SECRET_OF_MANA_PIECE | 921 | 3320 |  |  |  |
| `0x0F0132` | `$CF:0132` | SECRET_OF_MANA_PIECE | 58 | 3320 |  |  |  |
| `0x0F016C` | `$CF:016C` | SECRET_OF_MANA_PIECE | 83 | 3602 |  |  |  |
| `0x0F01BF` | `$CF:01BF` | SECRET_OF_MANA_PIECE | 367 | 1262 |  |  |  |
| `0x0F032E` | `$CF:032E` | SECRET_OF_MANA_PIECE | 132 | 674 |  |  |  |
| `0x0F03B2` | `$CF:03B2` | SECRET_OF_MANA_PIECE | 875 | 3302 |  |  |  |
| `0x0F071D` | `$CF:071D` | SECRET_OF_MANA_PIECE | 1097 | 3302 |  |  |  |
| `0x0F0B66` | `$CF:0B66` | SECRET_OF_MANA_PIECE | 173 | 482 |  |  |  |
| `0x0F0C13` | `$CF:0C13` | SECRET_OF_MANA_PIECE | 60 | 482 |  |  |  |
| `0x0F0C4F` | `$CF:0C4F` | SECRET_OF_MANA_PIECE | 294 | 872 |  |  |  |
| `0x0F0D75` | `$CF:0D75` | SECRET_OF_MANA_PIECE | 239 | 761 |  |  |  |
| `0x0F0E64` | `$CF:0E64` | SECRET_OF_MANA_PIECE | 475 | 1712 |  |  |  |
| `0x0F103F` | `$CF:103F` | SECRET_OF_MANA_PIECE | 65 | 1133 |  |  |  |
| `0x0F1080` | `$CF:1080` | SECRET_OF_MANA_PIECE | 660 | 1202 |  |  |  |
| `0x0F1314` | `$CF:1314` | SECRET_OF_MANA_PIECE | 58 | 1202 |  |  |  |
| `0x0F134E` | `$CF:134E` | SECRET_OF_MANA_PIECE | 1873 | 6146 |  |  |  |
| `0x0F1A9F` | `$CF:1A9F` | SECRET_OF_MANA_PIECE | 196 | 6146 |  |  |  |
| `0x0F1B63` | `$CF:1B63` | SECRET_OF_MANA_PIECE | 711 | 1922 |  |  |  |
| `0x0F1E2A` | `$CF:1E2A` | SECRET_OF_MANA_PIECE | 793 | 3074 |  |  |  |
| `0x0F2143` | `$CF:2143` | SECRET_OF_MANA_PIECE | 289 | 3074 |  |  |  |
| `0x0F2264` | `$CF:2264` | SECRET_OF_MANA_PIECE | 285 | 1202 |  |  |  |
| `0x0F2381` | `$CF:2381` | SECRET_OF_MANA_PIECE | 181 | 1202 |  |  |  |
| `0x0F2436` | `$CF:2436` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0F243C` | `$CF:243C` | SECRET_OF_MANA_PIECE | 512 | 1202 |  |  |  |
| `0x0F263C` | `$CF:263C` | SECRET_OF_MANA_PIECE | 39 | 1202 |  |  |  |
| `0x0F2663` | `$CF:2663` | SECRET_OF_MANA_PIECE | 59 | 402 |  |  |  |
| `0x0F269E` | `$CF:269E` | SECRET_OF_MANA_PIECE | 15 | 402 |  |  |  |
| `0x0F26AD` | `$CF:26AD` | SECRET_OF_MANA_PIECE | 169 | 602 |  |  |  |
| `0x0F2756` | `$CF:2756` | SECRET_OF_MANA_PIECE | 29 | 602 |  |  |  |
| `0x0F2773` | `$CF:2773` | SECRET_OF_MANA_PIECE | 13 | 30 |  |  |  |
| `0x0F2780` | `$CF:2780` | SECRET_OF_MANA_PIECE | 27 | 66 |  |  |  |
| `0x0F279B` | `$CF:279B` | SECRET_OF_MANA_PIECE | 321 | 2402 |  |  |  |
| `0x0F28DC` | `$CF:28DC` | SECRET_OF_MANA_PIECE | 275 | 2402 |  |  |  |
| `0x0F29EF` | `$CF:29EF` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0F29F4` | `$CF:29F4` | SECRET_OF_MANA_PIECE | 53 | 72 |  |  |  |
| `0x0F2A29` | `$CF:2A29` | SECRET_OF_MANA_PIECE | 42 | 72 |  |  |  |
| `0x0F2A53` | `$CF:2A53` | SECRET_OF_MANA_PIECE | 682 | 4354 |  |  |  |
| `0x0F2CFD` | `$CF:2CFD` | SECRET_OF_MANA_PIECE | 988 | 4354 |  |  |  |
| `0x0F30D9` | `$CF:30D9` | SECRET_OF_MANA_PIECE | 1124 | 4354 |  |  |  |
| `0x0F353D` | `$CF:353D` | SECRET_OF_MANA_PIECE | 1303 | 4354 |  |  |  |
| `0x0F3A54` | `$CF:3A54` | SECRET_OF_MANA_PIECE | 46 | 58 |  |  |  |
| `0x0F3A82` | `$CF:3A82` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0F3A8A` | `$CF:3A8A` | SECRET_OF_MANA_PIECE | 1106 | 9002 |  |  |  |
| `0x0F3EDC` | `$CF:3EDC` | SECRET_OF_MANA_PIECE | 427 | 9002 |  |  |  |
| `0x0F4087` | `$CF:4087` | SECRET_OF_MANA_PIECE | 12 | 12 |  |  |  |
| `0x0F4093` | `$CF:4093` | SECRET_OF_MANA_PIECE | 1347 | 7202 |  |  |  |
| `0x0F45D6` | `$CF:45D6` | SECRET_OF_MANA_PIECE | 535 | 7202 |  |  |  |
| `0x0F47ED` | `$CF:47ED` | SECRET_OF_MANA_PIECE | 1023 | 7202 |  |  |  |
| `0x0F4BEC` | `$CF:4BEC` | SECRET_OF_MANA_PIECE | 428 | 7202 |  |  |  |
| `0x0F4D98` | `$CF:4D98` | SECRET_OF_MANA_PIECE | 1598 | 5186 |  |  |  |
| `0x0F53D6` | `$CF:53D6` | SECRET_OF_MANA_PIECE | 1154 | 5186 |  |  |  |
| `0x0F5858` | `$CF:5858` | SECRET_OF_MANA_PIECE | 925 | 2242 |  |  |  |
| `0x0F5BF5` | `$CF:5BF5` | SECRET_OF_MANA_PIECE | 499 | 2242 |  |  |  |
| `0x0F5DE8` | `$CF:5DE8` | SECRET_OF_MANA_PIECE | 414 | 1282 |  |  |  |
| `0x0F5F86` | `$CF:5F86` | SECRET_OF_MANA_PIECE | 144 | 1282 |  |  |  |
| `0x0F6016` | `$CF:6016` | SECRET_OF_MANA_PIECE | 389 | 1602 |  |  |  |
| `0x0F619B` | `$CF:619B` | SECRET_OF_MANA_PIECE | 225 | 1602 |  |  |  |
| `0x0F627C` | `$CF:627C` | SECRET_OF_MANA_PIECE | 466 | 1602 |  |  |  |
| `0x0F644E` | `$CF:644E` | SECRET_OF_MANA_PIECE | 185 | 1602 |  |  |  |
| `0x0F6507` | `$CF:6507` | SECRET_OF_MANA_PIECE | 396 | 1602 |  |  |  |
| `0x0F6693` | `$CF:6693` | SECRET_OF_MANA_PIECE | 186 | 1602 |  |  |  |
| `0x0F674D` | `$CF:674D` | SECRET_OF_MANA_PIECE | 268 | 1154 |  |  |  |
| `0x0F6859` | `$CF:6859` | SECRET_OF_MANA_PIECE | 142 | 1154 |  |  |  |
| `0x0F68E7` | `$CF:68E7` | SECRET_OF_MANA_PIECE | 408 | 1298 |  |  |  |
| `0x0F6A7F` | `$CF:6A7F` | SECRET_OF_MANA_PIECE | 174 | 1298 |  |  |  |
| `0x0F6B2D` | `$CF:6B2D` | SECRET_OF_MANA_PIECE | 5 | 17 |  |  |  |
| `0x0F6B32` | `$CF:6B32` | SECRET_OF_MANA_PIECE | 5 | 14 |  |  |  |
| `0x0F6B37` | `$CF:6B37` | SECRET_OF_MANA_PIECE | 363 | 1730 |  |  |  |
| `0x0F6CA2` | `$CF:6CA2` | SECRET_OF_MANA_PIECE | 78 | 1730 |  |  |  |
| `0x0F6CF0` | `$CF:6CF0` | SECRET_OF_MANA_PIECE | 84 | 352 |  |  |  |
| `0x0F6D44` | `$CF:6D44` | SECRET_OF_MANA_PIECE | 109 | 211 |  |  |  |
| `0x0F6DB1` | `$CF:6DB1` | SECRET_OF_MANA_PIECE | 59 | 106 |  |  |  |
| `0x0F6DEC` | `$CF:6DEC` | SECRET_OF_MANA_PIECE | 64 | 119 |  |  |  |
| `0x0F6E2C` | `$CF:6E2C` | SECRET_OF_MANA_PIECE | 301 | 1039 |  |  |  |
| `0x0F6F59` | `$CF:6F59` | SECRET_OF_MANA_PIECE | 55 | 122 |  |  |  |
| `0x0F6F90` | `$CF:6F90` | SECRET_OF_MANA_PIECE | 486 | 1560 |  |  |  |
| `0x0F7176` | `$CF:7176` | SECRET_OF_MANA_PIECE | 46 | 212 |  |  |  |
| `0x0F71A4` | `$CF:71A4` | SECRET_OF_MANA_PIECE | 306 | 866 |  |  |  |
| `0x0F72D6` | `$CF:72D6` | SECRET_OF_MANA_PIECE | 153 | 866 |  |  |  |
| `0x0F736F` | `$CF:736F` | SECRET_OF_MANA_PIECE | 363 | 962 |  |  |  |
| `0x0F74DA` | `$CF:74DA` | SECRET_OF_MANA_PIECE | 187 | 962 |  |  |  |
| `0x0F7595` | `$CF:7595` | SECRET_OF_MANA_PIECE | 192 | 1058 |  |  |  |
| `0x0F7655` | `$CF:7655` | SECRET_OF_MANA_PIECE | 321 | 1442 |  |  |  |
| `0x0F7796` | `$CF:7796` | SECRET_OF_MANA_PIECE | 149 | 1442 |  |  |  |
| `0x0F782B` | `$CF:782B` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0F7830` | `$CF:7830` | SECRET_OF_MANA_PIECE | 156 | 1058 |  |  |  |
| `0x0F78CC` | `$CF:78CC` | SECRET_OF_MANA_PIECE | 216 | 898 |  |  |  |
| `0x0F79A4` | `$CF:79A4` | SECRET_OF_MANA_PIECE | 139 | 898 |  |  |  |
| `0x0F7A2F` | `$CF:7A2F` | SECRET_OF_MANA_PIECE | 1282 | 3842 |  |  |  |
| `0x0F7F31` | `$CF:7F31` | SECRET_OF_MANA_PIECE | 1061 | 3842 |  |  |  |
| `0x0F8356` | `$CF:8356` | SECRET_OF_MANA_PIECE | 197 | 12323 |  |  |  |
| `0x0F841B` | `$CF:841B` | SECRET_OF_MANA_PIECE | 101 | 211 |  |  |  |
| `0x0F8480` | `$CF:8480` | SECRET_OF_MANA_PIECE | 47 | 107 |  |  |  |
| `0x0F84AF` | `$CF:84AF` | SECRET_OF_MANA_PIECE | 4 | 4 |  |  |  |
| `0x0F84B3` | `$CF:84B3` | SECRET_OF_MANA_PIECE | 15 | 30 |  |  |  |
| `0x0F84C2` | `$CF:84C2` | SECRET_OF_MANA_PIECE | 92 | 194 |  |  |  |
| `0x0F851E` | `$CF:851E` | SECRET_OF_MANA_PIECE | 108 | 287 |  |  |  |
| `0x0F858A` | `$CF:858A` | SECRET_OF_MANA_PIECE | 124 | 374 |  |  |  |
| `0x0F8606` | `$CF:8606` | SECRET_OF_MANA_PIECE | 156 | 662 |  |  |  |
| `0x0F86A2` | `$CF:86A2` | SECRET_OF_MANA_PIECE | 205 | 706 |  |  |  |
| `0x0F876F` | `$CF:876F` | SECRET_OF_MANA_PIECE | 8 | 11 |  |  |  |
| `0x0F8777` | `$CF:8777` | SECRET_OF_MANA_PIECE | 957 | 4902 |  |  |  |
| `0x0F8B34` | `$CF:8B34` | SECRET_OF_MANA_PIECE | 1047 | 4902 |  |  |  |
| `0x0F8F4B` | `$CF:8F4B` | SECRET_OF_MANA_PIECE | 371 | 1218 |  |  |  |
| `0x0F90BE` | `$CF:90BE` | SECRET_OF_MANA_PIECE | 669 | 1218 |  |  |  |
| `0x0F935B` | `$CF:935B` | SECRET_OF_MANA_PIECE | 437 | 2162 |  |  |  |
| `0x0F9510` | `$CF:9510` | SECRET_OF_MANA_PIECE | 201 | 2162 |  |  |  |
| `0x0F95D9` | `$CF:95D9` | SECRET_OF_MANA_PIECE | 50 | 62 |  |  |  |
| `0x0F960B` | `$CF:960B` | SECRET_OF_MANA_PIECE | 32 | 62 |  |  |  |
| `0x0F962B` | `$CF:962B` | SECRET_OF_MANA_PIECE | 40 | 62 |  |  |  |
| `0x0F9653` | `$CF:9653` | SECRET_OF_MANA_PIECE | 26 | 62 |  |  |  |
| `0x0F966D` | `$CF:966D` | SECRET_OF_MANA_PIECE | 5 | 62 |  |  |  |
| `0x0F9672` | `$CF:9672` | SECRET_OF_MANA_PIECE | 8 | 62 |  |  |  |
| `0x0F967A` | `$CF:967A` | SECRET_OF_MANA_PIECE | 374 | 1026 |  |  |  |
| `0x0F97F0` | `$CF:97F0` | SECRET_OF_MANA_PIECE | 180 | 1026 |  |  |  |
| `0x0F98A4` | `$CF:98A4` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0F98B2` | `$CF:98B2` | SECRET_OF_MANA_PIECE | 7 | 18 |  |  |  |
| `0x0F98B9` | `$CF:98B9` | SECRET_OF_MANA_PIECE | 166 | 902 |  |  |  |
| `0x0F995F` | `$CF:995F` | SECRET_OF_MANA_PIECE | 42 | 902 |  |  |  |
| `0x0F9989` | `$CF:9989` | SECRET_OF_MANA_PIECE | 146 | 1202 |  |  |  |
| `0x0F9A1B` | `$CF:9A1B` | SECRET_OF_MANA_PIECE | 575 | 2306 |  |  |  |
| `0x0F9C5A` | `$CF:9C5A` | SECRET_OF_MANA_PIECE | 490 | 2306 |  |  |  |
| `0x0F9E44` | `$CF:9E44` | SECRET_OF_MANA_PIECE | 682 | 2690 |  |  |  |
| `0x0FA0EE` | `$CF:A0EE` | SECRET_OF_MANA_PIECE | 609 | 2690 |  |  |  |
| `0x0FA34F` | `$CF:A34F` | SECRET_OF_MANA_PIECE | 324 | 962 |  |  |  |
| `0x0FA493` | `$CF:A493` | SECRET_OF_MANA_PIECE | 200 | 962 |  |  |  |
| `0x0FA55B` | `$CF:A55B` | SECRET_OF_MANA_PIECE | 667 | 2306 |  |  |  |
| `0x0FA7F6` | `$CF:A7F6` | SECRET_OF_MANA_PIECE | 408 | 2306 |  |  |  |
| `0x0FA98E` | `$CF:A98E` | SECRET_OF_MANA_PIECE | 979 | 4610 |  |  |  |
| `0x0FAD61` | `$CF:AD61` | SECRET_OF_MANA_PIECE | 566 | 4610 |  |  |  |
| `0x0FAF97` | `$CF:AF97` | SECRET_OF_MANA_PIECE | 1802 | 9002 |  |  |  |
| `0x0FB6A1` | `$CF:B6A1` | SECRET_OF_MANA_PIECE | 738 | 9002 |  |  |  |
| `0x0FB983` | `$CF:B983` | SECRET_OF_MANA_PIECE | 1918 | 9002 |  |  |  |
| `0x0FC101` | `$CF:C101` | SECRET_OF_MANA_PIECE | 985 | 9002 |  |  |  |
| `0x0FC4DA` | `$CF:C4DA` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FC4E0` | `$CF:C4E0` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FC4E6` | `$CF:C4E6` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FC4EC` | `$CF:C4EC` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FC4F2` | `$CF:C4F2` | SECRET_OF_MANA_PIECE | 4 | 8 |  |  |  |
| `0x0FC4F6` | `$CF:C4F6` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0FC4FE` | `$CF:C4FE` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0FC50C` | `$CF:C50C` | SECRET_OF_MANA_PIECE | 379 | 1602 |  |  |  |
| `0x0FC687` | `$CF:C687` | SECRET_OF_MANA_PIECE | 197 | 1602 |  |  |  |
| `0x0FC74C` | `$CF:C74C` | SECRET_OF_MANA_PIECE | 9 | 17 |  |  |  |
| `0x0FC755` | `$CF:C755` | SECRET_OF_MANA_PIECE | 9 | 17 |  |  |  |
| `0x0FC75E` | `$CF:C75E` | SECRET_OF_MANA_PIECE | 496 | 3502 |  |  |  |
| `0x0FC94E` | `$CF:C94E` | SECRET_OF_MANA_PIECE | 407 | 3502 |  |  |  |
| `0x0FCAE5` | `$CF:CAE5` | SECRET_OF_MANA_PIECE | 275 | 1538 |  |  |  |
| `0x0FCBF8` | `$CF:CBF8` | SECRET_OF_MANA_PIECE | 177 | 1538 |  |  |  |
| `0x0FCCA9` | `$CF:CCA9` | SECRET_OF_MANA_PIECE | 673 | 3002 |  |  |  |
| `0x0FCF4A` | `$CF:CF4A` | SECRET_OF_MANA_PIECE | 374 | 3002 |  |  |  |
| `0x0FD0C0` | `$CF:D0C0` | SECRET_OF_MANA_PIECE | 807 | 3502 |  |  |  |
| `0x0FD3E7` | `$CF:D3E7` | SECRET_OF_MANA_PIECE | 336 | 3502 |  |  |  |
| `0x0FD537` | `$CF:D537` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FD53D` | `$CF:D53D` | SECRET_OF_MANA_PIECE | 9 | 10 |  |  |  |
| `0x0FD546` | `$CF:D546` | SECRET_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x0FD54A` | `$CF:D54A` | SECRET_OF_MANA_PIECE | 541 | 3002 |  |  |  |
| `0x0FD767` | `$CF:D767` | SECRET_OF_MANA_PIECE | 409 | 3002 |  |  |  |
| `0x0FD900` | `$CF:D900` | SECRET_OF_MANA_PIECE | 6 | 8 |  |  |  |
| `0x0FD906` | `$CF:D906` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FD90C` | `$CF:D90C` | SECRET_OF_MANA_PIECE | 646 | 2402 |  |  |  |
| `0x0FDB96` | `$CF:DB96` | SECRET_OF_MANA_PIECE | 377 | 2402 |  |  |  |
| `0x0FDD3A` | `$CF:DD3A` | SECRET_OF_MANA_PIECE | 4 | 8 |  |  |  |
| `0x0FDD3E` | `$CF:DD3E` | SECRET_OF_MANA_PIECE | 4 | 10 |  |  |  |
| `0x0FDD42` | `$CF:DD42` | SECRET_OF_MANA_PIECE | 10 | 10 |  |  |  |
| `0x0FDD4C` | `$CF:DD4C` | SECRET_OF_MANA_PIECE | 457 | 3002 |  |  |  |
| `0x0FDF15` | `$CF:DF15` | SECRET_OF_MANA_PIECE | 263 | 3002 |  |  |  |
| `0x0FE01C` | `$CF:E01C` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0FE02A` | `$CF:E02A` | SECRET_OF_MANA_PIECE | 4 | 8 |  |  |  |
| `0x0FE02E` | `$CF:E02E` | SECRET_OF_MANA_PIECE | 10 | 11 |  |  |  |
| `0x0FE038` | `$CF:E038` | SECRET_OF_MANA_PIECE | 14 | 22 |  |  |  |
| `0x0FE046` | `$CF:E046` | SECRET_OF_MANA_PIECE | 159 | 1602 |  |  |  |
| `0x0FE0E5` | `$CF:E0E5` | SECRET_OF_MANA_PIECE | 113 | 1602 |  |  |  |
| `0x0FE156` | `$CF:E156` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FE15C` | `$CF:E15C` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FE162` | `$CF:E162` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FE168` | `$CF:E168` | SECRET_OF_MANA_PIECE | 4 | 10 |  |  |  |
| `0x0FE16C` | `$CF:E16C` | SECRET_OF_MANA_PIECE | 22 | 26 |  |  |  |
| `0x0FE182` | `$CF:E182` | SECRET_OF_MANA_PIECE | 14 | 18 |  |  |  |
| `0x0FE190` | `$CF:E190` | SECRET_OF_MANA_PIECE | 4 | 10 |  |  |  |
| `0x0FE194` | `$CF:E194` | SECRET_OF_MANA_PIECE | 14 | 14 |  |  |  |
| `0x0FE1A2` | `$CF:E1A2` | SECRET_OF_MANA_PIECE | 25 | 26 |  |  |  |
| `0x0FE1BB` | `$CF:E1BB` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FE1C1` | `$CF:E1C1` | SECRET_OF_MANA_PIECE | 35 | 38 |  |  |  |
| `0x0FE1E4` | `$CF:E1E4` | SECRET_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x0FE1F0` | `$CF:E1F0` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0FE1F5` | `$CF:E1F5` | SECRET_OF_MANA_PIECE | 8 | 8 |  |  |  |
| `0x0FE1FD` | `$CF:E1FD` | SECRET_OF_MANA_PIECE | 66 | 902 |  |  |  |
| `0x0FE23F` | `$CF:E23F` | SECRET_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x0FE243` | `$CF:E243` | SECRET_OF_MANA_PIECE | 346 | 1026 |  |  |  |
| `0x0FE39D` | `$CF:E39D` | SECRET_OF_MANA_PIECE | 42 | 1026 |  |  |  |
| `0x0FE3C7` | `$CF:E3C7` | SECRET_OF_MANA_PIECE | 8 | 10 |  |  |  |
| `0x0FE3CF` | `$CF:E3CF` | SECRET_OF_MANA_PIECE | 7 | 8 |  |  |  |
| `0x0FE3D6` | `$CF:E3D6` | SECRET_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x0FE3DA` | `$CF:E3DA` | SECRET_OF_MANA_PIECE | 23 | 902 |  |  |  |
| `0x0FE3F1` | `$CF:E3F1` | SECRET_OF_MANA_PIECE | 210 | 770 |  |  |  |
| `0x0FE4C3` | `$CF:E4C3` | SECRET_OF_MANA_PIECE | 125 | 770 |  |  |  |
| `0x0FE540` | `$CF:E540` | SECRET_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x0FE544` | `$CF:E544` | SECRET_OF_MANA_PIECE | 5 | 6 |  |  |  |
| `0x0FE549` | `$CF:E549` | SECRET_OF_MANA_PIECE | 6 | 6 |  |  |  |
| `0x0FE54F` | `$CF:E54F` | SECRET_OF_MANA_PIECE | 4 | 6 |  |  |  |
| `0x0FE553` | `$CF:E553` | SECRET_OF_MANA_PIECE | 52 | 90 |  |  |  |
| `0x0FE587` | `$CF:E587` | SECRET_OF_MANA_PIECE | 34 | 90 |  |  |  |
| `0x0FE5A9` | `$CF:E5A9` | SECRET_OF_MANA_PIECE | 268 | 1026 |  |  |  |
| `0x0FE6B5` | `$CF:E6B5` | SECRET_OF_MANA_PIECE | 141 | 1026 |  |  |  |
| `0x0FE742` | `$CF:E742` | SECRET_OF_MANA_PIECE | 7 | 210 |  |  |  |
| `0x0FE749` | `$CF:E749` | SECRET_OF_MANA_PIECE | 42 | 217 |  |  |  |
| `0x0FE773` | `$CF:E773` | SECRET_OF_MANA_PIECE | 81 | 230 |  |  |  |
| `0x0FE7C4` | `$CF:E7C4` | SECRET_OF_MANA_PIECE | 12 | 22 |  |  |  |
| `0x0FE7D0` | `$CF:E7D0` | SECRET_OF_MANA_PIECE | 19 | 22 |  |  |  |
| `0x0FE7E3` | `$CF:E7E3` | SECRET_OF_MANA_PIECE | 5371 | 14594 |  |  |  |
| `0x0FFCDE` | `$CF:FCDE` | SECRET_OF_MANA_PIECE | 32 | 1298 |  |  |  |
| `0x1877E0` | `$D8:77E0` | SECRET_OF_MANA_TILES | 1498 | 3072 | 3072 |  |  |
| `0x1A1000` | `$DA:1000` | SECRET_OF_MANA_TILES | 10232 | 13312 | 13312 | 4bpp |  |
| `0x1A37F8` | `$DA:37F8` | SECRET_OF_MANA_TILES | 11571 | 16384 | 16384 | 4bpp |  |
| `0x1A652B` | `$DA:652B` | SECRET_OF_MANA_TILES | 8031 | 12288 | 12288 | 4bpp |  |
| `0x1A848A` | `$DA:848A` | SECRET_OF_MANA_TILES | 1137 | 2048 | 2048 | 4bpp |  |
| `0x1A88FB` | `$DA:88FB` | SECRET_OF_MANA_TILES | 4814 | 7168 | 7168 | 4bpp |  |
| `0x1A9BC9` | `$DA:9BC9` | SECRET_OF_MANA_TILES | 6769 | 10240 | 10240 | 4bpp |  |
| `0x1AB63A` | `$DA:B63A` | SECRET_OF_MANA_TILES | 1694 | 3072 | 3072 |  |  |
| `0x1ABC9C` | `$DA:BC9C` | SECRET_OF_MANA_TILES | 1727 | 3072 | 3072 |  |  |
| `0x1AC294` | `$DA:C294` | SECRET_OF_MANA_TILES | 2946 | 4608 | 4608 |  |  |
| `0x1ACEF6` | `$DA:CEF6` | SECRET_OF_MANA_TILES | 2301 | 4096 | 4096 |  |  |
| `0x1ADA27` | `$DA:DA27` | SECRET_OF_MANA_TILES | 3776 | 6144 | 6144 |  |  |
| `0x1AE598` | `$DA:E598` | SECRET_OF_MANA_TILES | 3609 | 6144 | 6144 |  |  |
| `0x1AF3C7` | `$DA:F3C7` | SECRET_OF_MANA_TILES | 460 | 1024 | 1024 | 4bpp |  |
| `0x1AF593` | `$DA:F593` | SECRET_OF_MANA_TILES | 439 | 1024 | 1024 | 4bpp |  |
| `0x1AF74A` | `$DA:F74A` | SECRET_OF_MANA_TILES | 1728 | 2048 | 2048 | 4bpp |  |
| `0x1AFE0A` | `$DA:FE0A` | SECRET_OF_MANA_TILES | 408 | 1024 | 1024 | 4bpp |  |
| `0x1B0000` | `$DB:0000` | SECRET_OF_MANA_TILES | 4351 | 7168 | 7168 |  |  |
| `0x1B0BE4` | `$DB:0BE4` | SECRET_OF_MANA_TILES | 8086 | 12288 | 12288 | 4bpp |  |
| `0x1B2B7A` | `$DB:2B7A` | SECRET_OF_MANA_TILES | 6456 | 9216 | 9216 | 4bpp |  |
| `0x1B35B1` | `$DB:35B1` | SECRET_OF_MANA_TILES | 3841 | 5120 | 5120 | 4bpp |  |
| `0x1B44B2` | `$DB:44B2` | SECRET_OF_MANA_TILES | 5868 | 8192 | 8192 | 4bpp |  |
| `0x1B5B9E` | `$DB:5B9E` | SECRET_OF_MANA_TILES | 7090 | 9216 | 9216 | 4bpp |  |
| `0x1B7750` | `$DB:7750` | SECRET_OF_MANA_TILES | 5942 | 9216 | 9216 | 4bpp |  |
| `0x1B8E86` | `$DB:8E86` | SECRET_OF_MANA_TILES | 2875 | 5120 | 5120 |  |  |
| `0x1B9B69` | `$DB:9B69` | SECRET_OF_MANA_TILES | 3006 | 5120 | 5120 |  |  |
| `0x1BA467` | `$DB:A467` | SECRET_OF_MANA_TILES | 1319 | 2048 | 2048 |  |  |
| `0x1BA683` | `$DB:A683` | SECRET_OF_MANA_TILES | 2007 | 3072 | 3072 |  |  |
| `0x1BADA1` | `$DB:ADA1` | SECRET_OF_MANA_TILES | 1347 | 2048 | 2048 |  |  |
| `0x1BB31C` | `$DB:B31C` | SECRET_OF_MANA_TILES | 3000 | 5120 | 5120 |  |  |
| `0x1BBC2C` | `$DB:BC2C` | SECRET_OF_MANA_TILES | 3904 | 6144 | 6144 |  |  |
| `0x1BC64A` | `$DB:C64A` | SECRET_OF_MANA_TILES | 2745 | 4096 | 4096 |  |  |
| `0x1BD1FA` | `$DB:D1FA` | SECRET_OF_MANA_TILES | 1720 | 3072 | 3072 |  |  |
| `0x1BD846` | `$DB:D846` | SECRET_OF_MANA_TILES | 323 | 1024 | 1024 | 4bpp |  |
| `0x1BD989` | `$DB:D989` | SECRET_OF_MANA_TILES | 1206 | 2048 | 2048 | 4bpp |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
031BE0   594  2112   031E32   306  1088   034784  1764  6272   034E6A  1242  4416
035346   882  3136   0356BA  2772  9856   036190  3402 12096   036EDC  3375 12000
037C0D   441  1568   037DC8  1035  3680   0381D5  4032 14336   039197  3915 13920
03A0E4  6570 23360   03BA90  4014 14272   03CA40   603  2144   03CC9D   747  2656
03CF8A  5121 18208   03E38D  4014 14272   03F33D   378  1344   03F4B9  1809  6432
03FBCC  6714 23872   041608  2205  7840   041EA7  1125  4000   04230E  5625 20000
043909  1683  5984   043F9E  2133  7584   0447F5  4500 16000   04598B  2250  8000
046257  2700  9600   046D6C  8361 29728   048E17  1845  6560   04954E  2700  9600
049FDC  4221 15008   04B05B  2862 10176   04BB8B  6066 21568
```
