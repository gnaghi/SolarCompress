# Front Mission Series - Gun Hazard (Japan)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 3145728 bytes (0x300000), no copier header |
| CRC-32 | `FD3FDBAC` |
| SHA-1 | `65da5aea2b08ef8a540a86710d9f97a590184848` |
| Mapping | HiROM |
| Listed in "Blocks" below | 1112 blocks, 1950985 bytes (62 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_GUN_HAZARD` | 165 | `$E9:6FA2` | 1112 | 1950985 | 3907209 | graphics, tilemaps |
| `SC_SNES_BRR` | 114 | sound chip | 69 | 234054 | 832192 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x024F15` | `$C2:4F15` | 7 | 57 | 5 |
| `0x02E856` | `$C2:E856` | 8 | 37 | 6 |
| `0x02F721` | `$C2:F721` | 10 | 5 | 5 |
| `0x07039B` | `$C7:039B` | 4 | 15 | 6 |
| `0x070473` | `$C7:0473` | 8 | 12 | 5 |
| `0x0705FB` | `$C7:05FB` | 8 | 18 | 10 |
| `0x0707A3` | `$C7:07A3` | 8 | 24 | 13 |
| `0x0737BE` | `$C7:37BE` | 3 | 11 | 5 |
| `0x079406` | `$C7:9406` | 16 | 25 | 6 |
| `0x07D400` | `$C7:D400` | 3 | 1112 | 1112 |

## Not covered

- `0x056C00`-`0x06F800` holds scripts and Japanese text, which are not compressed.

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x05F800` | `$C5:F800` | GUN_HAZARD | 2040 | 10112 | 4bpp | `0x07D403` |
| `0x06FA00` | `$C6:FA00` | GUN_HAZARD | 1535 | 2432 | 4bpp | `0x07D400` |
| `0x07E108` | `$C7:E108` | GUN_HAZARD | 7902 | 11392 | 4bpp | `0x07D406` |
| `0x07FFE6` | `$C7:FFE6` | GUN_HAZARD | 26 | 32 |  | `0x07D409` |
| `0x080000` | `$C8:0000` | GUN_HAZARD | 27037 | 32704 |  | `0x0737BE`, `0x07D40C` +1 |
| `0x08699D` | `$C8:699D` | GUN_HAZARD | 27017 | 31360 | 4bpp | `0x07D40F` |
| `0x08D326` | `$C8:D326` | GUN_HAZARD | 10950 | 15904 | 4bpp | `0x07D412` |
| `0x08FDEC` | `$C8:FDEC` | GUN_HAZARD | 530 | 640 | 4bpp | `0x07D415` |
| `0x090000` | `$C9:0000` | GUN_HAZARD | 16873 | 32512 | 4bpp | `0x0737C4`, `0x07D418` +1 |
| `0x0941E9` | `$C9:41E9` | GUN_HAZARD | 16109 | 23552 | 4bpp | `0x07D41B` |
| `0x0980D6` | `$C9:80D6` | GUN_HAZARD | 16107 | 23552 | 4bpp | `0x07D41E` |
| `0x09BFC1` | `$C9:BFC1` | GUN_HAZARD | 16087 | 23552 | 4bpp | `0x07D421` |
| `0x09FE98` | `$C9:FE98` | GUN_HAZARD | 358 | 2050 |  | `0x07D424` |
| `0x0A0000` | `$CA:0000` | GUN_HAZARD | 11644 | 15808 | 4bpp | `0x07D427`, `0x0703D3` +2 |
| `0x0A2D7C` | `$CA:2D7C` | GUN_HAZARD | 10758 | 15904 | 4bpp | `0x07D42A` |
| `0x0A5782` | `$CA:5782` | GUN_HAZARD | 10435 | 14496 | 4bpp | `0x07D42D` |
| `0x0A8045` | `$CA:8045` | GUN_HAZARD | 10386 | 13856 | 4bpp | `0x07D430` |
| `0x0AA8D7` | `$CA:A8D7` | GUN_HAZARD | 9807 | 13728 | 4bpp | `0x07D433` |
| `0x0ACF26` | `$CA:CF26` | GUN_HAZARD | 9605 | 11936 | 4bpp | `0x07D436` |
| `0x0AF4AB` | `$CA:F4AB` | GUN_HAZARD | 2901 | 11599 | 4bpp | `0x07D439` |
| `0x0B0000` | `$CB:0000` | GUN_HAZARD | 9583 | 15520 | 4bpp | `0x0737CA`, `0x0737D0` +1 |
| `0x0B256F` | `$CB:256F` | GUN_HAZARD | 9480 | 11392 | 4bpp | `0x07D43F` |
| `0x0B4A77` | `$CB:4A77` | GUN_HAZARD | 9473 | 25443 | 4bpp | `0x07D442` |
| `0x0B6F78` | `$CB:6F78` | GUN_HAZARD | 9218 | 14880 | 4bpp | `0x07D445` |
| `0x0B937A` | `$CB:937A` | GUN_HAZARD | 9164 | 21549 | 4bpp | `0x07D448` |
| `0x0BB746` | `$CB:B746` | GUN_HAZARD | 9093 | 14336 | 4bpp | `0x07D44B` |
| `0x0BDACB` | `$CB:DACB` | GUN_HAZARD | 9002 | 11488 | 4bpp | `0x07D44E` |
| `0x0BFDF5` | `$CB:FDF5` | GUN_HAZARD | 523 | 1024 | 4bpp | `0x07D451` |
| `0x0C0000` | `$CC:0000` | GUN_HAZARD | 9001 | 11424 | 4bpp | `0x0737D6`, `0x07D454` +1 |
| `0x0C2329` | `$CC:2329` | GUN_HAZARD | 8973 | 15296 | 4bpp | `0x07D457` |
| `0x0C4636` | `$CC:4636` | GUN_HAZARD | 8953 | 15904 | 4bpp | `0x07D45A` |
| `0x0C692F` | `$CC:692F` | GUN_HAZARD | 8796 | 11616 | 4bpp | `0x07D45D` |
| `0x0C8B8B` | `$CC:8B8B` | GUN_HAZARD | 8780 | 12544 | 4bpp | `0x07D460` |
| `0x0CADD7` | `$CC:ADD7` | GUN_HAZARD | 8748 | 12096 | 4bpp | `0x07D463` |
| `0x0CD003` | `$CC:D003` | GUN_HAZARD | 8724 | 21507 | 4bpp | `0x07D466` |
| `0x0CF217` | `$CC:F217` | GUN_HAZARD | 3561 | 4128 | 4bpp | `0x07D469` |
| `0x0D0000` | `$CD:0000` | GUN_HAZARD | 8639 | 15424 | 4bpp | `0x07D46C`, `0x02E876` +5 |
| `0x0D21BF` | `$CD:21BF` | GUN_HAZARD | 8618 | 15424 | 4bpp | `0x07D46F` |
| `0x0D4369` | `$CD:4369` | GUN_HAZARD | 8513 | 14496 | 4bpp | `0x07D472` |
| `0x0D64AA` | `$CD:64AA` | GUN_HAZARD | 8486 | 14560 | 4bpp | `0x07D475` |
| `0x0D85D0` | `$CD:85D0` | GUN_HAZARD | 8393 | 18269 | 4bpp | `0x07D478` |
| `0x0DA699` | `$CD:A699` | GUN_HAZARD | 8316 | 20589 | 4bpp | `0x07D47B` |
| `0x0DC715` | `$CD:C715` | GUN_HAZARD | 8298 | 14880 | 4bpp | `0x07D47E` |
| `0x0DE77F` | `$CD:E77F` | GUN_HAZARD | 6250 | 10112 | 4bpp | `0x07D481` |
| `0x0DFFE9` | `$CD:FFE9` | GUN_HAZARD | 23 | 32 |  | `0x07D484` |
| `0x0E0000` | `$CE:0000` | GUN_HAZARD | 8183 | 10944 | 4bpp | `0x0737DC`, `0x07D487` +1 |
| `0x0E1FF7` | `$CE:1FF7` | GUN_HAZARD | 8141 | 11648 | 4bpp | `0x07D48A` |
| `0x0E3FC4` | `$CE:3FC4` | GUN_HAZARD | 8136 | 15872 | 4bpp | `0x07D48D` |
| `0x0E5F8C` | `$CE:5F8C` | GUN_HAZARD | 8088 | 12064 | 4bpp | `0x07D490` |
| `0x0E7F24` | `$CE:7F24` | GUN_HAZARD | 7965 | 15232 | 4bpp | `0x07D493` |
| `0x0E9E41` | `$CE:9E41` | GUN_HAZARD | 7951 | 11072 | 4bpp | `0x07D496` |
| `0x0EBD50` | `$CE:BD50` | GUN_HAZARD | 7867 | 11584 | 4bpp | `0x07D499` |
| `0x0EDC0B` | `$CE:DC0B` | GUN_HAZARD | 7858 | 11040 | 4bpp | `0x07D49C` |
| `0x0EFABD` | `$CE:FABD` | GUN_HAZARD | 1344 | 2155 |  | `0x07D49F` |
| `0x0F0000` | `$CF:0000` | GUN_HAZARD | 7857 | 12512 | 4bpp | `0x07D4A2` |
| `0x0F1EB1` | `$CF:1EB1` | GUN_HAZARD | 7848 | 12736 | 4bpp | `0x07D4A5` |
| `0x0F3D59` | `$CF:3D59` | GUN_HAZARD | 7814 | 11872 | 4bpp | `0x07D4A8` |
| `0x0F5BDF` | `$CF:5BDF` | GUN_HAZARD | 7784 | 12768 | 4bpp | `0x07D4AB` |
| `0x0F7A47` | `$CF:7A47` | GUN_HAZARD | 7646 | 14368 | 4bpp | `0x07D4AE` |
| `0x0F9825` | `$CF:9825` | GUN_HAZARD | 7554 | 9632 | 4bpp | `0x07D4B1` |
| `0x0FB5A7` | `$CF:B5A7` | GUN_HAZARD | 7504 | 19601 | 4bpp | `0x07D4B4` |
| `0x0FD2F7` | `$CF:D2F7` | GUN_HAZARD | 7499 | 10112 | 4bpp | `0x07D4B7` |
| `0x0FF042` | `$CF:F042` | GUN_HAZARD | 4009 | 5536 | 4bpp | `0x07D4BA` |
| `0x0FFFEB` | `$CF:FFEB` | GUN_HAZARD | 19 | 16 |  | `0x07D4BD` |
| `0x100000` | `$D0:0000` | GUN_HAZARD | 7469 | 18083 | 4bpp | `0x07D4C0`, `0x024F3F` +7 |
| `0x101D2D` | `$D0:1D2D` | GUN_HAZARD | 7439 | 12768 | 4bpp | `0x07D4C3` |
| `0x103A3C` | `$D0:3A3C` | GUN_HAZARD | 7417 | 10720 | 4bpp | `0x07D4C6` |
| `0x105735` | `$D0:5735` | GUN_HAZARD | 7305 | 20311 | 4bpp | `0x07D4C9` |
| `0x1073BE` | `$D0:73BE` | GUN_HAZARD | 7260 | 17061 | 4bpp | `0x07D4CC` |
| `0x10901A` | `$D0:901A` | GUN_HAZARD | 7178 | 8616 |  | `0x07D4CF` |
| `0x10AC24` | `$D0:AC24` | GUN_HAZARD | 7072 | 8064 | 4bpp | `0x07D4D2` |
| `0x10C7C4` | `$D0:C7C4` | GUN_HAZARD | 7072 | 21569 | 4bpp | `0x07D4D5` |
| `0x10E364` | `$D0:E364` | GUN_HAZARD | 7061 | 21159 | 4bpp | `0x07D4D8` |
| `0x10FEF9` | `$D0:FEF9` | GUN_HAZARD | 259 | 1794 |  | `0x07D4DB` |
| `0x110000` | `$D1:0000` | GUN_HAZARD | 7004 | 12800 | 4bpp | `0x07D4DE`, `0x070853` +1 |
| `0x111B5C` | `$D1:1B5C` | GUN_HAZARD | 6922 | 8192 | 4bpp | `0x07D4E1` |
| `0x113666` | `$D1:3666` | GUN_HAZARD | 6847 | 15515 | 4bpp | `0x07D4E4` |
| `0x115125` | `$D1:5125` | GUN_HAZARD | 6805 | 10752 | 4bpp | `0x07D4E7` |
| `0x116BBA` | `$D1:6BBA` | GUN_HAZARD | 6789 | 13472 | 4bpp | `0x07D4EA` |
| `0x11863F` | `$D1:863F` | GUN_HAZARD | 6750 | 11264 | 4bpp | `0x07D4ED` |
| `0x11A09D` | `$D1:A09D` | GUN_HAZARD | 6706 | 22830 | 4bpp | `0x07D4F0` |
| `0x11BACF` | `$D1:BACF` | GUN_HAZARD | 6639 | 9568 | 4bpp | `0x07D4F3` |
| `0x11D4BE` | `$D1:D4BE` | GUN_HAZARD | 6620 | 11392 | 4bpp | `0x07D4F6` |
| `0x11EE9A` | `$D1:EE9A` | GUN_HAZARD | 4449 | 7808 | 4bpp | `0x07D4F9` |
| `0x11FFFB` | `$D1:FFFB` | GUN_HAZARD | 5 | 2 |  | `0x07D4FC` |
| `0x120000` | `$D2:0000` | GUN_HAZARD | 6590 | 14873 | 4bpp | `0x07D4FF`, `0x070643` +2 |
| `0x1219BE` | `$D2:19BE` | GUN_HAZARD | 6486 | 12704 | 4bpp | `0x07D502` |
| `0x123314` | `$D2:3314` | GUN_HAZARD | 6424 | 9888 | 4bpp | `0x07D505` |
| `0x124C2C` | `$D2:4C2C` | GUN_HAZARD | 6423 | 10592 | 4bpp | `0x07D508` |
| `0x126543` | `$D2:6543` | GUN_HAZARD | 6378 | 15552 | 4bpp | `0x07D50B` |
| `0x127E2D` | `$D2:7E2D` | GUN_HAZARD | 6351 | 13824 | 4bpp | `0x07D50E` |
| `0x1296FC` | `$D2:96FC` | GUN_HAZARD | 6333 | 13073 | 4bpp | `0x07D511` |
| `0x12AFB9` | `$D2:AFB9` | GUN_HAZARD | 6303 | 14377 | 4bpp | `0x07D514` |
| `0x12C858` | `$D2:C858` | GUN_HAZARD | 6086 | 10208 | 4bpp | `0x07D517` |
| `0x12E01E` | `$D2:E01E` | GUN_HAZARD | 5988 | 10880 | 4bpp | `0x07D51A` |
| `0x12F782` | `$D2:F782` | GUN_HAZARD | 2171 | 5408 | 4bpp | `0x07D51D` |
| `0x130000` | `$D3:0000` | GUN_HAZARD | 5963 | 7840 | 4bpp | `0x07D520`, `0x070473` +2 |
| `0x13174B` | `$D3:174B` | GUN_HAZARD | 5898 | 7744 | 4bpp | `0x07D523` |
| `0x132E55` | `$D3:2E55` | GUN_HAZARD | 5722 | 13053 | 4bpp | `0x07D526` |
| `0x1344AF` | `$D3:44AF` | GUN_HAZARD | 5704 | 8160 | 4bpp | `0x07D529` |
| `0x135AF7` | `$D3:5AF7` | GUN_HAZARD | 5673 | 13053 | 4bpp | `0x07D52C` |
| `0x137120` | `$D3:7120` | GUN_HAZARD | 5663 | 16415 | 4bpp | `0x07D52F` |
| `0x13873F` | `$D3:873F` | GUN_HAZARD | 5653 | 9600 | 4bpp | `0x07D532` |
| `0x139D54` | `$D3:9D54` | GUN_HAZARD | 5606 | 6048 | 4bpp | `0x07D535` |
| `0x13B33A` | `$D3:B33A` | GUN_HAZARD | 5562 | 8192 | 4bpp | `0x07D538` |
| `0x13C8F4` | `$D3:C8F4` | GUN_HAZARD | 5550 | 15453 | 4bpp | `0x07D53B` |
| `0x13DEA2` | `$D3:DEA2` | GUN_HAZARD | 5460 | 6656 | 4bpp | `0x07D53E` |
| `0x13F3F6` | `$D3:F3F6` | GUN_HAZARD | 3077 | 5280 | 4bpp | `0x07D541` |
| `0x140000` | `$D4:0000` | GUN_HAZARD | 5351 | 7744 | 4bpp | `0x07D544`, `0x024FE7` +7 |
| `0x1414E7` | `$D4:14E7` | GUN_HAZARD | 5343 | 7264 | 4bpp | `0x07D547` |
| `0x1429C6` | `$D4:29C6` | GUN_HAZARD | 5291 | 13533 | 4bpp | `0x07D54A` |
| `0x143E71` | `$D4:3E71` | GUN_HAZARD | 5192 | 6336 | 4bpp | `0x07D54D` |
| `0x1452B9` | `$D4:52B9` | GUN_HAZARD | 5187 | 19643 | 4bpp | `0x07D550` |
| `0x1466FC` | `$D4:66FC` | GUN_HAZARD | 5169 | 6976 | 4bpp | `0x07D553` |
| `0x147B2D` | `$D4:7B2D` | GUN_HAZARD | 5144 | 17547 |  | `0x07D556` |
| `0x148F45` | `$D4:8F45` | GUN_HAZARD | 5143 | 16430 | 4bpp | `0x07D559` |
| `0x14A35C` | `$D4:A35C` | GUN_HAZARD | 5111 | 21301 | 4bpp | `0x07D55C` |
| `0x14B753` | `$D4:B753` | GUN_HAZARD | 5106 | 20583 | 4bpp | `0x07D55F` |
| `0x14CB45` | `$D4:CB45` | GUN_HAZARD | 5087 | 5984 | 4bpp | `0x07D562` |
| `0x14DF24` | `$D4:DF24` | GUN_HAZARD | 5076 | 6400 | 4bpp | `0x07D565` |
| `0x14F2F8` | `$D4:F2F8` | GUN_HAZARD | 3328 | 4064 | 4bpp | `0x07D568` |
| `0x150000` | `$D5:0000` | GUN_HAZARD | 4996 | 6048 | 4bpp | `0x07D56B`, `0x0704AB` |
| `0x151384` | `$D5:1384` | GUN_HAZARD | 4976 | 7904 | 4bpp | `0x07D56E` |
| `0x1526F4` | `$D5:26F4` | GUN_HAZARD | 4957 | 5728 | 4bpp | `0x07D571` |
| `0x153A51` | `$D5:3A51` | GUN_HAZARD | 4952 | 7808 | 4bpp | `0x07D574` |
| `0x154DA9` | `$D5:4DA9` | GUN_HAZARD | 4889 | 7296 | 4bpp | `0x07D577` |
| `0x1560C2` | `$D5:60C2` | GUN_HAZARD | 4886 | 7936 | 4bpp | `0x07D57A` |
| `0x1573D8` | `$D5:73D8` | GUN_HAZARD | 4854 | 8192 | 4bpp | `0x07D57D` |
| `0x1586CE` | `$D5:86CE` | GUN_HAZARD | 4720 | 13583 | 4bpp | `0x07D580` |
| `0x15993E` | `$D5:993E` | GUN_HAZARD | 4704 | 8704 | 4bpp | `0x07D583` |
| `0x15AB9E` | `$D5:AB9E` | GUN_HAZARD | 4694 | 6016 | 4bpp | `0x07D586` |
| `0x15BDF4` | `$D5:BDF4` | GUN_HAZARD | 4654 | 13329 | 4bpp | `0x07D589` |
| `0x15D022` | `$D5:D022` | GUN_HAZARD | 4598 | 8832 | 4bpp | `0x07D58C` |
| `0x15E218` | `$D5:E218` | GUN_HAZARD | 4591 | 7136 | 4bpp | `0x07D58F` |
| `0x15F407` | `$D5:F407` | GUN_HAZARD | 3058 | 5824 | 4bpp | `0x07D592` |
| `0x160000` | `$D6:0000` | GUN_HAZARD | 4589 | 7776 | 4bpp | `0x07D595`, `0x0703CB` +1 |
| `0x1611ED` | `$D6:11ED` | GUN_HAZARD | 4567 | 7872 | 4bpp | `0x07D598` |
| `0x1623C4` | `$D6:23C4` | GUN_HAZARD | 4503 | 6880 | 4bpp | `0x07D59B` |
| `0x16355B` | `$D6:355B` | GUN_HAZARD | 4480 | 16163 | 4bpp | `0x07D59E` |
| `0x1646DB` | `$D6:46DB` | GUN_HAZARD | 4479 | 6304 | 4bpp | `0x07D5A1` |
| `0x16585A` | `$D6:585A` | GUN_HAZARD | 4456 | 18277 | 4bpp | `0x07D5A4` |
| `0x1669C2` | `$D6:69C2` | GUN_HAZARD | 4447 | 6048 | 4bpp | `0x07D5A7` |
| `0x167B21` | `$D6:7B21` | GUN_HAZARD | 4437 | 12275 | 4bpp | `0x07D5AA` |
| `0x168C76` | `$D6:8C76` | GUN_HAZARD | 4432 | 13853 | 4bpp | `0x07D5AD` |
| `0x169DC6` | `$D6:9DC6` | GUN_HAZARD | 4412 | 6048 | 4bpp | `0x07D5B0` |
| `0x16AF02` | `$D6:AF02` | GUN_HAZARD | 4410 | 7904 | 4bpp | `0x07D5B3` |
| `0x16C03C` | `$D6:C03C` | GUN_HAZARD | 4395 | 6656 | 4bpp | `0x07D5B6` |
| `0x16D167` | `$D6:D167` | GUN_HAZARD | 4395 | 7008 | 4bpp | `0x07D5B9` |
| `0x16E292` | `$D6:E292` | GUN_HAZARD | 4365 | 5632 | 4bpp | `0x07D5BC` |
| `0x16F39F` | `$D6:F39F` | GUN_HAZARD | 3166 | 4480 | 4bpp | `0x07D5BF` |
| `0x170000` | `$D7:0000` | GUN_HAZARD | 4361 | 11899 | 4bpp | `0x07D5C2`, `0x0707A3` |
| `0x171109` | `$D7:1109` | GUN_HAZARD | 4360 | 7520 | 4bpp | `0x07D5C5` |
| `0x172211` | `$D7:2211` | GUN_HAZARD | 4337 | 5824 | 4bpp | `0x07D5C8` |
| `0x173302` | `$D7:3302` | GUN_HAZARD | 4253 | 7552 | 4bpp | `0x07D5CB` |
| `0x17439F` | `$D7:439F` | GUN_HAZARD | 4244 | 8288 | 4bpp | `0x07D5CE` |
| `0x175433` | `$D7:5433` | GUN_HAZARD | 4218 | 7168 | 4bpp | `0x07D5D1` |
| `0x1764AD` | `$D7:64AD` | GUN_HAZARD | 4192 | 5952 | 4bpp | `0x07D5D4` |
| `0x17750D` | `$D7:750D` | GUN_HAZARD | 4163 | 5984 | 4bpp | `0x07D5D7` |
| `0x178550` | `$D7:8550` | GUN_HAZARD | 4134 | 5312 | 4bpp | `0x07D5DA` |
| `0x179576` | `$D7:9576` | GUN_HAZARD | 4127 | 12549 | 4bpp | `0x07D5DD` |
| `0x17A595` | `$D7:A595` | GUN_HAZARD | 4126 | 6144 | 4bpp | `0x07D5E0` |
| `0x17B5B3` | `$D7:B5B3` | GUN_HAZARD | 4006 | 6656 | 4bpp | `0x07D5E3` |
| `0x17C559` | `$D7:C559` | GUN_HAZARD | 3984 | 13601 | 4bpp | `0x07D5E6` |
| `0x17D4E9` | `$D7:D4E9` | GUN_HAZARD | 3979 | 13197 | 4bpp | `0x07D5E9` |
| `0x17E474` | `$D7:E474` | GUN_HAZARD | 3961 | 5824 | 4bpp | `0x07D5EC` |
| `0x17F3ED` | `$D7:F3ED` | GUN_HAZARD | 3053 | 10945 |  | `0x07D5EF` |
| `0x17FFDA` | `$D7:FFDA` | GUN_HAZARD | 38 | 51 |  | `0x07D5F2` |
| `0x180000` | `$D8:0000` | GUN_HAZARD | 3932 | 5145 |  | `0x07D5F5`, `0x0703B3` +4 |
| `0x180F5C` | `$D8:0F5C` | GUN_HAZARD | 3909 | 5600 |  | `0x07D5F8` |
| `0x181EA1` | `$D8:1EA1` | GUN_HAZARD | 3856 | 4953 |  | `0x07D5FB` |
| `0x182DB1` | `$D8:2DB1` | GUN_HAZARD | 3831 | 7136 | 4bpp | `0x07D5FE` |
| `0x183CA8` | `$D8:3CA8` | GUN_HAZARD | 3825 | 11269 | 4bpp | `0x07D601` |
| `0x184B99` | `$D8:4B99` | GUN_HAZARD | 3788 | 16749 | 4bpp | `0x07D604` |
| `0x185A65` | `$D8:5A65` | GUN_HAZARD | 3774 | 4640 | 4bpp | `0x07D607` |
| `0x186923` | `$D8:6923` | GUN_HAZARD | 3757 | 7232 | 4bpp | `0x07D60A` |
| `0x1877D0` | `$D8:77D0` | GUN_HAZARD | 3729 | 5408 | 4bpp | `0x07D60D` |
| `0x188661` | `$D8:8661` | GUN_HAZARD | 3722 | 5568 | 4bpp | `0x07D610` |
| `0x1894EB` | `$D8:94EB` | GUN_HAZARD | 3719 | 12229 | 4bpp | `0x07D613` |
| `0x18A372` | `$D8:A372` | GUN_HAZARD | 3707 | 4992 | 4bpp | `0x07D616` |
| `0x18B1ED` | `$D8:B1ED` | GUN_HAZARD | 3686 | 5632 | 4bpp | `0x07D619` |
| `0x18C053` | `$D8:C053` | GUN_HAZARD | 3684 | 4855 |  | `0x07D61C` |
| `0x18CEB7` | `$D8:CEB7` | GUN_HAZARD | 3658 | 7957 | 4bpp | `0x07D61F` |
| `0x18DD01` | `$D8:DD01` | GUN_HAZARD | 3656 | 12557 | 4bpp | `0x07D622` |
| `0x18EB49` | `$D8:EB49` | GUN_HAZARD | 3633 | 10949 | 4bpp | `0x07D625` |
| `0x18F97A` | `$D8:F97A` | GUN_HAZARD | 1648 | 2048 | 4bpp | `0x07D628` |
| `0x18FFEA` | `$D8:FFEA` | GUN_HAZARD | 22 | 32 |  | `0x07D62B` |
| `0x190000` | `$D9:0000` | GUN_HAZARD | 3632 | 5664 | 4bpp | `0x07D62E`, `0x0703AB` +1 |
| `0x190E30` | `$D9:0E30` | GUN_HAZARD | 3607 | 6048 | 4bpp | `0x07D631` |
| `0x191C47` | `$D9:1C47` | GUN_HAZARD | 3604 | 7360 | 4bpp | `0x07D634` |
| `0x192A5B` | `$D9:2A5B` | GUN_HAZARD | 3576 | 7977 | 4bpp | `0x07D637` |
| `0x193853` | `$D9:3853` | GUN_HAZARD | 3553 | 4133 |  | `0x07D63A` |
| `0x194634` | `$D9:4634` | GUN_HAZARD | 3542 | 9714 | 4bpp | `0x07D63D` |
| `0x19540A` | `$D9:540A` | GUN_HAZARD | 3527 | 12873 | 4bpp | `0x07D640` |
| `0x1961D1` | `$D9:61D1` | GUN_HAZARD | 3523 | 6016 | 4bpp | `0x07D643` |
| `0x196F94` | `$D9:6F94` | GUN_HAZARD | 3494 | 7540 | 4bpp | `0x07D646` |
| `0x197D3A` | `$D9:7D3A` | GUN_HAZARD | 3417 | 4723 |  | `0x07D649` |
| `0x198A93` | `$D9:8A93` | GUN_HAZARD | 3409 | 5120 | 4bpp | `0x07D64C` |
| `0x1997E4` | `$D9:97E4` | GUN_HAZARD | 3408 | 9651 | 4bpp | `0x07D64F` |
| `0x19A534` | `$D9:A534` | GUN_HAZARD | 3404 | 11269 | 4bpp | `0x07D652` |
| `0x19B280` | `$D9:B280` | GUN_HAZARD | 3386 | 4785 |  | `0x07D655` |
| `0x19BFBA` | `$D9:BFBA` | GUN_HAZARD | 3373 | 5152 | 4bpp | `0x07D658` |
| `0x19CCE7` | `$D9:CCE7` | GUN_HAZARD | 3352 | 4960 | 4bpp | `0x07D65B` |
| `0x19D9FF` | `$D9:D9FF` | GUN_HAZARD | 3344 | 10041 | 4bpp | `0x07D65E` |
| `0x19E70F` | `$D9:E70F` | GUN_HAZARD | 3343 | 11589 | 4bpp | `0x07D661` |
| `0x19F41E` | `$D9:F41E` | GUN_HAZARD | 3036 | 3744 | 4bpp | `0x07D664` |
| `0x1A0000` | `$DA:0000` | GUN_HAZARD | 3323 | 10991 | 4bpp | `0x07D667`, `0x070493` +3 |
| `0x1A0CFB` | `$DA:0CFB` | GUN_HAZARD | 3313 | 8322 |  | `0x07D66A` |
| `0x1A19EC` | `$DA:19EC` | GUN_HAZARD | 3304 | 4064 | 4bpp | `0x07D66D` |
| `0x1A26D4` | `$DA:26D4` | GUN_HAZARD | 3267 | 4431 |  | `0x07D670` |
| `0x1A3397` | `$DA:3397` | GUN_HAZARD | 3259 | 6848 | 4bpp | `0x07D673` |
| `0x1A4052` | `$DA:4052` | GUN_HAZARD | 3254 | 10323 | 4bpp | `0x07D676` |
| `0x1A4D08` | `$DA:4D08` | GUN_HAZARD | 3250 | 4064 | 4bpp | `0x07D679` |
| `0x1A59BA` | `$DA:59BA` | GUN_HAZARD | 3228 | 10949 | 4bpp | `0x07D67C` |
| `0x1A6656` | `$DA:6656` | GUN_HAZARD | 3206 | 8129 | 4bpp | `0x07D67F` |
| `0x1A72DC` | `$DA:72DC` | GUN_HAZARD | 3198 | 4064 | 4bpp | `0x07D682` |
| `0x1A7F5A` | `$DA:7F5A` | GUN_HAZARD | 3192 | 3744 | 4bpp | `0x07D685` |
| `0x1A8BD2` | `$DA:8BD2` | GUN_HAZARD | 3189 | 4491 |  | `0x07D688` |
| `0x1A9847` | `$DA:9847` | GUN_HAZARD | 3162 | 4032 | 4bpp | `0x07D68B` |
| `0x1AA4A1` | `$DA:A4A1` | GUN_HAZARD | 3160 | 4608 | 4bpp | `0x07D68E` |
| `0x1AB0F9` | `$DA:B0F9` | GUN_HAZARD | 3134 | 4576 | 4bpp | `0x07D691` |
| `0x1ABD37` | `$DA:BD37` | GUN_HAZARD | 3128 | 4353 |  | `0x07D694` |
| `0x1AC96F` | `$DA:C96F` | GUN_HAZARD | 3122 | 4415 |  | `0x07D697` |
| `0x1AD5A1` | `$DA:D5A1` | GUN_HAZARD | 3108 | 4064 | 4bpp | `0x07D69A` |
| `0x1AE1C5` | `$DA:E1C5` | GUN_HAZARD | 3105 | 3904 | 4bpp | `0x07D69D` |
| `0x1AEDE6` | `$DA:EDE6` | GUN_HAZARD | 3100 | 11609 | 4bpp | `0x07D6A0` |
| `0x1AFA02` | `$DA:FA02` | GUN_HAZARD | 1531 | 3891 | 4bpp | `0x07D6A3` |
| `0x1B0000` | `$DB:0000` | GUN_HAZARD | 3095 | 4448 | 4bpp | `0x07D6A6`, `0x0707DB` |
| `0x1B0C17` | `$DB:0C17` | GUN_HAZARD | 3094 | 4608 | 4bpp | `0x07D6A9` |
| `0x1B182D` | `$DB:182D` | GUN_HAZARD | 3092 | 4619 |  | `0x07D6AC` |
| `0x1B2441` | `$DB:2441` | GUN_HAZARD | 3029 | 5168 | 4bpp | `0x07D6AF` |
| `0x1B3016` | `$DB:3016` | GUN_HAZARD | 3028 | 5728 | 4bpp | `0x07D6B2` |
| `0x1B3BEA` | `$DB:3BEA` | GUN_HAZARD | 3010 | 12893 | 4bpp | `0x07D6B5` |
| `0x1B47AC` | `$DB:47AC` | GUN_HAZARD | 3010 | 8322 |  | `0x07D6B8` |
| `0x1B536E` | `$DB:536E` | GUN_HAZARD | 2990 | 4064 | 4bpp | `0x07D6BB` |
| `0x1B5F1C` | `$DB:5F1C` | GUN_HAZARD | 2974 | 11589 | 4bpp | `0x07D6BE` |
| `0x1B6ABA` | `$DB:6ABA` | GUN_HAZARD | 2951 | 7040 |  | `0x07D6C1` |
| `0x1B7641` | `$DB:7641` | GUN_HAZARD | 2938 | 7680 | 4bpp | `0x07D6C4` |
| `0x1B81BB` | `$DB:81BB` | GUN_HAZARD | 2934 | 4064 | 4bpp | `0x07D6C7` |
| `0x1B8D31` | `$DB:8D31` | GUN_HAZARD | 2932 | 4096 | 4bpp | `0x07D6CA` |
| `0x1B98A5` | `$DB:98A5` | GUN_HAZARD | 2914 | 3776 | 4bpp | `0x07D6CD` |
| `0x1BA407` | `$DB:A407` | GUN_HAZARD | 2904 | 11915 | 4bpp | `0x07D6D0` |
| `0x1BAF5F` | `$DB:AF5F` | GUN_HAZARD | 2899 | 3548 |  | `0x07D6D3` |
| `0x1BBAB2` | `$DB:BAB2` | GUN_HAZARD | 2896 | 3968 | 4bpp | `0x07D6D6` |
| `0x1BC602` | `$DB:C602` | GUN_HAZARD | 2883 | 13229 | 4bpp | `0x07D6D9` |
| `0x1BD145` | `$DB:D145` | GUN_HAZARD | 2875 | 3968 | 4bpp | `0x07D6DC` |
| `0x1BDC80` | `$DB:DC80` | GUN_HAZARD | 2869 | 6080 | 4bpp | `0x07D6DF` |
| `0x1BE7B5` | `$DB:E7B5` | GUN_HAZARD | 2860 | 4224 | 4bpp | `0x07D6E2` |
| `0x1BF2E1` | `$DB:F2E1` | GUN_HAZARD | 2856 | 3840 | 4bpp | `0x07D6E5` |
| `0x1BFE09` | `$DB:FE09` | GUN_HAZARD | 502 | 1794 | 4bpp | `0x07D6E8` |
| `0x1C0000` | `$DC:0000` | GUN_HAZARD | 2852 | 5376 | 4bpp | `0x07D6EB`, `0x0703BB` +14 |
| `0x1C0B24` | `$DC:0B24` | GUN_HAZARD | 2848 | 3936 | 4bpp | `0x07D6EE` |
| `0x1C1644` | `$DC:1644` | GUN_HAZARD | 2836 | 3251 |  | `0x07D6F1` |
| `0x1C2158` | `$DC:2158` | GUN_HAZARD | 2834 | 11911 | 4bpp | `0x07D6F4` |
| `0x1C2C6A` | `$DC:2C6A` | GUN_HAZARD | 2824 | 7040 | 4bpp | `0x07D6F7` |
| `0x1C3772` | `$DC:3772` | GUN_HAZARD | 2815 | 3744 | 4bpp | `0x07D6FA` |
| `0x1C4271` | `$DC:4271` | GUN_HAZARD | 2812 | 3971 |  | `0x07D6FD` |
| `0x1C4D6D` | `$DC:4D6D` | GUN_HAZARD | 2810 | 4000 | 4bpp | `0x07D700` |
| `0x1C5867` | `$DC:5867` | GUN_HAZARD | 2809 | 5408 | 4bpp | `0x07D703` |
| `0x1C6360` | `$DC:6360` | GUN_HAZARD | 2803 | 12877 | 4bpp | `0x07D706` |
| `0x1C6E53` | `$DC:6E53` | GUN_HAZARD | 2798 | 4096 | 4bpp | `0x07D709` |
| `0x1C7941` | `$DC:7941` | GUN_HAZARD | 2789 | 3424 | 4bpp | `0x07D70C` |
| `0x1C8426` | `$DC:8426` | GUN_HAZARD | 2754 | 3584 | 4bpp | `0x07D70F` |
| `0x1C8EE8` | `$DC:8EE8` | GUN_HAZARD | 2753 | 3530 |  | `0x07D712` |
| `0x1C99A9` | `$DC:99A9` | GUN_HAZARD | 2750 | 3328 | 4bpp | `0x07D715` |
| `0x1CA467` | `$DC:A467` | GUN_HAZARD | 2750 | 15821 | 4bpp | `0x07D718` |
| `0x1CAF25` | `$DC:AF25` | GUN_HAZARD | 2720 | 4096 | 4bpp | `0x07D71B` |
| `0x1CB9C5` | `$DC:B9C5` | GUN_HAZARD | 2701 | 4096 | 4bpp | `0x07D71E` |
| `0x1CC452` | `$DC:C452` | GUN_HAZARD | 2697 | 3449 |  | `0x07D721` |
| `0x1CCEDB` | `$DC:CEDB` | GUN_HAZARD | 2677 | 15789 | 4bpp | `0x07D724` |
| `0x1CD950` | `$DC:D950` | GUN_HAZARD | 2675 | 10243 | 4bpp | `0x07D727` |
| `0x1CE3C3` | `$DC:E3C3` | GUN_HAZARD | 2662 | 10015 | 4bpp | `0x07D72A` |
| `0x1CEE29` | `$DC:EE29` | GUN_HAZARD | 2661 | 5520 |  | `0x07D72D` |
| `0x1CF88E` | `$DC:F88E` | GUN_HAZARD | 1904 | 9665 |  | `0x07D730` |
| `0x1D0000` | `$DD:0000` | GUN_HAZARD | 2632 | 4224 | 4bpp | `0x07D733` |
| `0x1D0A48` | `$DD:0A48` | GUN_HAZARD | 2632 | 3904 | 4bpp | `0x07D736` |
| `0x1D1490` | `$DD:1490` | GUN_HAZARD | 2625 | 5120 | 4bpp | `0x07D739` |
| `0x1D1ED1` | `$DD:1ED1` | GUN_HAZARD | 2612 | 3456 | 4bpp | `0x07D73C` |
| `0x1D2905` | `$DD:2905` | GUN_HAZARD | 2600 | 3872 | 4bpp | `0x07D73F` |
| `0x1D332D` | `$DD:332D` | GUN_HAZARD | 2591 | 10629 | 4bpp | `0x07D742` |
| `0x1D3D4C` | `$DD:3D4C` | GUN_HAZARD | 2577 | 3875 |  | `0x07D745` |
| `0x1D475D` | `$DD:475D` | GUN_HAZARD | 2560 | 3936 | 4bpp | `0x07D748` |
| `0x1D515D` | `$DD:515D` | GUN_HAZARD | 2556 | 3648 | 4bpp | `0x07D74B` |
| `0x1D5B59` | `$DD:5B59` | GUN_HAZARD | 2555 | 9683 | 4bpp | `0x07D74E` |
| `0x1D6554` | `$DD:6554` | GUN_HAZARD | 2506 | 3545 |  | `0x07D751` |
| `0x1D6F1E` | `$DD:6F1E` | GUN_HAZARD | 2505 | 6443 | 4bpp | `0x07D754` |
| `0x1D78E7` | `$DD:78E7` | GUN_HAZARD | 2492 | 9343 | 4bpp | `0x07D757` |
| `0x1D82A3` | `$DD:82A3` | GUN_HAZARD | 2473 | 3168 | 4bpp | `0x07D75A` |
| `0x1D8C4C` | `$DD:8C4C` | GUN_HAZARD | 2458 | 3968 | 4bpp | `0x07D75D` |
| `0x1D95E6` | `$DD:95E6` | GUN_HAZARD | 2451 | 9009 | 4bpp | `0x07D760` |
| `0x1D9F79` | `$DD:9F79` | GUN_HAZARD | 2437 | 3616 | 4bpp | `0x07D763` |
| `0x1DA8FE` | `$DD:A8FE` | GUN_HAZARD | 2412 | 4128 | 4bpp | `0x07D766` |
| `0x1DB26A` | `$DD:B26A` | GUN_HAZARD | 2409 | 2864 |  | `0x07D769` |
| `0x1DBBD3` | `$DD:BBD3` | GUN_HAZARD | 2394 | 4096 | 4bpp | `0x07D76C` |
| `0x1DC52D` | `$DD:C52D` | GUN_HAZARD | 2373 | 13321 | 4bpp | `0x07D76F` |
| `0x1DCE72` | `$DD:CE72` | GUN_HAZARD | 2356 | 3872 | 4bpp | `0x07D772` |
| `0x1DD7A6` | `$DD:D7A6` | GUN_HAZARD | 2349 | 3776 | 4bpp | `0x07D775` |
| `0x1DE0D3` | `$DD:E0D3` | GUN_HAZARD | 2334 | 3840 | 4bpp | `0x07D778` |
| `0x1DE9F1` | `$DD:E9F1` | GUN_HAZARD | 2271 | 14821 | 4bpp | `0x07D77B` |
| `0x1DF2D0` | `$DD:F2D0` | GUN_HAZARD | 2252 | 3968 | 4bpp | `0x07D77E` |
| `0x1DFB9C` | `$DD:FB9C` | GUN_HAZARD | 1099 | 1496 |  | `0x07D781` |
| `0x1DFFE7` | `$DD:FFE7` | GUN_HAZARD | 25 | 32 |  | `0x07D784` |
| `0x1E0000` | `$DE:0000` | GUN_HAZARD | 2252 | 6459 | 4bpp | `0x07D787`, `0x070613` +1 |
| `0x1E08CC` | `$DE:08CC` | GUN_HAZARD | 2216 | 4768 | 4bpp | `0x07D78A` |
| `0x1E1174` | `$DE:1174` | GUN_HAZARD | 2212 | 10949 | 4bpp | `0x07D78D` |
| `0x1E1A18` | `$DE:1A18` | GUN_HAZARD | 2170 | 3223 |  | `0x07D790` |
| `0x1E2292` | `$DE:2292` | GUN_HAZARD | 2146 | 9043 | 4bpp | `0x07D793` |
| `0x1E2AF4` | `$DE:2AF4` | GUN_HAZARD | 2113 | 3129 |  | `0x07D796` |
| `0x1E3335` | `$DE:3335` | GUN_HAZARD | 2112 | 3159 |  | `0x07D799` |
| `0x1E3B75` | `$DE:3B75` | GUN_HAZARD | 2097 | 2880 | 4bpp | `0x07D79C` |
| `0x1E43A6` | `$DE:43A6` | GUN_HAZARD | 2090 | 7107 | 4bpp | `0x07D79F` |
| `0x1E4BD0` | `$DE:4BD0` | GUN_HAZARD | 2074 | 11919 | 4bpp | `0x07D7A2` |
| `0x1E53EA` | `$DE:53EA` | GUN_HAZARD | 2060 | 3072 | 4bpp | `0x07D7A5` |
| `0x1E5BF6` | `$DE:5BF6` | GUN_HAZARD | 2038 | 7159 | 4bpp | `0x07D7A8` |
| `0x1E63EC` | `$DE:63EC` | GUN_HAZARD | 2029 | 12229 | 4bpp | `0x07D7AB` |
| `0x1E6BD9` | `$DE:6BD9` | GUN_HAZARD | 2029 | 3968 | 4bpp | `0x07D7AE` |
| `0x1E73C6` | `$DE:73C6` | GUN_HAZARD | 2013 | 8130 | 3bpp | `0x07D7B1` |
| `0x1E7BA3` | `$DE:7BA3` | GUN_HAZARD | 1978 | 3104 | 4bpp | `0x07D7B4` |
| `0x1E835D` | `$DE:835D` | GUN_HAZARD | 1965 | 3200 | 4bpp | `0x07D7B7` |
| `0x1E8B0A` | `$DE:8B0A` | GUN_HAZARD | 1957 | 9025 |  | `0x07D7BA` |
| `0x1E92AF` | `$DE:92AF` | GUN_HAZARD | 1948 | 3136 | 4bpp | `0x07D7BD` |
| `0x1E9A4B` | `$DE:9A4B` | GUN_HAZARD | 1935 | 2198 |  | `0x07D7C0` |
| `0x1EA1DA` | `$DE:A1DA` | GUN_HAZARD | 1917 | 11593 | 4bpp | `0x07D7C3` |
| `0x1EA957` | `$DE:A957` | GUN_HAZARD | 1907 | 11589 | 4bpp | `0x07D7C6` |
| `0x1EB0CA` | `$DE:B0CA` | GUN_HAZARD | 1898 | 2240 | 4bpp | `0x07D7C9` |
| `0x1EB834` | `$DE:B834` | GUN_HAZARD | 1885 | 3360 | 4bpp | `0x07D7CC` |
| `0x1EBF91` | `$DE:BF91` | GUN_HAZARD | 1869 | 2944 | 4bpp | `0x07D7CF` |
| `0x1EC6DE` | `$DE:C6DE` | GUN_HAZARD | 1865 | 2351 |  | `0x07D7D2` |
| `0x1ECE27` | `$DE:CE27` | GUN_HAZARD | 1863 | 3808 | 4bpp | `0x07D7D5` |
| `0x1ED56E` | `$DE:D56E` | GUN_HAZARD | 1862 | 3040 | 4bpp | `0x07D7D8` |
| `0x1EDCB4` | `$DE:DCB4` | GUN_HAZARD | 1826 | 2162 |  | `0x07D7DB` |
| `0x1EE3D6` | `$DE:E3D6` | GUN_HAZARD | 1819 | 2857 |  | `0x07D7DE` |
| `0x1EEAF1` | `$DE:EAF1` | GUN_HAZARD | 1810 | 6469 | 4bpp | `0x07D7E1` |
| `0x1EF203` | `$DE:F203` | GUN_HAZARD | 1778 | 9665 | 4bpp | `0x07D7E4` |
| `0x1EF8F5` | `$DE:F8F5` | GUN_HAZARD | 1772 | 2816 | 4bpp | `0x07D7E7` |
| `0x1EFFE1` | `$DE:FFE1` | GUN_HAZARD | 30 | 30 |  | `0x07D7EA` |
| `0x1F0000` | `$DF:0000` | GUN_HAZARD | 1733 | 2816 | 4bpp | `0x07D7ED`, `0x0705FB` +1 |
| `0x1F06C5` | `$DF:06C5` | GUN_HAZARD | 1732 | 4157 |  | `0x07D7F0` |
| `0x1F0D89` | `$DF:0D89` | GUN_HAZARD | 1728 | 2189 |  | `0x07D7F3` |
| `0x1F1449` | `$DF:1449` | GUN_HAZARD | 1726 | 2816 | 4bpp | `0x07D7F6` |
| `0x1F1B07` | `$DF:1B07` | GUN_HAZARD | 1721 | 2396 |  | `0x07D7F9` |
| `0x1F21C0` | `$DF:21C0` | GUN_HAZARD | 1709 | 3381 | 4bpp | `0x07D7FC` |
| `0x1F286D` | `$DF:286D` | GUN_HAZARD | 1695 | 2861 | 4bpp | `0x07D7FF` |
| `0x1F2F0C` | `$DF:2F0C` | GUN_HAZARD | 1683 | 2497 |  | `0x07D802` |
| `0x1F359F` | `$DF:359F` | GUN_HAZARD | 1678 | 6469 | 4bpp | `0x07D805` |
| `0x1F3C2D` | `$DF:3C2D` | GUN_HAZARD | 1677 | 2880 | 4bpp | `0x07D808` |
| `0x1F42BA` | `$DF:42BA` | GUN_HAZARD | 1675 | 2816 | 4bpp | `0x07D80B` |
| `0x1F4945` | `$DF:4945` | GUN_HAZARD | 1606 | 2048 | 4bpp | `0x07D80E` |
| `0x1F4F8B` | `$DF:4F8B` | GUN_HAZARD | 1601 | 3586 |  | `0x07D811` |
| `0x1F55CC` | `$DF:55CC` | GUN_HAZARD | 1570 | 3008 | 4bpp | `0x07D814` |
| `0x1F5BEE` | `$DF:5BEE` | GUN_HAZARD | 1549 | 1984 | 4bpp | `0x07D817` |
| `0x1F61FB` | `$DF:61FB` | GUN_HAZARD | 1531 | 2432 | 4bpp | `0x07D81A` |
| `0x1F67F6` | `$DF:67F6` | GUN_HAZARD | 1529 | 2304 | 4bpp | `0x07D81D` |
| `0x1F6DEF` | `$DF:6DEF` | GUN_HAZARD | 1529 | 2048 | 4bpp | `0x07D820` |
| `0x1F73E8` | `$DF:73E8` | GUN_HAZARD | 1528 | 3072 | 4bpp | `0x07D823` |
| `0x1F79E0` | `$DF:79E0` | GUN_HAZARD | 1526 | 2944 | 4bpp | `0x07D826` |
| `0x1F7FD6` | `$DF:7FD6` | GUN_HAZARD | 1525 | 3074 |  | `0x07D829` |
| `0x1F85CB` | `$DF:85CB` | GUN_HAZARD | 1518 | 1937 |  | `0x07D82C` |
| `0x1F8BB9` | `$DF:8BB9` | GUN_HAZARD | 1506 | 2048 | 4bpp | `0x07D82F` |
| `0x1F919B` | `$DF:919B` | GUN_HAZARD | 1496 | 5568 |  | `0x07D832` |
| `0x1F9773` | `$DF:9773` | GUN_HAZARD | 1485 | 8723 | 4bpp | `0x07D835` |
| `0x1F9D40` | `$DF:9D40` | GUN_HAZARD | 1468 | 2048 | 4bpp | `0x07D838` |
| `0x1FA2FC` | `$DF:A2FC` | GUN_HAZARD | 1461 | 2048 | 4bpp | `0x07D83B` |
| `0x1FA8B1` | `$DF:A8B1` | GUN_HAZARD | 1454 | 3200 | 4bpp | `0x07D83E` |
| `0x1FAE5F` | `$DF:AE5F` | GUN_HAZARD | 1444 | 3074 |  | `0x07D841` |
| `0x1FB403` | `$DF:B403` | GUN_HAZARD | 1444 | 11589 | 4bpp | `0x07D844` |
| `0x1FB9A7` | `$DF:B9A7` | GUN_HAZARD | 1438 | 2048 | 4bpp | `0x07D847` |
| `0x1FBF45` | `$DF:BF45` | GUN_HAZARD | 1417 | 2880 | 4bpp | `0x07D84A` |
| `0x1FC4CE` | `$DF:C4CE` | GUN_HAZARD | 1417 | 2048 | 4bpp | `0x07D84D` |
| `0x1FCA57` | `$DF:CA57` | GUN_HAZARD | 1401 | 3074 |  | `0x07D850` |
| `0x1FCFD0` | `$DF:CFD0` | GUN_HAZARD | 1391 | 1784 |  | `0x07D853` |
| `0x1FD53F` | `$DF:D53F` | GUN_HAZARD | 1364 | 3074 |  | `0x07D856` |
| `0x1FDA93` | `$DF:DA93` | GUN_HAZARD | 1364 | 1792 | 4bpp | `0x07D859` |
| `0x1FDFE7` | `$DF:DFE7` | GUN_HAZARD | 1363 | 2048 | 4bpp | `0x07D85C` |
| `0x1FE53A` | `$DF:E53A` | GUN_HAZARD | 1359 | 4098 |  | `0x07D85F` |
| `0x1FEA89` | `$DF:EA89` | GUN_HAZARD | 1359 | 2048 | 4bpp | `0x07D862` |
| `0x1FEFD8` | `$DF:EFD8` | GUN_HAZARD | 1339 | 8130 |  | `0x07D865` |
| `0x1FF513` | `$DF:F513` | GUN_HAZARD | 1335 | 8066 |  | `0x07D868` |
| `0x1FFA4A` | `$DF:FA4A` | GUN_HAZARD | 1333 | 2050 |  | `0x07D86B` |
| `0x1FFF7F` | `$DF:FF7F` | GUN_HAZARD | 128 | 149 |  | `0x07D86E` |
| `0x200000` | `$E0:0000` | GUN_HAZARD | 1328 | 1757 |  | `0x07D871`, `0x024F15` +2 |
| `0x200530` | `$E0:0530` | GUN_HAZARD | 1326 | 2048 | 4bpp | `0x07D874` |
| `0x200A5E` | `$E0:0A5E` | GUN_HAZARD | 1320 | 3072 | 4bpp | `0x07D877` |
| `0x200F86` | `$E0:0F86` | GUN_HAZARD | 1307 | 1920 | 4bpp | `0x07D87A` |
| `0x2014A1` | `$E0:14A1` | GUN_HAZARD | 1290 | 2946 | 4bpp | `0x07D87D` |
| `0x2019AB` | `$E0:19AB` | GUN_HAZARD | 1289 | 3072 |  | `0x07D880` |
| `0x201EB4` | `$E0:1EB4` | GUN_HAZARD | 1283 | 2946 | 4bpp | `0x07D883` |
| `0x2023B7` | `$E0:23B7` | GUN_HAZARD | 1283 | 1920 | 4bpp | `0x07D886` |
| `0x2028BA` | `$E0:28BA` | GUN_HAZARD | 1270 | 2048 | 4bpp | `0x07D889` |
| `0x202DB0` | `$E0:2DB0` | GUN_HAZARD | 1266 | 6016 | 4bpp | `0x07D88C` |
| `0x2032A2` | `$E0:32A2` | GUN_HAZARD | 1263 | 3074 |  | `0x07D88F` |
| `0x203791` | `$E0:3791` | GUN_HAZARD | 1261 | 3074 |  | `0x07D892` |
| `0x203C7E` | `$E0:3C7E` | GUN_HAZARD | 1260 | 1824 |  | `0x07D895` |
| `0x20416A` | `$E0:416A` | GUN_HAZARD | 1259 | 1760 |  | `0x07D898` |
| `0x204655` | `$E0:4655` | GUN_HAZARD | 1256 | 4098 |  | `0x07D89B` |
| `0x204B3D` | `$E0:4B3D` | GUN_HAZARD | 1255 | 2306 |  | `0x07D89E` |
| `0x205024` | `$E0:5024` | GUN_HAZARD | 1253 | 3551 | 4bpp | `0x07D8A1` |
| `0x205509` | `$E0:5509` | GUN_HAZARD | 1251 | 2048 | 4bpp | `0x07D8A4` |
| `0x2059EC` | `$E0:59EC` | GUN_HAZARD | 1251 | 2048 | 4bpp | `0x07D8A7` |
| `0x205ECF` | `$E0:5ECF` | GUN_HAZARD | 1249 | 3586 |  | `0x07D8AA` |
| `0x2063B0` | `$E0:63B0` | GUN_HAZARD | 1248 | 2528 | 4bpp | `0x07D8AD` |
| `0x206890` | `$E0:6890` | GUN_HAZARD | 1242 | 4098 |  | `0x07D8B0` |
| `0x206D6A` | `$E0:6D6A` | GUN_HAZARD | 1242 | 2048 | 4bpp | `0x07D8B3` |
| `0x207244` | `$E0:7244` | GUN_HAZARD | 1241 | 7723 | 4bpp | `0x07D8B6` |
| `0x20771D` | `$E0:771D` | GUN_HAZARD | 1234 | 3074 |  | `0x07D8B9` |
| `0x207BEF` | `$E0:7BEF` | GUN_HAZARD | 1227 | 2048 | 4bpp | `0x07D8BC` |
| `0x2080BA` | `$E0:80BA` | GUN_HAZARD | 1224 | 2560 | 4bpp | `0x07D8BF` |
| `0x208582` | `$E0:8582` | GUN_HAZARD | 1223 | 2219 | 4bpp | `0x07D8C2` |
| `0x208A49` | `$E0:8A49` | GUN_HAZARD | 1220 | 3584 | 4bpp | `0x07D8C5` |
| `0x208F0D` | `$E0:8F0D` | GUN_HAZARD | 1219 | 2912 | 4bpp | `0x07D8C8` |
| `0x2093D0` | `$E0:93D0` | GUN_HAZARD | 1217 | 2354 |  | `0x07D8CB` |
| `0x209891` | `$E0:9891` | GUN_HAZARD | 1214 | 2048 |  | `0x07D8CE` |
| `0x209D4F` | `$E0:9D4F` | GUN_HAZARD | 1209 | 1667 |  | `0x07D8D1` |
| `0x20A208` | `$E0:A208` | GUN_HAZARD | 1206 | 2562 |  | `0x07D8D4` |
| `0x20A6BE` | `$E0:A6BE` | GUN_HAZARD | 1204 | 5326 | 3bpp | `0x07D8D7` |
| `0x20AB72` | `$E0:AB72` | GUN_HAZARD | 1198 | 5120 | 4bpp | `0x07D8DA` |
| `0x20B020` | `$E0:B020` | GUN_HAZARD | 1197 | 4525 | 4bpp | `0x07D8DD` |
| `0x20B4CD` | `$E0:B4CD` | GUN_HAZARD | 1191 | 1460 |  | `0x07D8E0` |
| `0x20B974` | `$E0:B974` | GUN_HAZARD | 1188 | 2048 | 4bpp | `0x07D8E3` |
| `0x20BE18` | `$E0:BE18` | GUN_HAZARD | 1188 | 1920 | 4bpp | `0x07D8E6` |
| `0x20C2BC` | `$E0:C2BC` | GUN_HAZARD | 1185 | 1794 | 4bpp | `0x07D8E9` |
| `0x20C75D` | `$E0:C75D` | GUN_HAZARD | 1183 | 1920 | 4bpp | `0x07D8EC` |
| `0x20CBFC` | `$E0:CBFC` | GUN_HAZARD | 1183 | 2048 | 4bpp | `0x07D8EF` |
| `0x20D09B` | `$E0:D09B` | GUN_HAZARD | 1182 | 1673 |  | `0x07D8F2` |
| `0x20D539` | `$E0:D539` | GUN_HAZARD | 1182 | 2048 | 4bpp | `0x07D8F5` |
| `0x20D9D7` | `$E0:D9D7` | GUN_HAZARD | 1178 | 1664 | 4bpp | `0x07D8F8` |
| `0x20DE71` | `$E0:DE71` | GUN_HAZARD | 1178 | 2048 | 4bpp | `0x07D8FB` |
| `0x20E30B` | `$E0:E30B` | GUN_HAZARD | 1170 | 1984 | 4bpp | `0x07D8FE` |
| `0x20E79D` | `$E0:E79D` | GUN_HAZARD | 1166 | 3586 |  | `0x07D901` |
| `0x20EC2B` | `$E0:EC2B` | GUN_HAZARD | 1161 | 1496 |  | `0x07D904` |
| `0x20F0B4` | `$E0:F0B4` | GUN_HAZARD | 1161 | 1424 |  | `0x07D907` |
| `0x20F53D` | `$E0:F53D` | GUN_HAZARD | 1151 | 1920 | 4bpp | `0x07D90A` |
| `0x20F9BC` | `$E0:F9BC` | GUN_HAZARD | 1146 | 2048 | 4bpp | `0x07D90D` |
| `0x20FE36` | `$E0:FE36` | GUN_HAZARD | 458 | 1024 | 4bpp | `0x07D910` |
| `0x210000` | `$E1:0000` | GUN_HAZARD | 1144 | 2048 | 4bpp | `0x07D913`, `0x07060B` +1 |
| `0x210478` | `$E1:0478` | GUN_HAZARD | 1138 | 1920 | 4bpp | `0x07D916` |
| `0x2108EA` | `$E1:08EA` | GUN_HAZARD | 1136 | 1550 |  | `0x07D919` |
| `0x210D5A` | `$E1:0D5A` | GUN_HAZARD | 1134 | 2562 |  | `0x07D91C` |
| `0x2111C8` | `$E1:11C8` | GUN_HAZARD | 1127 | 1984 | 4bpp | `0x07D91F` |
| `0x21162F` | `$E1:162F` | GUN_HAZARD | 1127 | 3084 |  | `0x07D922` |
| `0x211A96` | `$E1:1A96` | GUN_HAZARD | 1126 | 1262 |  | `0x07D925` |
| `0x211EFC` | `$E1:1EFC` | GUN_HAZARD | 1094 | 1415 |  | `0x07D928` |
| `0x212342` | `$E1:2342` | GUN_HAZARD | 1083 | 1660 |  | `0x07D92B` |
| `0x21277D` | `$E1:277D` | GUN_HAZARD | 1080 | 2050 |  | `0x07D92E` |
| `0x212BB5` | `$E1:2BB5` | GUN_HAZARD | 1075 | 2050 |  | `0x07D931` |
| `0x212FE8` | `$E1:2FE8` | GUN_HAZARD | 1062 | 1217 |  | `0x07D934` |
| `0x21340E` | `$E1:340E` | GUN_HAZARD | 1060 | 2538 |  | `0x07D937` |
| `0x213832` | `$E1:3832` | GUN_HAZARD | 1055 | 2048 | 4bpp | `0x07D93A` |
| `0x213C51` | `$E1:3C51` | GUN_HAZARD | 1041 | 1361 |  | `0x07D93D` |
| `0x214062` | `$E1:4062` | GUN_HAZARD | 1031 | 1514 |  | `0x07D940` |
| `0x214469` | `$E1:4469` | GUN_HAZARD | 1026 | 3873 | 4bpp | `0x07D943` |
| `0x21486B` | `$E1:486B` | GUN_HAZARD | 1023 | 2048 | 4bpp | `0x07D946` |
| `0x214C6A` | `$E1:4C6A` | GUN_HAZARD | 1015 | 1840 |  | `0x07D949` |
| `0x215061` | `$E1:5061` | GUN_HAZARD | 1013 | 1397 |  | `0x07D94C` |
| `0x215456` | `$E1:5456` | GUN_HAZARD | 1010 | 1664 | 4bpp | `0x07D94F` |
| `0x215848` | `$E1:5848` | GUN_HAZARD | 1002 | 2050 |  | `0x07D952` |
| `0x215C32` | `$E1:5C32` | GUN_HAZARD | 982 | 1794 | 4bpp | `0x07D955` |
| `0x216008` | `$E1:6008` | GUN_HAZARD | 978 | 1920 | 4bpp | `0x07D958` |
| `0x2163DA` | `$E1:63DA` | GUN_HAZARD | 975 | 2911 | 4bpp | `0x07D95B` |
| `0x2167A9` | `$E1:67A9` | GUN_HAZARD | 968 | 2050 |  | `0x07D95E` |
| `0x216B71` | `$E1:6B71` | GUN_HAZARD | 964 | 1442 |  | `0x07D961` |
| `0x216F35` | `$E1:6F35` | GUN_HAZARD | 962 | 1280 |  | `0x07D964` |
| `0x2172F7` | `$E1:72F7` | GUN_HAZARD | 954 | 1856 |  | `0x07D967` |
| `0x2176B1` | `$E1:76B1` | GUN_HAZARD | 948 | 4098 | 4bpp | `0x07D96A` |
| `0x217A65` | `$E1:7A65` | GUN_HAZARD | 947 | 1282 | 3bpp | `0x07D96D` |
| `0x217E18` | `$E1:7E18` | GUN_HAZARD | 945 | 1794 |  | `0x07D970` |
| `0x2181C9` | `$E1:81C9` | GUN_HAZARD | 942 | 1794 |  | `0x07D973` |
| `0x218577` | `$E1:8577` | GUN_HAZARD | 942 | 2050 |  | `0x07D976` |
| `0x218925` | `$E1:8925` | GUN_HAZARD | 942 | 1920 | 4bpp | `0x07D979` |
| `0x218CD3` | `$E1:8CD3` | GUN_HAZARD | 936 | 3074 | 4bpp | `0x07D97C` |
| `0x21907B` | `$E1:907B` | GUN_HAZARD | 936 | 1244 |  | `0x07D97F` |
| `0x219423` | `$E1:9423` | GUN_HAZARD | 921 | 2080 | 4bpp | `0x07D982` |
| `0x2197BC` | `$E1:97BC` | GUN_HAZARD | 918 | 2690 | 4bpp | `0x07D985` |
| `0x219B52` | `$E1:9B52` | GUN_HAZARD | 901 | 4096 | 4bpp | `0x07D988` |
| `0x219ED7` | `$E1:9ED7` | GUN_HAZARD | 899 | 2050 |  | `0x07D98B` |
| `0x21A25A` | `$E1:A25A` | GUN_HAZARD | 895 | 5856 |  | `0x07D98E` |
| `0x21A5D9` | `$E1:A5D9` | GUN_HAZARD | 894 | 2142 |  | `0x07D991` |
| `0x21A957` | `$E1:A957` | GUN_HAZARD | 890 | 3586 |  | `0x07D994` |
| `0x21ACD1` | `$E1:ACD1` | GUN_HAZARD | 886 | 2122 |  | `0x07D997` |
| `0x21B047` | `$E1:B047` | GUN_HAZARD | 886 | 2050 |  | `0x07D99A` |
| `0x21B3BD` | `$E1:B3BD` | GUN_HAZARD | 880 | 1920 | 4bpp | `0x07D99D` |
| `0x21B72D` | `$E1:B72D` | GUN_HAZARD | 872 | 1536 | 4bpp | `0x07D9A0` |
| `0x21BA95` | `$E1:BA95` | GUN_HAZARD | 868 | 1568 | 4bpp | `0x07D9A3` |
| `0x21BDF9` | `$E1:BDF9` | GUN_HAZARD | 860 | 1794 | 4bpp | `0x07D9A6` |
| `0x21C155` | `$E1:C155` | GUN_HAZARD | 859 | 1794 |  | `0x07D9A9` |
| `0x21C4B0` | `$E1:C4B0` | GUN_HAZARD | 854 | 3251 | 4bpp | `0x07D9AC` |
| `0x21C806` | `$E1:C806` | GUN_HAZARD | 850 | 1024 | 4bpp | `0x07D9AF` |
| `0x21CB58` | `$E1:CB58` | GUN_HAZARD | 847 | 1792 | 4bpp | `0x07D9B2` |
| `0x21CEA7` | `$E1:CEA7` | GUN_HAZARD | 836 | 2354 |  | `0x07D9B5` |
| `0x21D1EB` | `$E1:D1EB` | GUN_HAZARD | 833 | 1983 | 4bpp | `0x07D9B8` |
| `0x21D52C` | `$E1:D52C` | GUN_HAZARD | 832 | 1794 |  | `0x07D9BB` |
| `0x21D86C` | `$E1:D86C` | GUN_HAZARD | 830 | 2256 |  | `0x07D9BE` |
| `0x21DBAA` | `$E1:DBAA` | GUN_HAZARD | 826 | 3249 | 4bpp | `0x07D9C1` |
| `0x21DEE4` | `$E1:DEE4` | GUN_HAZARD | 825 | 965 |  | `0x07D9C4` |
| `0x21E21D` | `$E1:E21D` | GUN_HAZARD | 819 | 7682 | 4bpp | `0x07D9C7` |
| `0x21E550` | `$E1:E550` | GUN_HAZARD | 815 | 1794 |  | `0x07D9CA` |
| `0x21E87F` | `$E1:E87F` | GUN_HAZARD | 814 | 967 | 4bpp | `0x07D9CD` |
| `0x21EBAD` | `$E1:EBAD` | GUN_HAZARD | 813 | 2080 | 4bpp | `0x07D9D0` |
| `0x21EEDA` | `$E1:EEDA` | GUN_HAZARD | 812 | 2050 |  | `0x07D9D3` |
| `0x21F206` | `$E1:F206` | GUN_HAZARD | 812 | 2048 | 4bpp | `0x07D9D6` |
| `0x21F532` | `$E1:F532` | GUN_HAZARD | 808 | 1804 | 4bpp | `0x07D9D9` |
| `0x21F85A` | `$E1:F85A` | GUN_HAZARD | 806 | 1794 |  | `0x07D9DC` |
| `0x21FB80` | `$E1:FB80` | GUN_HAZARD | 805 | 1152 | 4bpp | `0x07D9DF` |
| `0x21FEA5` | `$E1:FEA5` | GUN_HAZARD | 344 | 880 |  | `0x07D9E2` |
| `0x220000` | `$E2:0000` | GUN_HAZARD | 802 | 3586 | 4bpp | `0x07D9E5`, `0x07062B` +1 |
| `0x220322` | `$E2:0322` | GUN_HAZARD | 800 | 1794 |  | `0x07D9E8` |
| `0x220642` | `$E2:0642` | GUN_HAZARD | 794 | 1024 | 4bpp | `0x07D9EB` |
| `0x22095C` | `$E2:095C` | GUN_HAZARD | 792 | 1024 | 4bpp | `0x07D9EE` |
| `0x220C74` | `$E2:0C74` | GUN_HAZARD | 790 | 1029 |  | `0x07D9F1` |
| `0x220F8A` | `$E2:0F8A` | GUN_HAZARD | 788 | 2096 |  | `0x07D9F4` |
| `0x22129E` | `$E2:129E` | GUN_HAZARD | 786 | 1024 | 4bpp | `0x07D9F7` |
| `0x2215B0` | `$E2:15B0` | GUN_HAZARD | 780 | 1344 | 4bpp | `0x07D9FA` |
| `0x2218BC` | `$E2:18BC` | GUN_HAZARD | 779 | 1024 | 4bpp | `0x07D9FD` |
| `0x221BC7` | `$E2:1BC7` | GUN_HAZARD | 773 | 1145 |  | `0x07DA00` |
| `0x221ECC` | `$E2:1ECC` | GUN_HAZARD | 769 | 2050 | 4bpp | `0x07DA03` |
| `0x2221CD` | `$E2:21CD` | GUN_HAZARD | 768 | 832 |  | `0x07DA06` |
| `0x2224CD` | `$E2:24CD` | GUN_HAZARD | 768 | 2050 |  | `0x07DA09` |
| `0x2227CD` | `$E2:27CD` | GUN_HAZARD | 767 | 2050 |  | `0x07DA0C` |
| `0x222ACC` | `$E2:2ACC` | GUN_HAZARD | 765 | 1024 | 4bpp | `0x07DA0F` |
| `0x222DC9` | `$E2:2DC9` | GUN_HAZARD | 764 | 1794 | 4bpp | `0x07DA12` |
| `0x2230C5` | `$E2:30C5` | GUN_HAZARD | 762 | 1109 |  | `0x07DA15` |
| `0x2233BF` | `$E2:33BF` | GUN_HAZARD | 760 | 992 | 4bpp | `0x07DA18` |
| `0x2236B7` | `$E2:36B7` | GUN_HAZARD | 760 | 1024 | 4bpp | `0x07DA1B` |
| `0x2239AF` | `$E2:39AF` | GUN_HAZARD | 756 | 1792 | 4bpp | `0x07DA1E` |
| `0x223CA3` | `$E2:3CA3` | GUN_HAZARD | 752 | 1024 | 4bpp | `0x07DA21` |
| `0x223F93` | `$E2:3F93` | GUN_HAZARD | 748 | 2050 |  | `0x07DA24` |
| `0x22427F` | `$E2:427F` | GUN_HAZARD | 746 | 1664 | 4bpp | `0x07DA27` |
| `0x224569` | `$E2:4569` | GUN_HAZARD | 742 | 2050 | 4bpp | `0x07DA2A` |
| `0x22484F` | `$E2:484F` | GUN_HAZARD | 741 | 2050 | 4bpp | `0x07DA2D` |
| `0x224B34` | `$E2:4B34` | GUN_HAZARD | 739 | 1216 |  | `0x07DA30` |
| `0x224E17` | `$E2:4E17` | GUN_HAZARD | 727 | 2050 |  | `0x07DA33` |
| `0x2250EE` | `$E2:50EE` | GUN_HAZARD | 727 | 920 |  | `0x07DA36` |
| `0x2253C5` | `$E2:53C5` | GUN_HAZARD | 722 | 1794 |  | `0x07DA39` |
| `0x225697` | `$E2:5697` | GUN_HAZARD | 717 | 1024 | 4bpp | `0x07DA3C` |
| `0x225964` | `$E2:5964` | GUN_HAZARD | 716 | 1024 | 4bpp | `0x07DA3F` |
| `0x225C30` | `$E2:5C30` | GUN_HAZARD | 715 | 1216 |  | `0x07DA42` |
| `0x225EFB` | `$E2:5EFB` | GUN_HAZARD | 715 | 1024 | 4bpp | `0x07DA45` |
| `0x2261C6` | `$E2:61C6` | GUN_HAZARD | 714 | 2050 |  | `0x07DA48` |
| `0x226490` | `$E2:6490` | GUN_HAZARD | 714 | 1794 | 4bpp | `0x07DA4B` |
| `0x22675A` | `$E2:675A` | GUN_HAZARD | 713 | 1024 | 4bpp | `0x07DA4E` |
| `0x226A23` | `$E2:6A23` | GUN_HAZARD | 710 | 1376 |  | `0x07DA51` |
| `0x226CE9` | `$E2:6CE9` | GUN_HAZARD | 705 | 1408 | 4bpp | `0x07DA54` |
| `0x226FAA` | `$E2:6FAA` | GUN_HAZARD | 703 | 1024 | 4bpp | `0x07DA57` |
| `0x227269` | `$E2:7269` | GUN_HAZARD | 693 | 2050 |  | `0x07DA5A` |
| `0x22751E` | `$E2:751E` | GUN_HAZARD | 691 | 1056 | 4bpp | `0x07DA5D` |
| `0x2277D1` | `$E2:77D1` | GUN_HAZARD | 685 | 896 | 4bpp | `0x07DA60` |
| `0x227A7E` | `$E2:7A7E` | GUN_HAZARD | 684 | 2048 |  | `0x07DA63` |
| `0x227D2A` | `$E2:7D2A` | GUN_HAZARD | 683 | 2060 |  | `0x07DA66` |
| `0x227FD5` | `$E2:7FD5` | GUN_HAZARD | 682 | 1794 |  | `0x07DA69` |
| `0x22827F` | `$E2:827F` | GUN_HAZARD | 681 | 1024 | 4bpp | `0x07DA6C` |
| `0x228528` | `$E2:8528` | GUN_HAZARD | 680 | 1024 | 4bpp | `0x07DA6F` |
| `0x2287D0` | `$E2:87D0` | GUN_HAZARD | 676 | 1024 | 4bpp | `0x07DA72` |
| `0x228A74` | `$E2:8A74` | GUN_HAZARD | 674 | 1024 | 4bpp | `0x07DA75` |
| `0x228D16` | `$E2:8D16` | GUN_HAZARD | 672 | 2048 | 4bpp | `0x07DA78` |
| `0x228FB6` | `$E2:8FB6` | GUN_HAZARD | 670 | 1028 |  | `0x07DA7B` |
| `0x229254` | `$E2:9254` | GUN_HAZARD | 668 | 1664 |  | `0x07DA7E` |
| `0x2294F0` | `$E2:94F0` | GUN_HAZARD | 664 | 1024 | 4bpp | `0x07DA81` |
| `0x229788` | `$E2:9788` | GUN_HAZARD | 662 | 1619 | 4bpp | `0x07DA84` |
| `0x229A1E` | `$E2:9A1E` | GUN_HAZARD | 655 | 1104 |  | `0x07DA87` |
| `0x229CAD` | `$E2:9CAD` | GUN_HAZARD | 655 | 1266 | 3bpp | `0x07DA8A` |
| `0x229F3C` | `$E2:9F3C` | GUN_HAZARD | 650 | 1024 | 4bpp | `0x07DA8D` |
| `0x22A1C6` | `$E2:A1C6` | GUN_HAZARD | 646 | 1794 |  | `0x07DA90` |
| `0x22A44C` | `$E2:A44C` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DA93` |
| `0x22A6CF` | `$E2:A6CF` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DA96` |
| `0x22A952` | `$E2:A952` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DA99` |
| `0x22ABD5` | `$E2:ABD5` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DA9C` |
| `0x22AE58` | `$E2:AE58` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DA9F` |
| `0x22B0DB` | `$E2:B0DB` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DAA2` |
| `0x22B35E` | `$E2:B35E` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DAA5` |
| `0x22B5E1` | `$E2:B5E1` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DAA8` |
| `0x22B864` | `$E2:B864` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DAAB` |
| `0x22BAE7` | `$E2:BAE7` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DAAE` |
| `0x22BD6A` | `$E2:BD6A` | GUN_HAZARD | 643 | 640 | 4bpp | `0x07DAB1` |
| `0x22BFED` | `$E2:BFED` | GUN_HAZARD | 641 | 640 | 4bpp | `0x07DAB4` |
| `0x22C26E` | `$E2:C26E` | GUN_HAZARD | 641 | 640 | 4bpp | `0x07DAB7` |
| `0x22C4EF` | `$E2:C4EF` | GUN_HAZARD | 640 | 640 | 4bpp | `0x07DABA` |
| `0x22C76F` | `$E2:C76F` | GUN_HAZARD | 640 | 640 | 4bpp | `0x07DABD` |
| `0x22C9EF` | `$E2:C9EF` | GUN_HAZARD | 640 | 640 | 4bpp | `0x07DAC0` |
| `0x22CC6F` | `$E2:CC6F` | GUN_HAZARD | 640 | 640 | 4bpp | `0x07DAC3` |
| `0x22CEEF` | `$E2:CEEF` | GUN_HAZARD | 638 | 640 | 4bpp | `0x07DAC6` |
| `0x22D16D` | `$E2:D16D` | GUN_HAZARD | 638 | 640 | 4bpp | `0x07DAC9` |
| `0x22D3EB` | `$E2:D3EB` | GUN_HAZARD | 634 | 640 | 4bpp | `0x07DACC` |
| `0x22D665` | `$E2:D665` | GUN_HAZARD | 634 | 640 | 4bpp | `0x07DACF` |
| `0x22D8DF` | `$E2:D8DF` | GUN_HAZARD | 633 | 640 | 4bpp | `0x07DAD2` |
| `0x22DB58` | `$E2:DB58` | GUN_HAZARD | 632 | 640 | 4bpp | `0x07DAD5` |
| `0x22DDD0` | `$E2:DDD0` | GUN_HAZARD | 632 | 640 | 4bpp | `0x07DAD8` |
| `0x22E048` | `$E2:E048` | GUN_HAZARD | 628 | 640 | 4bpp | `0x07DADB` |
| `0x22E2BC` | `$E2:E2BC` | GUN_HAZARD | 628 | 640 | 4bpp | `0x07DADE` |
| `0x22E530` | `$E2:E530` | GUN_HAZARD | 628 | 932 | 4bpp | `0x07DAE1` |
| `0x22E7A4` | `$E2:E7A4` | GUN_HAZARD | 627 | 640 | 4bpp | `0x07DAE4` |
| `0x22EA17` | `$E2:EA17` | GUN_HAZARD | 625 | 640 | 4bpp | `0x07DAE7` |
| `0x22EC88` | `$E2:EC88` | GUN_HAZARD | 624 | 640 | 4bpp | `0x07DAEA` |
| `0x22EEF8` | `$E2:EEF8` | GUN_HAZARD | 624 | 640 | 4bpp | `0x07DAED` |
| `0x22F168` | `$E2:F168` | GUN_HAZARD | 624 | 640 | 4bpp | `0x07DAF0` |
| `0x22F3D8` | `$E2:F3D8` | GUN_HAZARD | 624 | 640 | 4bpp | `0x07DAF3` |
| `0x22F648` | `$E2:F648` | GUN_HAZARD | 624 | 640 | 4bpp | `0x07DAF6` |
| `0x22F8B8` | `$E2:F8B8` | GUN_HAZARD | 623 | 640 | 4bpp | `0x07DAF9` |
| `0x22FB27` | `$E2:FB27` | GUN_HAZARD | 623 | 640 | 4bpp | `0x07DAFC` |
| `0x22FD96` | `$E2:FD96` | GUN_HAZARD | 618 | 640 | 4bpp | `0x07DAFF` |
| `0x230000` | `$E3:0000` | GUN_HAZARD | 623 | 640 | 4bpp | `0x07DB02`, `0x07066B` |
| `0x23026F` | `$E3:026F` | GUN_HAZARD | 623 | 2050 |  | `0x07DB05` |
| `0x2304DE` | `$E3:04DE` | GUN_HAZARD | 622 | 640 | 4bpp | `0x07DB08` |
| `0x23074C` | `$E3:074C` | GUN_HAZARD | 622 | 640 | 4bpp | `0x07DB0B` |
| `0x2309BA` | `$E3:09BA` | GUN_HAZARD | 622 | 640 | 4bpp | `0x07DB0E` |
| `0x230C28` | `$E3:0C28` | GUN_HAZARD | 622 | 640 | 4bpp | `0x07DB11` |
| `0x230E96` | `$E3:0E96` | GUN_HAZARD | 621 | 640 | 4bpp | `0x07DB14` |
| `0x231103` | `$E3:1103` | GUN_HAZARD | 620 | 640 | 4bpp | `0x07DB17` |
| `0x23136F` | `$E3:136F` | GUN_HAZARD | 619 | 1794 |  | `0x07DB1A` |
| `0x2315DA` | `$E3:15DA` | GUN_HAZARD | 618 | 640 | 4bpp | `0x07DB1D` |
| `0x231844` | `$E3:1844` | GUN_HAZARD | 616 | 640 | 4bpp | `0x07DB20` |
| `0x231AAC` | `$E3:1AAC` | GUN_HAZARD | 616 | 640 | 4bpp | `0x07DB23` |
| `0x231D14` | `$E3:1D14` | GUN_HAZARD | 615 | 1264 |  | `0x07DB26` |
| `0x231F7B` | `$E3:1F7B` | GUN_HAZARD | 615 | 640 | 4bpp | `0x07DB29` |
| `0x2321E2` | `$E3:21E2` | GUN_HAZARD | 615 | 640 | 4bpp | `0x07DB2C` |
| `0x232449` | `$E3:2449` | GUN_HAZARD | 615 | 640 | 4bpp | `0x07DB2F` |
| `0x2326B0` | `$E3:26B0` | GUN_HAZARD | 614 | 640 | 4bpp | `0x07DB32` |
| `0x232916` | `$E3:2916` | GUN_HAZARD | 613 | 640 | 4bpp | `0x07DB35` |
| `0x232B7B` | `$E3:2B7B` | GUN_HAZARD | 613 | 640 | 4bpp | `0x07DB38` |
| `0x232DE0` | `$E3:2DE0` | GUN_HAZARD | 613 | 640 | 4bpp | `0x07DB3B` |
| `0x233045` | `$E3:3045` | GUN_HAZARD | 612 | 640 | 4bpp | `0x07DB3E` |
| `0x2332A9` | `$E3:32A9` | GUN_HAZARD | 612 | 640 | 4bpp | `0x07DB41` |
| `0x23350D` | `$E3:350D` | GUN_HAZARD | 612 | 640 | 4bpp | `0x07DB44` |
| `0x233771` | `$E3:3771` | GUN_HAZARD | 612 | 640 | 4bpp | `0x07DB47` |
| `0x2339D5` | `$E3:39D5` | GUN_HAZARD | 612 | 640 | 4bpp | `0x07DB4A` |
| `0x233C39` | `$E3:3C39` | GUN_HAZARD | 611 | 1692 |  | `0x07DB4D` |
| `0x233E9C` | `$E3:3E9C` | GUN_HAZARD | 611 | 2050 | 4bpp | `0x07DB50` |
| `0x2340FF` | `$E3:40FF` | GUN_HAZARD | 610 | 640 | 4bpp | `0x07DB53` |
| `0x234361` | `$E3:4361` | GUN_HAZARD | 610 | 640 | 4bpp | `0x07DB56` |
| `0x2345C3` | `$E3:45C3` | GUN_HAZARD | 609 | 640 | 4bpp | `0x07DB59` |
| `0x234824` | `$E3:4824` | GUN_HAZARD | 608 | 640 | 4bpp | `0x07DB5C` |
| `0x234A84` | `$E3:4A84` | GUN_HAZARD | 608 | 640 | 4bpp | `0x07DB5F` |
| `0x234CE4` | `$E3:4CE4` | GUN_HAZARD | 607 | 640 | 4bpp | `0x07DB62` |
| `0x234F43` | `$E3:4F43` | GUN_HAZARD | 607 | 640 | 4bpp | `0x07DB65` |
| `0x2351A2` | `$E3:51A2` | GUN_HAZARD | 606 | 640 | 4bpp | `0x07DB68` |
| `0x235400` | `$E3:5400` | GUN_HAZARD | 606 | 640 | 4bpp | `0x07DB6B` |
| `0x23565E` | `$E3:565E` | GUN_HAZARD | 605 | 640 | 4bpp | `0x07DB6E` |
| `0x2358BB` | `$E3:58BB` | GUN_HAZARD | 605 | 640 | 4bpp | `0x07DB71` |
| `0x235B18` | `$E3:5B18` | GUN_HAZARD | 605 | 640 | 4bpp | `0x07DB74` |
| `0x235D75` | `$E3:5D75` | GUN_HAZARD | 605 | 1794 | 4bpp | `0x07DB77` |
| `0x235FD2` | `$E3:5FD2` | GUN_HAZARD | 604 | 640 | 4bpp | `0x07DB7A` |
| `0x23622E` | `$E3:622E` | GUN_HAZARD | 604 | 640 | 4bpp | `0x07DB7D` |
| `0x23648A` | `$E3:648A` | GUN_HAZARD | 603 | 640 | 4bpp | `0x07DB80` |
| `0x2366E5` | `$E3:66E5` | GUN_HAZARD | 602 | 640 | 4bpp | `0x07DB83` |
| `0x23693F` | `$E3:693F` | GUN_HAZARD | 602 | 640 | 4bpp | `0x07DB86` |
| `0x236B99` | `$E3:6B99` | GUN_HAZARD | 602 | 640 | 4bpp | `0x07DB89` |
| `0x236DF3` | `$E3:6DF3` | GUN_HAZARD | 601 | 640 | 4bpp | `0x07DB8C` |
| `0x23704C` | `$E3:704C` | GUN_HAZARD | 601 | 1615 | 4bpp | `0x07DB8F` |
| `0x2372A5` | `$E3:72A5` | GUN_HAZARD | 601 | 1024 | 4bpp | `0x07DB92` |
| `0x2374FE` | `$E3:74FE` | GUN_HAZARD | 600 | 640 | 4bpp | `0x07DB95` |
| `0x237756` | `$E3:7756` | GUN_HAZARD | 600 | 640 | 4bpp | `0x07DB98` |
| `0x2379AE` | `$E3:79AE` | GUN_HAZARD | 600 | 640 | 4bpp | `0x07DB9B` |
| `0x237C06` | `$E3:7C06` | GUN_HAZARD | 600 | 640 | 4bpp | `0x07DB9E` |
| `0x237E5E` | `$E3:7E5E` | GUN_HAZARD | 599 | 640 | 4bpp | `0x07DBA1` |
| `0x2380B5` | `$E3:80B5` | GUN_HAZARD | 598 | 640 | 4bpp | `0x07DBA4` |
| `0x23830B` | `$E3:830B` | GUN_HAZARD | 598 | 640 | 4bpp | `0x07DBA7` |
| `0x238561` | `$E3:8561` | GUN_HAZARD | 598 | 640 | 4bpp | `0x07DBAA` |
| `0x2387B7` | `$E3:87B7` | GUN_HAZARD | 598 | 640 | 4bpp | `0x07DBAD` |
| `0x238A0D` | `$E3:8A0D` | GUN_HAZARD | 598 | 1794 |  | `0x07DBB0` |
| `0x238C63` | `$E3:8C63` | GUN_HAZARD | 598 | 1024 | 4bpp | `0x07DBB3` |
| `0x238EB9` | `$E3:8EB9` | GUN_HAZARD | 597 | 640 | 4bpp | `0x07DBB6` |
| `0x23910E` | `$E3:910E` | GUN_HAZARD | 596 | 640 | 4bpp | `0x07DBB9` |
| `0x239362` | `$E3:9362` | GUN_HAZARD | 596 | 640 | 4bpp | `0x07DBBC` |
| `0x2395B6` | `$E3:95B6` | GUN_HAZARD | 596 | 640 | 4bpp | `0x07DBBF` |
| `0x23980A` | `$E3:980A` | GUN_HAZARD | 594 | 640 | 4bpp | `0x07DBC2` |
| `0x239A5C` | `$E3:9A5C` | GUN_HAZARD | 594 | 640 | 4bpp | `0x07DBC5` |
| `0x239CAE` | `$E3:9CAE` | GUN_HAZARD | 594 | 640 | 4bpp | `0x07DBC8` |
| `0x239F00` | `$E3:9F00` | GUN_HAZARD | 594 | 640 | 4bpp | `0x07DBCB` |
| `0x23A152` | `$E3:A152` | GUN_HAZARD | 594 | 640 | 4bpp | `0x07DBCE` |
| `0x23A3A4` | `$E3:A3A4` | GUN_HAZARD | 594 | 2050 |  | `0x07DBD1` |
| `0x23A5F6` | `$E3:A5F6` | GUN_HAZARD | 594 | 722 | 4bpp | `0x07DBD4` |
| `0x23A848` | `$E3:A848` | GUN_HAZARD | 593 | 640 | 4bpp | `0x07DBD7` |
| `0x23AA99` | `$E3:AA99` | GUN_HAZARD | 593 | 640 | 4bpp | `0x07DBDA` |
| `0x23ACEA` | `$E3:ACEA` | GUN_HAZARD | 592 | 640 | 4bpp | `0x07DBDD` |
| `0x23AF3A` | `$E3:AF3A` | GUN_HAZARD | 592 | 640 | 4bpp | `0x07DBE0` |
| `0x23B18A` | `$E3:B18A` | GUN_HAZARD | 592 | 640 | 4bpp | `0x07DBE3` |
| `0x23B3DA` | `$E3:B3DA` | GUN_HAZARD | 592 | 640 | 4bpp | `0x07DBE6` |
| `0x23B62A` | `$E3:B62A` | GUN_HAZARD | 592 | 640 | 4bpp | `0x07DBE9` |
| `0x23B87A` | `$E3:B87A` | GUN_HAZARD | 591 | 640 | 4bpp | `0x07DBEC` |
| `0x23BAC9` | `$E3:BAC9` | GUN_HAZARD | 591 | 640 | 4bpp | `0x07DBEF` |
| `0x23BD18` | `$E3:BD18` | GUN_HAZARD | 590 | 640 | 4bpp | `0x07DBF2` |
| `0x23BF66` | `$E3:BF66` | GUN_HAZARD | 589 | 640 | 4bpp | `0x07DBF5` |
| `0x23C1B3` | `$E3:C1B3` | GUN_HAZARD | 589 | 640 | 4bpp | `0x07DBF8` |
| `0x23C400` | `$E3:C400` | GUN_HAZARD | 588 | 640 | 4bpp | `0x07DBFB` |
| `0x23C64C` | `$E3:C64C` | GUN_HAZARD | 588 | 640 | 4bpp | `0x07DBFE` |
| `0x23C898` | `$E3:C898` | GUN_HAZARD | 586 | 640 | 4bpp | `0x07DC01` |
| `0x23CAE2` | `$E3:CAE2` | GUN_HAZARD | 586 | 640 | 4bpp | `0x07DC04` |
| `0x23CD2C` | `$E3:CD2C` | GUN_HAZARD | 586 | 640 | 4bpp | `0x07DC07` |
| `0x23CF76` | `$E3:CF76` | GUN_HAZARD | 586 | 640 | 4bpp | `0x07DC0A` |
| `0x23D1C0` | `$E3:D1C0` | GUN_HAZARD | 586 | 640 | 4bpp | `0x07DC0D` |
| `0x23D40A` | `$E3:D40A` | GUN_HAZARD | 586 | 1120 |  | `0x07DC10` |
| `0x23D654` | `$E3:D654` | GUN_HAZARD | 585 | 640 | 4bpp | `0x07DC13` |
| `0x23D89D` | `$E3:D89D` | GUN_HAZARD | 581 | 640 | 4bpp | `0x07DC16` |
| `0x23DAE2` | `$E3:DAE2` | GUN_HAZARD | 581 | 4098 |  | `0x07DC19` |
| `0x23DD27` | `$E3:DD27` | GUN_HAZARD | 580 | 640 | 4bpp | `0x07DC1C` |
| `0x23DF6B` | `$E3:DF6B` | GUN_HAZARD | 580 | 640 | 4bpp | `0x07DC1F` |
| `0x23E1AF` | `$E3:E1AF` | GUN_HAZARD | 580 | 640 | 4bpp | `0x07DC22` |
| `0x23E3F3` | `$E3:E3F3` | GUN_HAZARD | 580 | 1794 |  | `0x07DC25` |
| `0x23E637` | `$E3:E637` | GUN_HAZARD | 579 | 1024 | 4bpp | `0x07DC28` |
| `0x23E87A` | `$E3:E87A` | GUN_HAZARD | 578 | 640 | 4bpp | `0x07DC2B` |
| `0x23EABC` | `$E3:EABC` | GUN_HAZARD | 578 | 640 | 4bpp | `0x07DC2E` |
| `0x23ECFE` | `$E3:ECFE` | GUN_HAZARD | 578 | 640 | 4bpp | `0x07DC31` |
| `0x23EF40` | `$E3:EF40` | GUN_HAZARD | 577 | 640 | 4bpp | `0x07DC34` |
| `0x23F181` | `$E3:F181` | GUN_HAZARD | 577 | 640 | 4bpp | `0x07DC37` |
| `0x23F3C2` | `$E3:F3C2` | GUN_HAZARD | 577 | 640 | 4bpp | `0x07DC3A` |
| `0x23F603` | `$E3:F603` | GUN_HAZARD | 575 | 640 | 4bpp | `0x07DC3D` |
| `0x23F842` | `$E3:F842` | GUN_HAZARD | 574 | 640 | 4bpp | `0x07DC40` |
| `0x23FA80` | `$E3:FA80` | GUN_HAZARD | 574 | 1024 | 4bpp | `0x07DC43` |
| `0x23FCBE` | `$E3:FCBE` | GUN_HAZARD | 573 | 3586 |  | `0x07DC46` |
| `0x23FEFB` | `$E3:FEFB` | GUN_HAZARD | 256 | 290 |  | `0x07DC49` |
| `0x240000` | `$E4:0000` | GUN_HAZARD | 572 | 640 | 4bpp | `0x07DC4C`, `0x0704CB` +1 |
| `0x24023C` | `$E4:023C` | GUN_HAZARD | 572 | 640 | 4bpp | `0x07DC4F` |
| `0x240478` | `$E4:0478` | GUN_HAZARD | 572 | 1024 | 4bpp | `0x07DC52` |
| `0x2406B4` | `$E4:06B4` | GUN_HAZARD | 571 | 640 | 4bpp | `0x07DC55` |
| `0x2408EF` | `$E4:08EF` | GUN_HAZARD | 570 | 640 | 4bpp | `0x07DC58` |
| `0x240B29` | `$E4:0B29` | GUN_HAZARD | 570 | 640 | 4bpp | `0x07DC5B` |
| `0x240D63` | `$E4:0D63` | GUN_HAZARD | 569 | 640 | 4bpp | `0x07DC5E` |
| `0x240F9C` | `$E4:0F9C` | GUN_HAZARD | 567 | 1024 | 4bpp | `0x07DC61` |
| `0x2411D3` | `$E4:11D3` | GUN_HAZARD | 567 | 1024 | 4bpp | `0x07DC64` |
| `0x24140A` | `$E4:140A` | GUN_HAZARD | 566 | 640 | 4bpp | `0x07DC67` |
| `0x241640` | `$E4:1640` | GUN_HAZARD | 566 | 1024 | 4bpp | `0x07DC6A` |
| `0x241876` | `$E4:1876` | GUN_HAZARD | 564 | 640 | 4bpp | `0x07DC6D` |
| `0x241AAA` | `$E4:1AAA` | GUN_HAZARD | 564 | 640 | 4bpp | `0x07DC70` |
| `0x241CDE` | `$E4:1CDE` | GUN_HAZARD | 564 | 640 | 4bpp | `0x07DC73` |
| `0x241F12` | `$E4:1F12` | GUN_HAZARD | 563 | 640 | 4bpp | `0x07DC76` |
| `0x242145` | `$E4:2145` | GUN_HAZARD | 562 | 640 | 4bpp | `0x07DC79` |
| `0x242377` | `$E4:2377` | GUN_HAZARD | 562 | 640 | 4bpp | `0x07DC7C` |
| `0x2425A9` | `$E4:25A9` | GUN_HAZARD | 560 | 4096 | 4bpp | `0x07DC7F` |
| `0x2427D9` | `$E4:27D9` | GUN_HAZARD | 560 | 640 | 4bpp | `0x07DC82` |
| `0x242A09` | `$E4:2A09` | GUN_HAZARD | 560 | 640 | 4bpp | `0x07DC85` |
| `0x242C39` | `$E4:2C39` | GUN_HAZARD | 556 | 640 | 4bpp | `0x07DC88` |
| `0x242E65` | `$E4:2E65` | GUN_HAZARD | 556 | 640 | 4bpp | `0x07DC8B` |
| `0x243091` | `$E4:3091` | GUN_HAZARD | 556 | 640 | 4bpp | `0x07DC8E` |
| `0x2432BD` | `$E4:32BD` | GUN_HAZARD | 555 | 1024 | 4bpp | `0x07DC91` |
| `0x2434E8` | `$E4:34E8` | GUN_HAZARD | 554 | 640 | 4bpp | `0x07DC94` |
| `0x243712` | `$E4:3712` | GUN_HAZARD | 553 | 3586 |  | `0x07DC97` |
| `0x24393B` | `$E4:393B` | GUN_HAZARD | 552 | 640 | 4bpp | `0x07DC9A` |
| `0x243B63` | `$E4:3B63` | GUN_HAZARD | 550 | 640 | 4bpp | `0x07DC9D` |
| `0x243D89` | `$E4:3D89` | GUN_HAZARD | 550 | 1024 | 4bpp | `0x07DCA0` |
| `0x243FAF` | `$E4:3FAF` | GUN_HAZARD | 548 | 640 | 4bpp | `0x07DCA3` |
| `0x2441D3` | `$E4:41D3` | GUN_HAZARD | 546 | 640 | 4bpp | `0x07DCA6` |
| `0x2443F5` | `$E4:43F5` | GUN_HAZARD | 546 | 640 | 4bpp | `0x07DCA9` |
| `0x244617` | `$E4:4617` | GUN_HAZARD | 546 | 623 |  | `0x07DCAC` |
| `0x244839` | `$E4:4839` | GUN_HAZARD | 546 | 1024 | 4bpp | `0x07DCAF` |
| `0x244A5B` | `$E4:4A5B` | GUN_HAZARD | 544 | 640 | 4bpp | `0x07DCB2` |
| `0x244C7B` | `$E4:4C7B` | GUN_HAZARD | 543 | 1024 | 4bpp | `0x07DCB5` |
| `0x244E9A` | `$E4:4E9A` | GUN_HAZARD | 542 | 1280 | 4bpp | `0x07DCB8` |
| `0x2450B8` | `$E4:50B8` | GUN_HAZARD | 540 | 640 | 4bpp | `0x07DCBB` |
| `0x2452D4` | `$E4:52D4` | GUN_HAZARD | 540 | 640 | 4bpp | `0x07DCBE` |
| `0x2454F0` | `$E4:54F0` | GUN_HAZARD | 540 | 640 | 4bpp | `0x07DCC1` |
| `0x24570C` | `$E4:570C` | GUN_HAZARD | 540 | 640 | 4bpp | `0x07DCC4` |
| `0x245928` | `$E4:5928` | GUN_HAZARD | 538 | 640 | 4bpp | `0x07DCC7` |
| `0x245B42` | `$E4:5B42` | GUN_HAZARD | 538 | 640 | 4bpp | `0x07DCCA` |
| `0x245D5C` | `$E4:5D5C` | GUN_HAZARD | 538 | 1024 | 4bpp | `0x07DCCD` |
| `0x245F76` | `$E4:5F76` | GUN_HAZARD | 536 | 2050 |  | `0x07DCD0` |
| `0x24618E` | `$E4:618E` | GUN_HAZARD | 534 | 1024 | 4bpp | `0x07DCD3` |
| `0x2463A4` | `$E4:63A4` | GUN_HAZARD | 526 | 640 | 4bpp | `0x07DCD6` |
| `0x2465B2` | `$E4:65B2` | GUN_HAZARD | 526 | 640 | 4bpp | `0x07DCD9` |
| `0x2467C0` | `$E4:67C0` | GUN_HAZARD | 524 | 640 | 4bpp | `0x07DCDC` |
| `0x2469CC` | `$E4:69CC` | GUN_HAZARD | 524 | 640 | 4bpp | `0x07DCDF` |
| `0x246BD8` | `$E4:6BD8` | GUN_HAZARD | 524 | 1024 | 4bpp | `0x07DCE2` |
| `0x246DE4` | `$E4:6DE4` | GUN_HAZARD | 518 | 640 | 4bpp | `0x07DCE5` |
| `0x246FEA` | `$E4:6FEA` | GUN_HAZARD | 517 | 2050 |  | `0x07DCE8` |
| `0x2471EF` | `$E4:71EF` | GUN_HAZARD | 517 | 1957 | 4bpp | `0x07DCEB` |
| `0x2473F4` | `$E4:73F4` | GUN_HAZARD | 515 | 512 |  | `0x07DCEE` |
| `0x2475F7` | `$E4:75F7` | GUN_HAZARD | 515 | 512 |  | `0x07DCF1` |
| `0x2477FA` | `$E4:77FA` | GUN_HAZARD | 515 | 512 |  | `0x07DCF4` |
| `0x2479FD` | `$E4:79FD` | GUN_HAZARD | 514 | 860 |  | `0x07DCF7` |
| `0x247BFF` | `$E4:7BFF` | GUN_HAZARD | 512 | 1794 |  | `0x07DCFA` |
| `0x247DFF` | `$E4:7DFF` | GUN_HAZARD | 511 | 3074 |  | `0x07DCFD` |
| `0x247FFE` | `$E4:7FFE` | GUN_HAZARD | 511 | 770 |  | `0x07DD00` |
| `0x2481FD` | `$E4:81FD` | GUN_HAZARD | 510 | 640 | 4bpp | `0x07DD03` |
| `0x2483FB` | `$E4:83FB` | GUN_HAZARD | 508 | 2816 | 4bpp | `0x07DD06` |
| `0x2485F7` | `$E4:85F7` | GUN_HAZARD | 506 | 640 | 4bpp | `0x07DD09` |
| `0x2487F1` | `$E4:87F1` | GUN_HAZARD | 505 | 596 | 4bpp | `0x07DD0C` |
| `0x2489EA` | `$E4:89EA` | GUN_HAZARD | 495 | 1362 |  | `0x07DD0F` |
| `0x248BD9` | `$E4:8BD9` | GUN_HAZARD | 495 | 1794 |  | `0x07DD12` |
| `0x248DC8` | `$E4:8DC8` | GUN_HAZARD | 493 | 1024 | 4bpp | `0x07DD15` |
| `0x248FB5` | `$E4:8FB5` | GUN_HAZARD | 490 | 1794 | 3bpp | `0x07DD18` |
| `0x24919F` | `$E4:919F` | GUN_HAZARD | 486 | 834 |  | `0x07DD1B` |
| `0x249385` | `$E4:9385` | GUN_HAZARD | 484 | 1024 | 4bpp | `0x07DD1E` |
| `0x249569` | `$E4:9569` | GUN_HAZARD | 483 | 2050 |  | `0x07DD21` |
| `0x24974C` | `$E4:974C` | GUN_HAZARD | 483 | 480 |  | `0x07DD24` |
| `0x24992F` | `$E4:992F` | GUN_HAZARD | 482 | 1794 |  | `0x07DD27` |
| `0x249B11` | `$E4:9B11` | GUN_HAZARD | 477 | 1794 | 3bpp | `0x07DD2A` |
| `0x249CEE` | `$E4:9CEE` | GUN_HAZARD | 477 | 1328 |  | `0x07DD2D` |
| `0x249ECB` | `$E4:9ECB` | GUN_HAZARD | 476 | 832 |  | `0x07DD30` |
| `0x24A0A7` | `$E4:A0A7` | GUN_HAZARD | 476 | 1794 | 4bpp | `0x07DD33` |
| `0x24A283` | `$E4:A283` | GUN_HAZARD | 474 | 1024 |  | `0x07DD36` |
| `0x24A45D` | `$E4:A45D` | GUN_HAZARD | 473 | 3586 |  | `0x07DD39` |
| `0x24A636` | `$E4:A636` | GUN_HAZARD | 472 | 768 | 4bpp | `0x07DD3C` |
| `0x24A80E` | `$E4:A80E` | GUN_HAZARD | 470 | 640 | 4bpp | `0x07DD3F` |
| `0x24A9E4` | `$E4:A9E4` | GUN_HAZARD | 469 | 649 |  | `0x07DD42` |
| `0x24ABB9` | `$E4:ABB9` | GUN_HAZARD | 468 | 1794 | 3bpp | `0x07DD45` |
| `0x24AD8D` | `$E4:AD8D` | GUN_HAZARD | 467 | 2050 |  | `0x07DD48` |
| `0x24AF60` | `$E4:AF60` | GUN_HAZARD | 467 | 2050 |  | `0x07DD4B` |
| `0x24B133` | `$E4:B133` | GUN_HAZARD | 467 | 1280 | 3bpp | `0x07DD4E` |
| `0x24B306` | `$E4:B306` | GUN_HAZARD | 466 | 1794 |  | `0x07DD51` |
| `0x24B4D8` | `$E4:B4D8` | GUN_HAZARD | 462 | 3885 | 4bpp | `0x07DD54` |
| `0x24B6A6` | `$E4:B6A6` | GUN_HAZARD | 461 | 596 |  | `0x07DD57` |
| `0x24B873` | `$E4:B873` | GUN_HAZARD | 452 | 2050 |  | `0x07DD5A` |
| `0x24BA37` | `$E4:BA37` | GUN_HAZARD | 452 | 2050 |  | `0x07DD5D` |
| `0x24BBFB` | `$E4:BBFB` | GUN_HAZARD | 450 | 1794 | 3bpp | `0x07DD60` |
| `0x24BDBD` | `$E4:BDBD` | GUN_HAZARD | 450 | 1794 | 3bpp | `0x07DD63` |
| `0x24BF7F` | `$E4:BF7F` | GUN_HAZARD | 449 | 896 | 4bpp | `0x07DD66` |
| `0x24C140` | `$E4:C140` | GUN_HAZARD | 446 | 569 |  | `0x07DD69` |
| `0x24C2FE` | `$E4:C2FE` | GUN_HAZARD | 446 | 768 | 4bpp | `0x07DD6C` |
| `0x24C4BC` | `$E4:C4BC` | GUN_HAZARD | 443 | 3074 |  | `0x07DD6F` |
| `0x24C677` | `$E4:C677` | GUN_HAZARD | 442 | 2050 |  | `0x07DD72` |
| `0x24C831` | `$E4:C831` | GUN_HAZARD | 435 | 2050 | 4bpp | `0x07DD75` |
| `0x24C9E4` | `$E4:C9E4` | GUN_HAZARD | 434 | 1024 | 4bpp | `0x07DD78` |
| `0x24CB96` | `$E4:CB96` | GUN_HAZARD | 433 | 618 |  | `0x07DD7B` |
| `0x24CD47` | `$E4:CD47` | GUN_HAZARD | 433 | 1024 | 4bpp | `0x07DD7E` |
| `0x24CEF8` | `$E4:CEF8` | GUN_HAZARD | 432 | 1024 | 4bpp | `0x07DD81` |
| `0x24D0A8` | `$E4:D0A8` | GUN_HAZARD | 431 | 896 | 4bpp | `0x07DD84` |
| `0x24D257` | `$E4:D257` | GUN_HAZARD | 426 | 3074 |  | `0x07DD87` |
| `0x24D401` | `$E4:D401` | GUN_HAZARD | 426 | 541 |  | `0x07DD8A` |
| `0x24D5AB` | `$E4:D5AB` | GUN_HAZARD | 426 | 896 | 4bpp | `0x07DD8D` |
| `0x24D755` | `$E4:D755` | GUN_HAZARD | 425 | 1794 |  | `0x07DD90` |
| `0x24D8FE` | `$E4:D8FE` | GUN_HAZARD | 419 | 2050 |  | `0x07DD93` |
| `0x24DAA1` | `$E4:DAA1` | GUN_HAZARD | 419 | 1280 | 4bpp | `0x07DD96` |
| `0x24DC44` | `$E4:DC44` | GUN_HAZARD | 416 | 912 |  | `0x07DD99` |
| `0x24DDE4` | `$E4:DDE4` | GUN_HAZARD | 414 | 569 |  | `0x07DD9C` |
| `0x24DF82` | `$E4:DF82` | GUN_HAZARD | 411 | 2050 |  | `0x07DD9F` |
| `0x24E11D` | `$E4:E11D` | GUN_HAZARD | 408 | 452 |  | `0x07DDA2` |
| `0x24E2B5` | `$E4:E2B5` | GUN_HAZARD | 408 | 1794 | 4bpp | `0x07DDA5` |
| `0x24E44D` | `$E4:E44D` | GUN_HAZARD | 406 | 618 |  | `0x07DDA8` |
| `0x24E5E3` | `$E4:E5E3` | GUN_HAZARD | 405 | 1040 | 4bpp | `0x07DDAB` |
| `0x24E778` | `$E4:E778` | GUN_HAZARD | 405 | 1026 |  | `0x07DDAE` |
| `0x24E90D` | `$E4:E90D` | GUN_HAZARD | 403 | 2562 |  | `0x07DDB1` |
| `0x24EAA0` | `$E4:EAA0` | GUN_HAZARD | 403 | 2050 |  | `0x07DDB4` |
| `0x24EC33` | `$E4:EC33` | GUN_HAZARD | 403 | 2050 |  | `0x07DDB7` |
| `0x24EDC6` | `$E4:EDC6` | GUN_HAZARD | 403 | 1024 | 4bpp | `0x07DDBA` |
| `0x24EF59` | `$E4:EF59` | GUN_HAZARD | 401 | 2704 |  | `0x07DDBD` |
| `0x24F0EA` | `$E4:F0EA` | GUN_HAZARD | 399 | 880 |  | `0x07DDC0` |
| `0x24F279` | `$E4:F279` | GUN_HAZARD | 399 | 592 | 4bpp | `0x07DDC3` |
| `0x24F408` | `$E4:F408` | GUN_HAZARD | 399 | 1024 | 4bpp | `0x07DDC6` |
| `0x24F597` | `$E4:F597` | GUN_HAZARD | 397 | 1024 | 4bpp | `0x07DDC9` |
| `0x24F724` | `$E4:F724` | GUN_HAZARD | 395 | 3586 |  | `0x07DDCC` |
| `0x24F8AF` | `$E4:F8AF` | GUN_HAZARD | 394 | 2050 |  | `0x07DDCF` |
| `0x24FA39` | `$E4:FA39` | GUN_HAZARD | 394 | 1024 | 4bpp | `0x07DDD2` |
| `0x24FBC3` | `$E4:FBC3` | GUN_HAZARD | 393 | 2050 |  | `0x07DDD5` |
| `0x24FD4C` | `$E4:FD4C` | GUN_HAZARD | 392 | 512 | 4bpp | `0x07DDD8` |
| `0x24FED4` | `$E4:FED4` | GUN_HAZARD | 300 | 896 |  | `0x07DDDB` |
| `0x250000` | `$E5:0000` | GUN_HAZARD | 389 | 2050 |  | `0x07DDDE`, `0x0707F3` |
| `0x250185` | `$E5:0185` | GUN_HAZARD | 387 | 656 |  | `0x07DDE1` |
| `0x250308` | `$E5:0308` | GUN_HAZARD | 385 | 1184 | 4bpp | `0x07DDE4` |
| `0x250489` | `$E5:0489` | GUN_HAZARD | 381 | 640 | 4bpp | `0x07DDE7` |
| `0x250606` | `$E5:0606` | GUN_HAZARD | 381 | 514 |  | `0x07DDEA` |
| `0x250783` | `$E5:0783` | GUN_HAZARD | 377 | 2050 |  | `0x07DDED` |
| `0x2508FC` | `$E5:08FC` | GUN_HAZARD | 377 | 768 | 4bpp | `0x07DDF0` |
| `0x250A75` | `$E5:0A75` | GUN_HAZARD | 376 | 1154 |  | `0x07DDF3` |
| `0x250BED` | `$E5:0BED` | GUN_HAZARD | 375 | 642 |  | `0x07DDF6` |
| `0x250D64` | `$E5:0D64` | GUN_HAZARD | 375 | 1313 | 4bpp | `0x07DDF9` |
| `0x250EDB` | `$E5:0EDB` | GUN_HAZARD | 373 | 512 | 4bpp | `0x07DDFC` |
| `0x251050` | `$E5:1050` | GUN_HAZARD | 370 | 512 | 4bpp | `0x07DDFF` |
| `0x2511C2` | `$E5:11C2` | GUN_HAZARD | 365 | 2306 | 4bpp | `0x07DE02` |
| `0x25132F` | `$E5:132F` | GUN_HAZARD | 364 | 425 |  | `0x07DE05` |
| `0x25149B` | `$E5:149B` | GUN_HAZARD | 364 | 1024 | 4bpp | `0x07DE08` |
| `0x251607` | `$E5:1607` | GUN_HAZARD | 362 | 492 |  | `0x07DE0B` |
| `0x251771` | `$E5:1771` | GUN_HAZARD | 361 | 1612 |  | `0x07DE0E` |
| `0x2518DA` | `$E5:18DA` | GUN_HAZARD | 357 | 384 |  | `0x07DE11` |
| `0x251A3F` | `$E5:1A3F` | GUN_HAZARD | 356 | 512 | 4bpp | `0x07DE14` |
| `0x251BA3` | `$E5:1BA3` | GUN_HAZARD | 356 | 512 | 4bpp | `0x07DE17` |
| `0x251D07` | `$E5:1D07` | GUN_HAZARD | 352 | 640 |  | `0x07DE1A` |
| `0x251E67` | `$E5:1E67` | GUN_HAZARD | 352 | 611 |  | `0x07DE1D` |
| `0x251FC7` | `$E5:1FC7` | GUN_HAZARD | 341 | 1008 |  | `0x07DE20` |
| `0x25211C` | `$E5:211C` | GUN_HAZARD | 334 | 1794 |  | `0x07DE23` |
| `0x25226A` | `$E5:226A` | GUN_HAZARD | 333 | 3074 |  | `0x07DE26` |
| `0x2523B7` | `$E5:23B7` | GUN_HAZARD | 332 | 1794 |  | `0x07DE29` |
| `0x252503` | `$E5:2503` | GUN_HAZARD | 331 | 1794 |  | `0x07DE2C` |
| `0x25264E` | `$E5:264E` | GUN_HAZARD | 329 | 1755 | 4bpp | `0x07DE2F` |
| `0x252797` | `$E5:2797` | GUN_HAZARD | 315 | 1728 |  | `0x07DE32` |
| `0x2528D2` | `$E5:28D2` | GUN_HAZARD | 314 | 1794 | 4bpp | `0x07DE35` |
| `0x252A0C` | `$E5:2A0C` | GUN_HAZARD | 312 | 1792 |  | `0x07DE38` |
| `0x252B44` | `$E5:2B44` | GUN_HAZARD | 310 | 1627 | 4bpp | `0x07DE3B` |
| `0x252C7A` | `$E5:2C7A` | GUN_HAZARD | 309 | 434 |  | `0x07DE3E` |
| `0x252DAF` | `$E5:2DAF` | GUN_HAZARD | 308 | 4823 | 4bpp | `0x07DE41` |
| `0x252EE3` | `$E5:2EE3` | GUN_HAZARD | 306 | 2050 |  | `0x07DE44` |
| `0x253015` | `$E5:3015` | GUN_HAZARD | 306 | 415 |  | `0x07DE47` |
| `0x253147` | `$E5:3147` | GUN_HAZARD | 297 | 394 |  | `0x07DE4A` |
| `0x253270` | `$E5:3270` | GUN_HAZARD | 297 | 512 | 4bpp | `0x07DE4D` |
| `0x253399` | `$E5:3399` | GUN_HAZARD | 296 | 1794 |  | `0x07DE50` |
| `0x2534C1` | `$E5:34C1` | GUN_HAZARD | 294 | 618 |  | `0x07DE53` |
| `0x2535E7` | `$E5:35E7` | GUN_HAZARD | 294 | 429 |  | `0x07DE56` |
| `0x25370D` | `$E5:370D` | GUN_HAZARD | 289 | 2048 | 4bpp | `0x07DE59` |
| `0x25382E` | `$E5:382E` | GUN_HAZARD | 288 | 3586 |  | `0x07DE5C` |
| `0x25394E` | `$E5:394E` | GUN_HAZARD | 288 | 422 |  | `0x07DE5F` |
| `0x253A6E` | `$E5:3A6E` | GUN_HAZARD | 286 | 461 |  | `0x07DE62` |
| `0x253B8C` | `$E5:3B8C` | GUN_HAZARD | 286 | 352 |  | `0x07DE65` |
| `0x253CAA` | `$E5:3CAA` | GUN_HAZARD | 281 | 649 | 4bpp | `0x07DE68` |
| `0x253DC3` | `$E5:3DC3` | GUN_HAZARD | 279 | 1794 |  | `0x07DE6B` |
| `0x253EDA` | `$E5:3EDA` | GUN_HAZARD | 279 | 394 |  | `0x07DE6E` |
| `0x253FF1` | `$E5:3FF1` | GUN_HAZARD | 279 | 320 |  | `0x07DE71` |
| `0x254108` | `$E5:4108` | GUN_HAZARD | 278 | 2050 |  | `0x07DE74` |
| `0x25421E` | `$E5:421E` | GUN_HAZARD | 274 | 522 |  | `0x07DE77` |
| `0x254330` | `$E5:4330` | GUN_HAZARD | 274 | 679 | 4bpp | `0x07DE7A` |
| `0x254442` | `$E5:4442` | GUN_HAZARD | 273 | 384 |  | `0x07DE7D` |
| `0x254553` | `$E5:4553` | GUN_HAZARD | 273 | 624 |  | `0x07DE80` |
| `0x254664` | `$E5:4664` | GUN_HAZARD | 272 | 408 |  | `0x07DE83` |
| `0x254774` | `$E5:4774` | GUN_HAZARD | 271 | 528 | 4bpp | `0x07DE86` |
| `0x254883` | `$E5:4883` | GUN_HAZARD | 270 | 970 | 4bpp | `0x07DE89` |
| `0x254991` | `$E5:4991` | GUN_HAZARD | 269 | 2050 |  | `0x07DE8C` |
| `0x254A9E` | `$E5:4A9E` | GUN_HAZARD | 266 | 2050 |  | `0x07DE8F` |
| `0x254BA8` | `$E5:4BA8` | GUN_HAZARD | 266 | 384 |  | `0x07DE92` |
| `0x254CB2` | `$E5:4CB2` | GUN_HAZARD | 255 | 1026 | 4bpp | `0x07DE95` |
| `0x254DB1` | `$E5:4DB1` | GUN_HAZARD | 254 | 387 |  | `0x07DE98` |
| `0x254EAF` | `$E5:4EAF` | GUN_HAZARD | 252 | 2048 |  | `0x07DE9B` |
| `0x254FAB` | `$E5:4FAB` | GUN_HAZARD | 252 | 1026 | 4bpp | `0x07DE9E` |
| `0x2550A7` | `$E5:50A7` | GUN_HAZARD | 251 | 386 |  | `0x07DEA1` |
| `0x2551A2` | `$E5:51A2` | GUN_HAZARD | 250 | 2048 |  | `0x07DEA4` |
| `0x25529C` | `$E5:529C` | GUN_HAZARD | 250 | 618 |  | `0x07DEA7` |
| `0x255396` | `$E5:5396` | GUN_HAZARD | 249 | 1024 |  | `0x07DEAA` |
| `0x25548F` | `$E5:548F` | GUN_HAZARD | 247 | 2050 |  | `0x07DEAD` |
| `0x255586` | `$E5:5586` | GUN_HAZARD | 247 | 1317 | 4bpp | `0x07DEB0` |
| `0x25567D` | `$E5:567D` | GUN_HAZARD | 237 | 335 |  | `0x07DEB3` |
| `0x25576A` | `$E5:576A` | GUN_HAZARD | 228 | 448 |  | `0x07DEB6` |
| `0x25584E` | `$E5:584E` | GUN_HAZARD | 226 | 1026 | 4bpp | `0x07DEB9` |
| `0x255930` | `$E5:5930` | GUN_HAZARD | 224 | 768 | 4bpp | `0x07DEBC` |
| `0x255A10` | `$E5:5A10` | GUN_HAZARD | 223 | 400 |  | `0x07DEBF` |
| `0x255AEF` | `$E5:5AEF` | GUN_HAZARD | 222 | 2048 | 4bpp | `0x07DEC2` |
| `0x255BCD` | `$E5:5BCD` | GUN_HAZARD | 217 | 256 |  | `0x07DEC5` |
| `0x255CA6` | `$E5:5CA6` | GUN_HAZARD | 216 | 261 |  | `0x07DEC8` |
| `0x255D7E` | `$E5:5D7E` | GUN_HAZARD | 216 | 1794 |  | `0x07DECB` |
| `0x255E56` | `$E5:5E56` | GUN_HAZARD | 212 | 261 |  | `0x07DECE` |
| `0x255F2A` | `$E5:5F2A` | GUN_HAZARD | 209 | 2156 | 4bpp | `0x07DED1` |
| `0x255FFB` | `$E5:5FFB` | GUN_HAZARD | 201 | 982 | 4bpp | `0x07DED4` |
| `0x2560C4` | `$E5:60C4` | GUN_HAZARD | 198 | 4182 |  | `0x07DED7` |
| `0x25618A` | `$E5:618A` | GUN_HAZARD | 198 | 704 | 4bpp | `0x07DEDA` |
| `0x256250` | `$E5:6250` | GUN_HAZARD | 198 | 289 |  | `0x07DEDD` |
| `0x256316` | `$E5:6316` | GUN_HAZARD | 193 | 218 |  | `0x07DEE0` |
| `0x2563D7` | `$E5:63D7` | GUN_HAZARD | 189 | 258 |  | `0x07DEE3` |
| `0x256494` | `$E5:6494` | GUN_HAZARD | 186 | 233 |  | `0x07DEE6` |
| `0x25654E` | `$E5:654E` | GUN_HAZARD | 186 | 288 |  | `0x07DEE9` |
| `0x256608` | `$E5:6608` | GUN_HAZARD | 182 | 1794 | 4bpp | `0x07DEEC` |
| `0x2566BE` | `$E5:66BE` | GUN_HAZARD | 180 | 4098 |  | `0x07DEEF` |
| `0x256772` | `$E5:6772` | GUN_HAZARD | 178 | 1794 |  | `0x07DEF2` |
| `0x256824` | `$E5:6824` | GUN_HAZARD | 177 | 219 |  | `0x07DEF5` |
| `0x2568D5` | `$E5:68D5` | GUN_HAZARD | 175 | 224 |  | `0x07DEF8` |
| `0x256984` | `$E5:6984` | GUN_HAZARD | 172 | 2048 |  | `0x07DEFB` |
| `0x256A30` | `$E5:6A30` | GUN_HAZARD | 171 | 212 |  | `0x07DEFE` |
| `0x256ADB` | `$E5:6ADB` | GUN_HAZARD | 170 | 686 | 4bpp | `0x07DF01` |
| `0x256B85` | `$E5:6B85` | GUN_HAZARD | 170 | 233 |  | `0x07DF04` |
| `0x256C2F` | `$E5:6C2F` | GUN_HAZARD | 168 | 205 |  | `0x07DF07` |
| `0x256CD7` | `$E5:6CD7` | GUN_HAZARD | 163 | 160 |  | `0x07DF0A` |
| `0x256D7A` | `$E5:6D7A` | GUN_HAZARD | 163 | 247 |  | `0x07DF0D` |
| `0x256E1D` | `$E5:6E1D` | GUN_HAZARD | 161 | 205 |  | `0x07DF10` |
| `0x256EBE` | `$E5:6EBE` | GUN_HAZARD | 161 | 212 |  | `0x07DF13` |
| `0x256F5F` | `$E5:6F5F` | GUN_HAZARD | 152 | 256 |  | `0x07DF16` |
| `0x256FF7` | `$E5:6FF7` | GUN_HAZARD | 148 | 2048 |  | `0x07DF19` |
| `0x25708B` | `$E5:708B` | GUN_HAZARD | 148 | 184 |  | `0x07DF1C` |
| `0x25711F` | `$E5:711F` | GUN_HAZARD | 148 | 1024 | 4bpp | `0x07DF1F` |
| `0x2571B3` | `$E5:71B3` | GUN_HAZARD | 147 | 8130 |  | `0x07DF22` |
| `0x257246` | `$E5:7246` | GUN_HAZARD | 147 | 999 |  | `0x07DF25` |
| `0x2572D9` | `$E5:72D9` | GUN_HAZARD | 146 | 322 |  | `0x07DF28` |
| `0x25736B` | `$E5:736B` | GUN_HAZARD | 144 | 384 |  | `0x07DF2B` |
| `0x2573FB` | `$E5:73FB` | GUN_HAZARD | 143 | 2050 | 4bpp | `0x07DF2E` |
| `0x25748A` | `$E5:748A` | GUN_HAZARD | 143 | 170 |  | `0x07DF31` |
| `0x257519` | `$E5:7519` | GUN_HAZARD | 143 | 170 |  | `0x07DF34` |
| `0x2575A8` | `$E5:75A8` | GUN_HAZARD | 143 | 170 |  | `0x07DF37` |
| `0x257637` | `$E5:7637` | GUN_HAZARD | 143 | 1794 |  | `0x07DF3A` |
| `0x2576C6` | `$E5:76C6` | GUN_HAZARD | 140 | 2050 |  | `0x07DF3D` |
| `0x257752` | `$E5:7752` | GUN_HAZARD | 140 | 226 |  | `0x07DF40` |
| `0x2577DE` | `$E5:77DE` | GUN_HAZARD | 137 | 1794 | 4bpp | `0x07DF43` |
| `0x257867` | `$E5:7867` | GUN_HAZARD | 136 | 198 |  | `0x07DF46` |
| `0x2578EF` | `$E5:78EF` | GUN_HAZARD | 135 | 618 |  | `0x07DF49` |
| `0x257976` | `$E5:7976` | GUN_HAZARD | 135 | 184 |  | `0x07DF4C` |
| `0x2579FD` | `$E5:79FD` | GUN_HAZARD | 133 | 2050 |  | `0x07DF4F` |
| `0x257A82` | `$E5:7A82` | GUN_HAZARD | 132 | 2048 |  | `0x07DF52` |
| `0x257B06` | `$E5:7B06` | GUN_HAZARD | 127 | 232 |  | `0x07DF55` |
| `0x257B85` | `$E5:7B85` | GUN_HAZARD | 124 | 384 |  | `0x07DF58` |
| `0x257C01` | `$E5:7C01` | GUN_HAZARD | 121 | 164 |  | `0x07DF5B` |
| `0x257C7A` | `$E5:7C7A` | GUN_HAZARD | 119 | 142 |  | `0x07DF5E` |
| `0x257CF1` | `$E5:7CF1` | GUN_HAZARD | 118 | 160 |  | `0x07DF61` |
| `0x257D67` | `$E5:7D67` | GUN_HAZARD | 117 | 149 |  | `0x07DF64` |
| `0x257DDC` | `$E5:7DDC` | GUN_HAZARD | 117 | 2050 |  | `0x07DF67` |
| `0x257E51` | `$E5:7E51` | GUN_HAZARD | 116 | 149 |  | `0x07DF6A` |
| `0x257EC5` | `$E5:7EC5` | GUN_HAZARD | 114 | 128 |  | `0x07DF6D` |
| `0x257F37` | `$E5:7F37` | GUN_HAZARD | 112 | 135 |  | `0x07DF70` |
| `0x257FA7` | `$E5:7FA7` | GUN_HAZARD | 107 | 1794 |  | `0x07DF73` |
| `0x258012` | `$E5:8012` | GUN_HAZARD | 105 | 128 |  | `0x07DF76` |
| `0x25807B` | `$E5:807B` | GUN_HAZARD | 103 | 2050 |  | `0x07DF79` |
| `0x2580E2` | `$E5:80E2` | GUN_HAZARD | 96 | 128 |  | `0x07DF7C` |
| `0x258142` | `$E5:8142` | GUN_HAZARD | 95 | 107 |  | `0x07DF7F` |
| `0x2581A1` | `$E5:81A1` | GUN_HAZARD | 95 | 121 |  | `0x07DF82` |
| `0x258200` | `$E5:8200` | GUN_HAZARD | 93 | 107 |  | `0x07DF85` |
| `0x25825D` | `$E5:825D` | GUN_HAZARD | 92 | 114 |  | `0x07DF88` |
| `0x2582B9` | `$E5:82B9` | GUN_HAZARD | 90 | 2050 |  | `0x07DF8B` |
| `0x258313` | `$E5:8313` | GUN_HAZARD | 86 | 121 |  | `0x07DF8E` |
| `0x258369` | `$E5:8369` | GUN_HAZARD | 86 | 107 |  | `0x07DF91` |
| `0x2583BF` | `$E5:83BF` | GUN_HAZARD | 85 | 114 |  | `0x07DF94` |
| `0x258414` | `$E5:8414` | GUN_HAZARD | 85 | 128 |  | `0x07DF97` |
| `0x258469` | `$E5:8469` | GUN_HAZARD | 81 | 100 |  | `0x07DF9A` |
| `0x2584BA` | `$E5:84BA` | GUN_HAZARD | 80 | 130 |  | `0x07DF9D` |
| `0x25850A` | `$E5:850A` | GUN_HAZARD | 80 | 128 |  | `0x07DFA0` |
| `0x25855A` | `$E5:855A` | GUN_HAZARD | 79 | 2050 |  | `0x07DFA3` |
| `0x2585A9` | `$E5:85A9` | GUN_HAZARD | 78 | 114 |  | `0x07DFA6` |
| `0x2585F7` | `$E5:85F7` | GUN_HAZARD | 78 | 128 |  | `0x07DFA9` |
| `0x258645` | `$E5:8645` | GUN_HAZARD | 77 | 86 |  | `0x07DFAC` |
| `0x258692` | `$E5:8692` | GUN_HAZARD | 77 | 93 |  | `0x07DFAF` |
| `0x2586DF` | `$E5:86DF` | GUN_HAZARD | 76 | 93 |  | `0x07DFB2` |
| `0x25872B` | `$E5:872B` | GUN_HAZARD | 75 | 93 |  | `0x07DFB5` |
| `0x258776` | `$E5:8776` | GUN_HAZARD | 74 | 2050 |  | `0x07DFB8` |
| `0x2587C0` | `$E5:87C0` | GUN_HAZARD | 74 | 2050 | 4bpp | `0x07DFBB` |
| `0x25880A` | `$E5:880A` | GUN_HAZARD | 74 | 107 |  | `0x07DFBE` |
| `0x258854` | `$E5:8854` | GUN_HAZARD | 74 | 128 |  | `0x07DFC1` |
| `0x25889E` | `$E5:889E` | GUN_HAZARD | 74 | 2050 | 4bpp | `0x07DFC4` |
| `0x2588E8` | `$E5:88E8` | GUN_HAZARD | 72 | 121 |  | `0x07DFC7` |
| `0x258930` | `$E5:8930` | GUN_HAZARD | 71 | 93 |  | `0x07DFCA` |
| `0x258977` | `$E5:8977` | GUN_HAZARD | 70 | 258 |  | `0x07DFCD` |
| `0x2589BD` | `$E5:89BD` | GUN_HAZARD | 69 | 93 |  | `0x07DFD0` |
| `0x258A02` | `$E5:8A02` | GUN_HAZARD | 67 | 96 |  | `0x07DFD3` |
| `0x258A45` | `$E5:8A45` | GUN_HAZARD | 67 | 86 |  | `0x07DFD6` |
| `0x258A88` | `$E5:8A88` | GUN_HAZARD | 66 | 93 |  | `0x07DFD9` |
| `0x258ACA` | `$E5:8ACA` | GUN_HAZARD | 66 | 384 |  | `0x07DFDC` |
| `0x258B0C` | `$E5:8B0C` | GUN_HAZARD | 65 | 96 |  | `0x07DFDF` |
| `0x258B4D` | `$E5:8B4D` | GUN_HAZARD | 64 | 96 |  | `0x07DFE2` |
| `0x258B8D` | `$E5:8B8D` | GUN_HAZARD | 63 | 86 |  | `0x07DFE5` |
| `0x258BCC` | `$E5:8BCC` | GUN_HAZARD | 62 | 86 |  | `0x07DFE8` |
| `0x258C0A` | `$E5:8C0A` | GUN_HAZARD | 62 | 72 |  | `0x07DFEB` |
| `0x258C48` | `$E5:8C48` | GUN_HAZARD | 61 | 58 |  | `0x07DFEE` |
| `0x258C85` | `$E5:8C85` | GUN_HAZARD | 59 | 56 |  | `0x07DFF1` |
| `0x258CC0` | `$E5:8CC0` | GUN_HAZARD | 58 | 96 |  | `0x07DFF4` |
| `0x258CFA` | `$E5:8CFA` | GUN_HAZARD | 57 | 96 |  | `0x07DFF7` |
| `0x258D33` | `$E5:8D33` | GUN_HAZARD | 57 | 72 |  | `0x07DFFA` |
| `0x258D6C` | `$E5:8D6C` | GUN_HAZARD | 57 | 65 |  | `0x07DFFD` |
| `0x258DA5` | `$E5:8DA5` | GUN_HAZARD | 57 | 72 |  | `0x07E000` |
| `0x258DDE` | `$E5:8DDE` | GUN_HAZARD | 53 | 72 |  | `0x07E003` |
| `0x258E13` | `$E5:8E13` | GUN_HAZARD | 51 | 258 |  | `0x07E006` |
| `0x258E46` | `$E5:8E46` | GUN_HAZARD | 51 | 64 |  | `0x07E009` |
| `0x258E79` | `$E5:8E79` | GUN_HAZARD | 50 | 58 |  | `0x07E00C` |
| `0x258EAB` | `$E5:8EAB` | GUN_HAZARD | 50 | 64 |  | `0x07E00F` |
| `0x258EDD` | `$E5:8EDD` | GUN_HAZARD | 48 | 65 |  | `0x07E012` |
| `0x258F0D` | `$E5:8F0D` | GUN_HAZARD | 48 | 64 |  | `0x07E015` |
| `0x258F3D` | `$E5:8F3D` | GUN_HAZARD | 47 | 84 |  | `0x07E018` |
| `0x258F6C` | `$E5:8F6C` | GUN_HAZARD | 47 | 65 |  | `0x07E01B` |
| `0x258F9B` | `$E5:8F9B` | GUN_HAZARD | 46 | 64 |  | `0x07E01E` |
| `0x258FC9` | `$E5:8FC9` | GUN_HAZARD | 46 | 64 |  | `0x07E021` |
| `0x258FF7` | `$E5:8FF7` | GUN_HAZARD | 46 | 64 |  | `0x07E024` |
| `0x259025` | `$E5:9025` | GUN_HAZARD | 44 | 64 |  | `0x07E027` |
| `0x259051` | `$E5:9051` | GUN_HAZARD | 43 | 58 |  | `0x07E02A` |
| `0x25907C` | `$E5:907C` | GUN_HAZARD | 43 | 58 |  | `0x07E02D` |
| `0x2590A7` | `$E5:90A7` | GUN_HAZARD | 42 | 58 |  | `0x07E030` |
| `0x2590D1` | `$E5:90D1` | GUN_HAZARD | 42 | 44 |  | `0x07E033` |
| `0x2590FB` | `$E5:90FB` | GUN_HAZARD | 41 | 56 |  | `0x07E036` |
| `0x259124` | `$E5:9124` | GUN_HAZARD | 41 | 64 |  | `0x07E039` |
| `0x25914D` | `$E5:914D` | GUN_HAZARD | 40 | 58 |  | `0x07E03C` |
| `0x259175` | `$E5:9175` | GUN_HAZARD | 40 | 37 |  | `0x07E03F` |
| `0x25919D` | `$E5:919D` | GUN_HAZARD | 39 | 64 |  | `0x07E042` |
| `0x2591C4` | `$E5:91C4` | GUN_HAZARD | 38 | 64 |  | `0x07E045` |
| `0x2591EA` | `$E5:91EA` | GUN_HAZARD | 38 | 44 |  | `0x07E048` |
| `0x259210` | `$E5:9210` | GUN_HAZARD | 37 | 34 |  | `0x07E04B` |
| `0x259235` | `$E5:9235` | GUN_HAZARD | 37 | 112 |  | `0x07E04E` |
| `0x25925A` | `$E5:925A` | GUN_HAZARD | 37 | 64 |  | `0x07E051` |
| `0x25927F` | `$E5:927F` | GUN_HAZARD | 37 | 64 |  | `0x07E054` |
| `0x2592A4` | `$E5:92A4` | GUN_HAZARD | 37 | 64 |  | `0x07E057` |
| `0x2592C9` | `$E5:92C9` | GUN_HAZARD | 37 | 64 |  | `0x07E05A` |
| `0x2592EE` | `$E5:92EE` | GUN_HAZARD | 36 | 34 |  | `0x07E05D` |
| `0x259312` | `$E5:9312` | GUN_HAZARD | 36 | 37 |  | `0x07E060` |
| `0x259336` | `$E5:9336` | GUN_HAZARD | 36 | 37 |  | `0x07E063` |
| `0x25935A` | `$E5:935A` | GUN_HAZARD | 35 | 44 |  | `0x07E066` |
| `0x25937D` | `$E5:937D` | GUN_HAZARD | 35 | 37 |  | `0x07E069` |
| `0x2593A0` | `$E5:93A0` | GUN_HAZARD | 34 | 37 |  | `0x07E06C` |
| `0x2593C2` | `$E5:93C2` | GUN_HAZARD | 34 | 37 |  | `0x07E06F` |
| `0x2593E4` | `$E5:93E4` | GUN_HAZARD | 34 | 2050 |  | `0x07E072` |
| `0x259406` | `$E5:9406` | GUN_HAZARD | 33 | 64 |  | `0x07E075` |
| `0x259427` | `$E5:9427` | GUN_HAZARD | 33 | 37 |  | `0x07E078` |
| `0x259448` | `$E5:9448` | GUN_HAZARD | 33 | 64 |  | `0x07E07B` |
| `0x259469` | `$E5:9469` | GUN_HAZARD | 33 | 37 |  | `0x07E07E` |
| `0x25948A` | `$E5:948A` | GUN_HAZARD | 33 | 64 |  | `0x07E081` |
| `0x2594AB` | `$E5:94AB` | GUN_HAZARD | 32 | 64 |  | `0x07E084` |
| `0x2594CB` | `$E5:94CB` | GUN_HAZARD | 32 | 64 |  | `0x07E087` |
| `0x2594EB` | `$E5:94EB` | GUN_HAZARD | 32 | 64 |  | `0x07E08A` |
| `0x25950B` | `$E5:950B` | GUN_HAZARD | 32 | 64 |  | `0x07E08D` |
| `0x25952B` | `$E5:952B` | GUN_HAZARD | 32 | 64 |  | `0x07E090` |
| `0x25954B` | `$E5:954B` | GUN_HAZARD | 32 | 64 |  | `0x07E093` |
| `0x25956B` | `$E5:956B` | GUN_HAZARD | 29 | 32 |  | `0x07E096` |
| `0x259588` | `$E5:9588` | GUN_HAZARD | 29 | 32 |  | `0x07E099` |
| `0x2595A5` | `$E5:95A5` | GUN_HAZARD | 29 | 32 |  | `0x07E09C` |
| `0x2595C2` | `$E5:95C2` | GUN_HAZARD | 29 | 32 |  | `0x07E09F` |
| `0x2595DF` | `$E5:95DF` | GUN_HAZARD | 29 | 32 |  | `0x07E0A2` |
| `0x2595FC` | `$E5:95FC` | GUN_HAZARD | 28 | 30 |  | `0x07E0A5` |
| `0x259618` | `$E5:9618` | GUN_HAZARD | 28 | 32 |  | `0x07E0A8` |
| `0x259634` | `$E5:9634` | GUN_HAZARD | 27 | 32 |  | `0x07E0AB` |
| `0x25964F` | `$E5:964F` | GUN_HAZARD | 27 | 32 |  | `0x07E0AE` |
| `0x25966A` | `$E5:966A` | GUN_HAZARD | 25 | 32 |  | `0x07E0B1` |
| `0x259683` | `$E5:9683` | GUN_HAZARD | 25 | 32 |  | `0x07E0B4` |
| `0x25969C` | `$E5:969C` | GUN_HAZARD | 24 | 32 |  | `0x07E0B7` |
| `0x2596B4` | `$E5:96B4` | GUN_HAZARD | 24 | 32 |  | `0x07E0BA` |
| `0x2596CC` | `$E5:96CC` | GUN_HAZARD | 24 | 32 |  | `0x07E0BD` |
| `0x2596E4` | `$E5:96E4` | GUN_HAZARD | 24 | 32 |  | `0x07E0C0` |
| `0x2596FC` | `$E5:96FC` | GUN_HAZARD | 23 | 32 |  | `0x07E0C3` |
| `0x259713` | `$E5:9713` | GUN_HAZARD | 22 | 23 |  | `0x07E0C6` |
| `0x259729` | `$E5:9729` | GUN_HAZARD | 19 | 16 |  | `0x07E0C9` |
| `0x25973C` | `$E5:973C` | GUN_HAZARD | 19 | 16 |  | `0x07E0CC` |
| `0x25974F` | `$E5:974F` | GUN_HAZARD | 19 | 16 |  | `0x07E0CF` |
| `0x259762` | `$E5:9762` | GUN_HAZARD | 19 | 16 |  | `0x07E0D2` |
| `0x259775` | `$E5:9775` | GUN_HAZARD | 18 | 32 |  | `0x07E0D5` |
| `0x259787` | `$E5:9787` | GUN_HAZARD | 18 | 32 |  | `0x07E0D8` |
| `0x259799` | `$E5:9799` | GUN_HAZARD | 16 | 32 |  | `0x07E0DB` |
| `0x2597A9` | `$E5:97A9` | GUN_HAZARD | 15 | 32 |  | `0x07E0DE` |
| `0x2597B8` | `$E5:97B8` | GUN_HAZARD | 15 | 32 |  | `0x07E0E1` |
| `0x2597C7` | `$E5:97C7` | GUN_HAZARD | 15 | 32 |  | `0x07E0E4` |
| `0x2597D6` | `$E5:97D6` | GUN_HAZARD | 12 | 9 |  | `0x07E0E7` |
| `0x2597E2` | `$E5:97E2` | GUN_HAZARD | 12 | 9 |  | `0x07E0EA` |
| `0x2597EE` | `$E5:97EE` | GUN_HAZARD | 12 | 9 |  | `0x07E0ED` |
| `0x2597FA` | `$E5:97FA` | GUN_HAZARD | 12 | 9 |  | `0x07E0F0` |
| `0x259806` | `$E5:9806` | GUN_HAZARD | 12 | 9 |  | `0x07E0F3` |
| `0x259812` | `$E5:9812` | GUN_HAZARD | 12 | 9 |  | `0x07E0F6` |
| `0x25981E` | `$E5:981E` | GUN_HAZARD | 12 | 9 |  | `0x07E0F9` |
| `0x25982A` | `$E5:982A` | GUN_HAZARD | 12 | 9 |  | `0x07E0FC` |
| `0x259836` | `$E5:9836` | GUN_HAZARD | 12 | 9 |  | `0x07E0FF` |
| `0x259842` | `$E5:9842` | GUN_HAZARD | 12 | 9 |  | `0x07E102` |
| `0x25984E` | `$E5:984E` | GUN_HAZARD | 9 | 10 |  | `0x07E105` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
077994   459  1632   2A2B96   396  1408   2A2DC4  1620  5760   2A3418  1890  6720
2A3CB5   675  2400   2A3F58   675  2400   2A7348  2034  7232   2A7B3C  2250  8000
2A8408  1125  4000   2A95CD  2205  7840   2A9E6C  4050 14400   2AAE40  2250  8000
2AD0C3  4050 14400   2AE097 15975 56800   2B2647  1512  5376   2B2C31  1926  6848
2B33B9  8397 29856   2B5488  3375 12000   2B61B9  5103 18144   2B75AA  2691  9568
2B802F  6111 21728   2B9810  3033 10784   2BA3EB  6939 24672   2BBF08  4374 15552
2BD020  3654 12992   2BDE68  3933 13984   2BEDC7  7272 25856   2C0A31  3906 13888
2C1975  3816 13568   2C285F  4716 16768   2C3ACD  2205  7840   2C436C  3204 11392
2C4FF2  4518 16064   2C619A  3879 13792   2C70C3  6597 23456   2C8A8A  5832 20736
2CA154  1854  6592   2CA894  2475  8800   2CB241  1449  5152   2CB7EC  4230 15040
2CC874  2358  8384   2CD1AC  3591 12768   2CDFB5  1350  4800   2CE4FD  1845  6560
2CEC34  3933 13984   2CFE51  4329 15392   2D0F3C  2529  8992   2D194C  3375 12000
2D267D  5769 20512   2D3D08   999  3552   2D40F1  3195 11360   2D4D6E  4653 16544
2D619E  1116  3968   2D6C9A  2349  8352   2D75C9  3258 11584   2D8285  1683  5984
2D891A  3249 11552   2D95CD  3042 10816   2DAEE2  3033 10784   2DBABD  3933 13984
2DCA1C  4725 16800   2DDC93  2925 10400   2DF023  1359  4832   2DF574  7083 25184
2E1121  2007  7136   2E18FA  2736  9728   2E23AC  3609 12832   2E31C7  1359  4832
2E3718  2007  7136
```
