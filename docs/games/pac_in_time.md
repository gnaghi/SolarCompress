# Pac-In-Time (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `348BE5CA` |
| SHA-1 | `7cc73d8a4778ae83787603e1c26c0acba2bc3393` |
| Mapping | LoROM |
| Listed in "Blocks" below | 249 blocks, 577157 bytes (55 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_PAC_IN_TIME` | 191 | `$85:8000` | 249 | 577157 | 2056975 | graphics, levels |
| `SC_SNES_BRR` | 114 | sound chip | 26 | 38529 | 136992 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x0E5150` | `$9C:D150` | 3 | 18 | 9 |
| `0x0E51AD` | `$9C:D1AD` | 3 | 51 | 39 |
| `0x0E5252` | `$9C:D252` | 3 | 50 | 36 |
| `0x0E52FA` | `$9C:D2FA` | 3 | 15 | 11 |
| `0x0E5357` | `$9C:D357` | 3 | 28 | 22 |
| `0x0E53B7` | `$9C:D3B7` | 3 | 86 | 69 |
| `0x0E550D` | `$9C:D50D` | 3 | 18 | 9 |

## Not covered

- `0x040000` holds 256 curves, not a compression.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x048000` | `$89:8000` | PAC_IN_TIME | 18447 | 23552 | 4bpp | `0x0E5150` |
| `0x04C80F` | `$89:C80F` | PAC_IN_TIME | 14192 | 31232 | 4bpp |  |
| `0x050000` | `$8A:8000` | PAC_IN_TIME | 18169 | 31744 | 4bpp | `0x0E5153` |
| `0x0546F9` | `$8A:C6F9` | PAC_IN_TIME | 13710 | 16384 | 4bpp |  |
| `0x058000` | `$8B:8000` | PAC_IN_TIME | 17434 | 31744 | 4bpp | `0x0E5156` |
| `0x05C41A` | `$8B:C41A` | PAC_IN_TIME | 15046 | 31232 | 4bpp |  |
| `0x05FEE0` | `$8B:FEE0` | PAC_IN_TIME | 288 | 8278 |  |  |
| `0x060000` | `$8C:8000` | PAC_IN_TIME | 17146 | 32768 | 4bpp | `0x0E5159` |
| `0x067EFA` | `$8C:FEFA` | PAC_IN_TIME | 262 | 1634 |  |  |
| `0x068000` | `$8D:8000` | PAC_IN_TIME | 15891 | 31744 | 4bpp | `0x0E515C`, `0x0E515F` |
| `0x06BE13` | `$8D:BE13` | PAC_IN_TIME | 15702 | 31744 | 4bpp |  |
| `0x06FB69` | `$8D:FB69` | PAC_IN_TIME | 1174 | 1920 | 4bpp |  |
| `0x070000` | `$8E:8000` | PAC_IN_TIME | 15662 | 20480 | 4bpp | `0x0E5165` |
| `0x073D2E` | `$8E:BD2E` | PAC_IN_TIME | 15653 | 31744 | 4bpp |  |
| `0x077A53` | `$8E:FA53` | PAC_IN_TIME | 1367 | 2816 | 4bpp |  |
| `0x078000` | `$8F:8000` | PAC_IN_TIME | 15034 | 21504 | 4bpp | `0x0E5171` |
| `0x07BABA` | `$8F:BABA` | PAC_IN_TIME | 14685 | 31232 | 4bpp |  |
| `0x07F417` | `$8F:F417` | PAC_IN_TIME | 3008 | 13038 |  |  |
| `0x080000` | `$90:8000` | PAC_IN_TIME | 13182 | 31232 | 4bpp | `0x0E517D` |
| `0x08337E` | `$90:B37E` | PAC_IN_TIME | 13135 | 20480 | 4bpp |  |
| `0x0866CD` | `$90:E6CD` | PAC_IN_TIME | 6061 | 11264 | 4bpp |  |
| `0x087E7A` | `$90:FE7A` | PAC_IN_TIME | 388 | 2052 |  |  |
| `0x088000` | `$91:8000` | PAC_IN_TIME | 13035 | 31232 | 4bpp | `0x0E5183`, `0x0E51E9` |
| `0x08F384` | `$91:F384` | PAC_IN_TIME | 3186 | 12806 |  |  |
| `0x092C9A` | `$92:AC9A` | PAC_IN_TIME | 11391 | 18432 | 4bpp |  |
| `0x097B34` | `$92:FB34` | PAC_IN_TIME | 1225 | 3488 |  |  |
| `0x09D2F4` | `$93:D2F4` | PAC_IN_TIME | 10314 | 18432 | 4bpp |  |
| `0x09FB3E` | `$93:FB3E` | PAC_IN_TIME | 1218 | 3488 |  |  |
| `0x0A2774` | `$94:A774` | PAC_IN_TIME | 7877 | 26112 | 4bpp |  |
| `0x0A572C` | `$94:D72C` | PAC_IN_TIME | 3970 | 16464 |  | `0x0E51AD` |
| `0x0A7589` | `$94:F589` | PAC_IN_TIME | 2665 | 8196 |  |  |
| `0x0A8E98` | `$95:8E98` | PAC_IN_TIME | 3595 | 16108 |  | `0x0E51B6` |
| `0x0A9CA3` | `$95:9CA3` | PAC_IN_TIME | 3572 | 15668 |  | `0x0E51B9` |
| `0x0AAA97` | `$95:AA97` | PAC_IN_TIME | 3550 | 15166 |  | `0x0E51BC` |
| `0x0AB875` | `$95:B875` | PAC_IN_TIME | 3547 | 15012 |  | `0x0E51BF` |
| `0x0AC650` | `$95:C650` | PAC_IN_TIME | 3502 | 15520 |  | `0x0E51C2` |
| `0x0AD3FE` | `$95:D3FE` | PAC_IN_TIME | 3479 | 15126 |  | `0x0E51C5` |
| `0x0AE195` | `$95:E195` | PAC_IN_TIME | 3460 | 14684 |  | `0x0E51C8` |
| `0x0B0000` | `$96:8000` | PAC_IN_TIME | 3434 | 14772 |  | `0x0E51CE` |
| `0x0B0D6A` | `$96:8D6A` | PAC_IN_TIME | 3425 | 14954 |  | `0x0E51D1` |
| `0x0B1ACB` | `$96:9ACB` | PAC_IN_TIME | 3404 | 13446 |  | `0x0E51D4` |
| `0x0B2817` | `$96:A817` | PAC_IN_TIME | 3370 | 14774 |  | `0x0E51D7` |
| `0x0B3541` | `$96:B541` | PAC_IN_TIME | 3335 | 15210 |  | `0x0E51DA` |
| `0x0B4248` | `$96:C248` | PAC_IN_TIME | 3312 | 14284 |  | `0x0E51DD` |
| `0x0B4F38` | `$96:CF38` | PAC_IN_TIME | 3283 | 14070 |  | `0x0E51E0` |
| `0x0B5C0B` | `$96:DC0B` | PAC_IN_TIME | 3215 | 15322 |  | `0x0E51E3` |
| `0x0B7528` | `$96:F528` | PAC_IN_TIME | 2749 | 10726 |  |  |
| `0x0B8000` | `$97:8000` | PAC_IN_TIME | 3199 | 13576 |  |  |
| `0x0B8C7F` | `$97:8C7F` | PAC_IN_TIME | 3167 | 14744 |  | `0x0E51EF` |
| `0x0B98DE` | `$97:98DE` | PAC_IN_TIME | 3161 | 14234 |  | `0x0E51F2` |
| `0x0BA537` | `$97:A537` | PAC_IN_TIME | 3155 | 13050 |  | `0x0E51F5` |
| `0x0BBDD9` | `$97:BDD9` | PAC_IN_TIME | 3142 | 14040 |  | `0x0E51FB` |
| `0x0BCA1F` | `$97:CA1F` | PAC_IN_TIME | 3061 | 11786 |  |  |
| `0x0BD614` | `$97:D614` | PAC_IN_TIME | 3008 | 11224 |  | `0x0E5204` |
| `0x0BE1D4` | `$97:E1D4` | PAC_IN_TIME | 2989 | 14056 |  | `0x0E5207` |
| `0x0BED81` | `$97:ED81` | PAC_IN_TIME | 2980 | 12268 |  |  |
| `0x0BF925` | `$97:F925` | PAC_IN_TIME | 1744 | 8196 |  |  |
| `0x0C0000` | `$98:8000` | PAC_IN_TIME | 2945 | 8196 |  | `0x0E520D` |
| `0x0C0B81` | `$98:8B81` | PAC_IN_TIME | 2945 | 12558 |  | `0x0E5210` |
| `0x0C1702` | `$98:9702` | PAC_IN_TIME | 2936 | 11564 |  | `0x0E5213` |
| `0x0C227A` | `$98:A27A` | PAC_IN_TIME | 2915 | 13450 |  | `0x0E5216` |
| `0x0C2DDD` | `$98:ADDD` | PAC_IN_TIME | 2915 | 11760 |  | `0x0E5219` |
| `0x0C3940` | `$98:B940` | PAC_IN_TIME | 2912 | 12924 |  | `0x0E521C` |
| `0x0C44A0` | `$98:C4A0` | PAC_IN_TIME | 2902 | 13034 |  | `0x0E521F` |
| `0x0C4FF6` | `$98:CFF6` | PAC_IN_TIME | 2887 | 11094 |  | `0x0E5222` |
| `0x0C5B3D` | `$98:DB3D` | PAC_IN_TIME | 2887 | 13342 |  | `0x0E5225` |
| `0x0C6684` | `$98:E684` | PAC_IN_TIME | 2880 | 13038 |  | `0x0E5228` |
| `0x0C71C4` | `$98:F1C4` | PAC_IN_TIME | 2880 | 13286 |  |  |
| `0x0C7D04` | `$98:FD04` | PAC_IN_TIME | 759 | 2048 | 4bpp |  |
| `0x0C8000` | `$99:8000` | PAC_IN_TIME | 2878 | 11668 |  | `0x0E522E` |
| `0x0C8B3E` | `$99:8B3E` | PAC_IN_TIME | 2875 | 13846 |  | `0x0E5231` |
| `0x0C9679` | `$99:9679` | PAC_IN_TIME | 2805 | 12388 |  | `0x0E5234` |
| `0x0CA16E` | `$99:A16E` | PAC_IN_TIME | 2801 | 12318 |  |  |
| `0x0CAC5F` | `$99:AC5F` | PAC_IN_TIME | 2733 | 8192 |  | `0x0E523D` |
| `0x0CB70C` | `$99:B70C` | PAC_IN_TIME | 2723 | 10516 |  | `0x0E5240` |
| `0x0CC1AF` | `$99:C1AF` | PAC_IN_TIME | 2720 | 8196 |  | `0x0E5243` |
| `0x0CEB39` | `$99:EB39` | PAC_IN_TIME | 2605 | 10302 |  | `0x0E5252` |
| `0x0CF566` | `$99:F566` | PAC_IN_TIME | 2548 | 8196 |  |  |
| `0x0CFF5A` | `$99:FF5A` | PAC_IN_TIME | 165 | 8278 |  |  |
| `0x0D0000` | `$9A:8000` | PAC_IN_TIME | 2526 | 10710 |  | `0x0E5258` |
| `0x0D09DE` | `$9A:89DE` | PAC_IN_TIME | 2481 | 8196 |  | `0x0E525B` |
| `0x0D1D3B` | `$9A:9D3B` | PAC_IN_TIME | 2398 | 8196 |  | `0x0E5261` |
| `0x0D2699` | `$9A:A699` | PAC_IN_TIME | 2386 | 8196 |  | `0x0E5264` |
| `0x0D2FED` | `$9A:AFED` | PAC_IN_TIME | 2383 | 9986 |  | `0x0E5267` |
| `0x0D393C` | `$9A:B93C` | PAC_IN_TIME | 2382 | 8196 |  | `0x0E526A` |
| `0x0D428A` | `$9A:C28A` | PAC_IN_TIME | 2378 | 8196 |  | `0x0E526D` |
| `0x0D4BD4` | `$9A:CBD4` | PAC_IN_TIME | 2362 | 8196 |  | `0x0E5270` |
| `0x0D550E` | `$9A:D50E` | PAC_IN_TIME | 2361 | 11158 |  | `0x0E5273` |
| `0x0D5E47` | `$9A:DE47` | PAC_IN_TIME | 2353 | 8196 |  | `0x0E5276` |
| `0x0D6778` | `$9A:E778` | PAC_IN_TIME | 2346 | 10288 |  | `0x0E5279` |
| `0x0D70A2` | `$9A:F0A2` | PAC_IN_TIME | 2331 | 8196 |  |  |
| `0x0D8000` | `$9B:8000` | PAC_IN_TIME | 2322 | 10722 |  | `0x0E527F` |
| `0x0D8912` | `$9B:8912` | PAC_IN_TIME | 2312 | 8196 |  | `0x0E5282` |
| `0x0D921A` | `$9B:921A` | PAC_IN_TIME | 2290 | 8196 |  | `0x0E5285` |
| `0x0D9B0C` | `$9B:9B0C` | PAC_IN_TIME | 2259 | 8196 |  | `0x0E5288` |
| `0x0DA3DF` | `$9B:A3DF` | PAC_IN_TIME | 2242 | 10090 |  | `0x0E528B` |
| `0x0DACA1` | `$9B:ACA1` | PAC_IN_TIME | 2172 | 8196 |  | `0x0E528E` |
| `0x0DB51D` | `$9B:B51D` | PAC_IN_TIME | 2154 | 9420 |  | `0x0E5291` |
| `0x0DBD87` | `$9B:BD87` | PAC_IN_TIME | 2154 | 8196 | 4bpp | `0x0E5294` |
| `0x0DC5F1` | `$9B:C5F1` | PAC_IN_TIME | 2142 | 8196 |  | `0x0E5297` |
| `0x0DCE4F` | `$9B:CE4F` | PAC_IN_TIME | 2141 | 8196 |  | `0x0E529A` |
| `0x0DD6AC` | `$9B:D6AC` | PAC_IN_TIME | 2128 | 8196 |  | `0x0E529D` |
| `0x0DEEFC` | `$9B:EEFC` | PAC_IN_TIME | 2020 | 8196 |  | `0x0E52A6` |
| `0x0DFEAE` | `$9B:FEAE` | PAC_IN_TIME | 337 | 2052 |  |  |
| `0x0E0000` | `$9C:8000` | PAC_IN_TIME | 1962 | 2816 | 4bpp | `0x0E52AC` |
| `0x0E07AC` | `$9C:87AC` | PAC_IN_TIME | 1849 | 8196 |  | `0x0E52AF` |
| `0x0E0EE5` | `$9C:8EE5` | PAC_IN_TIME | 1836 | 7938 |  | `0x0E52B2` |
| `0x0E1611` | `$9C:9611` | PAC_IN_TIME | 1815 | 7596 |  | `0x0E52B5` |
| `0x0E1D28` | `$9C:9D28` | PAC_IN_TIME | 1774 | 8882 |  | `0x0E52B8` |
| `0x0E2416` | `$9C:A416` | PAC_IN_TIME | 1772 | 8196 |  |  |
| `0x0E2B02` | `$9C:AB02` | PAC_IN_TIME | 1743 | 9218 |  | `0x0E52C1` |
| `0x0E31D1` | `$9C:B1D1` | PAC_IN_TIME | 1692 | 8196 |  | `0x0E52C4` |
| `0x0E386D` | `$9C:B86D` | PAC_IN_TIME | 1663 | 2944 | 4bpp | `0x0E52C7` |
| `0x0E4B50` | `$9C:CB50` | PAC_IN_TIME | 1529 | 7554 |  | `0x0E52D3` |
| `0x0E573A` | `$9C:D73A` | PAC_IN_TIME | 1491 | 3968 | 4bpp |  |
| `0x0E6232` | `$9C:E232` | PAC_IN_TIME | 1271 | 3520 | 4bpp | `0x0E52DF` |
| `0x0E6729` | `$9C:E729` | PAC_IN_TIME | 1266 | 3520 | 4bpp | `0x0E52E2` |
| `0x0E6C1D` | `$9C:EC1D` | PAC_IN_TIME | 1266 | 3520 | 4bpp | `0x0E52E5` |
| `0x0E710F` | `$9C:F10F` | PAC_IN_TIME | 1229 | 3488 |  |  |
| `0x0E75DC` | `$9C:F5DC` | PAC_IN_TIME | 1218 | 3488 |  |  |
| `0x0E7AA0` | `$9C:FAA0` | PAC_IN_TIME | 1203 | 3456 |  |  |
| `0x0E8000` | `$9D:8000` | PAC_IN_TIME | 1170 | 3712 | 4bpp | `0x0E52FA` |
| `0x0E8C92` | `$9D:8C92` | PAC_IN_TIME | 1017 | 4032 | 4bpp | `0x0E5303` |
| `0x0E9473` | `$9D:9473` | PAC_IN_TIME | 986 | 4096 |  | `0x0E5309` |
| `0x0E984D` | `$9D:984D` | PAC_IN_TIME | 973 | 4032 | 4bpp | `0x0E530C` |
| `0x0E9C1A` | `$9D:9C1A` | PAC_IN_TIME | 964 | 3936 | 4bpp | `0x0E530F` |
| `0x0E9FDE` | `$9D:9FDE` | PAC_IN_TIME | 959 | 2048 | 4bpp | `0x0E5312` |
| `0x0EA39F` | `$9D:A39F` | PAC_IN_TIME | 958 | 3936 | 4bpp | `0x0E5315` |
| `0x0EAB18` | `$9D:AB18` | PAC_IN_TIME | 947 | 4064 | 4bpp | `0x0E531B` |
| `0x0EAECB` | `$9D:AECB` | PAC_IN_TIME | 947 | 4064 | 4bpp | `0x0E531E` |
| `0x0EB27E` | `$9D:B27E` | PAC_IN_TIME | 945 | 4064 |  | `0x0E5321` |
| `0x0EB62F` | `$9D:B62F` | PAC_IN_TIME | 938 | 2048 |  | `0x0E5324` |
| `0x0EB9D9` | `$9D:B9D9` | PAC_IN_TIME | 917 | 4064 |  |  |
| `0x0EC0E1` | `$9D:C0E1` | PAC_IN_TIME | 870 | 1856 |  |  |
| `0x0EC447` | `$9D:C447` | PAC_IN_TIME | 851 | 2048 | 4bpp |  |
| `0x0ECACE` | `$9D:CACE` | PAC_IN_TIME | 808 | 2560 | 4bpp |  |
| `0x0ED118` | `$9D:D118` | PAC_IN_TIME | 801 | 4096 |  |  |
| `0x0ED439` | `$9D:D439` | PAC_IN_TIME | 793 | 2048 |  |  |
| `0x0EE34E` | `$9D:E34E` | PAC_IN_TIME | 751 | 2048 |  | `0x0E5357` |
| `0x0EE63D` | `$9D:E63D` | PAC_IN_TIME | 723 | 4064 |  | `0x0E535A` |
| `0x0EE910` | `$9D:E910` | PAC_IN_TIME | 701 | 2052 |  | `0x0E535D` |
| `0x0EEE85` | `$9D:EE85` | PAC_IN_TIME | 656 | 3424 |  | `0x0E5363` |
| `0x0EF39E` | `$9D:F39E` | PAC_IN_TIME | 646 | 1096 |  | `0x0E5369` |
| `0x0EF624` | `$9D:F624` | PAC_IN_TIME | 634 | 2018 |  | `0x0E536C` |
| `0x0EFB0C` | `$9D:FB0C` | PAC_IN_TIME | 620 | 3008 | 4bpp | `0x0E5372` |
| `0x0EFD78` | `$9D:FD78` | PAC_IN_TIME | 608 | 3008 | 4bpp |  |
| `0x0F0000` | `$9E:8000` | PAC_IN_TIME | 602 | 917 |  | `0x0E5378` |
| `0x0F025A` | `$9E:825A` | PAC_IN_TIME | 599 | 3008 | 4bpp | `0x0E537B` |
| `0x0F04B1` | `$9E:84B1` | PAC_IN_TIME | 580 | 988 |  | `0x0E537E` |
| `0x0F0924` | `$9E:8924` | PAC_IN_TIME | 546 | 1472 | 4bpp | `0x0E5384` |
| `0x0F0B46` | `$9E:8B46` | PAC_IN_TIME | 523 | 3040 | 4bpp | `0x0E5387` |
| `0x0F0D51` | `$9E:8D51` | PAC_IN_TIME | 517 | 3676 | 4bpp | `0x0E538A` |
| `0x0F0F56` | `$9E:8F56` | PAC_IN_TIME | 504 | 8278 |  | `0x0E538D` |
| `0x0F114E` | `$9E:914E` | PAC_IN_TIME | 501 | 832 |  | `0x0E5390` |
| `0x0F1535` | `$9E:9535` | PAC_IN_TIME | 492 | 3424 |  | `0x0E5396` |
| `0x0F1721` | `$9E:9721` | PAC_IN_TIME | 491 | 1474 |  | `0x0E5399` |
| `0x0F190C` | `$9E:990C` | PAC_IN_TIME | 490 | 3424 |  | `0x0E539C` |
| `0x0F1AF6` | `$9E:9AF6` | PAC_IN_TIME | 488 | 8278 |  | `0x0E539F` |
| `0x0F1CDE` | `$9E:9CDE` | PAC_IN_TIME | 469 | 3456 | 4bpp | `0x0E53A2` |
| `0x0F1EB5` | `$9E:9EB5` | PAC_IN_TIME | 468 | 3072 |  | `0x0E53A5` |
| `0x0F2089` | `$9E:A089` | PAC_IN_TIME | 452 | 8278 |  | `0x0E53A8` |
| `0x0F295D` | `$9E:A95D` | PAC_IN_TIME | 446 | 1792 |  | `0x0E53B7` |
| `0x0F2B1B` | `$9E:AB1B` | PAC_IN_TIME | 424 | 8278 |  | `0x0E53BA` |
| `0x0F2CC3` | `$9E:ACC3` | PAC_IN_TIME | 423 | 1250 |  | `0x0E53BD` |
| `0x0F2E6A` | `$9E:AE6A` | PAC_IN_TIME | 421 | 452 |  | `0x0E53C0` |
| `0x0F3011` | `$9E:B011` | PAC_IN_TIME | 419 | 1442 |  | `0x0E53C3` |
| `0x0F31B4` | `$9E:B1B4` | PAC_IN_TIME | 415 | 1410 |  | `0x0E53C6` |
| `0x0F3353` | `$9E:B353` | PAC_IN_TIME | 414 | 1378 |  | `0x0E53C9` |
| `0x0F34F1` | `$9E:B4F1` | PAC_IN_TIME | 408 | 1346 |  | `0x0E53CC` |
| `0x0F3689` | `$9E:B689` | PAC_IN_TIME | 407 | 452 |  | `0x0E53CF` |
| `0x0F3820` | `$9E:B820` | PAC_IN_TIME | 406 | 994 |  | `0x0E53D2` |
| `0x0F39B6` | `$9E:B9B6` | PAC_IN_TIME | 406 | 1664 | 4bpp | `0x0E53D5` |
| `0x0F3B4C` | `$9E:BB4C` | PAC_IN_TIME | 406 | 1664 | 4bpp | `0x0E53D8` |
| `0x0F3E78` | `$9E:BE78` | PAC_IN_TIME | 397 | 1442 |  | `0x0E53DE` |
| `0x0F4005` | `$9E:C005` | PAC_IN_TIME | 397 | 452 |  | `0x0E53E1` |
| `0x0F4192` | `$9E:C192` | PAC_IN_TIME | 394 | 452 |  |  |
| `0x0F44A0` | `$9E:C4A0` | PAC_IN_TIME | 384 | 8278 |  | `0x0E53ED` |
| `0x0F4620` | `$9E:C620` | PAC_IN_TIME | 377 | 1792 |  | `0x0E53F0` |
| `0x0F4799` | `$9E:C799` | PAC_IN_TIME | 375 | 8278 |  | `0x0E53F3` |
| `0x0F4910` | `$9E:C910` | PAC_IN_TIME | 366 | 1218 |  | `0x0E53F6` |
| `0x0F4A7E` | `$9E:CA7E` | PAC_IN_TIME | 359 | 1282 |  | `0x0E53F9` |
| `0x0F4BE5` | `$9E:CBE5` | PAC_IN_TIME | 357 | 452 |  | `0x0E53FC` |
| `0x0F4D4C` | `$9E:CD4C` | PAC_IN_TIME | 352 | 8566 |  | `0x0E53FF` |
| `0x0F4EAC` | `$9E:CEAC` | PAC_IN_TIME | 352 | 896 |  | `0x0E5402` |
| `0x0F500C` | `$9E:D00C` | PAC_IN_TIME | 345 | 8566 |  | `0x0E5405` |
| `0x0F5165` | `$9E:D165` | PAC_IN_TIME | 343 | 8278 |  | `0x0E5408` |
| `0x0F5413` | `$9E:D413` | PAC_IN_TIME | 333 | 8278 |  | `0x0E5411` |
| `0x0F5560` | `$9E:D560` | PAC_IN_TIME | 332 | 1536 |  | `0x0E5414` |
| `0x0F56AC` | `$9E:D6AC` | PAC_IN_TIME | 323 | 8278 |  | `0x0E5417` |
| `0x0F57EF` | `$9E:D7EF` | PAC_IN_TIME | 321 | 8278 |  | `0x0E541A` |
| `0x0F5930` | `$9E:D930` | PAC_IN_TIME | 316 | 9286 |  | `0x0E541D` |
| `0x0F5A6C` | `$9E:DA6C` | PAC_IN_TIME | 315 | 1250 |  | `0x0E5420` |
| `0x0F5CDA` | `$9E:DCDA` | PAC_IN_TIME | 304 | 8278 |  | `0x0E5426` |
| `0x0F5E0A` | `$9E:DE0A` | PAC_IN_TIME | 298 | 8278 |  | `0x0E5429` |
| `0x0F605E` | `$9E:E05E` | PAC_IN_TIME | 297 | 2052 |  | `0x0E542F` |
| `0x0F6187` | `$9E:E187` | PAC_IN_TIME | 293 | 8278 |  | `0x0E5432` |
| `0x0F62AC` | `$9E:E2AC` | PAC_IN_TIME | 289 | 8710 |  |  |
| `0x0F63CD` | `$9E:E3CD` | PAC_IN_TIME | 282 | 1154 | 4bpp | `0x0E543B` |
| `0x0F64E7` | `$9E:E4E7` | PAC_IN_TIME | 280 | 1154 | 4bpp | `0x0E543E` |
| `0x0F65FF` | `$9E:E5FF` | PAC_IN_TIME | 279 | 1154 | 4bpp | `0x0E5441` |
| `0x0F6716` | `$9E:E716` | PAC_IN_TIME | 275 | 8854 |  | `0x0E5444` |
| `0x0F6829` | `$9E:E829` | PAC_IN_TIME | 272 | 8710 |  | `0x0E5447` |
| `0x0F6939` | `$9E:E939` | PAC_IN_TIME | 270 | 1634 |  | `0x0E544A` |
| `0x0F6A47` | `$9E:EA47` | PAC_IN_TIME | 265 | 8566 |  | `0x0E544D` |
| `0x0F6B50` | `$9E:EB50` | PAC_IN_TIME | 265 | 8422 | 4bpp | `0x0E5450` |
| `0x0F6C59` | `$9E:EC59` | PAC_IN_TIME | 264 | 4096 |  |  |
| `0x0F6D61` | `$9E:ED61` | PAC_IN_TIME | 261 | 1602 |  | `0x0E5459` |
| `0x0F6E66` | `$9E:EE66` | PAC_IN_TIME | 260 | 8422 |  | `0x0E545C` |
| `0x0F6F6A` | `$9E:EF6A` | PAC_IN_TIME | 259 | 8998 |  | `0x0E545F` |
| `0x0F736F` | `$9E:F36F` | PAC_IN_TIME | 255 | 512 |  | `0x0E546B` |
| `0x0F746E` | `$9E:F46E` | PAC_IN_TIME | 254 | 452 |  | `0x0E546E` |
| `0x0F756C` | `$9E:F56C` | PAC_IN_TIME | 250 | 2052 |  | `0x0E5471` |
| `0x0F7666` | `$9E:F666` | PAC_IN_TIME | 248 | 8422 |  | `0x0E5474` |
| `0x0F775E` | `$9E:F75E` | PAC_IN_TIME | 245 | 8278 |  | `0x0E5477` |
| `0x0F7853` | `$9E:F853` | PAC_IN_TIME | 239 | 1634 |  | `0x0E547A` |
| `0x0F7944` | `$9E:F944` | PAC_IN_TIME | 239 | 1634 |  | `0x0E547D` |
| `0x0F7A33` | `$9E:FA33` | PAC_IN_TIME | 239 | 8278 |  | `0x0E5480` |
| `0x0F7B22` | `$9E:FB22` | PAC_IN_TIME | 237 | 8566 |  | `0x0E5483` |
| `0x0F7C0F` | `$9E:FC0F` | PAC_IN_TIME | 231 | 8566 |  | `0x0E5486` |
| `0x0F7CF6` | `$9E:FCF6` | PAC_IN_TIME | 229 | 8422 |  | `0x0E5489` |
| `0x0F7DDB` | `$9E:FDDB` | PAC_IN_TIME | 228 | 8710 |  | `0x0E548C` |
| `0x0F7EBF` | `$9E:FEBF` | PAC_IN_TIME | 226 | 482 |  |  |
| `0x0F8000` | `$9F:8000` | PAC_IN_TIME | 221 | 1218 |  | `0x0E5492` |
| `0x0F80DD` | `$9F:80DD` | PAC_IN_TIME | 218 | 8278 |  | `0x0E5495` |
| `0x0F8290` | `$9F:8290` | PAC_IN_TIME | 215 | 8278 |  | `0x0E549B` |
| `0x0F8367` | `$9F:8367` | PAC_IN_TIME | 214 | 8278 |  | `0x0E549E` |
| `0x0F843D` | `$9F:843D` | PAC_IN_TIME | 213 | 8278 |  | `0x0E54A1` |
| `0x0F8512` | `$9F:8512` | PAC_IN_TIME | 210 | 8278 |  | `0x0E54A4` |
| `0x0F85E4` | `$9F:85E4` | PAC_IN_TIME | 209 | 8566 |  | `0x0E54A7` |
| `0x0F86B5` | `$9F:86B5` | PAC_IN_TIME | 208 | 1536 |  | `0x0E54AA` |
| `0x0F8785` | `$9F:8785` | PAC_IN_TIME | 206 | 452 |  | `0x0E54AD` |
| `0x0F8853` | `$9F:8853` | PAC_IN_TIME | 200 | 8278 |  | `0x0E54B0` |
| `0x0F891D` | `$9F:891D` | PAC_IN_TIME | 201 | 8278 |  | `0x0E54B3` |
| `0x0F89E6` | `$9F:89E6` | PAC_IN_TIME | 201 | 256 |  | `0x0E54B6` |
| `0x0F8AAF` | `$9F:8AAF` | PAC_IN_TIME | 200 | 644 | 4bpp |  |
| `0x0F9F2B` | `$9F:9F2B` | PAC_IN_TIME | 193 | 8422 |  | `0x0E550D` |
| `0x0F9FEC` | `$9F:9FEC` | PAC_IN_TIME | 179 | 8278 |  | `0x0E5510` |
| `0x0FA09F` | `$9F:A09F` | PAC_IN_TIME | 174 | 8278 |  |  |
| `0x0FA14D` | `$9F:A14D` | PAC_IN_TIME | 170 | 1984 | 4bpp | `0x0E5519` |
| `0x0FA1F7` | `$9F:A1F7` | PAC_IN_TIME | 167 | 8278 |  | `0x0E551C` |
| `0x0FA2A0` | `$9F:A2A0` | PAC_IN_TIME | 167 | 8278 |  |  |
| `0x0FA347` | `$9F:A347` | PAC_IN_TIME | 162 | 802 |  | `0x0E5525` |
| `0x0FA52D` | `$9F:A52D` | PAC_IN_TIME | 161 | 8278 |  | `0x0E552E` |
| `0x0FA5CE` | `$9F:A5CE` | PAC_IN_TIME | 159 | 8278 |  | `0x0E5531` |
| `0x0FA7A9` | `$9F:A7A9` | PAC_IN_TIME | 156 | 8278 |  | `0x0E553A` |
| `0x0FA8E1` | `$9F:A8E1` | PAC_IN_TIME | 149 | 384 |  | `0x0E5540` |
| `0x0FAB10` | `$9F:AB10` | PAC_IN_TIME | 109 | 290 |  |  |
| `0x0FB2BD` | `$9F:B2BD` | PAC_IN_TIME | 89 | 1014 | 4bpp |  |
| `0x0FBFE0` | `$9F:BFE0` | PAC_IN_TIME | 25 | 194 |  |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
095B1B   828  2944   095E57  1035  3680   09693D  2115  7520   097180   477  1696
09735D   342  1216   0974B3   720  2560   097783   945  3360   0A4E47  2277  8096
0A8001  3735 13280   0AFC9C   855  3040   0B689B  3213 11424   0BB18B  3150 11200
0CCC50  2691  9568   0CD6D4  2610  9280   0CE107  2610  9280   0D1390  2475  8800
0D79BE  1593  5664   0E3EEF  1620  5760   0E5D19  1305  4640   0EA75E   954  3392
0EE048   774  2752   0F06F6   558  1984   0F133D   504  1792   0F3CDA   414  1472
0F431D   387  1376   0F52BD   342  1216
```
