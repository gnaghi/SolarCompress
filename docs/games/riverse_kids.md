# Riverse Kids

Compressed data found in the ROM described below, a build whose header is empty.

| ROM | |
|---|---|
| Size | 524288 bytes (0x80000), no copier header |
| CRC-32 | `3A426A4A` |
| SHA-1 | `8b534317c0da7a8c8d2e35074feafde33548e038` |
| Mapping | LoROM |
| Listed in "Blocks" below | 19 blocks, 385100 bytes (73 % of the ROM) |

## Formats

| Format | No. | Routine | Blocks | Compressed | Decompressed | Content |
|---|---:|---|---:|---:|---:|---|
| `SC_RIVERSE_KIDS` | 121 | `LZEXT.ASM` | 19 | 385100 | 761731 | files: tiles, maps, sounds |

Format details: [FORMATS.md](../FORMATS.md).

## Where the addresses come from

- Each block starts with the letters `LZ`, which makes them easy to find.

Groups of 3-byte pointers (low, high, bank) to the blocks below, found by a search of the ROM. "Step" is the distance
between two pointers; entries may repeat, and a few may belong to something else.

| File offset | Address | Step | Entries | Different blocks |
|---|---|---:|---:|---:|
| `0x003906` | `$80:B906` | 3 | 12 | 6 |
| `0x00392E` | `$80:B92E` | 3 | 13 | 7 |

## Blocks

Sizes are in bytes. "Tiles?" is an automatic guess of the tile depth, right about 95 % of the time on known tiles;
empty = 2bpp tiles, tilemap, palette or other data. "Pointer at" gives file offsets, two at most.

| File offset | Address | Format | Compressed | Decompressed | Tiles? | Pointer at |
|---|---|---|---:|---:|---|---|
| `0x00D265` | `$81:D265` | RIVERSE_KIDS | 28296 | 32768 |  |  |
| `0x0140ED` | `$82:C0ED` | RIVERSE_KIDS | 21439 | 22973 |  |  |
| `0x0194AC` | `$83:94AC` | RIVERSE_KIDS | 1614 | 4791 |  |  |
| `0x019AFF` | `$83:9AFF` | RIVERSE_KIDS | 20827 | 43255 |  |  |
| `0x01EC5A` | `$83:EC5A` | RIVERSE_KIDS | 24919 | 48987 |  |  |
| `0x024DB1` | `$84:CDB1` | RIVERSE_KIDS | 29199 | 57324 |  |  |
| `0x02C06C` | `$85:C06C` | RIVERSE_KIDS | 26205 | 53768 |  | `0x003906` |
| `0x0326C9` | `$86:A6C9` | RIVERSE_KIDS | 26383 | 54190 |  | `0x00390C` |
| `0x038DF0` | `$87:8DF0` | RIVERSE_KIDS | 15955 | 34412 |  | `0x003912` |
| `0x03CC43` | `$87:CC43` | RIVERSE_KIDS | 32745 | 63086 |  | `0x003918` |
| `0x044C2C` | `$88:CC2C` | RIVERSE_KIDS | 9088 | 16895 |  | `0x003921` |
| `0x046FAC` | `$88:EFAC` | RIVERSE_KIDS | 20135 | 40788 |  | `0x003927` |
| `0x04BE53` | `$89:BE53` | RIVERSE_KIDS | 12076 | 23915 |  | `0x003934` |
| `0x04ED7F` | `$89:ED7F` | RIVERSE_KIDS | 27276 | 53621 |  | `0x00392E` |
| `0x05580B` | `$8A:D80B` | RIVERSE_KIDS | 18400 | 39250 |  | `0x00393A` |
| `0x05A002` | `$8B:A002` | RIVERSE_KIDS | 29415 | 61929 |  | `0x003940` |
| `0x0612E9` | `$8C:92E9` | RIVERSE_KIDS | 1351 | 3616 |  | `0x003946` |
| `0x061830` | `$8C:9830` | RIVERSE_KIDS | 14485 | 50768 |  | `0x00394C` |
| `0x0650C5` | `$8C:D0C5` | RIVERSE_KIDS | 25292 | 55395 | 4bpp | `0x003952` |
