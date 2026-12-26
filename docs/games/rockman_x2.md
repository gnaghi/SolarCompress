# Rockman X2 (Japan)

Compressed data found in the ROM described below.

| ROM | |
|---|---|
| Size | 1572864 bytes (0x180000), no copier header |
| CRC-32 | `299D7A89` |
| SHA-1 | `34dc37c8a1905ec5631fa666eba84bb78f9c5bdf` |
| Mapping | LoROM |
| Listed in "Blocks" below | 165 blocks, 443836 bytes (28 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_MEGA_MAN_X2` | 124 | `$80:B25E` | 165 | 443836 | 661040 | tiles |
| `SC_SNES_BRR` | 114 | sound chip | 31 | 61758 | 219584 | sound samples: [list below](#sound-samples) |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Table `$86:FA02` (`0x037A02`), 5 bytes per block: 3-byte address, then decompressed size (2 bytes). `Format2` is that size.
- Rockman X uses the same kind of table, but another format.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x037A02` | `$86:FA02` | 5 | 165 | 165 |

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | `Format2` | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|---|
| `0x0D0000` | `$9A:8000` | MEGA_MAN_X2 | 766 | 960 | 960 | 4bpp | `0x037A02` |
| `0x0D02FE` | `$9A:82FE` | MEGA_MAN_X2 | 872 | 1088 | 1088 | 4bpp | `0x037A07` |
| `0x0D0666` | `$9A:8666` | MEGA_MAN_X2 | 356 | 896 | 896 | 4bpp | `0x037A0C` |
| `0x0D07CA` | `$9A:87CA` | MEGA_MAN_X2 | 949 | 1312 | 1312 | 4bpp | `0x037A11` |
| `0x0D0B7F` | `$9A:8B7F` | MEGA_MAN_X2 | 775 | 896 | 896 | 4bpp | `0x037A16` |
| `0x0D0E86` | `$9A:8E86` | MEGA_MAN_X2 | 4766 | 6656 | 6656 | 4bpp | `0x037A1B` |
| `0x0D2124` | `$9A:A124` | MEGA_MAN_X2 | 6649 | 8512 | 8512 | 4bpp | `0x037A20` |
| `0x0D3B1D` | `$9A:BB1D` | MEGA_MAN_X2 | 2811 | 3424 | 3424 | 4bpp | `0x037A25` |
| `0x0D4618` | `$9A:C618` | MEGA_MAN_X2 | 268 | 288 | 288 |  | `0x037A2A` |
| `0x0D4724` | `$9A:C724` | MEGA_MAN_X2 | 1884 | 2560 | 2560 | 4bpp | `0x037A2F` |
| `0x0D4E80` | `$9A:CE80` | MEGA_MAN_X2 | 3022 | 4096 | 4096 | 4bpp | `0x037A34` |
| `0x0D5A4E` | `$9A:DA4E` | MEGA_MAN_X2 | 16 | 32 | 32 |  | `0x037A39` |
| `0x0D5A5E` | `$9A:DA5E` | MEGA_MAN_X2 | 18989 | 28160 | 28160 | 4bpp | `0x037A3E` |
| `0x0DA48B` | `$9B:A48B` | MEGA_MAN_X2 | 21455 | 28160 | 28160 | 4bpp | `0x037A43` |
| `0x0DF85A` | `$9B:F85A` | MEGA_MAN_X2 | 18726 | 25376 | 25376 | 4bpp | `0x037A48` |
| `0x0E4180` | `$9C:C180` | MEGA_MAN_X2 | 1635 | 2560 | 2560 |  | `0x037A4D` |
| `0x0E47E3` | `$9C:C7E3` | MEGA_MAN_X2 | 17293 | 23552 | 23552 | 4bpp | `0x037A52` |
| `0x0E8B70` | `$9D:8B70` | MEGA_MAN_X2 | 1894 | 2368 | 2368 | 4bpp | `0x037A57` |
| `0x0E92D6` | `$9D:92D6` | MEGA_MAN_X2 | 2920 | 3648 | 3648 | 4bpp | `0x037A5C` |
| `0x0E9E3E` | `$9D:9E3E` | MEGA_MAN_X2 | 4849 | 6752 | 6752 | 4bpp | `0x037A61` |
| `0x0EB12F` | `$9D:B12F` | MEGA_MAN_X2 | 358 | 2048 | 2048 | 4bpp | `0x037A66` |
| `0x0EB295` | `$9D:B295` | MEGA_MAN_X2 | 1926 | 3008 | 3008 | 4bpp | `0x037A6B` |
| `0x0EBA1B` | `$9D:BA1B` | MEGA_MAN_X2 | 226 | 256 | 256 |  | `0x037A70` |
| `0x0EBAFD` | `$9D:BAFD` | MEGA_MAN_X2 | 357 | 704 | 704 | 4bpp | `0x037A75` |
| `0x0EBC62` | `$9D:BC62` | MEGA_MAN_X2 | 725 | 1024 | 1024 | 4bpp | `0x037A7A` |
| `0x0EBF37` | `$9D:BF37` | MEGA_MAN_X2 | 234 | 352 | 352 |  | `0x037A7F` |
| `0x0EC021` | `$9D:C021` | MEGA_MAN_X2 | 1594 | 2048 | 2048 | 4bpp | `0x037A84` |
| `0x0EC65B` | `$9D:C65B` | MEGA_MAN_X2 | 20808 | 31872 | 31872 | 4bpp | `0x037A89` |
| `0x0F17A3` | `$9E:97A3` | MEGA_MAN_X2 | 56 | 96 | 96 |  | `0x037A8E` |
| `0x0F17DB` | `$9E:97DB` | MEGA_MAN_X2 | 1759 | 2240 | 2240 | 4bpp | `0x037A93` |
| `0x0F1EBA` | `$9E:9EBA` | MEGA_MAN_X2 | 228 | 288 | 288 |  | `0x037A98` |
| `0x0F1F9E` | `$9E:9F9E` | MEGA_MAN_X2 | 943 | 1152 | 1152 | 4bpp | `0x037A9D` |
| `0x0F234D` | `$9E:A34D` | MEGA_MAN_X2 | 330 | 896 | 896 | 4bpp | `0x037AA2` |
| `0x0F2497` | `$9E:A497` | MEGA_MAN_X2 | 548 | 1248 | 1248 | 4bpp | `0x037AA7` |
| `0x0F26BB` | `$9E:A6BB` | MEGA_MAN_X2 | 82 | 2048 | 2048 |  | `0x037AAC` |
| `0x0F270D` | `$9E:A70D` | MEGA_MAN_X2 | 3546 | 4992 | 4992 | 4bpp | `0x037AB1` |
| `0x0F34E7` | `$9E:B4E7` | MEGA_MAN_X2 | 982 | 1152 | 1152 | 4bpp | `0x037AB6` |
| `0x0F38BD` | `$9E:B8BD` | MEGA_MAN_X2 | 5211 | 7008 | 7008 | 4bpp | `0x037ABB` |
| `0x0F4D18` | `$9E:CD18` | MEGA_MAN_X2 | 1244 | 1568 | 1568 | 4bpp | `0x037AC0` |
| `0x0F51F4` | `$9E:D1F4` | MEGA_MAN_X2 | 18758 | 24000 | 24000 | 4bpp | `0x037AC5` |
| `0x0F9B3A` | `$9F:9B3A` | MEGA_MAN_X2 | 1027 | 1280 | 1280 | 4bpp | `0x037ACA` |
| `0x0F9F3D` | `$9F:9F3D` | MEGA_MAN_X2 | 860 | 1024 | 1024 | 4bpp | `0x037ACF` |
| `0x0FA299` | `$9F:A299` | MEGA_MAN_X2 | 600 | 1024 | 1024 |  | `0x037AD4` |
| `0x0FA4F1` | `$9F:A4F1` | MEGA_MAN_X2 | 1012 | 1600 | 1600 | 4bpp | `0x037AD9` |
| `0x0FA8E5` | `$9F:A8E5` | MEGA_MAN_X2 | 1689 | 2048 | 2048 | 4bpp | `0x037ADE` |
| `0x0FAF7E` | `$9F:AF7E` | MEGA_MAN_X2 | 2473 | 3072 | 3072 | 4bpp | `0x037AE3` |
| `0x0FB927` | `$9F:B927` | MEGA_MAN_X2 | 5277 | 7680 | 7680 | 4bpp | `0x037AE8` |
| `0x0FCDC4` | `$9F:CDC4` | MEGA_MAN_X2 | 1317 | 2304 | 2304 | 4bpp | `0x037AED` |
| `0x0FD2E9` | `$9F:D2E9` | MEGA_MAN_X2 | 1381 | 1792 | 1792 | 4bpp | `0x037AF2` |
| `0x0FD84E` | `$9F:D84E` | MEGA_MAN_X2 | 4500 | 6144 | 6144 | 4bpp | `0x037AF7` |
| `0x0FE9E2` | `$9F:E9E2` | MEGA_MAN_X2 | 2214 | 2816 | 2816 | 4bpp | `0x037AFC` |
| `0x0FF288` | `$9F:F288` | MEGA_MAN_X2 | 3362 | 3904 | 3904 | 4bpp | `0x037B01` |
| `0x0FFFAA` | `$9F:FFAA` | MEGA_MAN_X2 | 696 | 1024 | 1024 | 4bpp | `0x037B06` |
| `0x100262` | `$A0:8262` | MEGA_MAN_X2 | 144 | 4096 | 4096 |  | `0x037B0B` |
| `0x1002F2` | `$A0:82F2` | MEGA_MAN_X2 | 339 | 384 | 384 |  | `0x037B10` |
| `0x100445` | `$A0:8445` | MEGA_MAN_X2 | 20188 | 28160 | 28160 | 4bpp | `0x037B15` |
| `0x105321` | `$A0:D321` | MEGA_MAN_X2 | 307 | 352 | 352 |  | `0x037B1A` |
| `0x105454` | `$A0:D454` | MEGA_MAN_X2 | 3494 | 4096 | 4096 | 4bpp | `0x037B1F` |
| `0x1061FA` | `$A0:E1FA` | MEGA_MAN_X2 | 270 | 256 | 256 |  | `0x037B24` |
| `0x106308` | `$A0:E308` | MEGA_MAN_X2 | 1248 | 1536 | 1536 | 4bpp | `0x037B29` |
| `0x1067E8` | `$A0:E7E8` | MEGA_MAN_X2 | 750 | 928 | 928 | 4bpp | `0x037B2E` |
| `0x106AD6` | `$A0:EAD6` | MEGA_MAN_X2 | 2176 | 3328 | 3328 | 4bpp | `0x037B33` |
| `0x107356` | `$A0:F356` | MEGA_MAN_X2 | 1030 | 2048 | 2048 |  | `0x037B38` |
| `0x10775C` | `$A0:F75C` | MEGA_MAN_X2 | 2968 | 3584 | 3584 | 4bpp | `0x037B3D` |
| `0x1082F4` | `$A1:82F4` | MEGA_MAN_X2 | 450 | 2048 | 2048 |  | `0x037B42` |
| `0x1084B6` | `$A1:84B6` | MEGA_MAN_X2 | 359 | 640 | 640 | 4bpp | `0x037B47` |
| `0x10861D` | `$A1:861D` | MEGA_MAN_X2 | 2214 | 3616 | 3616 | 4bpp | `0x037B4C` |
| `0x108EC3` | `$A1:8EC3` | MEGA_MAN_X2 | 462 | 512 | 512 | 4bpp | `0x037B51` |
| `0x109091` | `$A1:9091` | MEGA_MAN_X2 | 1065 | 1024 | 1024 |  | `0x037B56` |
| `0x1094BA` | `$A1:94BA` | MEGA_MAN_X2 | 6109 | 7616 | 7616 | 4bpp | `0x037B5B` |
| `0x10AC97` | `$A1:AC97` | MEGA_MAN_X2 | 1181 | 1632 | 1632 | 4bpp | `0x037B60` |
| `0x10B134` | `$A1:B134` | MEGA_MAN_X2 | 4203 | 4960 | 4960 | 4bpp | `0x037B65` |
| `0x10C19F` | `$A1:C19F` | MEGA_MAN_X2 | 4574 | 6912 | 6912 | 4bpp | `0x037B6A` |
| `0x10D37D` | `$A1:D37D` | MEGA_MAN_X2 | 5752 | 7168 | 7168 | 4bpp | `0x037B6F` |
| `0x10E9F5` | `$A1:E9F5` | MEGA_MAN_X2 | 639 | 1920 | 1920 | 4bpp | `0x037B74` |
| `0x10EC74` | `$A1:EC74` | MEGA_MAN_X2 | 6835 | 7744 | 7744 | 4bpp | `0x037B79` |
| `0x110727` | `$A2:8727` | MEGA_MAN_X2 | 3673 | 5632 | 5632 | 4bpp | `0x037B7E` |
| `0x111580` | `$A2:9580` | MEGA_MAN_X2 | 5919 | 8192 | 8192 | 4bpp | `0x037B83` |
| `0x112C9F` | `$A2:AC9F` | MEGA_MAN_X2 | 5260 | 7232 | 7232 | 4bpp | `0x037B88` |
| `0x11412B` | `$A2:C12B` | MEGA_MAN_X2 | 1123 | 2336 | 2336 | 4bpp | `0x037B8D` |
| `0x11458E` | `$A2:C58E` | MEGA_MAN_X2 | 4982 | 6144 | 6144 | 4bpp | `0x037B92` |
| `0x115904` | `$A2:D904` | MEGA_MAN_X2 | 263 | 400 | 400 |  | `0x037B97` |
| `0x115A0B` | `$A2:DA0B` | MEGA_MAN_X2 | 374 | 2048 | 2048 |  | `0x037B9C` |
| `0x115B81` | `$A2:DB81` | MEGA_MAN_X2 | 350 | 2048 | 2048 |  | `0x037BA1` |
| `0x115CDF` | `$A2:DCDF` | MEGA_MAN_X2 | 2247 | 2784 | 2784 | 4bpp | `0x037BA6` |
| `0x1165A6` | `$A2:E5A6` | MEGA_MAN_X2 | 284 | 4096 | 4096 |  | `0x037BAB` |
| `0x1166C2` | `$A2:E6C2` | MEGA_MAN_X2 | 287 | 352 | 352 |  | `0x037BB0` |
| `0x1167E1` | `$A2:E7E1` | MEGA_MAN_X2 | 1434 | 1760 | 1760 | 4bpp | `0x037BB5` |
| `0x116D7B` | `$A2:ED7B` | MEGA_MAN_X2 | 758 | 768 | 768 | 4bpp | `0x037BBA` |
| `0x117071` | `$A2:F071` | MEGA_MAN_X2 | 696 | 992 | 992 | 4bpp | `0x037BBF` |
| `0x117329` | `$A2:F329` | MEGA_MAN_X2 | 333 | 544 | 544 | 4bpp | `0x037BC4` |
| `0x117476` | `$A2:F476` | MEGA_MAN_X2 | 450 | 1536 | 1536 | 4bpp | `0x037BC9` |
| `0x117638` | `$A2:F638` | MEGA_MAN_X2 | 5543 | 12288 | 12288 | 4bpp | `0x037BCE` |
| `0x118BDF` | `$A3:8BDF` | MEGA_MAN_X2 | 6621 | 8032 | 8032 | 4bpp | `0x037BD3` |
| `0x11A5BC` | `$A3:A5BC` | MEGA_MAN_X2 | 2908 | 4288 | 4288 | 4bpp | `0x037BD8` |
| `0x11B118` | `$A3:B118` | MEGA_MAN_X2 | 558 | 800 | 800 | 4bpp | `0x037BDD` |
| `0x11B346` | `$A3:B346` | MEGA_MAN_X2 | 406 | 4096 | 4096 |  | `0x037BE2` |
| `0x11B4DC` | `$A3:B4DC` | MEGA_MAN_X2 | 1855 | 4096 | 4096 |  | `0x037BE7` |
| `0x11BC1B` | `$A3:BC1B` | MEGA_MAN_X2 | 6522 | 7840 | 7840 | 4bpp | `0x037BEC` |
| `0x11D595` | `$A3:D595` | MEGA_MAN_X2 | 3061 | 4160 | 4160 | 4bpp | `0x037BF1` |
| `0x11E18A` | `$A3:E18A` | MEGA_MAN_X2 | 82 | 2048 | 2048 |  | `0x037BF6` |
| `0x11E1DC` | `$A3:E1DC` | MEGA_MAN_X2 | 16 | 32 | 32 |  | `0x037BFB` |
| `0x11E1EC` | `$A3:E1EC` | MEGA_MAN_X2 | 17107 | 21056 | 21056 | 4bpp | `0x037C00` |
| `0x1224BF` | `$A4:A4BF` | MEGA_MAN_X2 | 18538 | 29984 | 29984 | 4bpp | `0x037C05` |
| `0x126D29` | `$A4:ED29` | MEGA_MAN_X2 | 17543 | 25120 | 25120 | 4bpp | `0x037C0A` |
| `0x12B1B0` | `$A5:B1B0` | MEGA_MAN_X2 | 6742 | 9728 | 9728 | 4bpp | `0x037C0F` |
| `0x12CC06` | `$A5:CC06` | MEGA_MAN_X2 | 738 | 896 | 896 | 4bpp | `0x037C14` |
| `0x12CEE8` | `$A5:CEE8` | MEGA_MAN_X2 | 7930 | 11136 | 11136 | 4bpp | `0x037C19` |
| `0x12EDE2` | `$A5:EDE2` | MEGA_MAN_X2 | 7800 | 12288 | 12288 | 4bpp | `0x037C1E` |
| `0x130C5A` | `$A6:8C5A` | MEGA_MAN_X2 | 511 | 2048 | 2048 |  | `0x037C23` |
| `0x130E59` | `$A6:8E59` | MEGA_MAN_X2 | 16 | 32 | 32 |  | `0x037C28` |
| `0x130E69` | `$A6:8E69` | MEGA_MAN_X2 | 233 | 1216 | 1216 |  | `0x037C2D` |
| `0x130F52` | `$A6:8F52` | MEGA_MAN_X2 | 1796 | 2112 | 2112 | 4bpp | `0x037C32` |
| `0x131656` | `$A6:9656` | MEGA_MAN_X2 | 16 | 32 | 32 |  | `0x037C37` |
| `0x131666` | `$A6:9666` | MEGA_MAN_X2 | 16 | 32 | 32 |  | `0x037C3C` |
| `0x131676` | `$A6:9676` | MEGA_MAN_X2 | 200 | 576 | 576 | 4bpp | `0x037C41` |
| `0x13173E` | `$A6:973E` | MEGA_MAN_X2 | 1652 | 1920 | 1920 | 4bpp | `0x037C46` |
| `0x131DB2` | `$A6:9DB2` | MEGA_MAN_X2 | 740 | 1472 | 1472 | 4bpp | `0x037C4B` |
| `0x132096` | `$A6:A096` | MEGA_MAN_X2 | 1033 | 1184 | 1184 | 4bpp | `0x037C50` |
| `0x13249F` | `$A6:A49F` | MEGA_MAN_X2 | 525 | 608 | 608 | 4bpp | `0x037C55` |
| `0x1326AC` | `$A6:A6AC` | MEGA_MAN_X2 | 256 | 2048 | 2048 |  | `0x037C5A` |
| `0x1327AC` | `$A6:A7AC` | MEGA_MAN_X2 | 1107 | 2176 | 2176 | 4bpp | `0x037C5F` |
| `0x132BFF` | `$A6:ABFF` | MEGA_MAN_X2 | 837 | 960 | 960 | 4bpp | `0x037C64` |
| `0x132F44` | `$A6:AF44` | MEGA_MAN_X2 | 919 | 1184 | 1184 | 4bpp | `0x037C69` |
| `0x1332DB` | `$A6:B2DB` | MEGA_MAN_X2 | 131 | 160 | 160 |  | `0x037C6E` |
| `0x13335E` | `$A6:B35E` | MEGA_MAN_X2 | 706 | 960 | 960 | 4bpp | `0x037C73` |
| `0x133620` | `$A6:B620` | MEGA_MAN_X2 | 3143 | 5568 | 5568 | 4bpp | `0x037C78` |
| `0x134267` | `$A6:C267` | MEGA_MAN_X2 | 735 | 2048 | 2048 |  | `0x037C7D` |
| `0x134546` | `$A6:C546` | MEGA_MAN_X2 | 131 | 3072 | 3072 |  | `0x037C82` |
| `0x1345C9` | `$A6:C5C9` | MEGA_MAN_X2 | 494 | 2048 | 2048 |  | `0x037C87` |
| `0x1347B7` | `$A6:C7B7` | MEGA_MAN_X2 | 567 | 896 | 896 |  | `0x037C8C` |
| `0x1349EE` | `$A6:C9EE` | MEGA_MAN_X2 | 320 | 2048 | 2048 |  | `0x037C91` |
| `0x134B2E` | `$A6:CB2E` | MEGA_MAN_X2 | 2038 | 2528 | 2528 | 4bpp | `0x037C96` |
| `0x135324` | `$A6:D324` | MEGA_MAN_X2 | 358 | 448 | 448 |  | `0x037C9B` |
| `0x13548A` | `$A6:D48A` | MEGA_MAN_X2 | 540 | 4096 | 4096 |  | `0x037CA0` |
| `0x1356A6` | `$A6:D6A6` | MEGA_MAN_X2 | 2328 | 4608 | 4608 |  | `0x037CA5` |
| `0x135FBE` | `$A6:DFBE` | MEGA_MAN_X2 | 790 | 1024 | 1024 | 4bpp | `0x037CAA` |
| `0x1362D4` | `$A6:E2D4` | MEGA_MAN_X2 | 1035 | 1024 | 1024 | 4bpp | `0x037CAF` |
| `0x1366DF` | `$A6:E6DF` | MEGA_MAN_X2 | 16 | 32 | 32 |  | `0x037CB4` |
| `0x1366EF` | `$A6:E6EF` | MEGA_MAN_X2 | 61 | 320 | 320 |  | `0x037CB9` |
| `0x13672C` | `$A6:E72C` | MEGA_MAN_X2 | 252 | 352 | 352 |  | `0x037CBE` |
| `0x136828` | `$A6:E828` | MEGA_MAN_X2 | 1500 | 3136 | 3136 | 4bpp | `0x037CC3` |
| `0x136E04` | `$A6:EE04` | MEGA_MAN_X2 | 16 | 32 | 32 |  | `0x037CC8` |
| `0x136E14` | `$A6:EE14` | MEGA_MAN_X2 | 300 | 576 | 576 | 4bpp | `0x037CCD` |
| `0x136F40` | `$A6:EF40` | MEGA_MAN_X2 | 550 | 640 | 640 | 4bpp | `0x037CD2` |
| `0x137166` | `$A6:F166` | MEGA_MAN_X2 | 784 | 3072 | 3072 | 4bpp | `0x037CD7` |
| `0x137476` | `$A6:F476` | MEGA_MAN_X2 | 994 | 1504 | 1504 | 4bpp | `0x037CDC` |
| `0x137858` | `$A6:F858` | MEGA_MAN_X2 | 3046 | 3872 | 3872 | 4bpp | `0x037CE1` |
| `0x13843E` | `$A7:843E` | MEGA_MAN_X2 | 378 | 992 | 992 | 4bpp | `0x037CE6` |
| `0x1385B8` | `$A7:85B8` | MEGA_MAN_X2 | 394 | 768 | 768 | 4bpp | `0x037CEB` |
| `0x138742` | `$A7:8742` | MEGA_MAN_X2 | 318 | 800 | 800 | 4bpp | `0x037CF0` |
| `0x138880` | `$A7:8880` | MEGA_MAN_X2 | 451 | 1024 | 1024 | 4bpp | `0x037CF5` |
| `0x138A43` | `$A7:8A43` | MEGA_MAN_X2 | 474 | 480 | 480 |  | `0x037CFA` |
| `0x138C1D` | `$A7:8C1D` | MEGA_MAN_X2 | 1093 | 1216 | 1216 | 4bpp | `0x037CFF` |
| `0x139062` | `$A7:9062` | MEGA_MAN_X2 | 922 | 1312 | 1312 | 4bpp | `0x037D04` |
| `0x1393FC` | `$A7:93FC` | MEGA_MAN_X2 | 5108 | 6656 | 6656 | 4bpp | `0x037D09` |
| `0x13A7F0` | `$A7:A7F0` | MEGA_MAN_X2 | 660 | 1792 | 1792 | 4bpp | `0x037D0E` |
| `0x13AA84` | `$A7:AA84` | MEGA_MAN_X2 | 739 | 1024 | 1024 | 4bpp | `0x037D13` |
| `0x13AD67` | `$A7:AD67` | MEGA_MAN_X2 | 84 | 192 | 192 |  | `0x037D18` |
| `0x13ADBB` | `$A7:ADBB` | MEGA_MAN_X2 | 764 | 992 | 992 | 4bpp | `0x037D1D` |
| `0x13B0B7` | `$A7:B0B7` | MEGA_MAN_X2 | 365 | 448 | 448 |  | `0x037D22` |
| `0x13B224` | `$A7:B224` | MEGA_MAN_X2 | 3793 | 4736 | 4736 | 4bpp | `0x037D27` |
| `0x13C0F5` | `$A7:C0F5` | MEGA_MAN_X2 | 58 | 128 | 128 |  | `0x037D2C` |
| `0x13C12F` | `$A7:C12F` | MEGA_MAN_X2 | 763 | 2048 | 2048 |  | `0x037D31` |
| `0x13C42A` | `$A7:C42A` | MEGA_MAN_X2 | 402 | 448 | 448 |  | `0x037D36` |

## Sound samples

`SC_SNES_BRR`. These addresses were found by the shape of the data, not from the tables of the game: they are very likely, but
short samples (less than 30 blocks of 9 bytes) are missing. Offsets are in hexadecimal; sizes in bytes, compressed then
decompressed.

```text
offset  comp  dec.   offset  comp  dec.   offset  comp  dec.   offset  comp  dec.
030B22   342  1216   04AAED  1260  4480   04B0A8  1809  6432   04B7B9  2016  7168
04BF99  3258 11584   04CDB2  1332  4736   04D2E6  2178  7744   04DB68  2574  9152
04E576   963  3424   04E939  3609 12832   04F752  3429 12192   0504B7   459  1632
05A654  2088  7424   05AE97  2133  7584   05B708  2322  8256   05C035  2259  8032
05C924  6678 23744   05E355  4167 14816   05F3B8  5895 20960   060ADB  5067 18016
061EC2  2997 10656   062A93   819  2912   068BAE   585  2080   068E12   774  2752
069118   549  1952   069C40   486  1728   069EE0   360  1280   06A04B   333  1184
06A19B   297  1056   06A714   279   992   1345FA   441  1568
```
