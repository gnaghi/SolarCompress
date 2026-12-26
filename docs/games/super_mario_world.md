# Super Mario World (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 524288 bytes (0x80000), no copier header |
| CRC-32 | `3C41070F` |
| SHA-1 | `56265120a74b55260ff7cacc00da1f21cbcb64f4` |
| Mapping | LoROM |
| Listed in "Blocks" below | 71 blocks, 150833 bytes (29 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_LZ2` | 1 | `$00:B8F1` | 52 | 130317 | 177408 | tiles, mostly 3bpp |
| `SC_RLE1` | 100 | `$05:8126` | 17 | 7903 | 14690 | layer 2 backgrounds |
| `SC_RLE2` | 101 | `$04:DABA` | 2 | 12613 | 16384 | overworld map |
| `SC_SNES_BRR` | 114 | sound chip | 13 | 26730 | 95040 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- World map: layer 2 is `SC_RLE2` data, tile numbers at `0x022533` and attributes at `0x02402B`; graphics blocks 0x1C, 0x1D, 0x08 and 0x1E give its tiles (3 planes). Layer 1 is not compressed: 16x16 blocks at `$0C:F7DF`, defined at `$05:D000`.
- Low, high and bank bytes of the pointers are in separate tables, so no 3-byte table was found.
- `SC_RLE2` has no end mark: these two blocks are read with `MaxDataSize` = 8192.

## Not covered

- Level objects and sprites are lists of commands, not compressed data.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | Tiles? |
|---|---|---|---:|---:|---|
| `0x022533` | `$84:A533` | RLE2 | 6904 | 8192 |  |
| `0x02402B` | `$84:C02B` | RLE2 | 5709 | 8192 |  |
| `0x040000` | `$88:8000` | LZ2 | 16320 | 23808 | 4bpp |
| `0x043FC0` | `$88:BFC0` | LZ2 | 6713 | 9216 | 3bpp |
| `0x0459F9` | `$88:D9F9` | LZ2 | 2104 | 3072 | 3bpp |
| `0x046231` | `$88:E231` | LZ2 | 2698 | 3072 | 3bpp |
| `0x046CBB` | `$88:ECBB` | LZ2 | 2199 | 3072 | 3bpp |
| `0x047552` | `$88:F552` | LZ2 | 2603 | 3072 | 3bpp |
| `0x047F7D` | `$88:FF7D` | LZ2 | 2534 | 3072 | 3bpp |
| `0x048963` | `$89:8963` | LZ2 | 2569 | 3072 | 3bpp |
| `0x04936C` | `$89:936C` | LZ2 | 2468 | 3072 | 3bpp |
| `0x049D10` | `$89:9D10` | LZ2 | 2375 | 3072 | 3bpp |
| `0x04A657` | `$89:A657` | LZ2 | 2378 | 3072 | 3bpp |
| `0x04AFA1` | `$89:AFA1` | LZ2 | 2676 | 3072 | 3bpp |
| `0x04BA15` | `$89:BA15` | LZ2 | 2439 | 3072 | 3bpp |
| `0x04C39C` | `$89:C39C` | LZ2 | 2503 | 3072 | 3bpp |
| `0x04CD63` | `$89:CD63` | LZ2 | 2159 | 3072 | 3bpp |
| `0x04D5D2` | `$89:D5D2` | LZ2 | 2041 | 3072 | 3bpp |
| `0x04DDCB` | `$89:DDCB` | LZ2 | 2330 | 3072 | 3bpp |
| `0x04E6E5` | `$89:E6E5` | LZ2 | 2105 | 3072 | 3bpp |
| `0x04EF1E` | `$89:EF1E` | LZ2 | 2193 | 3072 | 3bpp |
| `0x04F7AF` | `$89:F7AF` | LZ2 | 2062 | 3072 | 3bpp |
| `0x04FFBD` | `$89:FFBD` | LZ2 | 2387 | 3072 | 3bpp |
| `0x050910` | `$8A:8910` | LZ2 | 2616 | 3072 | 3bpp |
| `0x051348` | `$8A:9348` | LZ2 | 1952 | 3072 | 3bpp |
| `0x051AE8` | `$8A:9AE8` | LZ2 | 2188 | 3072 | 3bpp |
| `0x052374` | `$8A:A374` | LZ2 | 1600 | 3072 | 3bpp |
| `0x0529B4` | `$8A:A9B4` | LZ2 | 2297 | 3072 | 3bpp |
| `0x0532AD` | `$8A:B2AD` | LZ2 | 2359 | 3072 | 3bpp |
| `0x053BE4` | `$8A:BBE4` | LZ2 | 1948 | 3072 | 3bpp |
| `0x054380` | `$8A:C380` | LZ2 | 2278 | 3072 | 3bpp |
| `0x054C66` | `$8A:CC66` | LZ2 | 2072 | 3072 | 3bpp |
| `0x05547E` | `$8A:D47E` | LZ2 | 2058 | 3072 | 3bpp |
| `0x055C88` | `$8A:DC88` | LZ2 | 2551 | 3072 | 3bpp |
| `0x05667F` | `$8A:E67F` | LZ2 | 1988 | 3072 | 3bpp |
| `0x056E43` | `$8A:EE43` | LZ2 | 2142 | 3072 | 3bpp |
| `0x0576A1` | `$8A:F6A1` | LZ2 | 2244 | 3072 | 3bpp |
| `0x057F65` | `$8A:FF65` | LZ2 | 2408 | 3072 | 3bpp |
| `0x0588CD` | `$8B:88CD` | LZ2 | 2301 | 3072 | 3bpp |
| `0x0591CA` | `$8B:91CA` | LZ2 | 2331 | 3072 | 3bpp |
| `0x059AE5` | `$8B:9AE5` | LZ2 | 2256 | 3072 | 3bpp |
| `0x05A3B5` | `$8B:A3B5` | LZ2 | 2668 | 3072 | 3bpp |
| `0x05AE21` | `$8B:AE21` | LZ2 | 2339 | 3072 | 3bpp |
| `0x05B744` | `$8B:B744` | LZ2 | 2344 | 3072 |  |
| `0x05C06C` | `$8B:C06C` | LZ2 | 1591 | 2048 |  |
| `0x05C6A3` | `$8B:C6A3` | LZ2 | 1240 | 2048 |  |
| `0x05CB7B` | `$8B:CB7B` | LZ2 | 1397 | 2048 |  |
| `0x05D0F0` | `$8B:D0F0` | LZ2 | 1737 | 2048 |  |
| `0x05D7B9` | `$8B:D7B9` | LZ2 | 2125 | 3072 | 3bpp |
| `0x05E006` | `$8B:E006` | LZ2 | 2352 | 3072 | 3bpp |
| `0x05E936` | `$8B:E936` | LZ2 | 2127 | 3072 | 3bpp |
| `0x05F185` | `$8B:F185` | LZ2 | 566 | 1024 | 4bpp |
| `0x05F3BB` | `$8B:F3BB` | LZ2 | 1093 | 1536 | 3bpp |
| `0x05F800` | `$8B:F800` | LZ2 | 1293 | 1536 | 3bpp |
| `0x065900` | `$8C:D900` | RLE1 | 441 | 864 | 4bpp |
| `0x065AB9` | `$8C:DAB9` | RLE1 | 440 | 864 | 4bpp |
| `0x065C71` | `$8C:DC71` | RLE1 | 211 | 864 |  |
| `0x065D44` | `$8C:DD44` | RLE1 | 272 | 864 | 4bpp |
| `0x065E54` | `$8C:DE54` | RLE1 | 261 | 864 | 4bpp |
| `0x065F59` | `$8C:DF59` | RLE1 | 426 | 864 | 4bpp |
| `0x066103` | `$8C:E103` | RLE1 | 879 | 864 |  |
| `0x066472` | `$8C:E472` | RLE1 | 514 | 864 | 4bpp |
| `0x066674` | `$8C:E674` | RLE1 | 16 | 864 |  |
| `0x066684` | `$8C:E684` | RLE1 | 316 | 864 | 3bpp |
| `0x0667C0` | `$8C:E7C0` | RLE1 | 302 | 865 | 4bpp |
| `0x0668EE` | `$8C:E8EE` | RLE1 | 16 | 865 |  |
| `0x0668FE` | `$8C:E8FE` | RLE1 | 900 | 864 |  |
| `0x066C82` | `$8C:EC82` | RLE1 | 766 | 864 | 4bpp |
| `0x066F80` | `$8C:EF80` | RLE1 | 501 | 864 | 4bpp |
| `0x067175` | `$8C:F175` | RLE1 | 741 | 864 |  |
| `0x06745A` | `$8C:F45A` | RLE1 | 901 | 864 | 4bpp |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
0781DB   324  1152   07835E   567  2016   078A03  1638  5824   0790A8  3141 11168
079CED  4734 16832   07AF6B  1692  6016   07B646   729  2592   07B91F  2700  9600
07C3AB   639  2272   07C62A  2277  8096   07CF0F  1386  4928   07D479  2394  8512
07DDD3  4509 16032
```
