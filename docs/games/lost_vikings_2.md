# Lost Vikings 2 (USA)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `3AA01DBD` |
| SHA-1 | `7a461513fcea58e3c8c9dbaa431ab6635dbb3ffd` |
| Mapping | LoROM |
| Listed in "Blocks" below | 303 blocks, 416305 bytes (40 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_PITFALL` | 247 | `$80:B8DE` (to RAM), `$80:BA4A` (to video memory) | 303 | 416305 | 641698 | levels, tiles, tilemaps |
| `SC_SNES_BRR` | 114 | sound chip | 55 | 80955 | 287840 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Table `$8B:8000` (`0x058000`), as in the first game.
- Some chunks are not compressed and are not listed.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. 

| File offset | Address | Format | Compressed | Decompressed | Tiles? |
|---|---|---|---:|---:|---|
| `0x058554` | `$8B:8554` | PITFALL | 363 | 448 |  |
| `0x0586BF` | `$8B:86BF` | PITFALL | 731 | 1280 |  |
| `0x05899A` | `$8B:899A` | PITFALL | 36 | 32 |  |
| `0x0589BE` | `$8B:89BE` | PITFALL | 1012 | 4864 | 4bpp |
| `0x058DB2` | `$8B:8DB2` | PITFALL | 46 | 64 |  |
| `0x05BA20` | `$8B:BA20` | PITFALL | 228 | 256 |  |
| `0x05BB04` | `$8B:BB04` | PITFALL | 19813 | 30464 | 4bpp |
| `0x060869` | `$8C:8869` | PITFALL | 4429 | 5024 |  |
| `0x0619B6` | `$8C:99B6` | PITFALL | 578 | 1024 |  |
| `0x061BF8` | `$8C:9BF8` | PITFALL | 326 | 369 |  |
| `0x061D3E` | `$8C:9D3E` | PITFALL | 416 | 896 |  |
| `0x061EDE` | `$8C:9EDE` | PITFALL | 433 | 527 |  |
| `0x06208F` | `$8C:A08F` | PITFALL | 785 | 1344 |  |
| `0x0623A0` | `$8C:A3A0` | PITFALL | 567 | 751 |  |
| `0x0625D7` | `$8C:A5D7` | PITFALL | 1399 | 2688 |  |
| `0x062B4E` | `$8C:AB4E` | PITFALL | 605 | 818 |  |
| `0x062DAB` | `$8C:ADAB` | PITFALL | 1412 | 2688 |  |
| `0x06332F` | `$8C:B32F` | PITFALL | 618 | 799 |  |
| `0x063599` | `$8C:B599` | PITFALL | 1524 | 2688 |  |
| `0x063B8D` | `$8C:BB8D` | PITFALL | 665 | 870 |  |
| `0x063E26` | `$8C:BE26` | PITFALL | 1437 | 2688 |  |
| `0x0643C3` | `$8C:C3C3` | PITFALL | 697 | 914 |  |
| `0x06467C` | `$8C:C67C` | PITFALL | 1599 | 2688 |  |
| `0x064CBB` | `$8C:CCBB` | PITFALL | 260 | 256 |  |
| `0x064DBF` | `$8C:CDBF` | PITFALL | 25100 | 32000 | 4bpp |
| `0x06AFCB` | `$8D:AFCB` | PITFALL | 4106 | 4496 |  |
| `0x06BFD5` | `$8D:BFD5` | PITFALL | 272 | 256 |  |
| `0x06C0E5` | `$8D:C0E5` | PITFALL | 474 | 1024 |  |
| `0x06C2BF` | `$8D:C2BF` | PITFALL | 596 | 786 |  |
| `0x06C513` | `$8D:C513` | PITFALL | 1795 | 4200 |  |
| `0x06CC16` | `$8D:CC16` | PITFALL | 705 | 929 |  |
| `0x06CED7` | `$8D:CED7` | PITFALL | 2358 | 5376 |  |
| `0x06D80D` | `$8D:D80D` | PITFALL | 803 | 1078 |  |
| `0x06DB30` | `$8D:DB30` | PITFALL | 2257 | 5376 |  |
| `0x06E401` | `$8D:E401` | PITFALL | 812 | 1135 |  |
| `0x06E72D` | `$8D:E72D` | PITFALL | 2336 | 5376 |  |
| `0x06F04D` | `$8D:F04D` | PITFALL | 780 | 1168 |  |
| `0x06F359` | `$8D:F359` | PITFALL | 2183 | 5376 |  |
| `0x06FBE0` | `$8D:FBE0` | PITFALL | 729 | 967 |  |
| `0x06FEB9` | `$8D:FEB9` | PITFALL | 2187 | 5376 |  |
| `0x070744` | `$8E:8744` | PITFALL | 243 | 256 |  |
| `0x070837` | `$8E:8837` | PITFALL | 21908 | 32544 | 4bpp |
| `0x075DCB` | `$8E:DDCB` | PITFALL | 5531 | 6344 |  |
| `0x077366` | `$8E:F366` | PITFALL | 589 | 1024 |  |
| `0x0775B3` | `$8E:F5B3` | PITFALL | 846 | 1171 |  |
| `0x077901` | `$8E:F901` | PITFALL | 2707 | 6336 |  |
| `0x078394` | `$8F:8394` | PITFALL | 841 | 1156 |  |
| `0x0786DD` | `$8F:86DD` | PITFALL | 2571 | 7168 |  |
| `0x0790E8` | `$8F:90E8` | PITFALL | 900 | 1201 |  |
| `0x07946C` | `$8F:946C` | PITFALL | 2935 | 7168 |  |
| `0x079FE3` | `$8F:9FE3` | PITFALL | 838 | 1138 |  |
| `0x07A329` | `$8F:A329` | PITFALL | 2480 | 6336 |  |
| `0x07ACD9` | `$8F:ACD9` | PITFALL | 779 | 1058 |  |
| `0x07AFE4` | `$8F:AFE4` | PITFALL | 2685 | 7168 |  |
| `0x07BA61` | `$8F:BA61` | PITFALL | 843 | 1098 |  |
| `0x07BDAC` | `$8F:BDAC` | PITFALL | 2470 | 6336 |  |
| `0x07C752` | `$8F:C752` | PITFALL | 212 | 256 |  |
| `0x07C826` | `$8F:C826` | PITFALL | 23080 | 30912 | 4bpp |
| `0x08224E` | `$90:A24E` | PITFALL | 4234 | 4536 |  |
| `0x0832D8` | `$90:B2D8` | PITFALL | 362 | 1024 |  |
| `0x083442` | `$90:B442` | PITFALL | 932 | 1246 |  |
| `0x0837E6` | `$90:B7E6` | PITFALL | 2341 | 5376 |  |
| `0x08410B` | `$90:C10B` | PITFALL | 876 | 1230 |  |
| `0x084477` | `$90:C477` | PITFALL | 2360 | 5376 |  |
| `0x084DAF` | `$90:CDAF` | PITFALL | 934 | 1276 |  |
| `0x085155` | `$90:D155` | PITFALL | 2111 | 5376 |  |
| `0x085994` | `$90:D994` | PITFALL | 896 | 1263 |  |
| `0x085D14` | `$90:DD14` | PITFALL | 2231 | 5376 |  |
| `0x0865CB` | `$90:E5CB` | PITFALL | 835 | 1140 |  |
| `0x08690E` | `$90:E90E` | PITFALL | 1983 | 5376 |  |
| `0x0870CD` | `$90:F0CD` | PITFALL | 897 | 1290 |  |
| `0x08744E` | `$90:F44E` | PITFALL | 2145 | 5376 |  |
| `0x087CAF` | `$90:FCAF` | PITFALL | 240 | 256 |  |
| `0x087D9F` | `$90:FD9F` | PITFALL | 24604 | 32192 | 4bpp |
| `0x08DDBB` | `$91:DDBB` | PITFALL | 6142 | 7048 |  |
| `0x08F5B9` | `$91:F5B9` | PITFALL | 500 | 1024 |  |
| `0x08F7AD` | `$91:F7AD` | PITFALL | 927 | 1237 |  |
| `0x08FB4C` | `$91:FB4C` | PITFALL | 2626 | 5376 |  |
| `0x09058E` | `$92:858E` | PITFALL | 972 | 1323 |  |
| `0x09095A` | `$92:895A` | PITFALL | 2850 | 5376 |  |
| `0x09147C` | `$92:947C` | PITFALL | 937 | 1312 |  |
| `0x091825` | `$92:9825` | PITFALL | 2706 | 5376 |  |
| `0x0922B7` | `$92:A2B7` | PITFALL | 880 | 1192 |  |
| `0x092627` | `$92:A627` | PITFALL | 2597 | 5376 |  |
| `0x09304C` | `$92:B04C` | PITFALL | 864 | 1136 |  |
| `0x0933AC` | `$92:B3AC` | PITFALL | 2280 | 5376 |  |
| `0x093C94` | `$92:BC94` | PITFALL | 915 | 1189 |  |
| `0x094027` | `$92:C027` | PITFALL | 2383 | 5376 |  |
| `0x094976` | `$92:C976` | PITFALL | 38 | 32 |  |
| `0x09499C` | `$92:C99C` | PITFALL | 37 | 32 |  |
| `0x0949C1` | `$92:C9C1` | PITFALL | 37 | 32 |  |
| `0x0949E6` | `$92:C9E6` | PITFALL | 38 | 32 |  |
| `0x094A0C` | `$92:CA0C` | PITFALL | 38 | 32 |  |
| `0x0CD432` | `$99:D432` | PITFALL | 455 | 512 | 4bpp |
| `0x0CD5F9` | `$99:D5F9` | PITFALL | 220 | 512 |  |
| `0x0CD6D5` | `$99:D6D5` | PITFALL | 48 | 64 |  |
| `0x0CD705` | `$99:D705` | PITFALL | 38 | 32 |  |
| `0x0CD72B` | `$99:D72B` | PITFALL | 658 | 768 | 4bpp |
| `0x0CD9BD` | `$99:D9BD` | PITFALL | 283 | 512 | 4bpp |
| `0x0CDAD8` | `$99:DAD8` | PITFALL | 227 | 256 |  |
| `0x0CDBBB` | `$99:DBBB` | PITFALL | 80 | 256 |  |
| `0x0CDC0B` | `$99:DC0B` | PITFALL | 1095 | 2560 | 4bpp |
| `0x0CE052` | `$99:E052` | PITFALL | 303 | 512 | 4bpp |
| `0x0CE181` | `$99:E181` | PITFALL | 259 | 256 |  |
| `0x0CE284` | `$99:E284` | PITFALL | 385 | 384 |  |
| `0x0CE405` | `$99:E405` | PITFALL | 214 | 256 |  |
| `0x0CE4DB` | `$99:E4DB` | PITFALL | 119 | 128 |  |
| `0x0CE552` | `$99:E552` | PITFALL | 174 | 256 |  |
| `0x0CE600` | `$99:E600` | PITFALL | 188 | 256 |  |
| `0x0CE6BC` | `$99:E6BC` | PITFALL | 142 | 128 |  |
| `0x0CE74A` | `$99:E74A` | PITFALL | 237 | 256 |  |
| `0x0CE837` | `$99:E837` | PITFALL | 154 | 256 |  |
| `0x0CE8D1` | `$99:E8D1` | PITFALL | 521 | 512 | 4bpp |
| `0x0CEADA` | `$99:EADA` | PITFALL | 539 | 512 | 4bpp |
| `0x0CECF5` | `$99:ECF5` | PITFALL | 38 | 32 |  |
| `0x0CED1B` | `$99:ED1B` | PITFALL | 287 | 256 |  |
| `0x0CEE3A` | `$99:EE3A` | PITFALL | 880 | 1152 | 4bpp |
| `0x0CF1AA` | `$99:F1AA` | PITFALL | 145 | 128 |  |
| `0x0CF23B` | `$99:F23B` | PITFALL | 140 | 128 |  |
| `0x0CF2C7` | `$99:F2C7` | PITFALL | 515 | 512 | 4bpp |
| `0x0CF4CA` | `$99:F4CA` | PITFALL | 264 | 256 |  |
| `0x0CF5D2` | `$99:F5D2` | PITFALL | 38 | 32 |  |
| `0x0CF5F8` | `$99:F5F8` | PITFALL | 243 | 256 |  |
| `0x0CF6EB` | `$99:F6EB` | PITFALL | 1034 | 1152 | 4bpp |
| `0x0CFAF5` | `$99:FAF5` | PITFALL | 141 | 128 |  |
| `0x0CFB82` | `$99:FB82` | PITFALL | 559 | 768 | 4bpp |
| `0x0CFDB1` | `$99:FDB1` | PITFALL | 365 | 1024 | 4bpp |
| `0x0CFF1E` | `$99:FF1E` | PITFALL | 100 | 128 |  |
| `0x0CFF82` | `$99:FF82` | PITFALL | 475 | 512 | 4bpp |
| `0x0D015D` | `$9A:815D` | PITFALL | 226 | 256 |  |
| `0x0D023F` | `$9A:823F` | PITFALL | 524 | 512 | 4bpp |
| `0x0D044B` | `$9A:844B` | PITFALL | 411 | 1024 | 4bpp |
| `0x0D05E6` | `$9A:85E6` | PITFALL | 126 | 128 |  |
| `0x0D0664` | `$9A:8664` | PITFALL | 144 | 128 |  |
| `0x0D06F4` | `$9A:86F4` | PITFALL | 268 | 256 |  |
| `0x0D0800` | `$9A:8800` | PITFALL | 1031 | 1152 | 4bpp |
| `0x0D0C07` | `$9A:8C07` | PITFALL | 38 | 32 |  |
| `0x0D0C2D` | `$9A:8C2D` | PITFALL | 287 | 512 | 4bpp |
| `0x0D0D4C` | `$9A:8D4C` | PITFALL | 105 | 128 |  |
| `0x0D0DB5` | `$9A:8DB5` | PITFALL | 68 | 128 |  |
| `0x0D0DF9` | `$9A:8DF9` | PITFALL | 37 | 32 |  |
| `0x0D0E1E` | `$9A:8E1E` | PITFALL | 259 | 384 |  |
| `0x0D0F21` | `$9A:8F21` | PITFALL | 500 | 512 | 4bpp |
| `0x0D1115` | `$9A:9115` | PITFALL | 214 | 256 |  |
| `0x0D11EB` | `$9A:91EB` | PITFALL | 267 | 256 |  |
| `0x0D12F6` | `$9A:92F6` | PITFALL | 447 | 1024 | 4bpp |
| `0x0D14B5` | `$9A:94B5` | PITFALL | 132 | 128 |  |
| `0x0D1539` | `$9A:9539` | PITFALL | 97 | 128 |  |
| `0x0D159A` | `$9A:959A` | PITFALL | 103 | 256 |  |
| `0x0D1601` | `$9A:9601` | PITFALL | 168 | 256 |  |
| `0x0D16A9` | `$9A:96A9` | PITFALL | 398 | 512 | 4bpp |
| `0x0D1837` | `$9A:9837` | PITFALL | 507 | 512 | 4bpp |
| `0x0D1A32` | `$9A:9A32` | PITFALL | 238 | 256 |  |
| `0x0D1B20` | `$9A:9B20` | PITFALL | 136 | 128 |  |
| `0x0D1BA8` | `$9A:9BA8` | PITFALL | 112 | 128 |  |
| `0x0D1C18` | `$9A:9C18` | PITFALL | 137 | 128 |  |
| `0x0D1CA1` | `$9A:9CA1` | PITFALL | 239 | 256 |  |
| `0x0D1D90` | `$9A:9D90` | PITFALL | 228 | 384 |  |
| `0x0D1E74` | `$9A:9E74` | PITFALL | 226 | 256 |  |
| `0x0D1F56` | `$9A:9F56` | PITFALL | 197 | 384 |  |
| `0x0D201B` | `$9A:A01B` | PITFALL | 208 | 384 |  |
| `0x0D20EB` | `$9A:A0EB` | PITFALL | 38 | 32 |  |
| `0x0D2111` | `$9A:A111` | PITFALL | 180 | 256 |  |
| `0x0D21C5` | `$9A:A1C5` | PITFALL | 359 | 1152 | 4bpp |
| `0x0D232C` | `$9A:A32C` | PITFALL | 144 | 128 |  |
| `0x0D23BC` | `$9A:A3BC` | PITFALL | 110 | 128 |  |
| `0x0D242A` | `$9A:A42A` | PITFALL | 485 | 512 |  |
| `0x0D260F` | `$9A:A60F` | PITFALL | 216 | 256 |  |
| `0x0D26E7` | `$9A:A6E7` | PITFALL | 230 | 256 |  |
| `0x0D27CD` | `$9A:A7CD` | PITFALL | 225 | 256 |  |
| `0x0D28AE` | `$9A:A8AE` | PITFALL | 104 | 128 |  |
| `0x0D2916` | `$9A:A916` | PITFALL | 1163 | 2048 | 4bpp |
| `0x0D2DA1` | `$9A:ADA1` | PITFALL | 1496 | 2560 | 4bpp |
| `0x0D3379` | `$9A:B379` | PITFALL | 1711 | 2048 | 4bpp |
| `0x0D3A28` | `$9A:BA28` | PITFALL | 2755 | 3072 | 4bpp |
| `0x0D44EB` | `$9A:C4EB` | PITFALL | 2316 | 3584 | 4bpp |
| `0x0D4DF7` | `$9A:CDF7` | PITFALL | 38 | 32 |  |
| `0x0D4E1D` | `$9A:CE1D` | PITFALL | 3519 | 7168 | 4bpp |
| `0x0D5BDC` | `$9A:DBDC` | PITFALL | 38 | 32 |  |
| `0x0D5C02` | `$9A:DC02` | PITFALL | 4762 | 6656 | 4bpp |
| `0x0D6E9C` | `$9A:EE9C` | PITFALL | 38 | 32 |  |
| `0x0D6EC2` | `$9A:EEC2` | PITFALL | 2723 | 4096 | 4bpp |
| `0x0D7965` | `$9A:F965` | PITFALL | 38 | 32 |  |
| `0x0D798B` | `$9A:F98B` | PITFALL | 306 | 384 |  |
| `0x0D7ABD` | `$9A:FABD` | PITFALL | 37 | 32 |  |
| `0x0D7AE2` | `$9A:FAE2` | PITFALL | 37 | 32 |  |
| `0x0D7B07` | `$9A:FB07` | PITFALL | 38 | 32 |  |
| `0x0D7B2D` | `$9A:FB2D` | PITFALL | 38 | 32 |  |
| `0x0D7B53` | `$9A:FB53` | PITFALL | 38 | 32 |  |
| `0x0D7B79` | `$9A:FB79` | PITFALL | 2303 | 3584 | 4bpp |
| `0x0D8478` | `$9B:8478` | PITFALL | 38 | 32 |  |
| `0x0D849E` | `$9B:849E` | PITFALL | 2459 | 3072 | 4bpp |
| `0x0D8E39` | `$9B:8E39` | PITFALL | 38 | 32 |  |
| `0x0D8E5F` | `$9B:8E5F` | PITFALL | 270 | 256 |  |
| `0x0D8F6D` | `$9B:8F6D` | PITFALL | 800 | 1024 | 4bpp |
| `0x0D928D` | `$9B:928D` | PITFALL | 4239 | 5120 | 4bpp |
| `0x0DA31C` | `$9B:A31C` | PITFALL | 38 | 32 |  |
| `0x0DA342` | `$9B:A342` | PITFALL | 4660 | 5632 | 4bpp |
| `0x0DB576` | `$9B:B576` | PITFALL | 38 | 32 |  |
| `0x0DB59C` | `$9B:B59C` | PITFALL | 1851 | 2560 | 4bpp |
| `0x0DBCD7` | `$9B:BCD7` | PITFALL | 2717 | 4096 | 4bpp |
| `0x0DC774` | `$9B:C774` | PITFALL | 38 | 32 |  |
| `0x0DC79A` | `$9B:C79A` | PITFALL | 3905 | 5632 | 4bpp |
| `0x0DD6DB` | `$9B:D6DB` | PITFALL | 37 | 32 |  |
| `0x0DD700` | `$9B:D700` | PITFALL | 150 | 256 |  |
| `0x0DD796` | `$9B:D796` | PITFALL | 355 | 512 | 4bpp |
| `0x0DD8F9` | `$9B:D8F9` | PITFALL | 97 | 512 | 4bpp |
| `0x0DD95A` | `$9B:D95A` | PITFALL | 2190 | 2968 | 4bpp |
| `0x0DE1E8` | `$9B:E1E8` | PITFALL | 5642 | 12096 | 4bpp |
| `0x0DF7F2` | `$9B:F7F2` | PITFALL | 230 | 341 |  |
| `0x0DF8D8` | `$9B:F8D8` | PITFALL | 38 | 32 |  |
| `0x0DF8FE` | `$9B:F8FE` | PITFALL | 11131 | 16384 | 4bpp |
| `0x0E2479` | `$9C:A479` | PITFALL | 182 | 192 |  |
| `0x0E252F` | `$9C:A52F` | PITFALL | 1429 | 1920 |  |
| `0x0E2AC4` | `$9C:AAC4` | PITFALL | 30592 | 37632 | 4bpp |
| `0x0EA244` | `$9D:A244` | PITFALL | 127 | 135 |  |
| `0x0EA2C3` | `$9D:A2C3` | PITFALL | 124 | 135 |  |
| `0x0EA33F` | `$9D:A33F` | PITFALL | 38 | 32 |  |
| `0x0EA365` | `$9D:A365` | PITFALL | 47 | 64 |  |
| `0x0EA394` | `$9D:A394` | PITFALL | 164 | 448 |  |
| `0x0EA438` | `$9D:A438` | PITFALL | 357 | 432 |  |
| `0x0EA59D` | `$9D:A59D` | PITFALL | 3697 | 4512 | 4bpp |
| `0x0EB40E` | `$9D:B40E` | PITFALL | 137 | 172 |  |
| `0x0EB497` | `$9D:B497` | PITFALL | 54 | 64 |  |
| `0x0EB4CD` | `$9D:B4CD` | PITFALL | 250 | 448 |  |
| `0x0EB5C7` | `$9D:B5C7` | PITFALL | 694 | 776 | 4bpp |
| `0x0EB87D` | `$9D:B87D` | PITFALL | 5168 | 8672 | 4bpp |
| `0x0ECCAD` | `$9D:CCAD` | PITFALL | 137 | 169 |  |
| `0x0ECD36` | `$9D:CD36` | PITFALL | 52 | 128 |  |
| `0x0ECD6A` | `$9D:CD6A` | PITFALL | 1449 | 2048 | 4bpp |
| `0x0ED313` | `$9D:D313` | PITFALL | 734 | 1024 | 4bpp |
| `0x0ED5F1` | `$9D:D5F1` | PITFALL | 38 | 32 |  |
| `0x0ED617` | `$9D:D617` | PITFALL | 2489 | 4096 | 4bpp |
| `0x0EDFD0` | `$9D:DFD0` | PITFALL | 285 | 388 |  |
| `0x0EE0ED` | `$9D:E0ED` | PITFALL | 333 | 504 |  |
| `0x0EE23A` | `$9D:E23A` | PITFALL | 329 | 528 |  |
| `0x0EE383` | `$9D:E383` | PITFALL | 313 | 472 |  |
| `0x0EE4BC` | `$9D:E4BC` | PITFALL | 277 | 404 |  |
| `0x0EE5D1` | `$9D:E5D1` | PITFALL | 36 | 32 |  |
| `0x0EE5F5` | `$9D:E5F5` | PITFALL | 283 | 428 |  |
| `0x0EE710` | `$9D:E710` | PITFALL | 12 | 12 |  |
| `0x0EE71C` | `$9D:E71C` | PITFALL | 387 | 680 |  |
| `0x0EE89F` | `$9D:E89F` | PITFALL | 268 | 256 |  |
| `0x0EE9AB` | `$9D:E9AB` | PITFALL | 275 | 256 |  |
| `0x0EEABE` | `$9D:EABE` | PITFALL | 268 | 256 |  |
| `0x0EEBCA` | `$9D:EBCA` | PITFALL | 273 | 256 |  |
| `0x0EECDB` | `$9D:ECDB` | PITFALL | 221 | 256 |  |
| `0x0EEDB8` | `$9D:EDB8` | PITFALL | 125 | 128 |  |
| `0x0EEE35` | `$9D:EE35` | PITFALL | 482 | 512 | 4bpp |
| `0x0EF017` | `$9D:F017` | PITFALL | 1148 | 1536 | 4bpp |
| `0x0EF493` | `$9D:F493` | PITFALL | 962 | 1536 | 4bpp |
| `0x0EF855` | `$9D:F855` | PITFALL | 979 | 1024 | 4bpp |
| `0x0EFC28` | `$9D:FC28` | PITFALL | 1569 | 2560 | 4bpp |
| `0x0F0249` | `$9E:8249` | PITFALL | 2361 | 6144 | 4bpp |
| `0x0F0B82` | `$9E:8B82` | PITFALL | 251 | 256 |  |
| `0x0F0C7D` | `$9E:8C7D` | PITFALL | 242 | 256 |  |
| `0x0F0D6F` | `$9E:8D6F` | PITFALL | 234 | 256 |  |
| `0x0F0E59` | `$9E:8E59` | PITFALL | 234 | 256 |  |
| `0x0F0F43` | `$9E:8F43` | PITFALL | 242 | 256 |  |
| `0x0F1035` | `$9E:9035` | PITFALL | 242 | 256 |  |
| `0x0F1127` | `$9E:9127` | PITFALL | 242 | 256 |  |
| `0x0F1219` | `$9E:9219` | PITFALL | 246 | 256 |  |
| `0x0F130F` | `$9E:930F` | PITFALL | 1553 | 2048 | 4bpp |
| `0x0F1F20` | `$9E:9F20` | PITFALL | 10809 | 13824 | 4bpp |
| `0x0F4959` | `$9E:C959` | PITFALL | 38 | 32 |  |
| `0x0F513F` | `$9E:D13F` | PITFALL | 38 | 32 |  |
| `0x0F5165` | `$9E:D165` | PITFALL | 2541 | 4096 | 4bpp |
| `0x0F5B52` | `$9E:DB52` | PITFALL | 2096 | 4096 | 4bpp |
| `0x0F6482` | `$9E:E482` | PITFALL | 128 | 145 |  |
| `0x0F6502` | `$9E:E502` | PITFALL | 38 | 32 |  |
| `0x0F6528` | `$9E:E528` | PITFALL | 370 | 1536 | 4bpp |
| `0x0F669A` | `$9E:E69A` | PITFALL | 140 | 128 |  |
| `0x0F6726` | `$9E:E726` | PITFALL | 180 | 192 |  |
| `0x0F67DA` | `$9E:E7DA` | PITFALL | 124 | 448 |  |
| `0x0F6856` | `$9E:E856` | PITFALL | 231 | 448 |  |
| `0x0F693D` | `$9E:E93D` | PITFALL | 846 | 968 |  |
| `0x0F6C8B` | `$9E:EC8B` | PITFALL | 3519 | 5664 | 4bpp |
| `0x0F7A4A` | `$9E:FA4A` | PITFALL | 186 | 213 |  |
| `0x0F7B04` | `$9E:FB04` | PITFALL | 2022 | 3584 | 4bpp |
| `0x0F82EA` | `$9F:82EA` | PITFALL | 2844 | 4096 | 4bpp |
| `0x0F8E06` | `$9F:8E06` | PITFALL | 38 | 32 |  |
| `0x0F8E2C` | `$9F:8E2C` | PITFALL | 107 | 96 |  |
| `0x0F8E97` | `$9F:8E97` | PITFALL | 188 | 232 |  |
| `0x0F8F53` | `$9F:8F53` | PITFALL | 289 | 512 |  |
| `0x0F9074` | `$9F:9074` | PITFALL | 266 | 312 |  |
| `0x0F917E` | `$9F:917E` | PITFALL | 376 | 616 |  |
| `0x0F92F6` | `$9F:92F6` | PITFALL | 248 | 297 |  |
| `0x0F93EE` | `$9F:93EE` | PITFALL | 38 | 32 |  |
| `0x0F9414` | `$9F:9414` | PITFALL | 38 | 32 |  |
| `0x0F943A` | `$9F:943A` | PITFALL | 1061 | 1536 | 4bpp |
| `0x0F985F` | `$9F:985F` | PITFALL | 226 | 229 |  |
| `0x0F9941` | `$9F:9941` | PITFALL | 170 | 170 |  |
| `0x0F99EB` | `$9F:99EB` | PITFALL | 402 | 453 |  |
| `0x0F9B7D` | `$9F:9B7D` | PITFALL | 617 | 770 |  |
| `0x0F9DE6` | `$9F:9DE6` | PITFALL | 725 | 899 |  |
| `0x0FA0BB` | `$9F:A0BB` | PITFALL | 139 | 139 |  |
| `0x0FA146` | `$9F:A146` | PITFALL | 534 | 768 | 4bpp |
| `0x0FA35C` | `$9F:A35C` | PITFALL | 38 | 32 |  |
| `0x0FA382` | `$9F:A382` | PITFALL | 107 | 128 |  |
| `0x0FA3ED` | `$9F:A3ED` | PITFALL | 38 | 32 |  |
| `0x0FA413` | `$9F:A413` | PITFALL | 38 | 32 |  |
| `0x0FA439` | `$9F:A439` | PITFALL | 38 | 32 |  |
| `0x0FA45F` | `$9F:A45F` | PITFALL | 38 | 32 |  |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
006A0C   396  1408   028496   999  3552   02887F  8442 30016   02B071  1116  3968
02B723  3546 12608   02C4FF  1179  4192   02C99C  2493  8864   02D3B5  2034  7232
02DC05  1485  5280   02E1D4  2124  7552   02FED9  1422  5056   030589  2241  7968
031E7A  1269  4512   032371  4419 15712   0334B6  1611  5728   033E80  1638  5824
0344E8  2268  8064   0356CC  1836  6528   035DFA   657  2336   03608D   315  1120
036BA2  2898 10304   03802E  2079  7392   038AA1  1278  4544   0391C6  1377  4896
03A75B  1179  4192   03ABF8  4347 15456   03BCF5  1143  4064   03C3DD   630  2240
03C655  1395  4960   03CD36   738  2624   03D01A   297  1056   03D145  1062  3776
03D56D   612  2176   03D7D3   360  1280   03DAB9  1152  4096   03DF3B   450  1600
03E11A  1233  4384   03E5ED   306  1088   03E721   873  3104   03EA8C   882  3136
03EE00   711  2528   03F164  1485  5280   03FA9C   594  2112   03FCF0  1791  6368
0403F1  1710  6080   040AA1  1413  5024   041366  1269  4512   04185D  1584  5632
041E8F  1782  6336   042587  1278  4544   058594   297  1056   06B00D   306  1088
09EF35   369  1312   0B23DD   279   992   0BB9B6   306  1088
```
