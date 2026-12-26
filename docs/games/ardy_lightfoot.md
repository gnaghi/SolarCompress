# Ardy Lightfoot (Europe)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1048576 bytes (0x100000), no copier header |
| CRC-32 | `D239398F` |
| SHA-1 | `2902d66c27420aabd0270ff772244eaf30368781` |
| Mapping | LoROM |
| Listed in "Blocks" below | 199 blocks, 453248 bytes (43 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_ARDY_LIGHTFOOT` | 240 | `$80:F603`, `$80:F977`, `$80:ABB1` | 159 | 323025 | 868352 | tiles (`Format2` = 1), maps (4096), tilemaps (0) |
| `SC_ARDY_HUFFMAN` | 104 | `$80:F430` | 25 | 88593 | 118930 | levels |
| `SC_ARDY_ZERO` | 119 | `$80:FA6D`, `$80:FAC0` | 15 | 41630 | 55136 | small tables of 512 bytes, tiles |
| `SC_SNES_BRR` | 114 | sound chip | 49 | 89622 | 318656 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Each table holds 3-byte pointers, one or two per level.
- Tiles, 8192 bytes per block: tables `$8E:8000` (112 entries), `$92:8000` (112) and `$98:8000` (56), `Format2` = 1.
- Maps: table `$8A:8000`, 112 entries, `Format2` = 4096.
- Tilemaps, 2048 bytes per block: table `$97:A0DA`, 112 entries, `Format2` = 0. The game reads two in a row and puts them one after the other.
- Levels: table `$8B:8000`, 56 entries for 25 blocks.
- 512-byte tables: table `$97:A22A`, 56 entries, `SC_ARDY_ZERO`.
- Block `0x030000` (`$86:8000`) goes on in the next bank. The game leaves out its last byte.
- Some blocks were found by a search of the parts of the ROM that no known table explained. They follow one another exactly, and the routine of the game reproduced each of them, but some may never be used by the game.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x050000` | `$8A:8000` | 3 | 112 | 18 |
| `0x058000` | `$8B:8000` | 3 | 56 | 25 |
| `0x070000` | `$8E:8000` | 3 | 112 | 23 |
| `0x090000` | `$92:8000` | 3 | 112 | 22 |
| `0x0BA0DA` | `$97:A0DA` | 3 | 168 | 37 |
| `0x0C0000` | `$98:8000` | 3 | 143 | 44 |
| `0x0C01B9` | `$98:81B9` | 3 | 19 | 6 |

## Not covered

- Table `$92:8150` leads to bit masks which select tiles of `$94:8000`: not a compression.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x030000` | `$86:8000` | ARDY_ZERO | 41050 | 47968 |  | 4bpp |  |
| `0x048000` | `$89:8000` | ARDY_HUFFMAN | 29 | 68 |  |  | `0x058054`, `0x058057` +3 |
| `0x04801D` | `$89:801D` | ARDY_LIGHTFOOT | 584 | 8192 | 1 |  | `0x0C0054`, `0x0C0066` |
| `0x048265` | `$89:8265` | ARDY_LIGHTFOOT | 234 | 8192 | 1 |  | `0x0C0057`, `0x0C005A` +3 |
| `0x04834F` | `$89:834F` | ARDY_LIGHTFOOT | 2962 | 4096 | 1 |  | `0x0C00FC`, `0x0C010E` |
| `0x048EE1` | `$89:8EE1` | ARDY_LIGHTFOOT | 1581 | 4096 | 1 |  |  |
| `0x04950E` | `$89:950E` | ARDY_LIGHTFOOT | 925 | 4096 | 1 |  | `0x0C00FF`, `0x0C0102` +1 |
| `0x0498AB` | `$89:98AB` | ARDY_LIGHTFOOT | 715 | 4096 | 1 |  |  |
| `0x049B76` | `$89:9B76` | ARDY_LIGHTFOOT | 143 | 4096 | 1 |  |  |
| `0x049C05` | `$89:9C05` | ARDY_LIGHTFOOT | 137 | 4096 | 1 |  |  |
| `0x049C8E` | `$89:9C8E` | ARDY_LIGHTFOOT | 869 | 4096 | 1 | 4bpp | `0x0C01AA` |
| `0x049FF3` | `$89:9FF3` | ARDY_LIGHTFOOT | 685 | 4096 | 1 | 4bpp |  |
| `0x04A2A0` | `$89:A2A0` | ARDY_LIGHTFOOT | 6999 | 8192 | 1 | 4bpp | `0x0700A8`, `0x0700AE` +3 |
| `0x04BDF7` | `$89:BDF7` | ARDY_LIGHTFOOT | 5645 | 8192 | 1 | 4bpp | `0x0700AB`, `0x0700B1` +3 |
| `0x04D404` | `$89:D404` | ARDY_LIGHTFOOT | 7455 | 8192 | 1 | 4bpp | `0x0900A8`, `0x0900AE` +5 |
| `0x050150` | `$8A:8150` | ARDY_LIGHTFOOT | 759 | 4096 | 4096 | 4bpp | `0x050003` |
| `0x050447` | `$8A:8447` | ARDY_LIGHTFOOT | 2852 | 4096 | 4096 | 4bpp | `0x050006`, `0x050009` +2 |
| `0x050F6B` | `$8A:8F6B` | ARDY_LIGHTFOOT | 753 | 4096 | 4096 | 4bpp | `0x0500A8`, `0x0500AB` +49 |
| `0x05125C` | `$8A:925C` | ARDY_LIGHTFOOT | 1102 | 4096 | 4096 | 4bpp | `0x05000C`, `0x05006C` +2 |
| `0x0516AA` | `$8A:96AA` | ARDY_LIGHTFOOT | 3695 | 4096 | 4096 | 4bpp | `0x050012`, `0x05009C` |
| `0x052519` | `$8A:A519` | ARDY_LIGHTFOOT | 3303 | 4096 | 4096 | 4bpp | `0x050015` |
| `0x053200` | `$8A:B200` | ARDY_LIGHTFOOT | 2112 | 4096 | 4096 | 4bpp | `0x0500BD` |
| `0x053A40` | `$8A:BA40` | ARDY_LIGHTFOOT | 2846 | 4096 | 4096 | 4bpp | `0x05000F`, `0x050018` +11 |
| `0x05455E` | `$8A:C55E` | ARDY_LIGHTFOOT | 217 | 4096 | 4096 |  | `0x0500C0`, `0x0500C3` +1 |
| `0x054637` | `$8A:C637` | ARDY_LIGHTFOOT | 749 | 4096 | 4096 | 4bpp | `0x050021`, `0x050081` +1 |
| `0x054924` | `$8A:C924` | ARDY_LIGHTFOOT | 1341 | 4096 | 4096 | 4bpp | `0x050024`, `0x050033` |
| `0x054E61` | `$8A:CE61` | ARDY_LIGHTFOOT | 444 | 4096 | 4096 | 4bpp | `0x050027`, `0x050078` +1 |
| `0x05501D` | `$8A:D01D` | ARDY_LIGHTFOOT | 1117 | 4096 | 4096 |  | `0x050000`, `0x05002A` +1 |
| `0x05547A` | `$8A:D47A` | ARDY_LIGHTFOOT | 170 | 4096 | 4096 |  | `0x0500D2` |
| `0x055524` | `$8A:D524` | ARDY_LIGHTFOOT | 1334 | 4096 | 4096 | 4bpp | `0x05002D`, `0x050030` +5 |
| `0x055A5A` | `$8A:DA5A` | ARDY_LIGHTFOOT | 1064 | 4096 | 4096 | 4bpp | `0x050045` |
| `0x055E82` | `$8A:DE82` | ARDY_LIGHTFOOT | 3125 | 4096 | 4096 | 4bpp | `0x050048` |
| `0x056AB7` | `$8A:EAB7` | ARDY_LIGHTFOOT | 2143 | 4096 | 4096 | 4bpp | `0x050054`, `0x050057` +9 |
| `0x0580A8` | `$8B:80A8` | ARDY_HUFFMAN | 7503 | 9728 |  | 4bpp | `0x058006` |
| `0x059DF7` | `$8B:9DF7` | ARDY_HUFFMAN | 8040 | 10841 |  |  | `0x05800F`, `0x058018` +1 |
| `0x05BD5F` | `$8B:BD5F` | ARDY_HUFFMAN | 7798 | 10603 |  |  | `0x05801B`, `0x05806F` +2 |
| `0x05DBD5` | `$8B:DBD5` | ARDY_HUFFMAN | 7463 | 10338 |  |  | `0x058024` |
| `0x060000` | `$8C:8000` | ARDY_HUFFMAN | 432 | 409 |  |  | `0x05806C`, `0x05807E` +1 |
| `0x0601B0` | `$8C:81B0` | ARDY_HUFFMAN | 6940 | 9110 |  |  | `0x05800C` |
| `0x061CCC` | `$8C:9CCC` | ARDY_HUFFMAN | 2252 | 2933 |  |  | `0x058012`, `0x05809C` |
| `0x062598` | `$8C:A598` | ARDY_HUFFMAN | 3485 | 4988 |  |  | `0x058021`, `0x058078` +2 |
| `0x063335` | `$8C:B335` | ARDY_HUFFMAN | 8566 | 10961 |  | 4bpp | `0x05802A` |
| `0x0654AB` | `$8C:D4AB` | ARDY_HUFFMAN | 121 | 137 |  |  | `0x05803F` |
| `0x065524` | `$8C:D524` | ARDY_HUFFMAN | 1112 | 1763 |  |  | `0x058042` |
| `0x06597C` | `$8C:D97C` | ARDY_HUFFMAN | 2170 | 3620 |  |  | `0x058045` |
| `0x0661F6` | `$8C:E1F6` | ARDY_HUFFMAN | 2276 | 3555 |  |  | `0x058048` |
| `0x066ADA` | `$8C:EADA` | ARDY_HUFFMAN | 1025 | 1889 |  | 4bpp | `0x05804B` |
| `0x066EDB` | `$8C:EEDB` | ARDY_HUFFMAN | 316 | 179 |  |  | `0x05804E` |
| `0x067017` | `$8C:F017` | ARDY_HUFFMAN | 329 | 270 |  |  | `0x058036`, `0x05803C` |
| `0x067160` | `$8C:F160` | ARDY_HUFFMAN | 323 | 265 |  |  | `0x058039` |
| `0x068000` | `$8D:8000` | ARDY_HUFFMAN | 5623 | 7134 |  |  | `0x058000`, `0x05802D` +4 |
| `0x0695F7` | `$8D:95F7` | ARDY_HUFFMAN | 710 | 879 |  | 4bpp | `0x058030`, `0x058063` +2 |
| `0x0698BD` | `$8D:98BD` | ARDY_HUFFMAN | 2504 | 2892 |  |  | `0x058003`, `0x058069` |
| `0x06A285` | `$8D:A285` | ARDY_HUFFMAN | 8123 | 10544 |  | 4bpp | `0x058009`, `0x058090` +1 |
| `0x06C240` | `$8D:C240` | ARDY_HUFFMAN | 4900 | 6935 |  |  | `0x058015` |
| `0x06D564` | `$8D:D564` | ARDY_HUFFMAN | 604 | 628 |  |  | `0x058051`, `0x058075` +2 |
| `0x06D7C0` | `$8D:D7C0` | ARDY_HUFFMAN | 5949 | 8261 |  |  | `0x058027`, `0x058087` |
| `0x070150` | `$8E:8150` | ARDY_LIGHTFOOT | 6374 | 8192 | 1 | 4bpp | `0x070000`, `0x07000C` +5 |
| `0x071A36` | `$8E:9A36` | ARDY_LIGHTFOOT | 5431 | 8192 | 1 | 4bpp | `0x07000F`, `0x070015` +2 |
| `0x072F6D` | `$8E:AF6D` | ARDY_LIGHTFOOT | 5867 | 8192 | 1 | 4bpp | `0x07001E`, `0x070024` +8 |
| `0x074658` | `$8E:C658` | ARDY_LIGHTFOOT | 4564 | 8192 | 1 | 4bpp | `0x070021`, `0x070033` +5 |
| `0x07582C` | `$8E:D82C` | ARDY_LIGHTFOOT | 6788 | 8192 | 1 | 4bpp | `0x070048`, `0x07004E` +2 |
| `0x078000` | `$8F:8000` | ARDY_LIGHTFOOT | 7013 | 8192 | 1 | 4bpp | `0x07004B`, `0x070051` +2 |
| `0x079B65` | `$8F:9B65` | ARDY_LIGHTFOOT | 5902 | 8192 | 1 | 4bpp | `0x070003`, `0x070057` +1 |
| `0x07B273` | `$8F:B273` | ARDY_LIGHTFOOT | 5184 | 8192 | 1 | 4bpp | `0x07006C`, `0x070072` +7 |
| `0x07C6B3` | `$8F:C6B3` | ARDY_LIGHTFOOT | 5816 | 8192 | 1 | 4bpp | `0x070006`, `0x0700D2` |
| `0x07DD6B` | `$8F:DD6B` | ARDY_LIGHTFOOT | 5338 | 8192 | 1 | 4bpp | `0x0900D8`, `0x0900FC` +1 |
| `0x080000` | `$90:8000` | ARDY_LIGHTFOOT | 5312 | 8192 | 1 | 4bpp | `0x070027`, `0x07013B` |
| `0x0814C0` | `$90:94C0` | ARDY_LIGHTFOOT | 5348 | 8192 | 1 | 4bpp | `0x070042`, `0x0700F0` +2 |
| `0x0829A4` | `$90:A9A4` | ARDY_LIGHTFOOT | 2036 | 8192 | 1 | 4bpp | `0x070045`, `0x0700F3` +2 |
| `0x083198` | `$90:B198` | ARDY_LIGHTFOOT | 3666 | 8192 | 1 | 4bpp | `0x0900F0`, `0x090102` +1 |
| `0x083FEA` | `$90:BFEA` | ARDY_LIGHTFOOT | 7770 | 8192 | 1 | 4bpp | `0x07005A`, `0x070060` +8 |
| `0x085E44` | `$90:DE44` | ARDY_LIGHTFOOT | 6124 | 8192 | 1 | 4bpp | `0x07005D`, `0x070063` +8 |
| `0x088000` | `$91:8000` | ARDY_LIGHTFOOT | 4073 | 8192 | 1 | 4bpp | `0x07002D` |
| `0x088FE9` | `$91:8FE9` | ARDY_LIGHTFOOT | 5839 | 8192 | 1 | 4bpp | `0x070018`, `0x0700D8` +2 |
| `0x08A6B8` | `$91:A6B8` | ARDY_LIGHTFOOT | 6365 | 8192 | 1 | 4bpp | `0x07001B`, `0x0700DB` +2 |
| `0x08BF95` | `$91:BF95` | ARDY_LIGHTFOOT | 4512 | 8192 | 1 | 4bpp | `0x07009C` |
| `0x08D135` | `$91:D135` | ARDY_LIGHTFOOT | 5032 | 8192 | 1 | 4bpp | `0x07009F` |
| `0x08E4DD` | `$91:E4DD` | ARDY_LIGHTFOOT | 6062 | 8192 | 1 | 4bpp | `0x07006F`, `0x070075` +7 |
| `0x0902D8` | `$92:82D8` | ARDY_LIGHTFOOT | 4473 | 8192 | 1 | 4bpp | `0x090003`, `0x090009` +54 |
| `0x091451` | `$92:9451` | ARDY_LIGHTFOOT | 5222 | 8192 | 1 | 4bpp | `0x09000C` |
| `0x0928B7` | `$92:A8B7` | ARDY_LIGHTFOOT | 4687 | 8192 | 1 | 4bpp | `0x09001E`, `0x090030` +2 |
| `0x093B06` | `$92:BB06` | ARDY_LIGHTFOOT | 5558 | 8192 | 1 | 4bpp | `0x090036`, `0x0900DE` +2 |
| `0x0950BC` | `$92:D0BC` | ARDY_LIGHTFOOT | 7182 | 8192 | 1 | 4bpp | `0x09004E`, `0x09010E` |
| `0x096CCA` | `$92:ECCA` | ARDY_LIGHTFOOT | 3450 | 8192 | 1 | 4bpp | `0x090072` |
| `0x098000` | `$93:8000` | ARDY_LIGHTFOOT | 3991 | 8192 | 1 | 4bpp | `0x090018` |
| `0x098F97` | `$93:8F97` | ARDY_LIGHTFOOT | 4124 | 8192 | 1 | 4bpp | `0x090024`, `0x090138` |
| `0x099FB3` | `$93:9FB3` | ARDY_LIGHTFOOT | 5723 | 8192 | 1 | 4bpp | `0x090048`, `0x090066` |
| `0x09B60E` | `$93:B60E` | ARDY_LIGHTFOOT | 5592 | 8192 | 1 | 4bpp | `0x090000`, `0x090054` +1 |
| `0x09CBE6` | `$93:CBE6` | ARDY_LIGHTFOOT | 697 | 8192 | 1 | 4bpp | `0x09009C` |
| `0x09CE9F` | `$93:CE9F` | ARDY_LIGHTFOOT | 3547 | 8192 | 1 | 4bpp | `0x090012`, `0x090120` +1 |
| `0x09DC7A` | `$93:DC7A` | ARDY_LIGHTFOOT | 4107 | 8192 | 1 | 4bpp | `0x09006C`, `0x090078` |
| `0x09EC85` | `$93:EC85` | ARDY_LIGHTFOOT | 4432 | 8192 | 1 | 4bpp | `0x09002A` |
| `0x0A1000` | `$94:9000` | ARDY_LIGHTFOOT | 3906 | 8192 | 1 | 4bpp | `0x090060`, `0x0900C6` +2 |
| `0x0A1F42` | `$94:9F42` | ARDY_LIGHTFOOT | 4929 | 8192 | 1 | 4bpp | `0x0900A2`, `0x0900EA` +2 |
| `0x0A3283` | `$94:B283` | ARDY_LIGHTFOOT | 6672 | 8192 | 1 | 4bpp | `0x090042` |
| `0x0A4C93` | `$94:CC93` | ARDY_LIGHTFOOT | 3799 | 8192 | 1 | 4bpp | `0x09007E`, `0x090084` +3 |
| `0x0A5B6A` | `$94:DB6A` | ARDY_LIGHTFOOT | 5145 | 8192 | 1 | 4bpp | `0x070009`, `0x0700D5` |
| `0x0A6F83` | `$94:EF83` | ARDY_LIGHTFOOT | 4109 | 8192 | 1 | 4bpp | `0x090006`, `0x0900D2` |
| `0x0BA2D2` | `$97:A2D2` | ARDY_LIGHTFOOT | 131 | 2048 |  |  | `0x0BA0E0`, `0x0BA1AC` |
| `0x0BA355` | `$97:A355` | ARDY_LIGHTFOOT | 54 | 2048 |  |  | `0x0BA0E3`, `0x0BA1AF` |
| `0x0BA38B` | `$97:A38B` | ARDY_ZERO | 74 | 512 |  |  | `0x0BA22D`, `0x0BA293` |
| `0x0BA3D5` | `$97:A3D5` | ARDY_LIGHTFOOT | 255 | 2048 |  | 4bpp | `0x0BA0DA`, `0x0BA0E6` +5 |
| `0x0BA4D4` | `$97:A4D4` | ARDY_LIGHTFOOT | 50 | 2048 |  |  | `0x0BA0E9`, `0x0BA0EF` +2 |
| `0x0BA506` | `$97:A506` | ARDY_ZERO | 42 | 512 |  |  | `0x0BA230`, `0x0BA233` +2 |
| `0x0BA530` | `$97:A530` | ARDY_LIGHTFOOT | 126 | 2048 |  |  | `0x0BA0F2`, `0x0BA1B2` +2 |
| `0x0BA5AE` | `$97:A5AE` | ARDY_LIGHTFOOT | 111 | 2048 |  |  | `0x0BA0F5`, `0x0BA1B5` +2 |
| `0x0BA61D` | `$97:A61D` | ARDY_ZERO | 24 | 512 |  |  | `0x0BA236`, `0x0BA296` +2 |
| `0x0BA635` | `$97:A635` | ARDY_LIGHTFOOT | 142 | 2048 |  |  | `0x0BA101`, `0x0BA215` |
| `0x0BA6C3` | `$97:A6C3` | ARDY_ZERO | 56 | 512 |  |  | `0x0BA23C`, `0x0BA2C6` |
| `0x0BA6FB` | `$97:A6FB` | ARDY_LIGHTFOOT | 287 | 2048 |  | 4bpp | `0x0BA107` |
| `0x0BA81A` | `$97:A81A` | ARDY_ZERO | 44 | 512 |  |  | `0x0BA23F` |
| `0x0BA846` | `$97:A846` | ARDY_LIGHTFOOT | 150 | 2048 |  | 4bpp | `0x0BA0F8`, `0x0BA0FE` +8 |
| `0x0BA8DC` | `$97:A8DC` | ARDY_LIGHTFOOT | 62 | 2048 |  |  | `0x0BA0FB`, `0x0BA10D` +5 |
| `0x0BA91A` | `$97:A91A` | ARDY_ZERO | 50 | 512 |  |  | `0x0BA239`, `0x0BA242` +14 |
| `0x0BA94C` | `$97:A94C` | ARDY_LIGHTFOOT | 47 | 2048 |  |  | `0x0BA11C`, `0x0BA11F` +6 |
| `0x0BA97B` | `$97:A97B` | ARDY_ZERO | 52 | 512 |  |  | `0x0BA24B`, `0x0BA2A2` +2 |
| `0x0BA9AF` | `$97:A9AF` | ARDY_LIGHTFOOT | 206 | 2048 |  |  | `0x0BA122`, `0x0BA128` +1 |
| `0x0BAA7D` | `$97:AA7D` | ARDY_LIGHTFOOT | 46 | 2048 |  |  | `0x0BA125`, `0x0BA12B` +2 |
| `0x0BAAAB` | `$97:AAAB` | ARDY_ZERO | 50 | 512 |  |  | `0x0BA24E`, `0x0BA251` +2 |
| `0x0BAADD` | `$97:AADD` | ARDY_LIGHTFOOT | 119 | 2048 |  |  | `0x0BA0DD`, `0x0BA131` +1 |
| `0x0BAB54` | `$97:AB54` | ARDY_ZERO | 34 | 512 |  |  | `0x0BA22A`, `0x0BA254` +1 |
| `0x0BAB76` | `$97:AB76` | ARDY_LIGHTFOOT | 38 | 2048 |  |  | `0x0BA134`, `0x0BA13A` +9 |
| `0x0BAB9C` | `$97:AB9C` | ARDY_LIGHTFOOT | 82 | 2048 |  |  | `0x0BA137`, `0x0BA13D` +5 |
| `0x0BABEE` | `$97:ABEE` | ARDY_LIGHTFOOT | 66 | 2048 |  |  |  |
| `0x0BAC30` | `$97:AC30` | ARDY_LIGHTFOOT | 66 | 2048 |  |  | `0x0BA161` |
| `0x0BAC72` | `$97:AC72` | ARDY_LIGHTFOOT | 66 | 2048 |  |  | `0x0BA167` |
| `0x0BACB4` | `$97:ACB4` | ARDY_LIGHTFOOT | 70 | 2048 |  |  | `0x0BA16D` |
| `0x0BACFA` | `$97:ACFA` | ARDY_LIGHTFOOT | 66 | 2048 |  |  | `0x0BA173` |
| `0x0BAD3C` | `$97:AD3C` | ARDY_ZERO | 10 | 512 |  |  | `0x0BA257`, `0x0BA263` +2 |
| `0x0BAD46` | `$97:AD46` | ARDY_ZERO | 32 | 512 |  |  | `0x0BA25A`, `0x0BA26C` +3 |
| `0x0BAD66` | `$97:AD66` | ARDY_ZERO | 20 | 512 |  |  | `0x0BA26F` |
| `0x0BAD7A` | `$97:AD7A` | ARDY_ZERO | 56 | 512 |  |  | `0x0BA272` |
| `0x0BADB2` | `$97:ADB2` | ARDY_LIGHTFOOT | 117 | 2048 |  | 4bpp | `0x0BA140` |
| `0x0BAE27` | `$97:AE27` | ARDY_LIGHTFOOT | 119 | 2048 |  | 3bpp | `0x0BA146`, `0x0BA14C` +12 |
| `0x0BAE9E` | `$97:AE9E` | ARDY_LIGHTFOOT | 48 | 2048 |  |  | `0x0BA149`, `0x0BA14F` +12 |
| `0x0BAECE` | `$97:AECE` | ARDY_ZERO | 36 | 512 |  |  | `0x0BA260`, `0x0BA266` +3 |
| `0x0C037A` | `$98:837A` | ARDY_LIGHTFOOT | 419 | 8192 | 1 |  | `0x0C0003`, `0x0C0069` |
| `0x0C051D` | `$98:851D` | ARDY_LIGHTFOOT | 139 | 4096 | 1 |  | `0x0C00AB`, `0x0C00E1` +1 |
| `0x0C05A8` | `$98:85A8` | ARDY_LIGHTFOOT | 82 | 4096 | 1 | 4bpp |  |
| `0x0C05FA` | `$98:85FA` | ARDY_LIGHTFOOT | 358 | 4096 | 1 | 4bpp | `0x0C00AE`, `0x0C00B1` +2 |
| `0x0C0760` | `$98:8760` | ARDY_LIGHTFOOT | 242 | 4096 | 1 |  |  |
| `0x0C0852` | `$98:8852` | ARDY_LIGHTFOOT | 510 | 4096 | 1 |  | `0x0C0156`, `0x0C0159` +2 |
| `0x0C0A50` | `$98:8A50` | ARDY_LIGHTFOOT | 498 | 4096 | 1 | 4bpp |  |
| `0x0C0C42` | `$98:8C42` | ARDY_LIGHTFOOT | 1488 | 8192 | 1 |  | `0x0C0012`, `0x0C009C` |
| `0x0C1212` | `$98:9212` | ARDY_LIGHTFOOT | 1038 | 4096 | 1 |  | `0x0C00BA`, `0x0C0144` |
| `0x0C1620` | `$98:9620` | ARDY_LIGHTFOOT | 844 | 4096 | 1 |  |  |
| `0x0C196C` | `$98:996C` | ARDY_LIGHTFOOT | 731 | 4096 | 1 |  | `0x0C0162`, `0x0C01EC` |
| `0x0C1C47` | `$98:9C47` | ARDY_LIGHTFOOT | 681 | 4096 | 1 |  |  |
| `0x0C1EF0` | `$98:9EF0` | ARDY_LIGHTFOOT | 4882 | 8192 | 1 |  | `0x0C000F`, `0x0C0018` +6 |
| `0x0C3202` | `$98:B202` | ARDY_LIGHTFOOT | 426 | 4096 | 1 | 4bpp | `0x0C00B7`, `0x0C00BD` +7 |
| `0x0C33AC` | `$98:B3AC` | ARDY_LIGHTFOOT | 369 | 4096 | 1 |  |  |
| `0x0C351D` | `$98:B51D` | ARDY_LIGHTFOOT | 1183 | 4096 | 1 | 4bpp | `0x0C015F`, `0x0C0165` +7 |
| `0x0C39BC` | `$98:B9BC` | ARDY_LIGHTFOOT | 1144 | 4096 | 1 |  |  |
| `0x0C3E34` | `$98:BE34` | ARDY_LIGHTFOOT | 653 | 8192 | 1 |  | `0x0C0024`, `0x0C0033` |
| `0x0C40C1` | `$98:C0C1` | ARDY_LIGHTFOOT | 190 | 4096 | 1 |  | `0x0C00CC`, `0x0C00DB` |
| `0x0C417F` | `$98:C17F` | ARDY_LIGHTFOOT | 126 | 4096 | 1 | 4bpp |  |
| `0x0C41FD` | `$98:C1FD` | ARDY_LIGHTFOOT | 813 | 4096 | 1 | 4bpp | `0x0C0174`, `0x0C0177` +3 |
| `0x0C452A` | `$98:C52A` | ARDY_LIGHTFOOT | 658 | 4096 | 1 |  |  |
| `0x0C47BC` | `$98:C7BC` | ARDY_LIGHTFOOT | 2538 | 8192 | 1 |  | `0x0C0000`, `0x0C002A` +1 |
| `0x0C51A6` | `$98:D1A6` | ARDY_LIGHTFOOT | 184 | 4096 | 1 |  | `0x0C00D2` |
| `0x0C525E` | `$98:D25E` | ARDY_LIGHTFOOT | 279 | 4096 | 1 |  |  |
| `0x0C5375` | `$98:D375` | ARDY_LIGHTFOOT | 247 | 4096 | 1 | 4bpp | `0x0C017A` |
| `0x0C546C` | `$98:D46C` | ARDY_LIGHTFOOT | 243 | 4096 | 1 | 4bpp |  |
| `0x0C555F` | `$98:D55F` | ARDY_LIGHTFOOT | 457 | 8192 | 1 | 4bpp | `0x0C0036`, `0x0C0039` +1 |
| `0x0C8000` | `$99:8000` | ARDY_LIGHTFOOT | 4203 | 8192 | 1 |  | `0x0C0015` |
| `0x0C906B` | `$99:906B` | ARDY_LIGHTFOOT | 4167 | 8192 | 1 |  | `0x0C0006`, `0x0C0009` +2 |
| `0x0CA0B2` | `$99:A0B2` | ARDY_LIGHTFOOT | 402 | 8192 | 1 |  | `0x0C0027`, `0x0C0087` |
| `0x0CA244` | `$99:A244` | ARDY_LIGHTFOOT | 203 | 4096 | 1 |  | `0x0C00CF`, `0x0C0120` +1 |
| `0x0CA30F` | `$99:A30F` | ARDY_LIGHTFOOT | 192 | 4096 | 1 |  |  |
| `0x0CA3CF` | `$99:A3CF` | ARDY_LIGHTFOOT | 1185 | 8192 | 1 |  | `0x0C000C`, `0x0C006C` +2 |
| `0x0CA870` | `$99:A870` | ARDY_LIGHTFOOT | 520 | 4096 | 1 |  | `0x0C00B4`, `0x0C0114` +2 |
| `0x0CAA78` | `$99:AA78` | ARDY_LIGHTFOOT | 714 | 4096 | 1 |  |  |
| `0x0CAD42` | `$99:AD42` | ARDY_LIGHTFOOT | 221 | 4096 | 1 |  | `0x0C015C`, `0x0C01BC` +2 |
| `0x0CAE1F` | `$99:AE1F` | ARDY_LIGHTFOOT | 221 | 4096 | 1 |  |  |
| `0x0CAEFC` | `$99:AEFC` | ARDY_LIGHTFOOT | 667 | 8192 | 1 |  | `0x0C0021`, `0x0C0078` +2 |
| `0x0CB197` | `$99:B197` | ARDY_LIGHTFOOT | 214 | 4096 | 1 |  | `0x0C00C9`, `0x0C012C` +1 |
| `0x0CB26D` | `$99:B26D` | ARDY_LIGHTFOOT | 119 | 4096 | 1 | 4bpp |  |
| `0x0CB2E4` | `$99:B2E4` | ARDY_LIGHTFOOT | 772 | 4096 | 1 | 4bpp | `0x0C0153`, `0x0C0171` +4 |
| `0x0CB5E8` | `$99:B5E8` | ARDY_LIGHTFOOT | 636 | 4096 | 1 |  |  |
| `0x0CB864` | `$99:B864` | ARDY_LIGHTFOOT | 175 | 4096 | 1 |  |  |
| `0x0CB913` | `$99:B913` | ARDY_LIGHTFOOT | 150 | 4096 | 1 |  |  |
| `0x0CB9A9` | `$99:B9A9` | ARDY_LIGHTFOOT | 1130 | 8192 | 1 |  | `0x0C003F` |
| `0x0CBE13` | `$99:BE13` | ARDY_LIGHTFOOT | 2027 | 8192 | 1 |  | `0x0C0030`, `0x0C0042` +3 |
| `0x0CC5FE` | `$99:C5FE` | ARDY_LIGHTFOOT | 1159 | 8192 | 1 |  | `0x0C0045` |
| `0x0CCA85` | `$99:CA85` | ARDY_LIGHTFOOT | 3294 | 8192 | 1 | 4bpp | `0x0C0048` |
| `0x0CD763` | `$99:D763` | ARDY_LIGHTFOOT | 571 | 4096 | 1 |  | `0x0C00E7`, `0x0C00EA` +2 |
| `0x0CD99E` | `$99:D99E` | ARDY_LIGHTFOOT | 454 | 4096 | 1 |  |  |
| `0x0CDB64` | `$99:DB64` | ARDY_LIGHTFOOT | 1566 | 8192 | 1 |  | `0x0C004B` |
| `0x0CE182` | `$99:E182` | ARDY_LIGHTFOOT | 581 | 4096 | 1 |  | `0x0C00F3` |
| `0x0CE3C7` | `$99:E3C7` | ARDY_LIGHTFOOT | 72 | 4096 | 1 |  |  |
| `0x0CE40F` | `$99:E40F` | ARDY_LIGHTFOOT | 384 | 4096 | 1 | 4bpp | `0x0C018F`, `0x0C0192` +3 |
| `0x0CE58F` | `$99:E58F` | ARDY_LIGHTFOOT | 380 | 4096 | 1 |  |  |
| `0x0CE70B` | `$99:E70B` | ARDY_LIGHTFOOT | 834 | 8192 | 1 |  | `0x0C004E` |
| `0x0CEA4D` | `$99:EA4D` | ARDY_LIGHTFOOT | 101 | 4096 | 1 |  | `0x0C00F6` |
| `0x0CEAB2` | `$99:EAB2` | ARDY_LIGHTFOOT | 84 | 4096 | 1 |  |  |
| `0x0CEB06` | `$99:EB06` | ARDY_LIGHTFOOT | 636 | 4096 | 1 |  | `0x0C019E` |
| `0x0CED82` | `$99:ED82` | ARDY_LIGHTFOOT | 640 | 4096 | 1 |  |  |
| `0x0CF002` | `$99:F002` | ARDY_LIGHTFOOT | 584 | 8192 | 1 |  | `0x0C0051`, `0x0C0075` +2 |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
09FE41   288  1024   0B9505   828  2944   0D0812  4914 17472   0D1B44  2961 10528
0D26D5  4059 14432   0D36B0  1332  4736   0D3C47   630  2240   0D3EBD  2268  8064
0D4856  1278  4544   0D4D54  1557  5536   0D5369  2097  7456   0D5B9A  1899  6752
0D6317   846  3008   0D6665  2565  9120   0D706A  1224  4352   0E0CA5  1080  3840
0E1423   540  1920   0E1644   468  1664   0E181D   891  3168   0E1BC1   324  1152
0E2216  3411 12128   0E2F6E   882  3136   0E32E5  2439  8672   0E3C71  2124  7552
0E45C7   639  2272   0E484B   783  2784   0E582C   963  3424   0E5BF4  1809  6432
0E630A   882  3136   0E6681  2223  7904   0E6F35  1602  5696   0E757C   828  2944
0E78BD   738  2624   0E91C9   612  2176   0E9702   891  3168   0E9FF1  2565  9120
0EA9FB  1449  5152   0EAFA9  1629  5792   0EB60B  2925 10400   0EC17D  1998  7104
0EC950  2349  8352   0ED282  2043  7264   0EDA82  6174 21952   0EF2A5  2133  7584
0EFAFF  1224  4352   0F0005  7101 25248   0F1BD5   936  3328   0F1F82  1035  3680
0F2392  3186 11328
```
