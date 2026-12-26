# Super Mario Kart (USA)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 524288 bytes (0x80000), no copier header |
| CRC-32 | `CD80DB86` |
| SHA-1 | `47e103d8398cf5b7cbb42b95df3a3c270691163b` |
| Mapping | HiROM |
| Listed in "Blocks" below | 83 blocks, 156534 bytes (30 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_LZ5` | 4 | `$84:E09E` (to bank `$7F`), `$84:DF38` (to bank `$7E`) | 83 | 157023 | 271415 | tracks, tiles, tilemaps |
| `SC_SNES_BRR` | 114 | sound chip | 25 | 34893 | 124064 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Table `$81:EB5B`: 64 pointers of 3 bytes. Other addresses are written in the code before a call to one of the two routines.
- **Tracks are compressed twice.** The first 24 entries of the table are the 20 courses and the 4 battle arenas. The result of the first decompression is another `SC_LZ5` block, which gives 16384 bytes: 128 x 128 tiles, one byte each.
- Blocks `0x0208A2` and `0x020946` overlap: the table names both, and the second one is the end of the first.
- Block `0x048F6A`: six bytes copy memory that the game has not written yet (positions 0xD90, 0xD91, 0xE62, 0xE89, 0xEF7 and 0xF0E). The library takes 0 there; the game takes whatever the memory holds.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x01EB5B` | `$C1:EB5B` | 3 | 64 | 62 |

## Not covered

- The list comes from the table and from the code; other blocks may exist.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x000000` | `$C0:0000` | LZ5 | 820 | 2048 | 4bpp | `0x01EBD3` |
| `0x0005D6` | `$C0:05D6` | LZ5 | 813 | 1824 |  | `0x01EBD9` |
| `0x000903` | `$C0:0903` | LZ5 | 692 | 2048 | 4bpp |  |
| `0x000BB7` | `$C0:0BB7` | LZ5 | 735 | 1792 | 4bpp |  |
| `0x000E96` | `$C0:0E96` | LZ5 | 474 | 928 | 4bpp |  |
| `0x001070` | `$C0:1070` | LZ5 | 1065 | 1824 | 4bpp | `0x01EBE5`, `0x01EBE8` |
| `0x001499` | `$C0:1499` | LZ5 | 85 | 288 |  | `0x01EC00` |
| `0x0014EE` | `$C0:14EE` | LZ5 | 2654 | 4288 |  | `0x01EBAF` |
| `0x010000` | `$C1:0000` | LZ5 | 2725 | 4992 | 4bpp |  |
| `0x010AA5` | `$C1:0AA5` | LZ5 | 1270 | 1824 | 4bpp | `0x01EBDC` |
| `0x010F9B` | `$C1:0F9B` | LZ5 | 861 | 1824 | 4bpp | `0x01EBD6`, `0x01EBDF` |
| `0x0112F8` | `$C1:12F8` | LZ5 | 1038 | 1792 | 4bpp |  |
| `0x011706` | `$C1:1706` | LZ5 | 1255 | 1824 | 4bpp | `0x01EBE2` |
| `0x011C0E` | `$C1:1C0E` | LZ5 | 867 | 2048 | 4bpp |  |
| `0x020000` | `$C2:0000` | LZ5 | 328 | 624 |  | `0x01EBEE` |
| `0x020148` | `$C2:0148` | LZ5 | 526 | 768 |  | `0x01EBEB` |
| `0x020356` | `$C2:0356` | LZ5 | 461 | 656 |  | `0x01EBF1` |
| `0x020523` | `$C2:0523` | LZ5 | 200 | 352 |  | `0x01EBFD` |
| `0x0205EB` | `$C2:05EB` | LZ5 | 202 | 336 |  | `0x01EBF7` |
| `0x0206B5` | `$C2:06B5` | LZ5 | 493 | 672 |  | `0x01EBF4` |
| `0x0208A2` | `$C2:08A2` | LZ5 | 653 | 1804 |  | `0x01EBFA` |
| `0x020946` | `$C2:0946` | LZ5 | 489 | 1536 |  | `0x01EC06` |
| `0x020B34` | `$C2:0B34` | LZ5 | 447 | 1536 |  | `0x01EC03` |
| `0x020CF3` | `$C2:0CF3` | LZ5 | 402 | 1536 |  | `0x01EC09` |
| `0x020E85` | `$C2:0E85` | LZ5 | 673 | 1536 | 4bpp | `0x01EC15` |
| `0x021126` | `$C2:1126` | LZ5 | 294 | 1536 | 4bpp | `0x01EC0F` |
| `0x02124C` | `$C2:124C` | LZ5 | 348 | 1536 | 4bpp | `0x01EC0C` |
| `0x0213A8` | `$C2:13A8` | LZ5 | 326 | 1536 | 4bpp | `0x01EC12` |
| `0x0214EE` | `$C2:14EE` | LZ5 | 631 | 2776 |  | `0x01EB97` |
| `0x021765` | `$C2:1765` | LZ5 | 798 | 4690 |  | `0x01EBA0` |
| `0x030000` | `$C3:0000` | LZ5 | 2973 | 3840 | 4bpp |  |
| `0x03103C` | `$C3:103C` | LZ5 | 3907 | 5482 |  | `0x01EB7F` |
| `0x031F7F` | `$C3:1F7F` | LZ5 | 128 | 168 |  |  |
| `0x03D551` | `$C3:D551` | LZ5 | 5504 | 6419 |  | `0x01EB6D` |
| `0x03EAD1` | `$C3:EAD1` | LZ5 | 1326 | 2787 |  | `0x01EB6A` |
| `0x040000` | `$C4:0000` | LZ5 | 1428 | 2304 | 4bpp |  |
| `0x040594` | `$C4:0594` | LZ5 | 3051 | 3840 | 4bpp |  |
| `0x04117F` | `$C4:117F` | LZ5 | 404 | 512 |  | `0x01EBBE` |
| `0x041313` | `$C4:1313` | LZ5 | 433 | 512 |  | `0x01EBBB` |
| `0x0414C4` | `$C4:14C4` | LZ5 | 433 | 512 |  | `0x01EBC1` |
| `0x041675` | `$C4:1675` | LZ5 | 442 | 512 |  | `0x01EBCD` |
| `0x04182F` | `$C4:182F` | LZ5 | 401 | 512 |  | `0x01EBC7` |
| `0x0419C0` | `$C4:19C0` | LZ5 | 411 | 512 |  | `0x01EBC4` |
| `0x041B5B` | `$C4:1B5B` | LZ5 | 432 | 512 |  | `0x01EBCA` |
| `0x041D0B` | `$C4:1D0B` | LZ5 | 422 | 512 |  | `0x01EBD0` |
| `0x041EBB` | `$C4:1EBB` | LZ5 | 276 | 640 | 4bpp | `0x01EBB8` |
| `0x048000` | `$C4:8000` | LZ5 | 457 | 1024 |  |  |
| `0x0481C9` | `$C4:81C9` | LZ5 | 3489 | 6400 |  | `0x01EBA6` |
| `0x048F6A` | `$C4:8F6A` | LZ5 | 3247 | 4698 |  | `0x01EBB5` |
| `0x049C19` | `$C4:9C19` | LZ5 | 601 | 1024 | 4bpp |  |
| `0x050000` | `$C5:0000` | LZ5 | 3141 | 4352 | 4bpp | `0x01EBA9` |
| `0x050C45` | `$C5:0C45` | LZ5 | 2545 | 4422 |  | `0x01EB88` |
| `0x051636` | `$C5:1636` | LZ5 | 2445 | 4352 |  | `0x01EBB2` |
| `0x05E770` | `$C5:E770` | LZ5 | 1669 | 2688 | 4bpp |  |
| `0x05EE00` | `$C5:EE00` | LZ5 | 4477 | 6457 |  |  |
| `0x060000` | `$C6:0000` | LZ5 | 393 | 640 | 4bpp |  |
| `0x060189` | `$C6:0189` | LZ5 | 921 | 1568 | 4bpp | `0x01EBA3` |
| `0x061F46` | `$C6:1F46` | LZ5 | 67 | 256 |  |  |
| `0x068000` | `$C6:8000` | LZ5 | 3372 | 5871 |  | `0x01EB5B` |
| `0x068D2C` | `$C6:8D2C` | LZ5 | 2047 | 4413 |  | `0x01EB70` |
| `0x06952B` | `$C6:952B` | LZ5 | 3354 | 5807 |  | `0x01EB85` |
| `0x06A245` | `$C6:A245` | LZ5 | 1502 | 4133 |  | `0x01EB73` |
| `0x06A823` | `$C6:A823` | LZ5 | 5957 | 7639 |  | `0x01EB61` |
| `0x06BF68` | `$C6:BF68` | LZ5 | 4188 | 5613 |  | `0x01EB67` |
| `0x06CFC4` | `$C6:CFC4` | LZ5 | 4586 | 6045 |  | `0x01EB79` |
| `0x06E1AE` | `$C6:E1AE` | LZ5 | 4484 | 5099 |  | `0x01EB82` |
| `0x06F338` | `$C6:F338` | LZ5 | 647 | 2219 |  | `0x01EB9D` |
| `0x06F5BF` | `$C6:F5BF` | LZ5 | 1204 | 3428 |  | `0x01EB8B` |
| `0x070000` | `$C7:0000` | LZ5 | 2732 | 4096 |  |  |
| `0x070B29` | `$C7:0B29` | LZ5 | 3667 | 16384 |  |  |
| `0x071996` | `$C7:1996` | LZ5 | 7748 | 17408 | 4bpp |  |
| `0x0737DA` | `$C7:37DA` | LZ5 | 10323 | 10589 |  |  |
| `0x07718A` | `$C7:718A` | LZ5 | 199 | 1536 |  | `0x01EC18` |
| `0x077251` | `$C7:7251` | LZ5 | 3501 | 4954 |  | `0x01EB91` |
| `0x078000` | `$C7:8000` | LZ5 | 2667 | 3456 |  | `0x01EBAC` |
| `0x078A6B` | `$C7:8A6B` | LZ5 | 5910 | 7308 |  | `0x01EB7C` |
| `0x07A181` | `$C7:A181` | LZ5 | 5796 | 7291 |  | `0x01EB94` |
| `0x07B825` | `$C7:B825` | LZ5 | 3330 | 6169 |  | `0x01EB8E` |
| `0x07C527` | `$C7:C527` | LZ5 | 4312 | 6427 |  | `0x01EB64` |
| `0x07D5FF` | `$C7:D5FF` | LZ5 | 4642 | 6996 |  | `0x01EB76` |
| `0x07E821` | `$C7:E821` | LZ5 | 1306 | 3413 |  | `0x01EB5E` |
| `0x07ED3B` | `$C7:ED3B` | LZ5 | 1106 | 4007 |  | `0x01EB9A` |
| `0x07FDBA` | `$C7:FDBA` | LZ5 | 395 | 883 | 4bpp |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
0150E6   333  1184   0255E4   297  1056   02C44C  1485  5280   02CA46  1314  4672
02CF68  1107  3936   02D3BB  1188  4224   02DBA4   288  1024   02DCC4  7416 26368
037FF5  1602  5696   038637  1989  7072   038E32  4005 14240   039DD7  1908  6784
03A54B  1215  4320   03AA0A   315  1120   03AB96  1035  3680   03AFA1  1215  4320
03B460   774  2752   03B90D   576  2048   03BB4D   747  2656   03BE5C   981  3488
03C231  1179  4192   03C6CC  1170  4160   03CB5E   576  2048   03CD9E  1701  6048
056051   477  1696
```
