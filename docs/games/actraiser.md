# ActRaiser (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `09097B2B` |
| SHA-1 | `b76621e0b9d882c8b8463203f5423ca7d45cc5bf` |
| Mapping | LoROM |
| Listed in "Blocks" below | 177 blocks, 457019 bytes (44 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_LZ10` | 9 | `$02:CBE2` | 177 | 457019 | 854915 | graphics, maps |
| `SC_SNES_BRR` | 114 | sound chip | 25 | 61596 | 219008 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- The loading scripts at `0x028000`-`0x028E8F` name the files by their file offset (3 bytes, low byte first). 80 maps start with two bytes, width and height in screens of 256 blocks: the address below is the one of the compressed block, two bytes later.
- The three blocks before `0x028000` are not in the scripts; they were kept because they follow one another exactly.
- Some blocks were found by a search of the parts of the ROM that no known table explained. They follow one another exactly, and the routine of the game reproduced each of them, but some may never be used by the game.

## Not covered

- Mode 7 pictures are not compressed.
- Palettes and small records named by the loading scripts are not compressed.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | Tiles? |
|---|---|---|---:|---:|---|
| `0x0053B7` | `$80:D3B7` | LZ10 | 2503 | 8192 |  |
| `0x005D7E` | `$80:DD7E` | LZ10 | 2569 | 8192 |  |
| `0x006788` | `$80:E788` | LZ10 | 2464 | 8192 |  |
| `0x02EE7F` | `$85:EE7F` | LZ10 | 4353 | 8192 | 4bpp |
| `0x031B77` | `$86:9B77` | LZ10 | 1161 | 1764 |  |
| `0x037B41` | `$86:FB41` | LZ10 | 1206 | 1895 |  |
| `0x03CC24` | `$87:CC24` | LZ10 | 974 | 1826 |  |
| `0x03D1A0` | `$87:D1A0` | LZ10 | 7689 | 40960 |  |
| `0x03EFA9` | `$87:EFA9` | LZ10 | 4120 | 5353 |  |
| `0x04FD30` | `$89:FD30` | LZ10 | 714 | 7168 |  |
| `0x053100` | `$8A:B100` | LZ10 | 5799 | 8192 | 4bpp |
| `0x0547A9` | `$8A:C7A9` | LZ10 | 75 | 512 | 4bpp |
| `0x055B17` | `$8A:DB17` | LZ10 | 7447 | 8192 | 4bpp |
| `0x05782E` | `$8A:F82E` | LZ10 | 2001 | 3204 |  |
| `0x05C300` | `$8B:C300` | LZ10 | 7202 | 8192 | 4bpp |
| `0x05DF24` | `$8B:DF24` | LZ10 | 7014 | 16128 |  |
| `0x05FA8A` | `$8B:FA8A` | LZ10 | 1390 | 2048 |  |
| `0x074000` | `$8E:C000` | LZ10 | 7010 | 8192 | 4bpp |
| `0x075B62` | `$8E:DB62` | LZ10 | 6973 | 8192 | 4bpp |
| `0x078000` | `$8F:8000` | LZ10 | 6952 | 8192 | 4bpp |
| `0x079B28` | `$8F:9B28` | LZ10 | 6930 | 8192 | 4bpp |
| `0x07B63A` | `$8F:B63A` | LZ10 | 6924 | 8192 | 4bpp |
| `0x07D146` | `$8F:D146` | LZ10 | 6917 | 8192 | 4bpp |
| `0x07EC4B` | `$8F:EC4B` | LZ10 | 4667 | 8192 | 4bpp |
| `0x07FE88` | `$8F:FE88` | LZ10 | 372 | 1024 | 4bpp |
| `0x080000` | `$90:8000` | LZ10 | 6886 | 8192 | 4bpp |
| `0x081AE6` | `$90:9AE6` | LZ10 | 6844 | 8192 | 4bpp |
| `0x0835A2` | `$90:B5A2` | LZ10 | 6751 | 8192 | 4bpp |
| `0x085001` | `$90:D001` | LZ10 | 6694 | 8192 | 4bpp |
| `0x086A27` | `$90:EA27` | LZ10 | 5521 | 8192 | 4bpp |
| `0x088000` | `$91:8000` | LZ10 | 6626 | 8192 | 4bpp |
| `0x0899E2` | `$91:99E2` | LZ10 | 6619 | 8192 | 4bpp |
| `0x08B3BD` | `$91:B3BD` | LZ10 | 6573 | 8192 | 4bpp |
| `0x08CD6A` | `$91:CD6A` | LZ10 | 6507 | 8192 | 4bpp |
| `0x08E6D5` | `$91:E6D5` | LZ10 | 6418 | 8192 | 4bpp |
| `0x090000` | `$92:8000` | LZ10 | 6447 | 8192 | 4bpp |
| `0x09192F` | `$92:992F` | LZ10 | 6405 | 8192 | 4bpp |
| `0x093234` | `$92:B234` | LZ10 | 6353 | 8192 | 4bpp |
| `0x094B05` | `$92:CB05` | LZ10 | 6331 | 8192 | 4bpp |
| `0x0963C0` | `$92:E3C0` | LZ10 | 6326 | 8192 | 4bpp |
| `0x097C76` | `$92:FC76` | LZ10 | 902 | 1645 |  |
| `0x098000` | `$93:8000` | LZ10 | 6312 | 8192 | 4bpp |
| `0x0998A8` | `$93:98A8` | LZ10 | 6279 | 8192 | 4bpp |
| `0x09B12F` | `$93:B12F` | LZ10 | 6171 | 8192 | 4bpp |
| `0x09C94A` | `$93:C94A` | LZ10 | 6130 | 8192 | 4bpp |
| `0x09E13C` | `$93:E13C` | LZ10 | 6123 | 8192 | 4bpp |
| `0x09F927` | `$93:F927` | LZ10 | 1744 | 2048 | 4bpp |
| `0x0A0000` | `$94:8000` | LZ10 | 6026 | 8192 | 4bpp |
| `0x0A178A` | `$94:978A` | LZ10 | 6011 | 8192 | 4bpp |
| `0x0A2F05` | `$94:AF05` | LZ10 | 5950 | 8192 | 4bpp |
| `0x0A4643` | `$94:C643` | LZ10 | 5939 | 8192 | 4bpp |
| `0x0A5D76` | `$94:DD76` | LZ10 | 5927 | 8192 | 4bpp |
| `0x0A749D` | `$94:F49D` | LZ10 | 2864 | 4108 |  |
| `0x0A8000` | `$95:8000` | LZ10 | 5916 | 8192 | 4bpp |
| `0x0A971C` | `$95:971C` | LZ10 | 5770 | 8192 | 4bpp |
| `0x0AADA6` | `$95:ADA6` | LZ10 | 5755 | 8192 | 4bpp |
| `0x0AC421` | `$95:C421` | LZ10 | 5737 | 8192 | 4bpp |
| `0x0ADA8A` | `$95:DA8A` | LZ10 | 5712 | 8192 | 4bpp |
| `0x0AF0DC` | `$95:F0DC` | LZ10 | 3661 | 12288 | 4bpp |
| `0x0AFF2B` | `$95:FF2B` | LZ10 | 206 | 2048 |  |
| `0x0B0000` | `$96:8000` | LZ10 | 5686 | 8192 | 4bpp |
| `0x0B1636` | `$96:9636` | LZ10 | 5502 | 8192 | 4bpp |
| `0x0B2BB4` | `$96:ABB4` | LZ10 | 5316 | 8192 | 4bpp |
| `0x0B4078` | `$96:C078` | LZ10 | 5185 | 8192 | 4bpp |
| `0x0B54B9` | `$96:D4B9` | LZ10 | 5130 | 8192 | 4bpp |
| `0x0B68C3` | `$96:E8C3` | LZ10 | 4184 | 8192 | 4bpp |
| `0x0B791B` | `$96:F91B` | LZ10 | 1725 | 2048 |  |
| `0x0B8000` | `$97:8000` | LZ10 | 4112 | 8192 | 4bpp |
| `0x0B9010` | `$97:9010` | LZ10 | 4084 | 8192 | 4bpp |
| `0x0BBF98` | `$97:BF98` | LZ10 | 3998 | 10240 | 4bpp |
| `0x0BCF38` | `$97:CF38` | LZ10 | 3435 | 16384 | 4bpp |
| `0x0BDCA5` | `$97:DCA5` | LZ10 | 3124 | 8192 | 4bpp |
| `0x0BE8D9` | `$97:E8D9` | LZ10 | 2727 | 4096 |  |
| `0x0BF380` | `$97:F380` | LZ10 | 2706 | 4926 |  |
| `0x0C0002` | `$98:8002` | LZ10 | 2539 | 9216 |  |
| `0x0C13D3` | `$98:93D3` | LZ10 | 2410 | 3769 |  |
| `0x0C1D3D` | `$98:9D3D` | LZ10 | 2408 | 3769 |  |
| `0x0C26A5` | `$98:A6A5` | LZ10 | 2314 | 3727 |  |
| `0x0C2FB1` | `$98:AFB1` | LZ10 | 2281 | 12288 | 4bpp |
| `0x0C389A` | `$98:B89A` | LZ10 | 2283 | 3580 |  |
| `0x0C4185` | `$98:C185` | LZ10 | 2275 | 3572 |  |
| `0x0C5BCD` | `$98:DBCD` | LZ10 | 2183 | 7168 | 4bpp |
| `0x0C6456` | `$98:E456` | LZ10 | 2129 | 9216 | 4bpp |
| `0x0C6CA7` | `$98:ECA7` | LZ10 | 2113 | 3296 |  |
| `0x0C74E8` | `$98:F4E8` | LZ10 | 2103 | 3937 |  |
| `0x0C8000` | `$99:8000` | LZ10 | 2078 | 4149 |  |
| `0x0CA81E` | `$99:A81E` | LZ10 | 2044 | 4069 |  |
| `0x0CB01A` | `$99:B01A` | LZ10 | 2015 | 2730 |  |
| `0x0CB7FB` | `$99:B7FB` | LZ10 | 1996 | 4096 | 4bpp |
| `0x0CBFC9` | `$99:BFC9` | LZ10 | 1968 | 8192 | 4bpp |
| `0x0CC779` | `$99:C779` | LZ10 | 1962 | 2492 |  |
| `0x0CCF23` | `$99:CF23` | LZ10 | 1907 | 3095 |  |
| `0x0CD696` | `$99:D696` | LZ10 | 1863 | 3091 |  |
| `0x0CE505` | `$99:E505` | LZ10 | 1816 | 6144 | 4bpp |
| `0x0CEC1D` | `$99:EC1D` | LZ10 | 1816 | 3185 |  |
| `0x0CF335` | `$99:F335` | LZ10 | 1811 | 2794 |  |
| `0x0D0000` | `$9A:8000` | LZ10 | 1796 | 2713 |  |
| `0x0D0706` | `$9A:8706` | LZ10 | 1781 | 4608 | 4bpp |
| `0x0D1B5A` | `$9A:9B5A` | LZ10 | 1667 | 2867 |  |
| `0x0D21DF` | `$9A:A1DF` | LZ10 | 1664 | 10240 | 4bpp |
| `0x0D285F` | `$9A:A85F` | LZ10 | 1656 | 2048 |  |
| `0x0D2ED7` | `$9A:AED7` | LZ10 | 1585 | 2637 |  |
| `0x0D413B` | `$9A:C13B` | LZ10 | 1494 | 3072 | 4bpp |
| `0x0D4CD7` | `$9A:CCD7` | LZ10 | 1471 | 7168 | 4bpp |
| `0x0D5298` | `$9A:D298` | LZ10 | 1424 | 5376 |  |
| `0x0D582A` | `$9A:D82A` | LZ10 | 1423 | 6144 | 4bpp |
| `0x0D6E46` | `$9A:EE46` | LZ10 | 1383 | 4096 | 4bpp |
| `0x0D73AF` | `$9A:F3AF` | LZ10 | 1382 | 4096 |  |
| `0x0D7E6B` | `$9A:FE6B` | LZ10 | 395 | 512 | 4bpp |
| `0x0D853D` | `$9B:853D` | LZ10 | 1292 | 4608 | 4bpp |
| `0x0D8A4B` | `$9B:8A4B` | LZ10 | 1233 | 6144 | 4bpp |
| `0x0D98A1` | `$9B:98A1` | LZ10 | 1197 | 1775 |  |
| `0x0DA1FD` | `$9B:A1FD` | LZ10 | 1171 | 5376 | 4bpp |
| `0x0DAB21` | `$9B:AB21` | LZ10 | 1156 | 2032 |  |
| `0x0DB407` | `$9B:B407` | LZ10 | 1091 | 10240 | 4bpp |
| `0x0DB84C` | `$9B:B84C` | LZ10 | 1085 | 4096 | 4bpp |
| `0x0DBC89` | `$9B:BC89` | LZ10 | 1084 | 2048 |  |
| `0x0DC0C5` | `$9B:C0C5` | LZ10 | 1044 | 2048 |  |
| `0x0DC4D9` | `$9B:C4D9` | LZ10 | 1040 | 1863 |  |
| `0x0DC8E9` | `$9B:C8E9` | LZ10 | 1037 | 1863 |  |
| `0x0DD104` | `$9B:D104` | LZ10 | 1027 | 5120 | 4bpp |
| `0x0DE504` | `$9B:E504` | LZ10 | 968 | 4096 |  |
| `0x0DE8CC` | `$9B:E8CC` | LZ10 | 957 | 2048 | 4bpp |
| `0x0DEC89` | `$9B:EC89` | LZ10 | 957 | 2048 |  |
| `0x0DF046` | `$9B:F046` | LZ10 | 916 | 1645 |  |
| `0x0DF3DC` | `$9B:F3DC` | LZ10 | 912 | 5120 | 4bpp |
| `0x0DF76C` | `$9B:F76C` | LZ10 | 909 | 2048 |  |
| `0x0DFAF9` | `$9B:FAF9` | LZ10 | 879 | 1480 |  |
| `0x0DFE6A` | `$9B:FE6A` | LZ10 | 386 | 1024 | 4bpp |
| `0x0E0002` | `$9C:8002` | LZ10 | 846 | 4096 | 4bpp |
| `0x0E0352` | `$9C:8352` | LZ10 | 845 | 4096 | 4bpp |
| `0x0E06A1` | `$9C:86A1` | LZ10 | 807 | 2304 | 4bpp |
| `0x0E0CD7` | `$9C:8CD7` | LZ10 | 673 | 1536 |  |
| `0x0E0F78` | `$9C:8F78` | LZ10 | 668 | 2048 | 4bpp |
| `0x0E1214` | `$9C:9214` | LZ10 | 667 | 2048 |  |
| `0x0E1996` | `$9C:9996` | LZ10 | 560 | 5376 | 4bpp |
| `0x0E1BC8` | `$9C:9BC8` | LZ10 | 553 | 1536 | 4bpp |
| `0x0E2168` | `$9C:A168` | LZ10 | 407 | 1024 | 4bpp |
| `0x0E245F` | `$9C:A45F` | LZ10 | 341 | 1024 |  |
| `0x0E25B6` | `$9C:A5B6` | LZ10 | 336 | 2048 |  |
| `0x0E2853` | `$9C:A853` | LZ10 | 303 | 1024 |  |
| `0x0E2984` | `$9C:A984` | LZ10 | 275 | 512 | 4bpp |
| `0x0E2A99` | `$9C:AA99` | LZ10 | 265 | 1536 | 4bpp |
| `0x0E34A8` | `$9C:B4A8` | LZ10 | 234 | 512 | 4bpp |
| `0x0E3594` | `$9C:B594` | LZ10 | 195 | 1024 | 4bpp |
| `0x0E3659` | `$9C:B659` | LZ10 | 194 | 768 | 4bpp |
| `0x0E371D` | `$9C:B71D` | LZ10 | 194 | 512 | 4bpp |
| `0x0E37E1` | `$9C:B7E1` | LZ10 | 179 | 1024 |  |
| `0x0E3896` | `$9C:B896` | LZ10 | 179 | 512 | 4bpp |
| `0x0E394B` | `$9C:B94B` | LZ10 | 171 | 256 |  |
| `0x0E39F8` | `$9C:B9F8` | LZ10 | 168 | 1024 | 4bpp |
| `0x0E3AA2` | `$9C:BAA2` | LZ10 | 164 | 512 | 4bpp |
| `0x0E3B48` | `$9C:BB48` | LZ10 | 163 | 512 | 4bpp |
| `0x0E3BED` | `$9C:BBED` | LZ10 | 153 | 1024 |  |
| `0x0E3C88` | `$9C:BC88` | LZ10 | 153 | 512 | 4bpp |
| `0x0E3D23` | `$9C:BD23` | LZ10 | 152 | 256 |  |
| `0x0E3DBD` | `$9C:BDBD` | LZ10 | 148 | 1024 |  |
| `0x0E3E53` | `$9C:BE53` | LZ10 | 148 | 256 |  |
| `0x0E3EE9` | `$9C:BEE9` | LZ10 | 148 | 1024 |  |
| `0x0E3F7F` | `$9C:BF7F` | LZ10 | 143 | 1024 | 4bpp |
| `0x0E4010` | `$9C:C010` | LZ10 | 139 | 512 | 4bpp |
| `0x0E409D` | `$9C:C09D` | LZ10 | 136 | 512 |  |
| `0x0E4127` | `$9C:C127` | LZ10 | 135 | 512 | 4bpp |
| `0x0E41B0` | `$9C:C1B0` | LZ10 | 131 | 1024 |  |
| `0x0E4235` | `$9C:C235` | LZ10 | 131 | 256 |  |
| `0x0E42BA` | `$9C:C2BA` | LZ10 | 130 | 256 |  |
| `0x0E5A3E` | `$9C:DA3E` | LZ10 | 125 | 256 |  |
| `0x0E5ABD` | `$9C:DABD` | LZ10 | 123 | 1024 |  |
| `0x0E5B3A` | `$9C:DB3A` | LZ10 | 120 | 256 |  |
| `0x0E5BB4` | `$9C:DBB4` | LZ10 | 119 | 256 |  |
| `0x0E5C2D` | `$9C:DC2D` | LZ10 | 118 | 512 | 4bpp |
| `0x0E5CA5` | `$9C:DCA5` | LZ10 | 116 | 256 |  |
| `0x0E5D1B` | `$9C:DD1B` | LZ10 | 116 | 256 |  |
| `0x0E5D91` | `$9C:DD91` | LZ10 | 116 | 256 |  |
| `0x0E5E07` | `$9C:DE07` | LZ10 | 114 | 256 |  |
| `0x0E5E7B` | `$9C:DE7B` | LZ10 | 94 | 256 |  |
| `0x0E5EDB` | `$9C:DEDB` | LZ10 | 72 | 512 | 4bpp |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
040002  2817 10016   040B05  2538  9024   04154D  2538  9024   041F39  2277  8096
042820  1440  5120   042DE8  2862 10176   043E11  2835 10080   044926  3402 12096
0456C5  3015 10720   0462E1   540  1920   0464FF  1350  4800   046A47  3924 13952
04799D  2259  8032   048272   342  1216   0483CA  1017  3616   048818  4509 16032
0499EF  3384 12032   04A729  5652 20096   04BD3F  2286  8128   04C62F  4860 17280
04D92D  1701  6048   04DFD4  1152  4096   04E456   918  3264   04E7EE   936  3328
04F14C  3042 10816
```
