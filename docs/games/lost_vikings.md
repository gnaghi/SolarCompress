# Lost Vikings, The (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `66989491` |
| SHA-1 | `2bd4c2af6e5d7252d16342fd1a64454dca3ce557` |
| Mapping | LoROM |
| Listed in "Blocks" below | 343 blocks, 503527 bytes (48 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_PITFALL` | 247 | `$80:BE2C` (to RAM), `$80:BCE9` (to video memory) | 343 | 503527 | 947408 | levels, tiles, tilemaps |
| `SC_SNES_BRR` | 114 | sound chip | 56 | 86211 | 306528 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Table `$8B:8000` (`0x058000`) gives the address of each chunk; chunks are designated by their number.
- Some chunks are not compressed and are not listed.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | Tiles? |
|---|---|---|---:|---:|---|
| `0x0585A4` | `$8B:85A4` | PITFALL | 356 | 448 |  |
| `0x058708` | `$8B:8708` | PITFALL | 822 | 1280 |  |
| `0x058A3E` | `$8B:8A3E` | PITFALL | 36 | 32 |  |
| `0x058A62` | `$8B:8A62` | PITFALL | 1751 | 4704 | 4bpp |
| `0x05ABF9` | `$8B:ABF9` | PITFALL | 22 | 32 |  |
| `0x05AC0F` | `$8B:AC0F` | PITFALL | 37 | 32 |  |
| `0x05AC34` | `$8B:AC34` | PITFALL | 28 | 32 |  |
| `0x05AC50` | `$8B:AC50` | PITFALL | 470 | 1024 | 4bpp |
| `0x05AE26` | `$8B:AE26` | PITFALL | 401 | 512 |  |
| `0x05AFB7` | `$8B:AFB7` | PITFALL | 234 | 256 |  |
| `0x05B0A1` | `$8B:B0A1` | PITFALL | 230 | 256 |  |
| `0x05B187` | `$8B:B187` | PITFALL | 18541 | 31968 | 4bpp |
| `0x05F9F4` | `$8B:F9F4` | PITFALL | 4736 | 5144 |  |
| `0x060C74` | `$8C:8C74` | PITFALL | 22458 | 31968 | 4bpp |
| `0x06642E` | `$8C:E42E` | PITFALL | 3877 | 3976 |  |
| `0x067353` | `$8C:F353` | PITFALL | 444 | 570 |  |
| `0x06750F` | `$8C:F50F` | PITFALL | 1338 | 2806 |  |
| `0x067A49` | `$8C:FA49` | PITFALL | 495 | 631 |  |
| `0x067C38` | `$8C:FC38` | PITFALL | 2535 | 6144 |  |
| `0x06861F` | `$8D:861F` | PITFALL | 403 | 520 |  |
| `0x0687B2` | `$8D:87B2` | PITFALL | 1666 | 5120 |  |
| `0x068E34` | `$8D:8E34` | PITFALL | 436 | 553 |  |
| `0x068FE8` | `$8D:8FE8` | PITFALL | 1935 | 4096 |  |
| `0x069777` | `$8D:9777` | PITFALL | 529 | 679 |  |
| `0x069988` | `$8D:9988` | PITFALL | 2571 | 6144 |  |
| `0x06A393` | `$8D:A393` | PITFALL | 464 | 629 |  |
| `0x06A563` | `$8D:A563` | PITFALL | 1854 | 6144 |  |
| `0x06ACA1` | `$8D:ACA1` | PITFALL | 536 | 681 |  |
| `0x06AEB9` | `$8D:AEB9` | PITFALL | 2181 | 6144 |  |
| `0x06B73E` | `$8D:B73E` | PITFALL | 362 | 512 | 4bpp |
| `0x06B8A8` | `$8D:B8A8` | PITFALL | 67 | 128 |  |
| `0x06B8EB` | `$8D:B8EB` | PITFALL | 38 | 32 |  |
| `0x06B911` | `$8D:B911` | PITFALL | 37 | 32 |  |
| `0x06B936` | `$8D:B936` | PITFALL | 205 | 256 |  |
| `0x06BA03` | `$8D:BA03` | PITFALL | 21605 | 32384 | 4bpp |
| `0x070E68` | `$8E:8E68` | PITFALL | 4615 | 5480 |  |
| `0x07206F` | `$8E:A06F` | PITFALL | 459 | 624 |  |
| `0x07223A` | `$8E:A23A` | PITFALL | 1361 | 3456 |  |
| `0x07278B` | `$8E:A78B` | PITFALL | 471 | 668 |  |
| `0x072962` | `$8E:A962` | PITFALL | 1401 | 4704 |  |
| `0x072EDB` | `$8E:AEDB` | PITFALL | 544 | 684 |  |
| `0x0730FB` | `$8E:B0FB` | PITFALL | 1715 | 6144 |  |
| `0x0737AE` | `$8E:B7AE` | PITFALL | 564 | 747 |  |
| `0x0739E2` | `$8E:B9E2` | PITFALL | 1380 | 4608 |  |
| `0x073F46` | `$8E:BF46` | PITFALL | 498 | 713 |  |
| `0x074138` | `$8E:C138` | PITFALL | 1916 | 7680 |  |
| `0x0748B4` | `$8E:C8B4` | PITFALL | 512 | 687 |  |
| `0x074AB4` | `$8E:CAB4` | PITFALL | 1963 | 6144 |  |
| `0x07525F` | `$8E:D25F` | PITFALL | 207 | 256 |  |
| `0x07532E` | `$8E:D32E` | PITFALL | 226 | 256 |  |
| `0x075410` | `$8E:D410` | PITFALL | 234 | 256 |  |
| `0x0754FA` | `$8E:D4FA` | PITFALL | 23134 | 32544 | 4bpp |
| `0x07AF58` | `$8F:AF58` | PITFALL | 4472 | 4928 |  |
| `0x07C0D0` | `$8F:C0D0` | PITFALL | 115 | 128 |  |
| `0x07C143` | `$8F:C143` | PITFALL | 538 | 718 |  |
| `0x07C35D` | `$8F:C35D` | PITFALL | 1615 | 6336 | 4bpp |
| `0x07C9AC` | `$8F:C9AC` | PITFALL | 575 | 714 |  |
| `0x07CBEB` | `$8F:CBEB` | PITFALL | 1412 | 4212 |  |
| `0x07D16F` | `$8F:D16F` | PITFALL | 626 | 834 |  |
| `0x07D3E1` | `$8F:D3E1` | PITFALL | 2592 | 6336 |  |
| `0x07DE01` | `$8F:DE01` | PITFALL | 683 | 1072 |  |
| `0x07E0AC` | `$8F:E0AC` | PITFALL | 1959 | 6720 |  |
| `0x07E853` | `$8F:E853` | PITFALL | 676 | 910 |  |
| `0x07EAF7` | `$8F:EAF7` | PITFALL | 1177 | 5376 |  |
| `0x07EF90` | `$8F:EF90` | PITFALL | 677 | 1019 |  |
| `0x07F235` | `$8F:F235` | PITFALL | 1363 | 7200 |  |
| `0x07F788` | `$8F:F788` | PITFALL | 703 | 931 |  |
| `0x07FA47` | `$8F:FA47` | PITFALL | 1446 | 5688 |  |
| `0x07FFED` | `$8F:FFED` | PITFALL | 678 | 865 |  |
| `0x080293` | `$90:8293` | PITFALL | 1111 | 4410 |  |
| `0x0806EA` | `$90:86EA` | PITFALL | 225 | 256 |  |
| `0x0807CB` | `$90:87CB` | PITFALL | 219 | 256 |  |
| `0x0808A6` | `$90:88A6` | PITFALL | 22256 | 32000 | 4bpp |
| `0x085F96` | `$90:DF96` | PITFALL | 4692 | 6392 |  |
| `0x0871EA` | `$90:F1EA` | PITFALL | 498 | 512 |  |
| `0x0873DC` | `$90:F3DC` | PITFALL | 8486 | 15488 | 4bpp |
| `0x089502` | `$91:9502` | PITFALL | 2083 | 2520 |  |
| `0x089D25` | `$91:9D25` | PITFALL | 306 | 512 |  |
| `0x089E57` | `$91:9E57` | PITFALL | 622 | 897 |  |
| `0x08A0C5` | `$91:A0C5` | PITFALL | 1591 | 6256 |  |
| `0x08A6FC` | `$91:A6FC` | PITFALL | 699 | 941 |  |
| `0x08A9B7` | `$91:A9B7` | PITFALL | 3003 | 10270 |  |
| `0x08B572` | `$91:B572` | PITFALL | 682 | 1017 |  |
| `0x08B81C` | `$91:B81C` | PITFALL | 2277 | 7400 |  |
| `0x08C101` | `$91:C101` | PITFALL | 811 | 1389 |  |
| `0x08C42C` | `$91:C42C` | PITFALL | 2681 | 12320 |  |
| `0x08CEA5` | `$91:CEA5` | PITFALL | 698 | 930 |  |
| `0x08D15F` | `$91:D15F` | PITFALL | 2935 | 7900 |  |
| `0x08DCD6` | `$91:DCD6` | PITFALL | 774 | 1129 |  |
| `0x08DFDC` | `$91:DFDC` | PITFALL | 3218 | 10240 |  |
| `0x08EC6E` | `$91:EC6E` | PITFALL | 720 | 1002 |  |
| `0x08EF3E` | `$91:EF3E` | PITFALL | 2303 | 10384 |  |
| `0x08F83D` | `$91:F83D` | PITFALL | 841 | 1279 |  |
| `0x08FB86` | `$91:FB86` | PITFALL | 2240 | 10384 |  |
| `0x090446` | `$92:8446` | PITFALL | 200 | 256 |  |
| `0x09050E` | `$92:850E` | PITFALL | 30 | 32 |  |
| `0x09052C` | `$92:852C` | PITFALL | 242 | 256 |  |
| `0x09061E` | `$92:861E` | PITFALL | 16574 | 28896 | 4bpp |
| `0x0946DC` | `$92:C6DC` | PITFALL | 5272 | 7600 |  |
| `0x095B74` | `$92:DB74` | PITFALL | 2014 | 2480 |  |
| `0x096352` | `$92:E352` | PITFALL | 357 | 400 |  |
| `0x0964B7` | `$92:E4B7` | PITFALL | 1026 | 1800 |  |
| `0x0968B9` | `$92:E8B9` | PITFALL | 642 | 893 |  |
| `0x096B3B` | `$92:EB3B` | PITFALL | 2901 | 6528 |  |
| `0x097690` | `$92:F690` | PITFALL | 543 | 703 |  |
| `0x0978AF` | `$92:F8AF` | PITFALL | 2331 | 5100 |  |
| `0x0981CA` | `$93:81CA` | PITFALL | 549 | 700 |  |
| `0x0983EF` | `$93:83EF` | PITFALL | 2665 | 6400 |  |
| `0x098E58` | `$93:8E58` | PITFALL | 903 | 1327 |  |
| `0x0991DF` | `$93:91DF` | PITFALL | 3155 | 8000 |  |
| `0x099E32` | `$93:9E32` | PITFALL | 925 | 1431 |  |
| `0x09A1CF` | `$93:A1CF` | PITFALL | 3033 | 7854 |  |
| `0x09ADA8` | `$93:ADA8` | PITFALL | 915 | 1431 |  |
| `0x09B13B` | `$93:B13B` | PITFALL | 3653 | 10640 |  |
| `0x09BF80` | `$93:BF80` | PITFALL | 848 | 1230 |  |
| `0x09C2D0` | `$93:C2D0` | PITFALL | 4177 | 11536 |  |
| `0x09D321` | `$93:D321` | PITFALL | 230 | 256 |  |
| `0x09D407` | `$93:D407` | PITFALL | 12403 | 17248 | 4bpp |
| `0x0A047A` | `$94:847A` | PITFALL | 2716 | 3040 | 4bpp |
| `0x0A0F16` | `$94:8F16` | PITFALL | 285 | 328 |  |
| `0x0A1033` | `$94:9033` | PITFALL | 405 | 540 |  |
| `0x0A11C8` | `$94:91C8` | PITFALL | 264 | 540 | 4bpp |
| `0x0A12D0` | `$94:92D0` | PITFALL | 38 | 32 |  |
| `0x0A7CF6` | `$94:FCF6` | PITFALL | 114 | 256 |  |
| `0x0A7D68` | `$94:FD68` | PITFALL | 170 | 256 |  |
| `0x0C9812` | `$99:9812` | PITFALL | 38 | 32 |  |
| `0x0C9838` | `$99:9838` | PITFALL | 141 | 128 |  |
| `0x0C98C5` | `$99:98C5` | PITFALL | 209 | 512 | 4bpp |
| `0x0C9996` | `$99:9996` | PITFALL | 328 | 384 |  |
| `0x0C9ADE` | `$99:9ADE` | PITFALL | 547 | 1024 | 4bpp |
| `0x0C9D01` | `$99:9D01` | PITFALL | 198 | 512 | 4bpp |
| `0x0C9DC7` | `$99:9DC7` | PITFALL | 1157 | 2048 | 4bpp |
| `0x0CA24C` | `$99:A24C` | PITFALL | 1024 | 2048 | 4bpp |
| `0x0CA64C` | `$99:A64C` | PITFALL | 145 | 128 |  |
| `0x0CA6DD` | `$99:A6DD` | PITFALL | 36 | 32 |  |
| `0x0CA701` | `$99:A701` | PITFALL | 1328 | 3072 | 4bpp |
| `0x0CAC31` | `$99:AC31` | PITFALL | 2858 | 6144 | 4bpp |
| `0x0CB75B` | `$99:B75B` | PITFALL | 38 | 32 |  |
| `0x0CB781` | `$99:B781` | PITFALL | 683 | 2048 | 4bpp |
| `0x0CBA2C` | `$99:BA2C` | PITFALL | 973 | 1536 | 4bpp |
| `0x0CBDF9` | `$99:BDF9` | PITFALL | 224 | 512 | 4bpp |
| `0x0CBED9` | `$99:BED9` | PITFALL | 351 | 1024 | 4bpp |
| `0x0CC038` | `$99:C038` | PITFALL | 29 | 32 |  |
| `0x0CC055` | `$99:C055` | PITFALL | 29 | 32 |  |
| `0x0CC072` | `$99:C072` | PITFALL | 3354 | 5632 | 4bpp |
| `0x0CCD8C` | `$99:CD8C` | PITFALL | 38 | 32 |  |
| `0x0CCDB2` | `$99:CDB2` | PITFALL | 4885 | 8704 | 4bpp |
| `0x0CE0C7` | `$99:E0C7` | PITFALL | 28 | 32 |  |
| `0x0CE0E3` | `$99:E0E3` | PITFALL | 2270 | 5120 | 4bpp |
| `0x0CE9C1` | `$99:E9C1` | PITFALL | 199 | 320 |  |
| `0x0CEA88` | `$99:EA88` | PITFALL | 38 | 32 |  |
| `0x0CEAAE` | `$99:EAAE` | PITFALL | 3399 | 6144 | 4bpp |
| `0x0CF7F5` | `$99:F7F5` | PITFALL | 38 | 32 |  |
| `0x0CF81B` | `$99:F81B` | PITFALL | 2085 | 5120 | 4bpp |
| `0x0D0040` | `$9A:8040` | PITFALL | 29 | 32 |  |
| `0x0D005D` | `$9A:805D` | PITFALL | 2665 | 6144 | 4bpp |
| `0x0D0AC6` | `$9A:8AC6` | PITFALL | 37 | 32 |  |
| `0x0D0AEB` | `$9A:8AEB` | PITFALL | 2742 | 6656 | 4bpp |
| `0x0D15A1` | `$9A:95A1` | PITFALL | 88 | 128 |  |
| `0x0D15F9` | `$9A:95F9` | PITFALL | 38 | 32 |  |
| `0x0D161F` | `$9A:961F` | PITFALL | 3161 | 6144 | 4bpp |
| `0x0D2278` | `$9A:A278` | PITFALL | 38 | 32 |  |
| `0x0D229E` | `$9A:A29E` | PITFALL | 1243 | 2560 | 4bpp |
| `0x0D2779` | `$9A:A779` | PITFALL | 37 | 32 |  |
| `0x0D279E` | `$9A:A79E` | PITFALL | 660 | 1024 | 4bpp |
| `0x0D2A32` | `$9A:AA32` | PITFALL | 37 | 32 |  |
| `0x0D2A57` | `$9A:AA57` | PITFALL | 2099 | 5120 | 4bpp |
| `0x0D328A` | `$9A:B28A` | PITFALL | 79 | 128 |  |
| `0x0D32D9` | `$9A:B2D9` | PITFALL | 624 | 1024 | 4bpp |
| `0x0D3549` | `$9A:B549` | PITFALL | 38 | 32 |  |
| `0x0D356F` | `$9A:B56F` | PITFALL | 892 | 2048 | 4bpp |
| `0x0D38EB` | `$9A:B8EB` | PITFALL | 67 | 64 |  |
| `0x0D392E` | `$9A:B92E` | PITFALL | 2607 | 6144 | 4bpp |
| `0x0D435D` | `$9A:C35D` | PITFALL | 295 | 384 |  |
| `0x0D4484` | `$9A:C484` | PITFALL | 645 | 1920 | 4bpp |
| `0x0D4709` | `$9A:C709` | PITFALL | 98 | 96 |  |
| `0x0D476B` | `$9A:C76B` | PITFALL | 221 | 384 |  |
| `0x0D4848` | `$9A:C848` | PITFALL | 533 | 1536 | 4bpp |
| `0x0D4A5D` | `$9A:CA5D` | PITFALL | 38 | 32 |  |
| `0x0D4A83` | `$9A:CA83` | PITFALL | 36 | 32 |  |
| `0x0D4AA7` | `$9A:CAA7` | PITFALL | 258 | 2048 | 4bpp |
| `0x0D4BA9` | `$9A:CBA9` | PITFALL | 65 | 512 |  |
| `0x0D4BEA` | `$9A:CBEA` | PITFALL | 1044 | 2048 |  |
| `0x0D4FFE` | `$9A:CFFE` | PITFALL | 297 | 1024 | 4bpp |
| `0x0D5127` | `$9A:D127` | PITFALL | 652 | 768 | 4bpp |
| `0x0D53B3` | `$9A:D3B3` | PITFALL | 533 | 512 | 4bpp |
| `0x0D55C8` | `$9A:D5C8` | PITFALL | 215 | 320 |  |
| `0x0D569F` | `$9A:D69F` | PITFALL | 421 | 512 | 4bpp |
| `0x0D5844` | `$9A:D844` | PITFALL | 2888 | 3584 | 4bpp |
| `0x0D638C` | `$9A:E38C` | PITFALL | 224 | 256 |  |
| `0x0D646C` | `$9A:E46C` | PITFALL | 217 | 256 |  |
| `0x0D6545` | `$9A:E545` | PITFALL | 292 | 384 |  |
| `0x0D6669` | `$9A:E669` | PITFALL | 1499 | 2048 | 4bpp |
| `0x0D6C44` | `$9A:EC44` | PITFALL | 124 | 128 |  |
| `0x0D6CC0` | `$9A:ECC0` | PITFALL | 460 | 512 | 4bpp |
| `0x0D6E8C` | `$9A:EE8C` | PITFALL | 133 | 128 |  |
| `0x0D6F11` | `$9A:EF11` | PITFALL | 50 | 256 |  |
| `0x0D6F43` | `$9A:EF43` | PITFALL | 737 | 1024 | 4bpp |
| `0x0D7224` | `$9A:F224` | PITFALL | 279 | 384 |  |
| `0x0D733B` | `$9A:F33B` | PITFALL | 39 | 96 |  |
| `0x0D7362` | `$9A:F362` | PITFALL | 1494 | 1536 | 4bpp |
| `0x0D7938` | `$9A:F938` | PITFALL | 260 | 256 |  |
| `0x0D7A3C` | `$9A:FA3C` | PITFALL | 524 | 512 | 4bpp |
| `0x0D7C48` | `$9A:FC48` | PITFALL | 376 | 512 | 4bpp |
| `0x0D7DC0` | `$9A:FDC0` | PITFALL | 262 | 640 | 4bpp |
| `0x0D7EC6` | `$9A:FEC6` | PITFALL | 37 | 32 |  |
| `0x0D7EEB` | `$9A:FEEB` | PITFALL | 407 | 512 | 4bpp |
| `0x0D8082` | `$9B:8082` | PITFALL | 80 | 128 |  |
| `0x0D80D2` | `$9B:80D2` | PITFALL | 483 | 512 | 4bpp |
| `0x0D82B5` | `$9B:82B5` | PITFALL | 210 | 256 |  |
| `0x0D8387` | `$9B:8387` | PITFALL | 168 | 512 | 4bpp |
| `0x0D842F` | `$9B:842F` | PITFALL | 247 | 384 |  |
| `0x0D8526` | `$9B:8526` | PITFALL | 38 | 32 |  |
| `0x0D854C` | `$9B:854C` | PITFALL | 1249 | 2048 | 4bpp |
| `0x0D8A2D` | `$9B:8A2D` | PITFALL | 145 | 192 |  |
| `0x0D8ABE` | `$9B:8ABE` | PITFALL | 38 | 32 |  |
| `0x0D8AE4` | `$9B:8AE4` | PITFALL | 38 | 32 |  |
| `0x0D8B0A` | `$9B:8B0A` | PITFALL | 1761 | 2560 | 4bpp |
| `0x0D91EB` | `$9B:91EB` | PITFALL | 38 | 32 |  |
| `0x0D9211` | `$9B:9211` | PITFALL | 38 | 32 |  |
| `0x0D9237` | `$9B:9237` | PITFALL | 3413 | 6656 | 4bpp |
| `0x0D9F8C` | `$9B:9F8C` | PITFALL | 863 | 1536 | 4bpp |
| `0x0DA2EB` | `$9B:A2EB` | PITFALL | 1046 | 1536 | 4bpp |
| `0x0DA701` | `$9B:A701` | PITFALL | 409 | 512 | 4bpp |
| `0x0DA89A` | `$9B:A89A` | PITFALL | 449 | 1536 | 4bpp |
| `0x0DAA5B` | `$9B:AA5B` | PITFALL | 173 | 256 |  |
| `0x0DAB08` | `$9B:AB08` | PITFALL | 640 | 1152 | 4bpp |
| `0x0DAD88` | `$9B:AD88` | PITFALL | 321 | 1024 | 4bpp |
| `0x0DAEC9` | `$9B:AEC9` | PITFALL | 532 | 1024 | 4bpp |
| `0x0DB0DD` | `$9B:B0DD` | PITFALL | 497 | 512 | 4bpp |
| `0x0DB2CE` | `$9B:B2CE` | PITFALL | 543 | 1024 | 4bpp |
| `0x0DB4ED` | `$9B:B4ED` | PITFALL | 226 | 512 | 4bpp |
| `0x0DB5CF` | `$9B:B5CF` | PITFALL | 175 | 256 |  |
| `0x0DB67E` | `$9B:B67E` | PITFALL | 215 | 256 |  |
| `0x0DB755` | `$9B:B755` | PITFALL | 93 | 96 |  |
| `0x0DB7B2` | `$9B:B7B2` | PITFALL | 361 | 384 |  |
| `0x0DB91B` | `$9B:B91B` | PITFALL | 810 | 768 | 4bpp |
| `0x0DBC45` | `$9B:BC45` | PITFALL | 392 | 512 | 4bpp |
| `0x0DBDCD` | `$9B:BDCD` | PITFALL | 324 | 384 |  |
| `0x0DBF11` | `$9B:BF11` | PITFALL | 232 | 512 | 4bpp |
| `0x0DBFF9` | `$9B:BFF9` | PITFALL | 284 | 512 | 4bpp |
| `0x0DC115` | `$9B:C115` | PITFALL | 182 | 256 |  |
| `0x0DC1CB` | `$9B:C1CB` | PITFALL | 305 | 1024 | 4bpp |
| `0x0DC2FC` | `$9B:C2FC` | PITFALL | 124 | 192 |  |
| `0x0DC378` | `$9B:C378` | PITFALL | 322 | 1024 | 4bpp |
| `0x0DC4BA` | `$9B:C4BA` | PITFALL | 111 | 192 |  |
| `0x0DC529` | `$9B:C529` | PITFALL | 1025 | 1024 | 4bpp |
| `0x0DC92A` | `$9B:C92A` | PITFALL | 699 | 1024 | 4bpp |
| `0x0DCBE5` | `$9B:CBE5` | PITFALL | 343 | 512 | 4bpp |
| `0x0DCD3C` | `$9B:CD3C` | PITFALL | 404 | 512 | 4bpp |
| `0x0DCED0` | `$9B:CED0` | PITFALL | 301 | 512 | 4bpp |
| `0x0DCFFD` | `$9B:CFFD` | PITFALL | 287 | 512 | 4bpp |
| `0x0DD11C` | `$9B:D11C` | PITFALL | 658 | 768 | 4bpp |
| `0x0DD3AE` | `$9B:D3AE` | PITFALL | 2568 | 3584 | 4bpp |
| `0x0DDDB6` | `$9B:DDB6` | PITFALL | 3114 | 4096 | 4bpp |
| `0x0DE9E0` | `$9B:E9E0` | PITFALL | 2538 | 3584 | 4bpp |
| `0x0DF3CA` | `$9B:F3CA` | PITFALL | 2819 | 3584 | 4bpp |
| `0x0DFECD` | `$9B:FECD` | PITFALL | 536 | 2048 | 4bpp |
| `0x0E00E5` | `$9C:80E5` | PITFALL | 818 | 1024 | 4bpp |
| `0x0E0417` | `$9C:8417` | PITFALL | 377 | 1024 | 4bpp |
| `0x0E0590` | `$9C:8590` | PITFALL | 38 | 32 |  |
| `0x0E05B6` | `$9C:85B6` | PITFALL | 60 | 64 |  |
| `0x0E05F2` | `$9C:85F2` | PITFALL | 250 | 256 |  |
| `0x0E06EC` | `$9C:86EC` | PITFALL | 390 | 448 |  |
| `0x0E0872` | `$9C:8872` | PITFALL | 1442 | 1824 | 4bpp |
| `0x0E0E14` | `$9C:8E14` | PITFALL | 12042 | 15616 | 4bpp |
| `0x0E3D1E` | `$9C:BD1E` | PITFALL | 275 | 1024 |  |
| `0x0E3E31` | `$9C:BE31` | PITFALL | 262 | 339 |  |
| `0x0E3F37` | `$9C:BF37` | PITFALL | 37 | 32 |  |
| `0x0E3F5C` | `$9C:BF5C` | PITFALL | 1688 | 3072 | 4bpp |
| `0x0E45F4` | `$9C:C5F4` | PITFALL | 1448 | 4096 | 4bpp |
| `0x0E4B9C` | `$9C:CB9C` | PITFALL | 1528 | 3072 | 4bpp |
| `0x0E5194` | `$9C:D194` | PITFALL | 38 | 32 |  |
| `0x0E51BA` | `$9C:D1BA` | PITFALL | 1967 | 2560 | 4bpp |
| `0x0E5969` | `$9C:D969` | PITFALL | 518 | 2560 | 4bpp |
| `0x0E5B6F` | `$9C:DB6F` | PITFALL | 892 | 2560 | 4bpp |
| `0x0E5EEB` | `$9C:DEEB` | PITFALL | 612 | 2560 | 4bpp |
| `0x0E614F` | `$9C:E14F` | PITFALL | 144 | 256 |  |
| `0x0E61DF` | `$9C:E1DF` | PITFALL | 1419 | 2048 |  |
| `0x0E676A` | `$9C:E76A` | PITFALL | 21176 | 36864 | 4bpp |
| `0x0EBA22` | `$9D:BA22` | PITFALL | 110 | 122 |  |
| `0x0EBA90` | `$9D:BA90` | PITFALL | 112 | 122 |  |
| `0x0EBB00` | `$9D:BB00` | PITFALL | 38 | 32 |  |
| `0x0EBB26` | `$9D:BB26` | PITFALL | 4932 | 8192 | 4bpp |
| `0x0ECE6A` | `$9D:CE6A` | PITFALL | 47 | 64 |  |
| `0x0ECE99` | `$9D:CE99` | PITFALL | 164 | 448 |  |
| `0x0ECF3D` | `$9D:CF3D` | PITFALL | 357 | 432 |  |
| `0x0ED0A2` | `$9D:D0A2` | PITFALL | 3697 | 4512 | 4bpp |
| `0x0EDF13` | `$9D:DF13` | PITFALL | 69 | 84 |  |
| `0x0EDF58` | `$9D:DF58` | PITFALL | 38 | 32 |  |
| `0x0EDF7E` | `$9D:DF7E` | PITFALL | 201 | 448 |  |
| `0x0EE047` | `$9D:E047` | PITFALL | 544 | 576 | 4bpp |
| `0x0EE267` | `$9D:E267` | PITFALL | 5611 | 7200 | 4bpp |
| `0x0EF852` | `$9D:F852` | PITFALL | 68 | 81 |  |
| `0x0EF896` | `$9D:F896` | PITFALL | 179 | 277 |  |
| `0x0EF949` | `$9D:F949` | PITFALL | 776 | 2560 | 4bpp |
| `0x0EFC51` | `$9D:FC51` | PITFALL | 783 | 2560 | 4bpp |
| `0x0EFF60` | `$9D:FF60` | PITFALL | 759 | 2560 | 4bpp |
| `0x0F0257` | `$9E:8257` | PITFALL | 746 | 2560 | 4bpp |
| `0x0F0541` | `$9E:8541` | PITFALL | 535 | 2560 | 4bpp |
| `0x0F0758` | `$9E:8758` | PITFALL | 1171 | 2560 | 4bpp |
| `0x0F0BEB` | `$9E:8BEB` | PITFALL | 442 | 2560 | 4bpp |
| `0x0F0DA5` | `$9E:8DA5` | PITFALL | 774 | 2560 | 4bpp |
| `0x0F10AB` | `$9E:90AB` | PITFALL | 669 | 2560 | 4bpp |
| `0x0F1348` | `$9E:9348` | PITFALL | 629 | 2560 | 4bpp |
| `0x0F15BD` | `$9E:95BD` | PITFALL | 52 | 128 |  |
| `0x0F15F1` | `$9E:95F1` | PITFALL | 483 | 512 | 4bpp |
| `0x0F17D4` | `$9E:97D4` | PITFALL | 330 | 512 | 4bpp |
| `0x0F191E` | `$9E:991E` | PITFALL | 489 | 512 | 4bpp |
| `0x0F1B07` | `$9E:9B07` | PITFALL | 326 | 512 | 4bpp |
| `0x0F1C4D` | `$9E:9C4D` | PITFALL | 163 | 228 |  |
| `0x0F1CF0` | `$9E:9CF0` | PITFALL | 235 | 376 |  |
| `0x0F1DDB` | `$9E:9DDB` | PITFALL | 399 | 684 |  |
| `0x0F1F6A` | `$9E:9F6A` | PITFALL | 258 | 384 |  |
| `0x0F206C` | `$9E:A06C` | PITFALL | 246 | 340 |  |
| `0x0F2162` | `$9E:A162` | PITFALL | 94 | 512 |  |
| `0x0F21C0` | `$9E:A1C0` | PITFALL | 8755 | 32768 | 4bpp |
| `0x0F43F3` | `$9E:C3F3` | PITFALL | 36 | 32 |  |
| `0x0F4417` | `$9E:C417` | PITFALL | 132 | 160 |  |
| `0x0F449B` | `$9E:C49B` | PITFALL | 23480 | 32160 | 4bpp |
| `0x0FA053` | `$9F:A053` | PITFALL | 4030 | 4416 |  |
| `0x0FB011` | `$9F:B011` | PITFALL | 1795 | 6912 |  |
| `0x0FB714` | `$9F:B714` | PITFALL | 294 | 512 | 4bpp |
| `0x0FB83A` | `$9F:B83A` | PITFALL | 325 | 512 | 4bpp |
| `0x0FB97F` | `$9F:B97F` | PITFALL | 275 | 256 |  |
| `0x0FBA92` | `$9F:BA92` | PITFALL | 281 | 256 |  |
| `0x0FBBAB` | `$9F:BBAB` | PITFALL | 335 | 456 |  |
| `0x0FBCFA` | `$9F:BCFA` | PITFALL | 285 | 391 |  |
| `0x0FBE17` | `$9F:BE17` | PITFALL | 126 | 153 |  |
| `0x0FBE95` | `$9F:BE95` | PITFALL | 174 | 231 |  |
| `0x0FBF43` | `$9F:BF43` | PITFALL | 86 | 128 |  |
| `0x0FBF99` | `$9F:BF99` | PITFALL | 1397 | 2048 | 4bpp |
| `0x0FC50E` | `$9F:C50E` | PITFALL | 54 | 64 |  |
| `0x0FC544` | `$9F:C544` | PITFALL | 37 | 32 |  |
| `0x0FC569` | `$9F:C569` | PITFALL | 1337 | 1536 | 4bpp |
| `0x0FCAA2` | `$9F:CAA2` | PITFALL | 38 | 32 |  |
| `0x0FCAC8` | `$9F:CAC8` | PITFALL | 624 | 1024 | 4bpp |
| `0x0FCD38` | `$9F:CD38` | PITFALL | 582 | 1024 | 4bpp |
| `0x0FCF7E` | `$9F:CF7E` | PITFALL | 283 | 428 |  |
| `0x0FD099` | `$9F:D099` | PITFALL | 12 | 12 |  |
| `0x0FD0A5` | `$9F:D0A5` | PITFALL | 242 | 384 |  |
| `0x0FD197` | `$9F:D197` | PITFALL | 25 | 32 |  |
| `0x0FD1B0` | `$9F:D1B0` | PITFALL | 411 | 384 |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
006603   396  1408   010F11   333  1184   02A9FA   999  3552   02B9C5  1188  4224
02BE6B  1386  4928   02C3D7   909  3232   02C766  8442 30016   02E862  3231 11488
02F503  1440  5120   02FAA5   954  3392   02FE61  2493  8864   03087A  2034  7232
03106E  2781  9888   031B4D  2952 10496   0326D7  2097  7456   032F0A  2898 10304
033A5E  2619  9312   035B79  1422  5056   036109   450  1600   036C9E  1269  4512
037195  4419 15712   0382DA  3546 12608   0390B6  1611  5728   039A80  1638  5824
03B025   558  1984   03B784  1836  6528   03BEB2   657  2336   03C145  5148 18304
03D563   315  1120   03E078  2898 10304   03EE32  5994 21312   04059E   630  2240
0408E7  1395  4960   040FC8   297  1056   0410F3   855  3040   04144C   612  2176
0416B2   360  1280   04181C   414  1472   041C36  1152  4096   0420B8   450  1600
04227C  1179  4192   042719   306  1088   04284D   873  3104   042BB8  1008  3584
042FAA   882  3136   04331E   711  2528   0439F4   594  2112   043C48   738  2624
043FF2  1908  6784   044768  1035  3680   0585CC   315  1120   07AF6C   324  1152
0C140E   288  1024   0C4893   297  1056   0E6258   360  1280   0EE08C   315  1120
```
