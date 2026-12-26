# Breath of Fire (USA)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1572864 bytes (0x180000), no copier header |
| CRC-32 | `C788B696` |
| SHA-1 | `b8a9e3023b92e0f4139428f6d7a9e0f9db70f60e` |
| Mapping | LoROM |
| Listed in "Blocks" below | 683 blocks, 270102 bytes (17 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_BREATH_OF_FIRE_TEXT` | 258 | reads its words at `$80:B976` | 440 | 19341 | 24404 | dialogue |
| `SC_BREATH_OF_FIRE` | 256 | `$80:9075` | 243 | 250847 | 300480 | graphics |
| `SC_SNES_BRR` | 114 | sound chip | 23 | 48294 | 171712 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Graphics: table `$98:8000` (`0x0C0000`), 256 entries of 5 bytes: 24-bit pointer, then the decompressed size on 16 bits, which is `Format2` below. Bit 7 of the bank set: the block is not compressed; those are not listed.
- Texts: 16-bit table at `0x077000`. Entries below 0x120 count from `0x060000`, the others from `0x068000`. The dictionary is at `0x063400`.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x0C0000` | `$98:8000` | 5 | 249 | 243 |

## Not covered

- Maps: no compression was found in them.
- 437 of the 440 texts end exactly where the next one starts; the other three share their end or are followed by unused bytes.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x060000` | `$8C:8000` | BREATH_OF_FIRE_TEXT | 50 | 71 |  |  |  |
| `0x060032` | `$8C:8032` | BREATH_OF_FIRE_TEXT | 23 | 36 |  |  |  |
| `0x060049` | `$8C:8049` | BREATH_OF_FIRE_TEXT | 52 | 70 |  |  |  |
| `0x06007D` | `$8C:807D` | BREATH_OF_FIRE_TEXT | 61 | 70 |  |  |  |
| `0x0600BA` | `$8C:80BA` | BREATH_OF_FIRE_TEXT | 39 | 58 |  |  |  |
| `0x0600E1` | `$8C:80E1` | BREATH_OF_FIRE_TEXT | 15 | 16 |  |  |  |
| `0x0600F0` | `$8C:80F0` | BREATH_OF_FIRE_TEXT | 55 | 71 |  |  |  |
| `0x060127` | `$8C:8127` | BREATH_OF_FIRE_TEXT | 25 | 41 |  |  |  |
| `0x060140` | `$8C:8140` | BREATH_OF_FIRE_TEXT | 43 | 49 |  |  |  |
| `0x06016B` | `$8C:816B` | BREATH_OF_FIRE_TEXT | 52 | 72 |  |  |  |
| `0x06019F` | `$8C:819F` | BREATH_OF_FIRE_TEXT | 50 | 53 |  |  |  |
| `0x0601D1` | `$8C:81D1` | BREATH_OF_FIRE_TEXT | 52 | 74 |  |  |  |
| `0x060205` | `$8C:8205` | BREATH_OF_FIRE_TEXT | 48 | 52 |  |  |  |
| `0x060235` | `$8C:8235` | BREATH_OF_FIRE_TEXT | 50 | 68 |  |  |  |
| `0x060267` | `$8C:8267` | BREATH_OF_FIRE_TEXT | 24 | 36 |  |  |  |
| `0x06027F` | `$8C:827F` | BREATH_OF_FIRE_TEXT | 30 | 63 |  |  |  |
| `0x06029D` | `$8C:829D` | BREATH_OF_FIRE_TEXT | 50 | 72 |  |  |  |
| `0x0602CF` | `$8C:82CF` | BREATH_OF_FIRE_TEXT | 84 | 114 |  |  |  |
| `0x060323` | `$8C:8323` | BREATH_OF_FIRE_TEXT | 21 | 21 |  |  |  |
| `0x060338` | `$8C:8338` | BREATH_OF_FIRE_TEXT | 27 | 35 |  |  |  |
| `0x060353` | `$8C:8353` | BREATH_OF_FIRE_TEXT | 11 | 26 |  |  |  |
| `0x06035E` | `$8C:835E` | BREATH_OF_FIRE_TEXT | 55 | 71 |  |  |  |
| `0x060395` | `$8C:8395` | BREATH_OF_FIRE_TEXT | 61 | 76 |  |  |  |
| `0x0603D2` | `$8C:83D2` | BREATH_OF_FIRE_TEXT | 100 | 112 |  |  |  |
| `0x060436` | `$8C:8436` | BREATH_OF_FIRE_TEXT | 40 | 49 |  |  |  |
| `0x06045E` | `$8C:845E` | BREATH_OF_FIRE_TEXT | 62 | 70 |  |  |  |
| `0x06049C` | `$8C:849C` | BREATH_OF_FIRE_TEXT | 44 | 69 |  |  |  |
| `0x0604C8` | `$8C:84C8` | BREATH_OF_FIRE_TEXT | 6 | 6 |  |  |  |
| `0x0604CE` | `$8C:84CE` | BREATH_OF_FIRE_TEXT | 66 | 70 |  |  |  |
| `0x060510` | `$8C:8510` | BREATH_OF_FIRE_TEXT | 52 | 60 |  |  |  |
| `0x060544` | `$8C:8544` | BREATH_OF_FIRE_TEXT | 60 | 63 |  |  |  |
| `0x060580` | `$8C:8580` | BREATH_OF_FIRE_TEXT | 28 | 32 |  |  |  |
| `0x06059C` | `$8C:859C` | BREATH_OF_FIRE_TEXT | 40 | 57 |  |  |  |
| `0x0605C4` | `$8C:85C4` | BREATH_OF_FIRE_TEXT | 48 | 67 |  |  |  |
| `0x0605F4` | `$8C:85F4` | BREATH_OF_FIRE_TEXT | 77 | 113 |  |  |  |
| `0x060641` | `$8C:8641` | BREATH_OF_FIRE_TEXT | 54 | 63 |  |  |  |
| `0x060677` | `$8C:8677` | BREATH_OF_FIRE_TEXT | 42 | 53 |  |  |  |
| `0x0606A1` | `$8C:86A1` | BREATH_OF_FIRE_TEXT | 38 | 52 |  |  |  |
| `0x0606C7` | `$8C:86C7` | BREATH_OF_FIRE_TEXT | 41 | 65 |  |  |  |
| `0x0606F0` | `$8C:86F0` | BREATH_OF_FIRE_TEXT | 65 | 96 |  |  |  |
| `0x060731` | `$8C:8731` | BREATH_OF_FIRE_TEXT | 53 | 73 |  |  |  |
| `0x060766` | `$8C:8766` | BREATH_OF_FIRE_TEXT | 47 | 64 |  |  |  |
| `0x060795` | `$8C:8795` | BREATH_OF_FIRE_TEXT | 62 | 67 |  |  |  |
| `0x0607D3` | `$8C:87D3` | BREATH_OF_FIRE_TEXT | 62 | 75 |  |  |  |
| `0x060811` | `$8C:8811` | BREATH_OF_FIRE_TEXT | 54 | 63 |  |  |  |
| `0x060847` | `$8C:8847` | BREATH_OF_FIRE_TEXT | 67 | 78 |  |  |  |
| `0x06088A` | `$8C:888A` | BREATH_OF_FIRE_TEXT | 67 | 96 |  |  |  |
| `0x0608CD` | `$8C:88CD` | BREATH_OF_FIRE_TEXT | 45 | 64 |  |  |  |
| `0x0608FA` | `$8C:88FA` | BREATH_OF_FIRE_TEXT | 92 | 118 |  |  |  |
| `0x060956` | `$8C:8956` | BREATH_OF_FIRE_TEXT | 60 | 71 |  |  |  |
| `0x060992` | `$8C:8992` | BREATH_OF_FIRE_TEXT | 21 | 31 |  |  |  |
| `0x0609A7` | `$8C:89A7` | BREATH_OF_FIRE_TEXT | 58 | 65 |  |  |  |
| `0x0609E1` | `$8C:89E1` | BREATH_OF_FIRE_TEXT | 92 | 112 |  |  |  |
| `0x060A3D` | `$8C:8A3D` | BREATH_OF_FIRE_TEXT | 21 | 34 |  |  |  |
| `0x060A52` | `$8C:8A52` | BREATH_OF_FIRE_TEXT | 55 | 66 |  |  |  |
| `0x060A89` | `$8C:8A89` | BREATH_OF_FIRE_TEXT | 72 | 99 |  |  |  |
| `0x060AD1` | `$8C:8AD1` | BREATH_OF_FIRE_TEXT | 40 | 49 |  |  |  |
| `0x060AF9` | `$8C:8AF9` | BREATH_OF_FIRE_TEXT | 59 | 97 |  |  |  |
| `0x060B34` | `$8C:8B34` | BREATH_OF_FIRE_TEXT | 30 | 36 |  |  |  |
| `0x060B52` | `$8C:8B52` | BREATH_OF_FIRE_TEXT | 64 | 72 |  |  |  |
| `0x060B92` | `$8C:8B92` | BREATH_OF_FIRE_TEXT | 102 | 131 |  |  |  |
| `0x060BF8` | `$8C:8BF8` | BREATH_OF_FIRE_TEXT | 57 | 82 |  |  |  |
| `0x060C31` | `$8C:8C31` | BREATH_OF_FIRE_TEXT | 7 | 12 |  |  |  |
| `0x060C38` | `$8C:8C38` | BREATH_OF_FIRE_TEXT | 62 | 74 |  |  |  |
| `0x060C76` | `$8C:8C76` | BREATH_OF_FIRE_TEXT | 56 | 70 |  |  |  |
| `0x060CAE` | `$8C:8CAE` | BREATH_OF_FIRE_TEXT | 56 | 64 |  |  |  |
| `0x060CE6` | `$8C:8CE6` | BREATH_OF_FIRE_TEXT | 31 | 47 |  |  |  |
| `0x060D05` | `$8C:8D05` | BREATH_OF_FIRE_TEXT | 64 | 75 |  |  |  |
| `0x060D45` | `$8C:8D45` | BREATH_OF_FIRE_TEXT | 49 | 59 |  |  |  |
| `0x060D76` | `$8C:8D76` | BREATH_OF_FIRE_TEXT | 69 | 75 |  |  |  |
| `0x060DBB` | `$8C:8DBB` | BREATH_OF_FIRE_TEXT | 23 | 32 |  |  |  |
| `0x060DD2` | `$8C:8DD2` | BREATH_OF_FIRE_TEXT | 24 | 30 |  |  |  |
| `0x060DEA` | `$8C:8DEA` | BREATH_OF_FIRE_TEXT | 21 | 21 |  |  |  |
| `0x060DFF` | `$8C:8DFF` | BREATH_OF_FIRE_TEXT | 24 | 26 |  |  |  |
| `0x060E17` | `$8C:8E17` | BREATH_OF_FIRE_TEXT | 36 | 51 |  |  |  |
| `0x060E3B` | `$8C:8E3B` | BREATH_OF_FIRE_TEXT | 23 | 28 |  |  |  |
| `0x060E52` | `$8C:8E52` | BREATH_OF_FIRE_TEXT | 37 | 54 |  |  |  |
| `0x060E77` | `$8C:8E77` | BREATH_OF_FIRE_TEXT | 48 | 51 |  |  |  |
| `0x060EA7` | `$8C:8EA7` | BREATH_OF_FIRE_TEXT | 41 | 47 |  |  |  |
| `0x060ED0` | `$8C:8ED0` | BREATH_OF_FIRE_TEXT | 51 | 69 |  |  |  |
| `0x060F03` | `$8C:8F03` | BREATH_OF_FIRE_TEXT | 51 | 69 |  |  |  |
| `0x060F36` | `$8C:8F36` | BREATH_OF_FIRE_TEXT | 30 | 37 |  |  |  |
| `0x060F54` | `$8C:8F54` | BREATH_OF_FIRE_TEXT | 33 | 51 |  |  |  |
| `0x060F75` | `$8C:8F75` | BREATH_OF_FIRE_TEXT | 32 | 39 |  |  |  |
| `0x060F95` | `$8C:8F95` | BREATH_OF_FIRE_TEXT | 43 | 66 |  |  |  |
| `0x060FC0` | `$8C:8FC0` | BREATH_OF_FIRE_TEXT | 46 | 65 |  |  |  |
| `0x060FEE` | `$8C:8FEE` | BREATH_OF_FIRE_TEXT | 65 | 76 |  |  |  |
| `0x06102F` | `$8C:902F` | BREATH_OF_FIRE_TEXT | 7 | 12 |  |  |  |
| `0x061036` | `$8C:9036` | BREATH_OF_FIRE_TEXT | 55 | 64 |  |  |  |
| `0x06106D` | `$8C:906D` | BREATH_OF_FIRE_TEXT | 57 | 71 |  |  |  |
| `0x0610A6` | `$8C:90A6` | BREATH_OF_FIRE_TEXT | 35 | 35 |  |  |  |
| `0x0610C9` | `$8C:90C9` | BREATH_OF_FIRE_TEXT | 54 | 73 |  |  |  |
| `0x0610FF` | `$8C:90FF` | BREATH_OF_FIRE_TEXT | 46 | 68 |  |  |  |
| `0x06112D` | `$8C:912D` | BREATH_OF_FIRE_TEXT | 54 | 66 |  |  |  |
| `0x061163` | `$8C:9163` | BREATH_OF_FIRE_TEXT | 58 | 64 |  |  |  |
| `0x06119D` | `$8C:919D` | BREATH_OF_FIRE_TEXT | 49 | 66 |  |  |  |
| `0x0611CE` | `$8C:91CE` | BREATH_OF_FIRE_TEXT | 55 | 74 |  |  |  |
| `0x061205` | `$8C:9205` | BREATH_OF_FIRE_TEXT | 41 | 52 |  |  |  |
| `0x06122E` | `$8C:922E` | BREATH_OF_FIRE_TEXT | 16 | 26 |  |  |  |
| `0x06123E` | `$8C:923E` | BREATH_OF_FIRE_TEXT | 42 | 48 |  |  |  |
| `0x061268` | `$8C:9268` | BREATH_OF_FIRE_TEXT | 45 | 51 |  |  |  |
| `0x061295` | `$8C:9295` | BREATH_OF_FIRE_TEXT | 65 | 71 |  |  |  |
| `0x0612D6` | `$8C:92D6` | BREATH_OF_FIRE_TEXT | 41 | 43 |  |  |  |
| `0x0612FF` | `$8C:92FF` | BREATH_OF_FIRE_TEXT | 36 | 37 |  |  |  |
| `0x061323` | `$8C:9323` | BREATH_OF_FIRE_TEXT | 31 | 37 |  |  |  |
| `0x061342` | `$8C:9342` | BREATH_OF_FIRE_TEXT | 35 | 44 |  |  |  |
| `0x061365` | `$8C:9365` | BREATH_OF_FIRE_TEXT | 187 | 227 |  |  |  |
| `0x061420` | `$8C:9420` | BREATH_OF_FIRE_TEXT | 82 | 106 |  |  |  |
| `0x061472` | `$8C:9472` | BREATH_OF_FIRE_TEXT | 46 | 55 |  |  |  |
| `0x0614A0` | `$8C:94A0` | BREATH_OF_FIRE_TEXT | 30 | 40 |  |  |  |
| `0x0614BE` | `$8C:94BE` | BREATH_OF_FIRE_TEXT | 50 | 74 |  |  |  |
| `0x0614F0` | `$8C:94F0` | BREATH_OF_FIRE_TEXT | 39 | 51 |  |  |  |
| `0x061517` | `$8C:9517` | BREATH_OF_FIRE_TEXT | 34 | 52 |  |  |  |
| `0x061539` | `$8C:9539` | BREATH_OF_FIRE_TEXT | 40 | 52 |  |  |  |
| `0x061561` | `$8C:9561` | BREATH_OF_FIRE_TEXT | 25 | 26 |  |  |  |
| `0x06157A` | `$8C:957A` | BREATH_OF_FIRE_TEXT | 8 | 19 |  |  |  |
| `0x061582` | `$8C:9582` | BREATH_OF_FIRE_TEXT | 44 | 51 |  |  |  |
| `0x0615AE` | `$8C:95AE` | BREATH_OF_FIRE_TEXT | 76 | 108 |  |  |  |
| `0x0615FA` | `$8C:95FA` | BREATH_OF_FIRE_TEXT | 63 | 74 |  |  |  |
| `0x061639` | `$8C:9639` | BREATH_OF_FIRE_TEXT | 93 | 121 |  |  |  |
| `0x061696` | `$8C:9696` | BREATH_OF_FIRE_TEXT | 108 | 128 |  |  |  |
| `0x061702` | `$8C:9702` | BREATH_OF_FIRE_TEXT | 55 | 63 |  |  |  |
| `0x061739` | `$8C:9739` | BREATH_OF_FIRE_TEXT | 32 | 40 |  |  |  |
| `0x061759` | `$8C:9759` | BREATH_OF_FIRE_TEXT | 68 | 92 |  |  |  |
| `0x06179D` | `$8C:979D` | BREATH_OF_FIRE_TEXT | 28 | 41 |  |  |  |
| `0x0617B9` | `$8C:97B9` | BREATH_OF_FIRE_TEXT | 61 | 68 |  |  |  |
| `0x0617F6` | `$8C:97F6` | BREATH_OF_FIRE_TEXT | 52 | 71 |  |  |  |
| `0x06182A` | `$8C:982A` | BREATH_OF_FIRE_TEXT | 37 | 51 |  |  |  |
| `0x06184F` | `$8C:984F` | BREATH_OF_FIRE_TEXT | 15 | 29 |  |  |  |
| `0x06185E` | `$8C:985E` | BREATH_OF_FIRE_TEXT | 33 | 42 |  |  |  |
| `0x06187F` | `$8C:987F` | BREATH_OF_FIRE_TEXT | 34 | 41 |  |  |  |
| `0x0618A1` | `$8C:98A1` | BREATH_OF_FIRE_TEXT | 177 | 253 |  |  |  |
| `0x061952` | `$8C:9952` | BREATH_OF_FIRE_TEXT | 38 | 58 |  |  |  |
| `0x061978` | `$8C:9978` | BREATH_OF_FIRE_TEXT | 37 | 47 |  |  |  |
| `0x06199D` | `$8C:999D` | BREATH_OF_FIRE_TEXT | 54 | 97 |  |  |  |
| `0x0619D3` | `$8C:99D3` | BREATH_OF_FIRE_TEXT | 32 | 63 |  |  |  |
| `0x0619F3` | `$8C:99F3` | BREATH_OF_FIRE_TEXT | 38 | 71 |  |  |  |
| `0x0619F7` | `$8C:99F7` | BREATH_OF_FIRE_TEXT | 34 | 60 |  |  |  |
| `0x061A19` | `$8C:9A19` | BREATH_OF_FIRE_TEXT | 29 | 35 |  |  |  |
| `0x061A36` | `$8C:9A36` | BREATH_OF_FIRE_TEXT | 39 | 40 |  |  |  |
| `0x061A5D` | `$8C:9A5D` | BREATH_OF_FIRE_TEXT | 7 | 11 |  |  |  |
| `0x061A64` | `$8C:9A64` | BREATH_OF_FIRE_TEXT | 28 | 47 |  |  |  |
| `0x061A80` | `$8C:9A80` | BREATH_OF_FIRE_TEXT | 37 | 67 |  |  |  |
| `0x061AA5` | `$8C:9AA5` | BREATH_OF_FIRE_TEXT | 31 | 40 |  |  |  |
| `0x061AC4` | `$8C:9AC4` | BREATH_OF_FIRE_TEXT | 7 | 8 |  |  |  |
| `0x061ACB` | `$8C:9ACB` | BREATH_OF_FIRE_TEXT | 28 | 38 |  |  |  |
| `0x061AE7` | `$8C:9AE7` | BREATH_OF_FIRE_TEXT | 21 | 22 |  |  |  |
| `0x061AFC` | `$8C:9AFC` | BREATH_OF_FIRE_TEXT | 9 | 10 |  |  |  |
| `0x061B05` | `$8C:9B05` | BREATH_OF_FIRE_TEXT | 39 | 50 |  |  |  |
| `0x061B2C` | `$8C:9B2C` | BREATH_OF_FIRE_TEXT | 56 | 71 |  |  |  |
| `0x061B64` | `$8C:9B64` | BREATH_OF_FIRE_TEXT | 143 | 170 |  |  |  |
| `0x061BF3` | `$8C:9BF3` | BREATH_OF_FIRE_TEXT | 38 | 46 |  |  |  |
| `0x061C19` | `$8C:9C19` | BREATH_OF_FIRE_TEXT | 174 | 216 |  |  |  |
| `0x061CC7` | `$8C:9CC7` | BREATH_OF_FIRE_TEXT | 28 | 41 |  |  |  |
| `0x061CE3` | `$8C:9CE3` | BREATH_OF_FIRE_TEXT | 32 | 39 |  |  |  |
| `0x061D03` | `$8C:9D03` | BREATH_OF_FIRE_TEXT | 48 | 62 |  |  |  |
| `0x061D33` | `$8C:9D33` | BREATH_OF_FIRE_TEXT | 7 | 13 |  |  |  |
| `0x061D3A` | `$8C:9D3A` | BREATH_OF_FIRE_TEXT | 53 | 57 |  |  |  |
| `0x061D6F` | `$8C:9D6F` | BREATH_OF_FIRE_TEXT | 24 | 29 |  |  |  |
| `0x061D87` | `$8C:9D87` | BREATH_OF_FIRE_TEXT | 73 | 91 |  |  |  |
| `0x061D9C` | `$8C:9D9C` | BREATH_OF_FIRE_TEXT | 52 | 68 |  |  |  |
| `0x061DD0` | `$8C:9DD0` | BREATH_OF_FIRE_TEXT | 46 | 54 |  |  |  |
| `0x061DFE` | `$8C:9DFE` | BREATH_OF_FIRE_TEXT | 31 | 37 |  |  |  |
| `0x061E1D` | `$8C:9E1D` | BREATH_OF_FIRE_TEXT | 50 | 69 |  |  |  |
| `0x061E4F` | `$8C:9E4F` | BREATH_OF_FIRE_TEXT | 53 | 66 |  |  |  |
| `0x061E84` | `$8C:9E84` | BREATH_OF_FIRE_TEXT | 40 | 56 |  |  |  |
| `0x061EAC` | `$8C:9EAC` | BREATH_OF_FIRE_TEXT | 40 | 63 |  |  |  |
| `0x061ED4` | `$8C:9ED4` | BREATH_OF_FIRE_TEXT | 52 | 71 |  |  |  |
| `0x061F08` | `$8C:9F08` | BREATH_OF_FIRE_TEXT | 59 | 74 |  |  |  |
| `0x061F43` | `$8C:9F43` | BREATH_OF_FIRE_TEXT | 31 | 44 |  |  |  |
| `0x061F62` | `$8C:9F62` | BREATH_OF_FIRE_TEXT | 43 | 52 |  |  |  |
| `0x061F8D` | `$8C:9F8D` | BREATH_OF_FIRE_TEXT | 83 | 93 |  |  |  |
| `0x061FE0` | `$8C:9FE0` | BREATH_OF_FIRE_TEXT | 43 | 50 |  |  |  |
| `0x06200B` | `$8C:A00B` | BREATH_OF_FIRE_TEXT | 57 | 63 |  |  |  |
| `0x062044` | `$8C:A044` | BREATH_OF_FIRE_TEXT | 78 | 109 |  |  |  |
| `0x062092` | `$8C:A092` | BREATH_OF_FIRE_TEXT | 34 | 46 |  |  |  |
| `0x0620B4` | `$8C:A0B4` | BREATH_OF_FIRE_TEXT | 32 | 35 |  |  |  |
| `0x0620D4` | `$8C:A0D4` | BREATH_OF_FIRE_TEXT | 26 | 36 |  |  |  |
| `0x0620EE` | `$8C:A0EE` | BREATH_OF_FIRE_TEXT | 69 | 97 |  |  |  |
| `0x062133` | `$8C:A133` | BREATH_OF_FIRE_TEXT | 12 | 21 |  |  |  |
| `0x06213F` | `$8C:A13F` | BREATH_OF_FIRE_TEXT | 36 | 38 |  |  |  |
| `0x062163` | `$8C:A163` | BREATH_OF_FIRE_TEXT | 37 | 49 |  |  |  |
| `0x062188` | `$8C:A188` | BREATH_OF_FIRE_TEXT | 53 | 60 |  |  |  |
| `0x0621BD` | `$8C:A1BD` | BREATH_OF_FIRE_TEXT | 24 | 24 |  |  |  |
| `0x0621D5` | `$8C:A1D5` | BREATH_OF_FIRE_TEXT | 49 | 58 |  |  |  |
| `0x062206` | `$8C:A206` | BREATH_OF_FIRE_TEXT | 100 | 118 |  |  |  |
| `0x06226A` | `$8C:A26A` | BREATH_OF_FIRE_TEXT | 46 | 66 |  |  |  |
| `0x062298` | `$8C:A298` | BREATH_OF_FIRE_TEXT | 40 | 43 |  |  |  |
| `0x0622C0` | `$8C:A2C0` | BREATH_OF_FIRE_TEXT | 41 | 50 |  |  |  |
| `0x0622E9` | `$8C:A2E9` | BREATH_OF_FIRE_TEXT | 8 | 15 |  |  |  |
| `0x0622F1` | `$8C:A2F1` | BREATH_OF_FIRE_TEXT | 44 | 59 |  |  |  |
| `0x06231D` | `$8C:A31D` | BREATH_OF_FIRE_TEXT | 46 | 52 |  |  |  |
| `0x06234B` | `$8C:A34B` | BREATH_OF_FIRE_TEXT | 48 | 64 |  |  |  |
| `0x06237B` | `$8C:A37B` | BREATH_OF_FIRE_TEXT | 62 | 68 |  |  |  |
| `0x0623B9` | `$8C:A3B9` | BREATH_OF_FIRE_TEXT | 110 | 122 |  |  |  |
| `0x062427` | `$8C:A427` | BREATH_OF_FIRE_TEXT | 43 | 51 |  |  |  |
| `0x062452` | `$8C:A452` | BREATH_OF_FIRE_TEXT | 42 | 51 |  |  |  |
| `0x06247C` | `$8C:A47C` | BREATH_OF_FIRE_TEXT | 85 | 106 |  |  |  |
| `0x0624D1` | `$8C:A4D1` | BREATH_OF_FIRE_TEXT | 17 | 22 |  |  |  |
| `0x0624E2` | `$8C:A4E2` | BREATH_OF_FIRE_TEXT | 53 | 61 |  |  |  |
| `0x062517` | `$8C:A517` | BREATH_OF_FIRE_TEXT | 22 | 27 |  |  |  |
| `0x06252D` | `$8C:A52D` | BREATH_OF_FIRE_TEXT | 172 | 217 |  |  |  |
| `0x0625D9` | `$8C:A5D9` | BREATH_OF_FIRE_TEXT | 28 | 30 |  |  |  |
| `0x0625F5` | `$8C:A5F5` | BREATH_OF_FIRE_TEXT | 4 | 10 |  |  |  |
| `0x0625F9` | `$8C:A5F9` | BREATH_OF_FIRE_TEXT | 49 | 72 |  |  |  |
| `0x06262A` | `$8C:A62A` | BREATH_OF_FIRE_TEXT | 31 | 44 |  |  |  |
| `0x062649` | `$8C:A649` | BREATH_OF_FIRE_TEXT | 105 | 129 |  |  |  |
| `0x0626B2` | `$8C:A6B2` | BREATH_OF_FIRE_TEXT | 77 | 91 |  |  |  |
| `0x0626FF` | `$8C:A6FF` | BREATH_OF_FIRE_TEXT | 54 | 64 |  |  |  |
| `0x062735` | `$8C:A735` | BREATH_OF_FIRE_TEXT | 38 | 52 |  |  |  |
| `0x06275B` | `$8C:A75B` | BREATH_OF_FIRE_TEXT | 63 | 66 |  |  |  |
| `0x06279A` | `$8C:A79A` | BREATH_OF_FIRE_TEXT | 58 | 72 |  |  |  |
| `0x0627D4` | `$8C:A7D4` | BREATH_OF_FIRE_TEXT | 85 | 108 |  |  |  |
| `0x062829` | `$8C:A829` | BREATH_OF_FIRE_TEXT | 48 | 54 |  |  |  |
| `0x062859` | `$8C:A859` | BREATH_OF_FIRE_TEXT | 8 | 18 |  |  |  |
| `0x062861` | `$8C:A861` | BREATH_OF_FIRE_TEXT | 24 | 28 |  |  |  |
| `0x062879` | `$8C:A879` | BREATH_OF_FIRE_TEXT | 122 | 149 |  |  |  |
| `0x0628F3` | `$8C:A8F3` | BREATH_OF_FIRE_TEXT | 41 | 44 |  |  |  |
| `0x06291C` | `$8C:A91C` | BREATH_OF_FIRE_TEXT | 44 | 52 |  |  |  |
| `0x062948` | `$8C:A948` | BREATH_OF_FIRE_TEXT | 44 | 56 |  |  |  |
| `0x062974` | `$8C:A974` | BREATH_OF_FIRE_TEXT | 57 | 70 |  |  |  |
| `0x0629AD` | `$8C:A9AD` | BREATH_OF_FIRE_TEXT | 59 | 61 |  |  |  |
| `0x0629E8` | `$8C:A9E8` | BREATH_OF_FIRE_TEXT | 67 | 70 |  |  |  |
| `0x062A2B` | `$8C:AA2B` | BREATH_OF_FIRE_TEXT | 29 | 29 |  |  |  |
| `0x062A48` | `$8C:AA48` | BREATH_OF_FIRE_TEXT | 59 | 73 |  |  |  |
| `0x062A83` | `$8C:AA83` | BREATH_OF_FIRE_TEXT | 18 | 21 |  |  |  |
| `0x062A95` | `$8C:AA95` | BREATH_OF_FIRE_TEXT | 7 | 7 |  |  |  |
| `0x062A9C` | `$8C:AA9C` | BREATH_OF_FIRE_TEXT | 62 | 65 |  |  |  |
| `0x062ADA` | `$8C:AADA` | BREATH_OF_FIRE_TEXT | 57 | 71 |  |  |  |
| `0x062B13` | `$8C:AB13` | BREATH_OF_FIRE_TEXT | 35 | 43 |  |  |  |
| `0x062B36` | `$8C:AB36` | BREATH_OF_FIRE_TEXT | 56 | 67 |  |  |  |
| `0x062B6E` | `$8C:AB6E` | BREATH_OF_FIRE_TEXT | 60 | 67 |  |  |  |
| `0x062BAA` | `$8C:ABAA` | BREATH_OF_FIRE_TEXT | 23 | 35 |  |  |  |
| `0x062BC1` | `$8C:ABC1` | BREATH_OF_FIRE_TEXT | 3 | 20 |  |  |  |
| `0x062BC4` | `$8C:ABC4` | BREATH_OF_FIRE_TEXT | 19 | 23 |  |  |  |
| `0x062BD7` | `$8C:ABD7` | BREATH_OF_FIRE_TEXT | 83 | 100 |  |  |  |
| `0x062C2A` | `$8C:AC2A` | BREATH_OF_FIRE_TEXT | 11 | 11 |  |  |  |
| `0x062C35` | `$8C:AC35` | BREATH_OF_FIRE_TEXT | 65 | 97 |  |  |  |
| `0x062C76` | `$8C:AC76` | BREATH_OF_FIRE_TEXT | 49 | 73 |  |  |  |
| `0x062CA7` | `$8C:ACA7` | BREATH_OF_FIRE_TEXT | 42 | 54 |  |  |  |
| `0x062CD1` | `$8C:ACD1` | BREATH_OF_FIRE_TEXT | 37 | 45 |  |  |  |
| `0x062CF6` | `$8C:ACF6` | BREATH_OF_FIRE_TEXT | 30 | 41 |  |  |  |
| `0x062D14` | `$8C:AD14` | BREATH_OF_FIRE_TEXT | 45 | 69 |  |  |  |
| `0x062D41` | `$8C:AD41` | BREATH_OF_FIRE_TEXT | 54 | 68 |  |  |  |
| `0x062D77` | `$8C:AD77` | BREATH_OF_FIRE_TEXT | 28 | 45 |  |  |  |
| `0x062D93` | `$8C:AD93` | BREATH_OF_FIRE_TEXT | 79 | 97 |  |  |  |
| `0x062DE2` | `$8C:ADE2` | BREATH_OF_FIRE_TEXT | 67 | 71 |  |  |  |
| `0x062E25` | `$8C:AE25` | BREATH_OF_FIRE_TEXT | 41 | 55 |  |  |  |
| `0x062E4E` | `$8C:AE4E` | BREATH_OF_FIRE_TEXT | 5 | 6 |  |  |  |
| `0x062E53` | `$8C:AE53` | BREATH_OF_FIRE_TEXT | 32 | 38 |  |  |  |
| `0x062E73` | `$8C:AE73` | BREATH_OF_FIRE_TEXT | 45 | 65 |  |  |  |
| `0x062EA0` | `$8C:AEA0` | BREATH_OF_FIRE_TEXT | 43 | 49 |  |  |  |
| `0x062ECB` | `$8C:AECB` | BREATH_OF_FIRE_TEXT | 109 | 138 |  |  |  |
| `0x062F38` | `$8C:AF38` | BREATH_OF_FIRE_TEXT | 14 | 17 |  |  |  |
| `0x062F46` | `$8C:AF46` | BREATH_OF_FIRE_TEXT | 59 | 63 |  |  |  |
| `0x062F81` | `$8C:AF81` | BREATH_OF_FIRE_TEXT | 50 | 63 |  |  |  |
| `0x062FB3` | `$8C:AFB3` | BREATH_OF_FIRE_TEXT | 35 | 48 |  |  |  |
| `0x062FD6` | `$8C:AFD6` | BREATH_OF_FIRE_TEXT | 61 | 72 |  |  |  |
| `0x063013` | `$8C:B013` | BREATH_OF_FIRE_TEXT | 56 | 67 |  |  |  |
| `0x06304B` | `$8C:B04B` | BREATH_OF_FIRE_TEXT | 26 | 35 |  |  |  |
| `0x063065` | `$8C:B065` | BREATH_OF_FIRE_TEXT | 55 | 62 |  |  |  |
| `0x06309C` | `$8C:B09C` | BREATH_OF_FIRE_TEXT | 42 | 48 |  |  |  |
| `0x0630C6` | `$8C:B0C6` | BREATH_OF_FIRE_TEXT | 39 | 50 |  |  |  |
| `0x0630ED` | `$8C:B0ED` | BREATH_OF_FIRE_TEXT | 43 | 49 |  |  |  |
| `0x063118` | `$8C:B118` | BREATH_OF_FIRE_TEXT | 23 | 35 |  |  |  |
| `0x06312F` | `$8C:B12F` | BREATH_OF_FIRE_TEXT | 64 | 65 |  |  |  |
| `0x06316F` | `$8C:B16F` | BREATH_OF_FIRE_TEXT | 21 | 22 |  |  |  |
| `0x063184` | `$8C:B184` | BREATH_OF_FIRE_TEXT | 43 | 48 |  |  |  |
| `0x0631AF` | `$8C:B1AF` | BREATH_OF_FIRE_TEXT | 25 | 35 |  |  |  |
| `0x0631C8` | `$8C:B1C8` | BREATH_OF_FIRE_TEXT | 46 | 60 |  |  |  |
| `0x0631F6` | `$8C:B1F6` | BREATH_OF_FIRE_TEXT | 34 | 48 |  |  |  |
| `0x063218` | `$8C:B218` | BREATH_OF_FIRE_TEXT | 28 | 35 |  |  |  |
| `0x063234` | `$8C:B234` | BREATH_OF_FIRE_TEXT | 18 | 26 |  |  |  |
| `0x063246` | `$8C:B246` | BREATH_OF_FIRE_TEXT | 36 | 51 |  |  |  |
| `0x06326A` | `$8C:B26A` | BREATH_OF_FIRE_TEXT | 64 | 71 |  |  |  |
| `0x0632AA` | `$8C:B2AA` | BREATH_OF_FIRE_TEXT | 25 | 25 |  |  |  |
| `0x0632C3` | `$8C:B2C3` | BREATH_OF_FIRE_TEXT | 94 | 107 |  |  |  |
| `0x063321` | `$8C:B321` | BREATH_OF_FIRE_TEXT | 38 | 44 |  |  |  |
| `0x063347` | `$8C:B347` | BREATH_OF_FIRE_TEXT | 38 | 39 |  |  |  |
| `0x06336D` | `$8C:B36D` | BREATH_OF_FIRE_TEXT | 43 | 48 |  |  |  |
| `0x068000` | `$8D:8000` | BREATH_OF_FIRE_TEXT | 18 | 47 |  |  |  |
| `0x068012` | `$8D:8012` | BREATH_OF_FIRE_TEXT | 30 | 37 |  |  |  |
| `0x068030` | `$8D:8030` | BREATH_OF_FIRE_TEXT | 18 | 28 |  |  |  |
| `0x068042` | `$8D:8042` | BREATH_OF_FIRE_TEXT | 13 | 14 |  |  |  |
| `0x06804F` | `$8D:804F` | BREATH_OF_FIRE_TEXT | 40 | 47 |  |  |  |
| `0x068077` | `$8D:8077` | BREATH_OF_FIRE_TEXT | 39 | 39 |  |  |  |
| `0x06809E` | `$8D:809E` | BREATH_OF_FIRE_TEXT | 40 | 47 |  |  |  |
| `0x0680C6` | `$8D:80C6` | BREATH_OF_FIRE_TEXT | 42 | 45 |  |  |  |
| `0x0680F0` | `$8D:80F0` | BREATH_OF_FIRE_TEXT | 55 | 62 |  |  |  |
| `0x068127` | `$8D:8127` | BREATH_OF_FIRE_TEXT | 53 | 59 |  |  |  |
| `0x06815C` | `$8D:815C` | BREATH_OF_FIRE_TEXT | 33 | 41 |  |  |  |
| `0x06817D` | `$8D:817D` | BREATH_OF_FIRE_TEXT | 52 | 58 |  |  |  |
| `0x0681B1` | `$8D:81B1` | BREATH_OF_FIRE_TEXT | 59 | 63 |  |  |  |
| `0x0681EC` | `$8D:81EC` | BREATH_OF_FIRE_TEXT | 44 | 60 |  |  |  |
| `0x068218` | `$8D:8218` | BREATH_OF_FIRE_TEXT | 54 | 57 |  |  |  |
| `0x06824E` | `$8D:824E` | BREATH_OF_FIRE_TEXT | 10 | 20 |  |  |  |
| `0x068258` | `$8D:8258` | BREATH_OF_FIRE_TEXT | 45 | 47 |  |  |  |
| `0x068285` | `$8D:8285` | BREATH_OF_FIRE_TEXT | 66 | 75 |  |  |  |
| `0x0682C7` | `$8D:82C7` | BREATH_OF_FIRE_TEXT | 62 | 69 |  |  |  |
| `0x068305` | `$8D:8305` | BREATH_OF_FIRE_TEXT | 29 | 44 |  |  |  |
| `0x068322` | `$8D:8322` | BREATH_OF_FIRE_TEXT | 62 | 73 |  |  |  |
| `0x068360` | `$8D:8360` | BREATH_OF_FIRE_TEXT | 101 | 118 |  |  |  |
| `0x0683C5` | `$8D:83C5` | BREATH_OF_FIRE_TEXT | 38 | 65 |  |  |  |
| `0x0683EB` | `$8D:83EB` | BREATH_OF_FIRE_TEXT | 38 | 58 |  |  |  |
| `0x068411` | `$8D:8411` | BREATH_OF_FIRE_TEXT | 44 | 45 |  |  |  |
| `0x06843D` | `$8D:843D` | BREATH_OF_FIRE_TEXT | 43 | 45 |  |  |  |
| `0x068468` | `$8D:8468` | BREATH_OF_FIRE_TEXT | 47 | 54 |  |  |  |
| `0x068497` | `$8D:8497` | BREATH_OF_FIRE_TEXT | 39 | 46 |  |  |  |
| `0x0684BE` | `$8D:84BE` | BREATH_OF_FIRE_TEXT | 51 | 70 |  |  |  |
| `0x0684F1` | `$8D:84F1` | BREATH_OF_FIRE_TEXT | 41 | 48 |  |  |  |
| `0x06851A` | `$8D:851A` | BREATH_OF_FIRE_TEXT | 45 | 65 |  |  |  |
| `0x068547` | `$8D:8547` | BREATH_OF_FIRE_TEXT | 36 | 50 |  |  |  |
| `0x06856B` | `$8D:856B` | BREATH_OF_FIRE_TEXT | 45 | 70 |  |  |  |
| `0x068598` | `$8D:8598` | BREATH_OF_FIRE_TEXT | 49 | 65 |  |  |  |
| `0x0685C9` | `$8D:85C9` | BREATH_OF_FIRE_TEXT | 45 | 73 |  |  |  |
| `0x0685F6` | `$8D:85F6` | BREATH_OF_FIRE_TEXT | 73 | 74 |  |  |  |
| `0x06863F` | `$8D:863F` | BREATH_OF_FIRE_TEXT | 49 | 66 |  |  |  |
| `0x068670` | `$8D:8670` | BREATH_OF_FIRE_TEXT | 12 | 16 |  |  |  |
| `0x06867C` | `$8D:867C` | BREATH_OF_FIRE_TEXT | 60 | 71 |  |  |  |
| `0x0686B8` | `$8D:86B8` | BREATH_OF_FIRE_TEXT | 42 | 58 |  |  |  |
| `0x0686E2` | `$8D:86E2` | BREATH_OF_FIRE_TEXT | 33 | 53 |  |  |  |
| `0x068703` | `$8D:8703` | BREATH_OF_FIRE_TEXT | 18 | 33 |  |  |  |
| `0x068715` | `$8D:8715` | BREATH_OF_FIRE_TEXT | 66 | 70 |  |  |  |
| `0x068757` | `$8D:8757` | BREATH_OF_FIRE_TEXT | 33 | 36 |  |  |  |
| `0x068778` | `$8D:8778` | BREATH_OF_FIRE_TEXT | 58 | 64 |  |  |  |
| `0x0687B2` | `$8D:87B2` | BREATH_OF_FIRE_TEXT | 35 | 50 |  |  |  |
| `0x0687D5` | `$8D:87D5` | BREATH_OF_FIRE_TEXT | 22 | 23 |  |  |  |
| `0x0687EB` | `$8D:87EB` | BREATH_OF_FIRE_TEXT | 37 | 51 |  |  |  |
| `0x068810` | `$8D:8810` | BREATH_OF_FIRE_TEXT | 28 | 31 |  |  |  |
| `0x06882C` | `$8D:882C` | BREATH_OF_FIRE_TEXT | 31 | 40 |  |  |  |
| `0x06884B` | `$8D:884B` | BREATH_OF_FIRE_TEXT | 35 | 38 |  |  |  |
| `0x06886E` | `$8D:886E` | BREATH_OF_FIRE_TEXT | 30 | 45 |  |  |  |
| `0x06888C` | `$8D:888C` | BREATH_OF_FIRE_TEXT | 18 | 29 |  |  |  |
| `0x06889E` | `$8D:889E` | BREATH_OF_FIRE_TEXT | 44 | 46 |  |  |  |
| `0x0688CA` | `$8D:88CA` | BREATH_OF_FIRE_TEXT | 16 | 16 |  |  |  |
| `0x0688DA` | `$8D:88DA` | BREATH_OF_FIRE_TEXT | 40 | 52 |  |  |  |
| `0x068902` | `$8D:8902` | BREATH_OF_FIRE_TEXT | 48 | 64 |  |  |  |
| `0x068932` | `$8D:8932` | BREATH_OF_FIRE_TEXT | 31 | 56 |  |  |  |
| `0x068951` | `$8D:8951` | BREATH_OF_FIRE_TEXT | 47 | 64 |  |  |  |
| `0x068980` | `$8D:8980` | BREATH_OF_FIRE_TEXT | 11 | 11 |  |  |  |
| `0x06898B` | `$8D:898B` | BREATH_OF_FIRE_TEXT | 39 | 46 |  |  |  |
| `0x0689B2` | `$8D:89B2` | BREATH_OF_FIRE_TEXT | 60 | 63 |  |  |  |
| `0x0689EE` | `$8D:89EE` | BREATH_OF_FIRE_TEXT | 50 | 64 |  |  |  |
| `0x068A20` | `$8D:8A20` | BREATH_OF_FIRE_TEXT | 22 | 22 |  |  |  |
| `0x068A36` | `$8D:8A36` | BREATH_OF_FIRE_TEXT | 57 | 72 |  |  |  |
| `0x068A6F` | `$8D:8A6F` | BREATH_OF_FIRE_TEXT | 36 | 48 |  |  |  |
| `0x068A93` | `$8D:8A93` | BREATH_OF_FIRE_TEXT | 59 | 64 |  |  |  |
| `0x068ACE` | `$8D:8ACE` | BREATH_OF_FIRE_TEXT | 57 | 69 |  |  |  |
| `0x068B07` | `$8D:8B07` | BREATH_OF_FIRE_TEXT | 51 | 69 |  |  |  |
| `0x068B3A` | `$8D:8B3A` | BREATH_OF_FIRE_TEXT | 37 | 47 |  |  |  |
| `0x068B5F` | `$8D:8B5F` | BREATH_OF_FIRE_TEXT | 51 | 59 |  |  |  |
| `0x068B92` | `$8D:8B92` | BREATH_OF_FIRE_TEXT | 32 | 45 |  |  |  |
| `0x068BB2` | `$8D:8BB2` | BREATH_OF_FIRE_TEXT | 39 | 48 |  |  |  |
| `0x068BD9` | `$8D:8BD9` | BREATH_OF_FIRE_TEXT | 12 | 15 |  |  |  |
| `0x068BE5` | `$8D:8BE5` | BREATH_OF_FIRE_TEXT | 26 | 32 |  |  |  |
| `0x068BFF` | `$8D:8BFF` | BREATH_OF_FIRE_TEXT | 56 | 62 |  |  |  |
| `0x068C37` | `$8D:8C37` | BREATH_OF_FIRE_TEXT | 29 | 35 |  |  |  |
| `0x068C54` | `$8D:8C54` | BREATH_OF_FIRE_TEXT | 63 | 84 |  |  |  |
| `0x068C93` | `$8D:8C93` | BREATH_OF_FIRE_TEXT | 140 | 154 |  |  |  |
| `0x068D1F` | `$8D:8D1F` | BREATH_OF_FIRE_TEXT | 27 | 30 |  |  |  |
| `0x068D3A` | `$8D:8D3A` | BREATH_OF_FIRE_TEXT | 46 | 55 |  |  |  |
| `0x068D68` | `$8D:8D68` | BREATH_OF_FIRE_TEXT | 29 | 47 |  |  |  |
| `0x068D85` | `$8D:8D85` | BREATH_OF_FIRE_TEXT | 19 | 19 |  |  |  |
| `0x068D98` | `$8D:8D98` | BREATH_OF_FIRE_TEXT | 29 | 43 |  |  |  |
| `0x068DB5` | `$8D:8DB5` | BREATH_OF_FIRE_TEXT | 30 | 34 |  |  |  |
| `0x068DD3` | `$8D:8DD3` | BREATH_OF_FIRE_TEXT | 51 | 66 |  |  |  |
| `0x068E06` | `$8D:8E06` | BREATH_OF_FIRE_TEXT | 43 | 55 |  |  |  |
| `0x068E31` | `$8D:8E31` | BREATH_OF_FIRE_TEXT | 50 | 58 |  |  |  |
| `0x068E63` | `$8D:8E63` | BREATH_OF_FIRE_TEXT | 40 | 58 |  |  |  |
| `0x068E8B` | `$8D:8E8B` | BREATH_OF_FIRE_TEXT | 25 | 31 |  |  |  |
| `0x068EA4` | `$8D:8EA4` | BREATH_OF_FIRE_TEXT | 16 | 16 |  |  |  |
| `0x068EB4` | `$8D:8EB4` | BREATH_OF_FIRE_TEXT | 49 | 73 |  |  |  |
| `0x068EE5` | `$8D:8EE5` | BREATH_OF_FIRE_TEXT | 54 | 61 |  |  |  |
| `0x068F1B` | `$8D:8F1B` | BREATH_OF_FIRE_TEXT | 25 | 28 |  |  |  |
| `0x068F34` | `$8D:8F34` | BREATH_OF_FIRE_TEXT | 10 | 11 |  |  |  |
| `0x068F3E` | `$8D:8F3E` | BREATH_OF_FIRE_TEXT | 52 | 78 |  |  |  |
| `0x068F72` | `$8D:8F72` | BREATH_OF_FIRE_TEXT | 19 | 22 |  |  |  |
| `0x068F85` | `$8D:8F85` | BREATH_OF_FIRE_TEXT | 9 | 9 |  |  |  |
| `0x068F8E` | `$8D:8F8E` | BREATH_OF_FIRE_TEXT | 14 | 14 |  |  |  |
| `0x068F9C` | `$8D:8F9C` | BREATH_OF_FIRE_TEXT | 12 | 12 |  |  |  |
| `0x068FA8` | `$8D:8FA8` | BREATH_OF_FIRE_TEXT | 14 | 14 |  |  |  |
| `0x068FB6` | `$8D:8FB6` | BREATH_OF_FIRE_TEXT | 13 | 13 |  |  |  |
| `0x068FC3` | `$8D:8FC3` | BREATH_OF_FIRE_TEXT | 19 | 23 |  |  |  |
| `0x068FD6` | `$8D:8FD6` | BREATH_OF_FIRE_TEXT | 17 | 17 |  |  |  |
| `0x068FE7` | `$8D:8FE7` | BREATH_OF_FIRE_TEXT | 25 | 25 |  |  |  |
| `0x069000` | `$8D:9000` | BREATH_OF_FIRE_TEXT | 43 | 52 |  |  |  |
| `0x06902B` | `$8D:902B` | BREATH_OF_FIRE_TEXT | 19 | 20 |  |  |  |
| `0x06903E` | `$8D:903E` | BREATH_OF_FIRE_TEXT | 4 | 18 |  |  |  |
| `0x069042` | `$8D:9042` | BREATH_OF_FIRE_TEXT | 54 | 56 |  |  |  |
| `0x069078` | `$8D:9078` | BREATH_OF_FIRE_TEXT | 55 | 77 |  |  |  |
| `0x0690AF` | `$8D:90AF` | BREATH_OF_FIRE_TEXT | 14 | 19 |  |  |  |
| `0x0690BD` | `$8D:90BD` | BREATH_OF_FIRE_TEXT | 53 | 62 |  |  |  |
| `0x0690F2` | `$8D:90F2` | BREATH_OF_FIRE_TEXT | 22 | 39 |  |  |  |
| `0x069108` | `$8D:9108` | BREATH_OF_FIRE_TEXT | 16 | 22 |  |  |  |
| `0x069118` | `$8D:9118` | BREATH_OF_FIRE_TEXT | 20 | 32 |  |  |  |
| `0x06912C` | `$8D:912C` | BREATH_OF_FIRE_TEXT | 36 | 37 |  |  |  |
| `0x069150` | `$8D:9150` | BREATH_OF_FIRE_TEXT | 41 | 43 |  |  |  |
| `0x069179` | `$8D:9179` | BREATH_OF_FIRE_TEXT | 44 | 45 |  |  |  |
| `0x0691A5` | `$8D:91A5` | BREATH_OF_FIRE_TEXT | 52 | 75 |  |  |  |
| `0x0691D9` | `$8D:91D9` | BREATH_OF_FIRE_TEXT | 42 | 51 |  |  |  |
| `0x069203` | `$8D:9203` | BREATH_OF_FIRE_TEXT | 10 | 24 |  |  |  |
| `0x06920D` | `$8D:920D` | BREATH_OF_FIRE_TEXT | 45 | 64 |  |  |  |
| `0x06923A` | `$8D:923A` | BREATH_OF_FIRE_TEXT | 23 | 37 |  |  |  |
| `0x069251` | `$8D:9251` | BREATH_OF_FIRE_TEXT | 97 | 128 |  |  |  |
| `0x0692B2` | `$8D:92B2` | BREATH_OF_FIRE_TEXT | 22 | 22 |  |  |  |
| `0x0692C8` | `$8D:92C8` | BREATH_OF_FIRE_TEXT | 34 | 52 |  |  |  |
| `0x0692EA` | `$8D:92EA` | BREATH_OF_FIRE_TEXT | 22 | 36 |  |  |  |
| `0x069311` | `$8D:9311` | BREATH_OF_FIRE_TEXT | 16 | 32 |  |  |  |
| `0x069321` | `$8D:9321` | BREATH_OF_FIRE_TEXT | 34 | 41 |  |  |  |
| `0x069343` | `$8D:9343` | BREATH_OF_FIRE_TEXT | 54 | 68 |  |  |  |
| `0x069379` | `$8D:9379` | BREATH_OF_FIRE_TEXT | 23 | 24 |  |  |  |
| `0x069390` | `$8D:9390` | BREATH_OF_FIRE_TEXT | 37 | 52 |  |  |  |
| `0x0693B5` | `$8D:93B5` | BREATH_OF_FIRE_TEXT | 17 | 25 |  |  |  |
| `0x0693C6` | `$8D:93C6` | BREATH_OF_FIRE_TEXT | 90 | 100 |  |  |  |
| `0x069420` | `$8D:9420` | BREATH_OF_FIRE_TEXT | 35 | 46 |  |  |  |
| `0x069443` | `$8D:9443` | BREATH_OF_FIRE_TEXT | 17 | 21 |  |  |  |
| `0x069454` | `$8D:9454` | BREATH_OF_FIRE_TEXT | 22 | 24 |  |  |  |
| `0x06946A` | `$8D:946A` | BREATH_OF_FIRE_TEXT | 29 | 30 |  |  |  |
| `0x069487` | `$8D:9487` | BREATH_OF_FIRE_TEXT | 32 | 37 |  |  |  |
| `0x0694A7` | `$8D:94A7` | BREATH_OF_FIRE_TEXT | 9 | 12 |  |  |  |
| `0x0694B0` | `$8D:94B0` | BREATH_OF_FIRE_TEXT | 16 | 23 |  |  |  |
| `0x0694C0` | `$8D:94C0` | BREATH_OF_FIRE_TEXT | 51 | 56 |  |  |  |
| `0x0694F3` | `$8D:94F3` | BREATH_OF_FIRE_TEXT | 58 | 64 |  |  |  |
| `0x06952D` | `$8D:952D` | BREATH_OF_FIRE_TEXT | 131 | 157 |  |  |  |
| `0x0695B0` | `$8D:95B0` | BREATH_OF_FIRE_TEXT | 60 | 75 |  |  |  |
| `0x0695EC` | `$8D:95EC` | BREATH_OF_FIRE_TEXT | 10 | 17 |  |  |  |
| `0x0695F6` | `$8D:95F6` | BREATH_OF_FIRE_TEXT | 10 | 17 |  |  |  |
| `0x069600` | `$8D:9600` | BREATH_OF_FIRE_TEXT | 21 | 30 |  |  |  |
| `0x069615` | `$8D:9615` | BREATH_OF_FIRE_TEXT | 10 | 17 |  |  |  |
| `0x06961F` | `$8D:961F` | BREATH_OF_FIRE_TEXT | 10 | 17 |  |  |  |
| `0x069629` | `$8D:9629` | BREATH_OF_FIRE_TEXT | 19 | 26 |  |  |  |
| `0x06963C` | `$8D:963C` | BREATH_OF_FIRE_TEXT | 54 | 61 |  |  |  |
| `0x069672` | `$8D:9672` | BREATH_OF_FIRE_TEXT | 59 | 67 |  |  |  |
| `0x0696AD` | `$8D:96AD` | BREATH_OF_FIRE_TEXT | 45 | 57 |  |  |  |
| `0x0696DA` | `$8D:96DA` | BREATH_OF_FIRE_TEXT | 34 | 47 |  |  |  |
| `0x0696FC` | `$8D:96FC` | BREATH_OF_FIRE_TEXT | 53 | 62 |  |  |  |
| `0x069731` | `$8D:9731` | BREATH_OF_FIRE_TEXT | 19 | 33 |  |  |  |
| `0x069744` | `$8D:9744` | BREATH_OF_FIRE_TEXT | 36 | 47 |  |  |  |
| `0x069768` | `$8D:9768` | BREATH_OF_FIRE_TEXT | 46 | 51 |  |  |  |
| `0x069796` | `$8D:9796` | BREATH_OF_FIRE_TEXT | 26 | 26 |  |  |  |
| `0x0C0500` | `$98:8500` | BREATH_OF_FIRE | 380 | 512 | 512 | 4bpp | `0x0C0000` |
| `0x0C067C` | `$98:867C` | BREATH_OF_FIRE | 287 | 352 | 352 |  | `0x0C0005` |
| `0x0C079B` | `$98:879B` | BREATH_OF_FIRE | 892 | 1024 | 1024 | 4bpp | `0x0C000A` |
| `0x0C0B17` | `$98:8B17` | BREATH_OF_FIRE | 673 | 800 | 800 | 4bpp | `0x0C000F` |
| `0x0C0DB8` | `$98:8DB8` | BREATH_OF_FIRE | 516 | 576 | 576 | 4bpp | `0x0C0014` |
| `0x0C0FBC` | `$98:8FBC` | BREATH_OF_FIRE | 236 | 256 | 256 |  | `0x0C0019` |
| `0x0C10A8` | `$98:90A8` | BREATH_OF_FIRE | 873 | 1024 | 1024 | 4bpp | `0x0C001E` |
| `0x0C1411` | `$98:9411` | BREATH_OF_FIRE | 743 | 864 | 864 | 4bpp | `0x0C0023` |
| `0x0C16F8` | `$98:96F8` | BREATH_OF_FIRE | 1536 | 2016 | 2016 | 4bpp | `0x0C0028` |
| `0x0C1CF8` | `$98:9CF8` | BREATH_OF_FIRE | 765 | 928 | 928 | 4bpp | `0x0C002D` |
| `0x0C1FF5` | `$98:9FF5` | BREATH_OF_FIRE | 1338 | 1536 | 1536 | 4bpp | `0x0C0032` |
| `0x0C252F` | `$98:A52F` | BREATH_OF_FIRE | 2491 | 3072 | 3072 |  | `0x0C0037` |
| `0x0C2EEA` | `$98:AEEA` | BREATH_OF_FIRE | 2855 | 3584 | 3584 | 4bpp | `0x0C003C` |
| `0x0C4211` | `$98:C211` | BREATH_OF_FIRE | 6603 | 7168 | 7168 | 4bpp | `0x0C0046` |
| `0x0C5BDC` | `$98:DBDC` | BREATH_OF_FIRE | 421 | 512 | 512 | 4bpp | `0x0C004B` |
| `0x0C6181` | `$98:E181` | BREATH_OF_FIRE | 1291 | 1536 | 1536 | 4bpp | `0x0C0055` |
| `0x0C668C` | `$98:E68C` | BREATH_OF_FIRE | 679 | 928 | 928 | 4bpp | `0x0C005A` |
| `0x0C6933` | `$98:E933` | BREATH_OF_FIRE | 812 | 864 | 864 | 4bpp | `0x0C005F` |
| `0x0C6C5F` | `$98:EC5F` | BREATH_OF_FIRE | 3919 | 4672 | 4672 | 4bpp | `0x0C0064` |
| `0x0C7BAE` | `$98:FBAE` | BREATH_OF_FIRE | 2682 | 3008 | 3008 | 4bpp | `0x0C0069` |
| `0x0C8628` | `$99:8628` | BREATH_OF_FIRE | 1251 | 1472 | 1472 |  | `0x0C006E` |
| `0x0C8E4B` | `$99:8E4B` | BREATH_OF_FIRE | 851 | 992 | 992 | 4bpp | `0x0C0078` |
| `0x0C919E` | `$99:919E` | BREATH_OF_FIRE | 242 | 384 | 384 |  | `0x0C007D` |
| `0x0C9290` | `$99:9290` | BREATH_OF_FIRE | 1795 | 2048 | 2048 | 4bpp | `0x0C0082` |
| `0x0C9993` | `$99:9993` | BREATH_OF_FIRE | 191 | 192 | 192 |  | `0x0C0087` |
| `0x0C9A52` | `$99:9A52` | BREATH_OF_FIRE | 771 | 1024 | 1024 | 4bpp | `0x0C008C` |
| `0x0C9D55` | `$99:9D55` | BREATH_OF_FIRE | 2286 | 2528 | 2528 | 4bpp | `0x0C0091` |
| `0x0CA643` | `$99:A643` | BREATH_OF_FIRE | 2977 | 3360 | 3360 | 4bpp | `0x0C0096` |
| `0x0CB1E4` | `$99:B1E4` | BREATH_OF_FIRE | 785 | 960 | 960 | 4bpp | `0x0C009B` |
| `0x0CB4F5` | `$99:B4F5` | BREATH_OF_FIRE | 993 | 1024 | 1024 | 4bpp | `0x0C00A0` |
| `0x0CB8D6` | `$99:B8D6` | BREATH_OF_FIRE | 857 | 1024 | 1024 | 4bpp | `0x0C00A5` |
| `0x0CBC2F` | `$99:BC2F` | BREATH_OF_FIRE | 1310 | 1344 | 1344 | 4bpp | `0x0C00AA` |
| `0x0CC14D` | `$99:C14D` | BREATH_OF_FIRE | 908 | 992 | 992 | 4bpp | `0x0C00AF` |
| `0x0CC4D9` | `$99:C4D9` | BREATH_OF_FIRE | 840 | 928 | 928 | 4bpp | `0x0C00B4` |
| `0x0CC821` | `$99:C821` | BREATH_OF_FIRE | 795 | 960 | 960 | 4bpp | `0x0C00B9` |
| `0x0CCB3C` | `$99:CB3C` | BREATH_OF_FIRE | 792 | 1024 | 1024 | 4bpp | `0x0C00BE` |
| `0x0CCE54` | `$99:CE54` | BREATH_OF_FIRE | 861 | 1024 | 1024 | 4bpp | `0x0C00C3` |
| `0x0CD1B1` | `$99:D1B1` | BREATH_OF_FIRE | 249 | 256 | 256 |  | `0x0C00C8` |
| `0x0CD2AA` | `$99:D2AA` | BREATH_OF_FIRE | 690 | 800 | 800 | 4bpp | `0x0C00CD` |
| `0x0CD55C` | `$99:D55C` | BREATH_OF_FIRE | 826 | 1024 | 1024 | 4bpp | `0x0C00D2` |
| `0x0CD896` | `$99:D896` | BREATH_OF_FIRE | 240 | 384 | 384 |  | `0x0C00D7` |
| `0x0CD986` | `$99:D986` | BREATH_OF_FIRE | 203 | 256 | 256 |  | `0x0C00DC` |
| `0x0CDA51` | `$99:DA51` | BREATH_OF_FIRE | 417 | 512 | 512 | 4bpp | `0x0C00E1` |
| `0x0CDBF2` | `$99:DBF2` | BREATH_OF_FIRE | 461 | 576 | 576 | 4bpp | `0x0C00E6` |
| `0x0CDDBF` | `$99:DDBF` | BREATH_OF_FIRE | 412 | 512 | 512 | 4bpp | `0x0C00EB` |
| `0x0CDF5B` | `$99:DF5B` | BREATH_OF_FIRE | 888 | 1024 | 1024 | 4bpp | `0x0C00F0` |
| `0x0CE2D3` | `$99:E2D3` | BREATH_OF_FIRE | 390 | 448 | 448 |  | `0x0C00F5` |
| `0x0CE459` | `$99:E459` | BREATH_OF_FIRE | 822 | 992 | 992 | 4bpp | `0x0C00FA` |
| `0x0CE78F` | `$99:E78F` | BREATH_OF_FIRE | 313 | 352 | 352 |  | `0x0C00FF` |
| `0x0CE8C8` | `$99:E8C8` | BREATH_OF_FIRE | 342 | 384 | 384 |  | `0x0C0104` |
| `0x0CEA1E` | `$99:EA1E` | BREATH_OF_FIRE | 437 | 544 | 544 | 4bpp | `0x0C0109` |
| `0x0CEBD3` | `$99:EBD3` | BREATH_OF_FIRE | 1527 | 1664 | 1664 | 4bpp | `0x0C010E` |
| `0x0CF1CA` | `$99:F1CA` | BREATH_OF_FIRE | 702 | 832 | 832 | 4bpp | `0x0C0113` |
| `0x0CF488` | `$99:F488` | BREATH_OF_FIRE | 281 | 480 | 480 |  | `0x0C0118` |
| `0x0CF5A1` | `$99:F5A1` | BREATH_OF_FIRE | 706 | 960 | 960 | 4bpp | `0x0C011D` |
| `0x0CF863` | `$99:F863` | BREATH_OF_FIRE | 1249 | 1536 | 1536 | 4bpp | `0x0C0122` |
| `0x0CFD44` | `$99:FD44` | BREATH_OF_FIRE | 756 | 896 | 896 | 4bpp | `0x0C0127` |
| `0x0D0038` | `$9A:8038` | BREATH_OF_FIRE | 464 | 544 | 544 | 4bpp | `0x0C012C` |
| `0x0D0208` | `$9A:8208` | BREATH_OF_FIRE | 3387 | 3744 | 3744 | 4bpp | `0x0C0131` |
| `0x0D0F43` | `$9A:8F43` | BREATH_OF_FIRE | 3735 | 3968 | 3968 | 4bpp | `0x0C0136` |
| `0x0D1DDA` | `$9A:9DDA` | BREATH_OF_FIRE | 287 | 352 | 352 |  | `0x0C013B` |
| `0x0D1EF9` | `$9A:9EF9` | BREATH_OF_FIRE | 799 | 992 | 992 | 4bpp | `0x0C0140` |
| `0x0D2218` | `$9A:A218` | BREATH_OF_FIRE | 2868 | 4096 | 4096 | 4bpp | `0x0C0145` |
| `0x0D2D4C` | `$9A:AD4C` | BREATH_OF_FIRE | 868 | 928 | 928 | 4bpp | `0x0C014A` |
| `0x0D30B0` | `$9A:B0B0` | BREATH_OF_FIRE | 776 | 1024 | 1024 | 4bpp | `0x0C014F` |
| `0x0D33B8` | `$9A:B3B8` | BREATH_OF_FIRE | 378 | 512 | 512 | 4bpp | `0x0C0154` |
| `0x0D3532` | `$9A:B532` | BREATH_OF_FIRE | 1781 | 2048 | 2048 | 4bpp | `0x0C0159` |
| `0x0D3C27` | `$9A:BC27` | BREATH_OF_FIRE | 1053 | 1216 | 1216 | 4bpp | `0x0C015E` |
| `0x0D4044` | `$9A:C044` | BREATH_OF_FIRE | 832 | 1024 | 1024 | 4bpp | `0x0C0163` |
| `0x0D4384` | `$9A:C384` | BREATH_OF_FIRE | 830 | 1024 | 1024 | 4bpp | `0x0C0168` |
| `0x0D46C2` | `$9A:C6C2` | BREATH_OF_FIRE | 289 | 384 | 384 |  | `0x0C016D` |
| `0x0D47E3` | `$9A:C7E3` | BREATH_OF_FIRE | 716 | 928 | 928 | 4bpp | `0x0C0172` |
| `0x0D4AAF` | `$9A:CAAF` | BREATH_OF_FIRE | 389 | 480 | 480 |  | `0x0C0177` |
| `0x0D4C34` | `$9A:CC34` | BREATH_OF_FIRE | 1263 | 1472 | 1472 | 4bpp | `0x0C017C` |
| `0x0D5263` | `$9A:D263` | BREATH_OF_FIRE | 229 | 384 | 384 |  | `0x0C0186` |
| `0x0D5348` | `$9A:D348` | BREATH_OF_FIRE | 1397 | 1536 | 1536 | 4bpp | `0x0C018B` |
| `0x0D58BD` | `$9A:D8BD` | BREATH_OF_FIRE | 764 | 896 | 896 | 4bpp | `0x0C0190` |
| `0x0D5BB9` | `$9A:DBB9` | BREATH_OF_FIRE | 365 | 448 | 448 |  | `0x0C0195` |
| `0x0D5D26` | `$9A:DD26` | BREATH_OF_FIRE | 579 | 960 | 960 |  | `0x0C019A` |
| `0x0D5F69` | `$9A:DF69` | BREATH_OF_FIRE | 442 | 512 | 512 | 4bpp | `0x0C019F` |
| `0x0D6123` | `$9A:E123` | BREATH_OF_FIRE | 1733 | 2048 | 2048 | 4bpp | `0x0C01A4` |
| `0x0D67E8` | `$9A:E7E8` | BREATH_OF_FIRE | 939 | 992 | 992 | 4bpp | `0x0C01A9` |
| `0x0D6B93` | `$9A:EB93` | BREATH_OF_FIRE | 293 | 352 | 352 |  | `0x0C01AE` |
| `0x0D6CB8` | `$9A:ECB8` | BREATH_OF_FIRE | 683 | 768 | 768 | 4bpp | `0x0C01B3` |
| `0x0D6F63` | `$9A:EF63` | BREATH_OF_FIRE | 411 | 512 | 512 | 4bpp | `0x0C01B8` |
| `0x0D70FE` | `$9A:F0FE` | BREATH_OF_FIRE | 454 | 480 | 480 |  | `0x0C01BD` |
| `0x0D72C4` | `$9A:F2C4` | BREATH_OF_FIRE | 2079 | 2496 | 2496 | 4bpp | `0x0C01C2` |
| `0x0D7AE3` | `$9A:FAE3` | BREATH_OF_FIRE | 587 | 864 | 864 | 4bpp | `0x0C01C7` |
| `0x0D7D2E` | `$9A:FD2E` | BREATH_OF_FIRE | 377 | 512 | 512 | 4bpp | `0x0C01CC` |
| `0x0D7EA7` | `$9A:FEA7` | BREATH_OF_FIRE | 155 | 160 | 160 |  | `0x0C01D1` |
| `0x0D7F42` | `$9A:FF42` | BREATH_OF_FIRE | 360 | 480 | 480 |  | `0x0C01D6` |
| `0x0D80AA` | `$9B:80AA` | BREATH_OF_FIRE | 343 | 480 | 480 |  | `0x0C01DB` |
| `0x0D8201` | `$9B:8201` | BREATH_OF_FIRE | 417 | 480 | 480 |  | `0x0C01E0` |
| `0x0D83A2` | `$9B:83A2` | BREATH_OF_FIRE | 1354 | 1472 | 1472 |  | `0x0C01E5` |
| `0x0D88EC` | `$9B:88EC` | BREATH_OF_FIRE | 281 | 320 | 320 |  | `0x0C01EA` |
| `0x0D8A05` | `$9B:8A05` | BREATH_OF_FIRE | 124 | 128 | 128 |  | `0x0C01EF` |
| `0x0D8A81` | `$9B:8A81` | BREATH_OF_FIRE | 2051 | 2368 | 2368 | 4bpp | `0x0C01F4` |
| `0x0D9284` | `$9B:9284` | BREATH_OF_FIRE | 410 | 448 | 448 |  | `0x0C01F9` |
| `0x0D941E` | `$9B:941E` | BREATH_OF_FIRE | 440 | 512 | 512 | 4bpp | `0x0C01FE` |
| `0x0D95D6` | `$9B:95D6` | BREATH_OF_FIRE | 190 | 256 | 256 |  | `0x0C0203` |
| `0x0D9694` | `$9B:9694` | BREATH_OF_FIRE | 3004 | 3392 | 3392 | 4bpp | `0x0C0208` |
| `0x0DA270` | `$9B:A270` | BREATH_OF_FIRE | 700 | 832 | 832 | 4bpp | `0x0C0212` |
| `0x0DA52C` | `$9B:A52C` | BREATH_OF_FIRE | 869 | 1024 | 1024 | 4bpp | `0x0C0217` |
| `0x0DA891` | `$9B:A891` | BREATH_OF_FIRE | 221 | 384 | 384 |  | `0x0C021C` |
| `0x0DA96E` | `$9B:A96E` | BREATH_OF_FIRE | 1540 | 1856 | 1856 | 4bpp | `0x0C0221` |
| `0x0DAF72` | `$9B:AF72` | BREATH_OF_FIRE | 1998 | 2848 | 2848 | 4bpp | `0x0C0226` |
| `0x0DB740` | `$9B:B740` | BREATH_OF_FIRE | 913 | 1024 | 1024 | 4bpp | `0x0C022B` |
| `0x0DBAD1` | `$9B:BAD1` | BREATH_OF_FIRE | 709 | 832 | 832 | 4bpp | `0x0C0230` |
| `0x0DBD96` | `$9B:BD96` | BREATH_OF_FIRE | 413 | 448 | 448 |  | `0x0C0235` |
| `0x0DBF33` | `$9B:BF33` | BREATH_OF_FIRE | 444 | 512 | 512 |  | `0x0C023A` |
| `0x0DC0EF` | `$9B:C0EF` | BREATH_OF_FIRE | 871 | 992 | 992 | 4bpp | `0x0C023F` |
| `0x0DC456` | `$9B:C456` | BREATH_OF_FIRE | 438 | 544 | 544 | 4bpp | `0x0C0244` |
| `0x0DC60C` | `$9B:C60C` | BREATH_OF_FIRE | 2270 | 2560 | 2560 | 4bpp | `0x0C0249` |
| `0x0DCEEA` | `$9B:CEEA` | BREATH_OF_FIRE | 844 | 864 | 864 | 4bpp | `0x0C024E` |
| `0x0DD236` | `$9B:D236` | BREATH_OF_FIRE | 1336 | 1504 | 1504 | 4bpp | `0x0C0253` |
| `0x0DD76E` | `$9B:D76E` | BREATH_OF_FIRE | 917 | 1024 | 1024 | 4bpp | `0x0C0258` |
| `0x0DDB03` | `$9B:DB03` | BREATH_OF_FIRE | 669 | 832 | 832 | 4bpp | `0x0C025D` |
| `0x0DDDA0` | `$9B:DDA0` | BREATH_OF_FIRE | 580 | 672 | 672 | 4bpp | `0x0C0262` |
| `0x0DDFE4` | `$9B:DFE4` | BREATH_OF_FIRE | 822 | 1024 | 1024 | 4bpp | `0x0C0267` |
| `0x0DE31A` | `$9B:E31A` | BREATH_OF_FIRE | 432 | 512 | 512 | 4bpp | `0x0C026C` |
| `0x0DE4CA` | `$9B:E4CA` | BREATH_OF_FIRE | 907 | 1024 | 1024 |  | `0x0C0271` |
| `0x0DE855` | `$9B:E855` | BREATH_OF_FIRE | 958 | 1152 | 1152 | 4bpp | `0x0C0276` |
| `0x0DEC13` | `$9B:EC13` | BREATH_OF_FIRE | 462 | 512 | 512 | 4bpp | `0x0C027B` |
| `0x0DEDE1` | `$9B:EDE1` | BREATH_OF_FIRE | 1582 | 2048 | 2048 | 4bpp | `0x0C0280` |
| `0x0DF40F` | `$9B:F40F` | BREATH_OF_FIRE | 442 | 512 | 512 | 4bpp | `0x0C0285` |
| `0x0DF5C9` | `$9B:F5C9` | BREATH_OF_FIRE | 648 | 672 | 672 | 4bpp | `0x0C028A` |
| `0x0DF851` | `$9B:F851` | BREATH_OF_FIRE | 295 | 416 | 416 |  | `0x0C028F` |
| `0x0DF978` | `$9B:F978` | BREATH_OF_FIRE | 157 | 160 | 160 |  | `0x0C0294` |
| `0x0DFA15` | `$9B:FA15` | BREATH_OF_FIRE | 241 | 384 | 384 |  | `0x0C0299` |
| `0x0DFB06` | `$9B:FB06` | BREATH_OF_FIRE | 415 | 512 | 512 | 4bpp | `0x0C029E` |
| `0x0DFCA5` | `$9B:FCA5` | BREATH_OF_FIRE | 466 | 544 | 544 | 4bpp | `0x0C02A3` |
| `0x0DFE77` | `$9B:FE77` | BREATH_OF_FIRE | 449 | 512 | 512 | 4bpp | `0x0C02A8` |
| `0x0E0038` | `$9C:8038` | BREATH_OF_FIRE | 881 | 1024 | 1024 |  | `0x0C02AD` |
| `0x0E03A9` | `$9C:83A9` | BREATH_OF_FIRE | 913 | 992 | 992 | 4bpp | `0x0C02B2` |
| `0x0E073A` | `$9C:873A` | BREATH_OF_FIRE | 344 | 512 | 512 | 4bpp | `0x0C02B7` |
| `0x0E0892` | `$9C:8892` | BREATH_OF_FIRE | 9275 | 11104 | 11104 | 4bpp | `0x0C02BC` |
| `0x0E2CCD` | `$9C:ACCD` | BREATH_OF_FIRE | 300 | 416 | 416 |  | `0x0C02C1` |
| `0x0E2DF9` | `$9C:ADF9` | BREATH_OF_FIRE | 734 | 928 | 928 | 4bpp | `0x0C02C6` |
| `0x0E30D7` | `$9C:B0D7` | BREATH_OF_FIRE | 1328 | 1504 | 1504 | 4bpp | `0x0C02CB` |
| `0x0E3607` | `$9C:B607` | BREATH_OF_FIRE | 376 | 480 | 480 |  | `0x0C02D0` |
| `0x0E377F` | `$9C:B77F` | BREATH_OF_FIRE | 435 | 480 | 480 |  | `0x0C02D5` |
| `0x0E3932` | `$9C:B932` | BREATH_OF_FIRE | 851 | 960 | 960 | 4bpp | `0x0C02DA` |
| `0x0E3C85` | `$9C:BC85` | BREATH_OF_FIRE | 775 | 864 | 864 | 4bpp | `0x0C02DF` |
| `0x0E3F8C` | `$9C:BF8C` | BREATH_OF_FIRE | 724 | 768 | 768 | 4bpp | `0x0C02E4` |
| `0x0E4260` | `$9C:C260` | BREATH_OF_FIRE | 1447 | 1760 | 1760 | 4bpp | `0x0C02E9` |
| `0x0E4807` | `$9C:C807` | BREATH_OF_FIRE | 849 | 992 | 992 | 4bpp | `0x0C02EE` |
| `0x0E4B58` | `$9C:CB58` | BREATH_OF_FIRE | 859 | 1024 | 1024 | 4bpp | `0x0C02F3` |
| `0x0E4EB3` | `$9C:CEB3` | BREATH_OF_FIRE | 755 | 960 | 960 | 4bpp | `0x0C02F8` |
| `0x0E51A6` | `$9C:D1A6` | BREATH_OF_FIRE | 487 | 544 | 544 | 4bpp | `0x0C02FD` |
| `0x0E538D` | `$9C:D38D` | BREATH_OF_FIRE | 857 | 1024 | 1024 | 4bpp | `0x0C0302` |
| `0x0E56E6` | `$9C:D6E6` | BREATH_OF_FIRE | 2310 | 2464 | 2464 | 4bpp | `0x0C0307` |
| `0x0E5FEC` | `$9C:DFEC` | BREATH_OF_FIRE | 837 | 1024 | 1024 | 4bpp | `0x0C030C` |
| `0x0E6331` | `$9C:E331` | BREATH_OF_FIRE | 466 | 544 | 544 | 4bpp | `0x0C0311` |
| `0x0E65A3` | `$9C:E5A3` | BREATH_OF_FIRE | 137 | 192 | 192 |  | `0x0C031B` |
| `0x0E662C` | `$9C:E62C` | BREATH_OF_FIRE | 696 | 896 | 896 | 4bpp | `0x0C0320` |
| `0x0E68E4` | `$9C:E8E4` | BREATH_OF_FIRE | 418 | 480 | 480 |  | `0x0C0325` |
| `0x0E6A86` | `$9C:EA86` | BREATH_OF_FIRE | 228 | 288 | 288 |  | `0x0C032A` |
| `0x0E6B6A` | `$9C:EB6A` | BREATH_OF_FIRE | 5966 | 7168 | 7168 | 4bpp | `0x0C032F` |
| `0x0E82B8` | `$9D:82B8` | BREATH_OF_FIRE | 403 | 512 | 512 |  | `0x0C0334` |
| `0x0E844B` | `$9D:844B` | BREATH_OF_FIRE | 294 | 544 | 544 | 4bpp | `0x0C0339` |
| `0x0E8571` | `$9D:8571` | BREATH_OF_FIRE | 640 | 1024 | 1024 | 4bpp | `0x0C033E` |
| `0x0E87F1` | `$9D:87F1` | BREATH_OF_FIRE | 4372 | 5120 | 5120 | 4bpp | `0x0C0343` |
| `0x0E9905` | `$9D:9905` | BREATH_OF_FIRE | 2319 | 2912 | 2912 | 4bpp | `0x0C0348` |
| `0x0EA214` | `$9D:A214` | BREATH_OF_FIRE | 448 | 480 | 480 |  | `0x0C034D` |
| `0x0EA3D4` | `$9D:A3D4` | BREATH_OF_FIRE | 713 | 992 | 992 | 4bpp | `0x0C0352` |
| `0x0EA69D` | `$9D:A69D` | BREATH_OF_FIRE | 602 | 736 | 736 | 4bpp | `0x0C0357` |
| `0x0EA8F7` | `$9D:A8F7` | BREATH_OF_FIRE | 882 | 1024 | 1024 | 4bpp | `0x0C035C` |
| `0x0EAC69` | `$9D:AC69` | BREATH_OF_FIRE | 597 | 640 | 640 | 4bpp | `0x0C0361` |
| `0x0EAEBE` | `$9D:AEBE` | BREATH_OF_FIRE | 787 | 960 | 960 | 4bpp | `0x0C0366` |
| `0x0EB1D1` | `$9D:B1D1` | BREATH_OF_FIRE | 1322 | 1536 | 1536 | 4bpp | `0x0C036B` |
| `0x0EB6FB` | `$9D:B6FB` | BREATH_OF_FIRE | 437 | 512 | 512 | 4bpp | `0x0C0370` |
| `0x0EB8B0` | `$9D:B8B0` | BREATH_OF_FIRE | 605 | 736 | 736 | 4bpp | `0x0C0375` |
| `0x0EBB0D` | `$9D:BB0D` | BREATH_OF_FIRE | 200 | 320 | 320 |  | `0x0C037A` |
| `0x0EBBD5` | `$9D:BBD5` | BREATH_OF_FIRE | 425 | 448 | 448 |  | `0x0C037F` |
| `0x0EBD7E` | `$9D:BD7E` | BREATH_OF_FIRE | 328 | 448 | 448 |  | `0x0C0384` |
| `0x0EBEC6` | `$9D:BEC6` | BREATH_OF_FIRE | 604 | 768 | 768 | 4bpp | `0x0C0389` |
| `0x0EC122` | `$9D:C122` | BREATH_OF_FIRE | 1148 | 1664 | 1664 | 4bpp | `0x0C038E` |
| `0x0EC59E` | `$9D:C59E` | BREATH_OF_FIRE | 429 | 512 | 512 | 4bpp | `0x0C0393` |
| `0x0EC74B` | `$9D:C74B` | BREATH_OF_FIRE | 221 | 256 | 256 |  | `0x0C0398` |
| `0x0EC828` | `$9D:C828` | BREATH_OF_FIRE | 448 | 512 | 512 | 4bpp | `0x0C039D` |
| `0x0EC9E8` | `$9D:C9E8` | BREATH_OF_FIRE | 649 | 800 | 800 | 4bpp | `0x0C03A2` |
| `0x0ECC71` | `$9D:CC71` | BREATH_OF_FIRE | 643 | 736 | 736 | 4bpp | `0x0C03A7` |
| `0x0ECEF4` | `$9D:CEF4` | BREATH_OF_FIRE | 135 | 288 | 288 |  | `0x0C03AC` |
| `0x0ECF7B` | `$9D:CF7B` | BREATH_OF_FIRE | 262 | 288 | 288 |  | `0x0C03B1` |
| `0x0ED081` | `$9D:D081` | BREATH_OF_FIRE | 123 | 128 | 128 |  | `0x0C03B6` |
| `0x0ED0FC` | `$9D:D0FC` | BREATH_OF_FIRE | 119 | 128 | 128 |  | `0x0C03BB` |
| `0x0ED173` | `$9D:D173` | BREATH_OF_FIRE | 809 | 960 | 960 | 4bpp | `0x0C03C0` |
| `0x0ED49C` | `$9D:D49C` | BREATH_OF_FIRE | 698 | 832 | 832 | 4bpp | `0x0C03C5` |
| `0x0ED756` | `$9D:D756` | BREATH_OF_FIRE | 327 | 384 | 384 |  | `0x0C03CA` |
| `0x0ED89D` | `$9D:D89D` | BREATH_OF_FIRE | 1280 | 1472 | 1472 | 4bpp | `0x0C03CF` |
| `0x0EDD9D` | `$9D:DD9D` | BREATH_OF_FIRE | 414 | 448 | 448 |  | `0x0C03D4` |
| `0x0EDF3B` | `$9D:DF3B` | BREATH_OF_FIRE | 640 | 1024 | 1024 | 4bpp | `0x0C03D9` |
| `0x0EE1BB` | `$9D:E1BB` | BREATH_OF_FIRE | 746 | 896 | 896 | 4bpp | `0x0C03DE` |
| `0x0EE4A5` | `$9D:E4A5` | BREATH_OF_FIRE | 79 | 128 | 128 |  | `0x0C03E3` |
| `0x0EE4F4` | `$9D:E4F4` | BREATH_OF_FIRE | 1240 | 1376 | 1376 | 4bpp | `0x0C03E8` |
| `0x0EE9CC` | `$9D:E9CC` | BREATH_OF_FIRE | 224 | 256 | 256 |  | `0x0C03ED` |
| `0x0EEAAC` | `$9D:EAAC` | BREATH_OF_FIRE | 514 | 576 | 576 | 4bpp | `0x0C03F2` |
| `0x0EECAE` | `$9D:ECAE` | BREATH_OF_FIRE | 355 | 384 | 384 |  | `0x0C03F7` |
| `0x0EEE11` | `$9D:EE11` | BREATH_OF_FIRE | 679 | 768 | 768 | 4bpp | `0x0C03FC` |
| `0x0EF0B8` | `$9D:F0B8` | BREATH_OF_FIRE | 429 | 512 | 512 | 4bpp | `0x0C0401` |
| `0x0EF265` | `$9D:F265` | BREATH_OF_FIRE | 643 | 736 | 736 | 4bpp | `0x0C0406` |
| `0x0EF4E8` | `$9D:F4E8` | BREATH_OF_FIRE | 805 | 1024 | 1024 | 4bpp | `0x0C040B` |
| `0x0EF80D` | `$9D:F80D` | BREATH_OF_FIRE | 239 | 768 | 768 | 4bpp | `0x0C0410` |
| `0x0EF8FC` | `$9D:F8FC` | BREATH_OF_FIRE | 669 | 736 | 736 | 4bpp | `0x0C0415` |
| `0x0EFB99` | `$9D:FB99` | BREATH_OF_FIRE | 831 | 992 | 992 | 4bpp | `0x0C041A` |
| `0x0EFED8` | `$9D:FED8` | BREATH_OF_FIRE | 815 | 896 | 896 | 4bpp | `0x0C041F` |
| `0x0F0207` | `$9E:8207` | BREATH_OF_FIRE | 1250 | 1472 | 1472 | 4bpp | `0x0C0424` |
| `0x0F06E9` | `$9E:86E9` | BREATH_OF_FIRE | 822 | 960 | 960 | 4bpp | `0x0C0429` |
| `0x0F0A1F` | `$9E:8A1F` | BREATH_OF_FIRE | 240 | 384 | 384 |  | `0x0C042E` |
| `0x0F0B0F` | `$9E:8B0F` | BREATH_OF_FIRE | 1620 | 2016 | 2016 | 4bpp | `0x0C0433` |
| `0x0F1163` | `$9E:9163` | BREATH_OF_FIRE | 532 | 768 | 768 | 4bpp | `0x0C0438` |
| `0x0F1377` | `$9E:9377` | BREATH_OF_FIRE | 713 | 1024 | 1024 | 4bpp | `0x0C043D` |
| `0x0F1640` | `$9E:9640` | BREATH_OF_FIRE | 2000 | 2624 | 2624 | 4bpp | `0x0C0442` |
| `0x0F1E10` | `$9E:9E10` | BREATH_OF_FIRE | 5477 | 8192 | 8192 | 4bpp | `0x0C0447` |
| `0x0F3375` | `$9E:B375` | BREATH_OF_FIRE | 2013 | 2560 | 2560 | 4bpp | `0x0C044C` |
| `0x0F3B52` | `$9E:BB52` | BREATH_OF_FIRE | 155 | 192 | 192 |  | `0x0C0451` |
| `0x0F3BED` | `$9E:BBED` | BREATH_OF_FIRE | 236 | 384 | 384 |  | `0x0C0456` |
| `0x0F3CD9` | `$9E:BCD9` | BREATH_OF_FIRE | 149 | 192 | 192 |  | `0x0C045B` |
| `0x0F3D6E` | `$9E:BD6E` | BREATH_OF_FIRE | 825 | 896 | 896 | 4bpp | `0x0C0460` |
| `0x0F40A7` | `$9E:C0A7` | BREATH_OF_FIRE | 161 | 256 | 256 |  | `0x0C0465` |
| `0x0F4148` | `$9E:C148` | BREATH_OF_FIRE | 864 | 896 | 896 | 4bpp | `0x0C046A` |
| `0x0F44A8` | `$9E:C4A8` | BREATH_OF_FIRE | 834 | 1024 | 1024 | 4bpp | `0x0C046F` |
| `0x0F47EA` | `$9E:C7EA` | BREATH_OF_FIRE | 1873 | 2720 | 2720 | 4bpp | `0x0C0474` |
| `0x0F4F3B` | `$9E:CF3B` | BREATH_OF_FIRE | 3028 | 3520 | 3520 | 4bpp | `0x0C0479` |
| `0x0F5B0F` | `$9E:DB0F` | BREATH_OF_FIRE | 2920 | 3808 | 3808 | 4bpp | `0x0C047E` |
| `0x0F6677` | `$9E:E677` | BREATH_OF_FIRE | 376 | 448 | 448 |  | `0x0C0483` |
| `0x0F67EF` | `$9E:E7EF` | BREATH_OF_FIRE | 396 | 512 | 512 | 4bpp | `0x0C0488` |
| `0x0F697B` | `$9E:E97B` | BREATH_OF_FIRE | 7418 | 8192 | 8192 | 4bpp | `0x0C048D` |
| `0x0F8675` | `$9F:8675` | BREATH_OF_FIRE | 675 | 800 | 800 | 4bpp | `0x0C0492` |
| `0x0F8918` | `$9F:8918` | BREATH_OF_FIRE | 666 | 896 | 896 | 4bpp | `0x0C0497` |
| `0x0F8BB2` | `$9F:8BB2` | BREATH_OF_FIRE | 778 | 928 | 928 | 4bpp | `0x0C049C` |
| `0x0F8EBC` | `$9F:8EBC` | BREATH_OF_FIRE | 199 | 256 | 256 |  | `0x0C04A1` |
| `0x0F8F83` | `$9F:8F83` | BREATH_OF_FIRE | 839 | 992 | 992 | 4bpp | `0x0C04A6` |
| `0x0F92CA` | `$9F:92CA` | BREATH_OF_FIRE | 753 | 928 | 928 | 4bpp | `0x0C04AB` |
| `0x0F95BB` | `$9F:95BB` | BREATH_OF_FIRE | 147 | 256 | 256 |  | `0x0C04B0` |
| `0x0F964E` | `$9F:964E` | BREATH_OF_FIRE | 353 | 448 | 448 |  | `0x0C04B5` |
| `0x0F97AF` | `$9F:97AF` | BREATH_OF_FIRE | 1781 | 2112 | 2112 | 4bpp | `0x0C04BA` |
| `0x0F9EA4` | `$9F:9EA4` | BREATH_OF_FIRE | 761 | 928 | 928 | 4bpp | `0x0C04BF` |
| `0x0FA19D` | `$9F:A19D` | BREATH_OF_FIRE | 5031 | 5536 | 5536 | 4bpp | `0x0C04C4` |
| `0x0FB544` | `$9F:B544` | BREATH_OF_FIRE | 665 | 768 | 768 | 4bpp | `0x0C04C9` |
| `0x0FB7DD` | `$9F:B7DD` | BREATH_OF_FIRE | 5731 | 6272 | 6272 | 4bpp | `0x0C04CE` |
| `0x0FCE40` | `$9F:CE40` | BREATH_OF_FIRE | 5886 | 6656 | 6656 | 4bpp | `0x0C04D3` |
| `0x0FE53E` | `$9F:E53E` | BREATH_OF_FIRE | 1249 | 1408 | 1408 | 4bpp | `0x0C04D8` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
010886   297  1056   031D37   648  2304   0505CC   288  1024   057B0B   279   992
089E28  1431  5088   08A3FE  1413  5024   08A983  1134  4032   08ADF1  3321 11808
08BAEA  7272 25856   08D752  9063 32224   08FAB9   981  3488   08FE8E  2979 10592
090A31   783  2784   090D40  3492 12416   091AE4  4599 16352   092CDB  1674  5952
0933E3   477  1696   0935C0   738  2624   0938A2  2538  9024   0942CB  2250  8000
094B95  1647  5856   13B6A7   288  1024   154FF2   702  2496
```
