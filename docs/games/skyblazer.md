# Skyblazer (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `4A25D0C8` |
| SHA-1 | `967875d587b02533018f3d29f0715c107d31f19b` |
| Mapping | LoROM |
| Listed in "Blocks" below | 16 blocks, 205195 bytes (20 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_SKY_BLAZER` | 249 | `$04:CE3A` | 16 | 205195 | 262144 | tiles, 16384 bytes per block |
| `SC_SNES_BRR` | 114 | sound chip | 30 | 75132 | 267136 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x080000` | `$90:8000` | 3 | 21 | 6 |
| `0x080004` | `$90:8004` | 4 | 14 | 10 |

## Not covered

- Data whose format is not known near `0x028400`.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x080040` | `$90:8040` | SKY_BLAZER | 13164 | 16384 | 16384 | 4bpp | `0x080000` |
| `0x0833AC` | `$90:B3AC` | SKY_BLAZER | 11475 | 16384 | 16384 | 4bpp | `0x080004` |
| `0x08607F` | `$90:E07F` | SKY_BLAZER | 14909 | 16384 | 16384 | 4bpp | `0x080008` |
| `0x089ABC` | `$91:9ABC` | SKY_BLAZER | 14577 | 16384 | 16384 | 4bpp | `0x08000C` |
| `0x08D3AD` | `$91:D3AD` | SKY_BLAZER | 13811 | 16384 | 16384 | 4bpp | `0x080010` |
| `0x0909A0` | `$92:89A0` | SKY_BLAZER | 11841 | 16384 | 16384 | 4bpp | `0x080014` |
| `0x0937E1` | `$92:B7E1` | SKY_BLAZER | 13129 | 16384 | 16384 | 4bpp | `0x080018` |
| `0x096B2A` | `$92:EB2A` | SKY_BLAZER | 12795 | 16384 | 16384 | 4bpp | `0x08001C` |
| `0x099D25` | `$93:9D25` | SKY_BLAZER | 13872 | 16384 | 16384 | 4bpp | `0x080020` |
| `0x09D355` | `$93:D355` | SKY_BLAZER | 10954 | 16384 | 16384 | 4bpp | `0x080024` |
| `0x09FE1F` | `$93:FE1F` | SKY_BLAZER | 11154 | 16384 | 16384 | 4bpp | `0x080028` |
| `0x0A29B1` | `$94:A9B1` | SKY_BLAZER | 12641 | 16384 | 16384 | 4bpp | `0x08002C` |
| `0x0A5B12` | `$94:DB12` | SKY_BLAZER | 14518 | 16384 | 16384 | 4bpp | `0x080030` |
| `0x0A93C8` | `$95:93C8` | SKY_BLAZER | 15634 | 16384 | 16384 | 4bpp | `0x080034` |
| `0x0AD0DA` | `$95:D0DA` | SKY_BLAZER | 10332 | 16384 | 16384 | 4bpp | `0x080038` |
| `0x0AF936` | `$95:F936` | SKY_BLAZER | 10389 | 16384 | 16384 | 4bpp | `0x08003C` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
051198  1440  5120   051738  4068 14464   05271C  3609 12832   053536  1377  4896
0548B2  2853 10144   0553D8   864  3072   055738  1719  6112   055DF0  3168 11264
056A50  2736  9728   057500  4914 17472   058832  4545 16160   0599F4  1080  3840
059E2C  1242  4416   05A306   990  3520   05A6E4  1314  4672   05AC06  2988 10624
05B7B2  1305  4640   05BCCC  4140 14720   05CDDA  1161  4128   05D264  2358  8384
05DB9A   792  2816   05DEB2  1953  6944   05E654  2286  8128   05EF42  1224  4352
060104  3411 12128   060E58  2250  8000   061722  4896 17408   062A42  8118 28864
0649F8  2034  7232   0687E4   297  1056
```
