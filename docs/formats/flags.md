# Flag bits, then commands of various sizes

A bit (sometimes two or more) tells whether the next item is a literal byte or a command; the operands of the command are whole bytes.
This is the principle of [LZSS](lzss.md), but the commands have several sizes, or carry some of their fields in the flag bits.

## Common rules

- **Flag byte.** Unless stated otherwise, flags come from a reservoir of 8 bits, refilled with the byte at the current position of the
  block when a bit is needed and none is left. The refill can therefore happen in the middle of a command, between two of its operands:
  the commands below are to be read strictly from left to right. Each format gives the order of the bits, MSB or LSB first. `bits(n)`
  always takes the most significant bit of the number first. Bits left over at the end are ignored.
- **Notation.** In the command tables, bits in backquotes come from the reservoir, in reading order; `u8`, `u16`... are bytes read
  directly.
- **Known size.** When the end condition is "*size* bytes", the decoder stops as soon as the result is complete. If the last command goes
  further, the excess is dropped, but its operands are read whole and belong to the block.
- **End mark.** When the format has an end mark or a count instead, the size field, if there is one, is not needed, and a result of more
  than 65536 bytes is an error.
- **Errors.** The library rejects a block that contains a distance of 0, a copy that starts before the first byte of the result (unless
  the format defines what precedes it), a size of more than 65536, or that needs bytes after the end of the file.
- **Limit** is the largest size `SolarRecompress` accepts; without a limit, 65536 bytes.

## Formats

### SC_ASUKA_KENZAN_1 (133)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | 0x34, otherwise the block is rejected |
| 1 | `u32` | size (0 = empty) |
| 5 | | first flag byte, then commands |

The flag comes **after** the first byte of each command, and a literal below 0x80 has none. Flags are LSB first. First read a byte *b*:

| Command | Meaning |
|---|---|
| *b* < 0x80 | literal *b*; no flag is read |
| *b* >= 0x80, `0` | literal *b* |
| *b* >= 0x80, `10`, `u8` *c* | copy(0x1000 - (*b* x 16 + (*c* >> 4)), (*c* & 15) + 3): distances 1 to 0x800, lengths 3 to 18 |
| *b* >= 0x80, `11`, `u8` *c*, `u8` *n* | copy(0x10000 - (*b* x 256 + *c*), *n* + 4): distances 1 to 0x8000, lengths 4 to 259 |

The refill is **early**: the first flag byte is at offset 5, and each following one is taken as soon as the eighth bit of the previous one
has been used, before the next byte of the command or of the block is read. The end is reached when the result has *size* bytes. A flag
byte that was taken in advance, of which no bit was used, and after which nothing was read is not part of the block: a compressor may omit
it.

Example:

    block   34 0F 00 00 00 10 41 90 42 90 FF D2 FF A2 43 44 45 46
    result  41 90 42 90 FF D2 41 90 42 90 FF 43 44 45 46

### SC_BAHAMUT_LAGOON (135)

Flags are grouped by 8, but a *joint* can end a group early, or start a group of up to 255 flags. Joints form a chain: each one gives the
offset of the next, and the last one ends the block.

| Offset | Size | Field |
|---:|---|---|
| 0 | `u16` | offset of the first joint, minus 2 |
| 2 | | groups |

The decoder keeps the offset *J* of the next joint, a register *F* of flags and the number *left* of items still in the group (0 at the
start). Before each item, if *left* is 0:

1. if the current offset is greater than *J*, the block is invalid;
2. if it is equal to *J*, this is a joint: read `u8` *c*. If *c* is 0, the block ends here, after this byte. Otherwise read `u16` *J*
   (offset of the next joint from the start of the block, this time without subtracting anything), then `u8` *F*, and *left* = *c*;
3. otherwise, read `u8` *F*, and *left* = 8.

Then take bit 0 of *F*, shift *F* right by one bit (a 0 enters at the top), decrement *left*, and read the item:

| Flag | Item |
|---|---|
| `0` | `u8` literal |
| `1` | `u16` *w*: copy(*w* & 0xFFF, (*w* >> 12) + 3): distances 1 to 0xFFF, lengths 3 to 18 |

Since zeros enter *F*, the items of a joint beyond the eighth are all literals. Offsets are only compared between groups: *J* must fall
exactly on the start of a group. There is no size field.

`SC_TRIALS_OF_MANA_CHAIN` (264, see [games.md](games.md)) is a variant, with four differences: the field at offset 0 is the offset of the
first joint itself; *w* has an 11-bit distance and a 5-bit length: copy((*w* & 0x7FF) + 1, (*w* >> 11) + 3); a joint announces up to 255
items when compressing, against 127 here; and a flag byte equal to 0 always sets *left* to 8, even in a joint.

For a compressor: the library never writes *c* above 127, and when *c* is less than 8 it sets the unused high bits of *F* to 1. The whole
block must be smaller than 65536 bytes.

Example:

    block   00 00 11 18 00 08 41 42 43 03 60 30 31 32 33 34 35 36 37 38 39 58 59 5A 00
    result  41 42 43 41 42 43 41 42 43 41 42 43 30 31 32 33 34 35 36 37 38 39 58 59 5A

### SC_CB_CHARA_WARS (141)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | bits 6-0: *m*, shortest length; bit 7: *x*, long copies exist |
| 1 | `u16` | size; 0 means 65536 |
| 3 | | flags and commands, LSB first |

| Command | Meaning |
|---|---|
| `1`, `u8` | literal |
| `0`, `u16` *w* | distance (*w* & 0xFFF) + 1, *n* = *w* >> 12. If *n* = 15 and *x* = 1, read `u8` and add it to *n*. Length = *n* + *m* |

Lengths thus go from *m* to *m* + 15, or to *m* + 270 when *x* = 1. The end is reached when the result has *size* bytes. Limit: 32768
bytes.

Example:

    block   82 27 00 D7 41 42 43 02 70 30 00 F0 07 59 5A
    result  41 42 43 41 42 43 41 42 43 41 42 43 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30
            30 30 30 30 30 59 5A

### SC_FLINTSTONES (161)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | 0x9A, otherwise the block is rejected |
| 1 | `u16` | size modulo 65536 (not needed) |
| 3 | | flags and commands, MSB first |

A flag of `0` is followed by a `u8` literal. A flag of `1` is followed by a byte *b*, which chooses the command. The letters *x* and *z*
are single bits of the reservoir, read where they appear.

| *b* | Then | Distance | Length |
|---|---|---|---|
| `%nnoooooo`, *nn* = 0 to 2 | | *oooooo* + 1 (1 to 0x40) | *nn* + 2 (2 to 4) |
| `%11nnnooo`, *nnn* = 0 to 5 | bit *x*, `u8` *y* | (*ooo* x 512 + *x* x 256 + *y*) + 1 (1 to 0x1000) | *nnn* + 3 (3 to 8) |
| `%11110nnn` | `bits(4)` *k* | NEAR[*k*] | *nnn* + 5 (5 to 12) |
| `%111110kk` | bit *x*, `u8` `%jjnnnnnn` | ALL[*kk* x 8 + *x* x 4 + *jj*] | *nnnnnn* + 9 (9 to 72) |
| `%111111nn` | bit *x*, `u8` `%mmmooooo`, bit *z*, `u8` *y* | (*ooooo* x 512 + *z* x 256 + *y*) + 1 (1 to 0x4000) | (*nn* x 16 + *x* x 8 + *mmm*) + 4 (4 to 67) |

The end mark is the command of the last row with *b* = 0xFF, *x* = 1 and `%mmmooooo` = 0xFF; *z* and *y* are then absent, and the block
ends after that byte. So a length of 67 cannot be used with a distance above 0x3E00.

Distances of the two tables, in hexadecimal, from index 0:

    NEAR   1    2    3    4    6    8    C   10   18   20   30   40   60   80   C0  100
    ALL    1    2    3    4    6    8    C   10   18   20   30   40   60   80   A0   C0
          E0  100  140  180  200  300  400  600  800  C00 1000 1800 2000 2800 3000 4000

Example, with one command of each kind:

    block   9A 1E 00 1A 41 42 43 42 C8 05 F0 B4 F8 81 FC 20 01 C0 FF FF
    result  41 42 43 41 42 43 41 42 43 41 43 41 42 43 41 42 43 41 42 43 41 42 43 41 42 41 42 41 42 41

### SC_FRONT_MISSION_2 (162)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u16` | number of commands (0 = empty result) |
| 2 | | flags and commands, LSB first |

| Command | Meaning |
|---|---|
| `0`, `u8` | literal |
| `1`, `u8` `%nnnnnnn0` | copy(1, *n* + 3): repeats the last byte 3 to 130 times |
| `1`, `u8` `%hhhhnnn1`, `u8` *l* | copy(*h* x 256 + *l*, 2 x *n* + 4): distances 1 to 0xFFF, even lengths from 4 to 18 |

Literals count as commands. The block ends after the last command; the size is not written anywhere. Limit: 65535 bytes, and 65535
commands.

Example:

    block   0B 00 40 41 42 43 44 45 46 03 06 30 01 10 58 59
    result  41 42 43 44 45 46 41 42 43 44 45 46 30 30 30 30 30 30 30 30 30 30 30 30 58 59

### SC_KAMEN_RIDER_SD (170)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | *h*: 0 to 17, 0x20 or 0x40; any other value is rejected |
| 1 | *h* x `u8` | the table of repeated bytes, if *h* <= 17 |
| | | flags and commands, MSB first |

The table T has 17 entries; those the block does not give are 0. With *h* = 0x20 or 0x40 the block gives none, and T is one of these
(hexadecimal):

    0x20   00 FF 80 C0 E0 F0 F8 FC FE 7F 3F 1F 0F 07 03 01 18
    0x40   9E C9 92 CB B9 B0 BC AF BB A8 A6 A4 B5 AD B7 CA A9

A flag of `0` is followed by a `u8` literal, a flag of `1` by a byte *b*:

| *b* | Meaning |
|---|---|
| 0x00 to 0x9F, `%nnnooooo` | copy(*o* + 1, *n* + 2): distances 1 to 32, lengths 2 to 6 |
| 0xA0 to 0xAF, `%1010innn` | write T[*i*] *n* + 2 times (2 to 9) |
| 0xB0 to 0xBE, `%1011iiii` | write T[*i* + 2] twice |
| 0xBF | end of the block |
| 0xC0 to 0xFF, `%11nnhhhh`, `u8` *l* | copy(*h* x 256 + *l* + 1, *n* + 3): distances 1 to 0x1000, lengths 3 to 6 |

Limit: 65535 bytes.

Example:

    block   02 55 07 8D A7 41 42 43 82 A8 5A 70 C0 07 BF
    result  55 55 55 55 55 55 55 55 55 41 42 43 41 42 43 41 42 43 07 07 5A 55 55 55 55 55 07 07

### SC_KNIGHTS_OF_THE_ROUND (174)

Two streams: the flags, and the bytes. They are read independently, so a refill never takes a byte between two operands.

| Offset | Size | Field |
|---:|---|---|
| 0 | `u16` | *f*: size of the flag stream |
| 2 | *f* | flag stream, LSB first |
| 2 + *f* | `u16` | size (0 = empty) |
| 4 + *f* | 4 x `u8` | the common bytes C0, C1, C2, C3 |
| 8 + *f* | | byte stream |

The flag stream gives the commands, the byte stream their operands:

| Flags | Bytes | Meaning |
|---|---|---|
| `1` | `u8` | literal |
| `01` | `u8` *l*, `u8` `%hhhhnnnn` | copy of *n* + 3 bytes (3 to 18) from index *v* = *h* x 256 + *l* of a ring, see below |
| `001` | | writes C0 |
| `0001`, `bits(3)` *n* | `u8` *o* | copy(0x100 - *o*, *n* + 2): distances 1 to 0x100, lengths 2 to 9 |
| `00001` | | writes C1 |
| `000001` | | writes C2 |
| `0000001` | | writes C3 |
| `0000000` | `u8` *n*, then *n* + 16 bytes | the *n* + 16 literals (16 to 271) |

The ring is the one of LZSS: 0x1000 bytes filled with 0x20, where the result is written from index 0xFEE on. The distance is
(position + 0xFEE - *v*) mod 0x1000, and 0x1000 when this is 0. The short copy can also read the 0x20 bytes that precede the result.

The end is reached when the result has *size* bytes. The block ends where the stream that went furthest stops, normally the byte stream.
Limit: 65535 bytes.

Example, with one command of each kind:

    block   05 00 25 12 82 40 00 1B 00 57 58 59 5A 41 E0 F0 FE 00 30 31 32 33 34 35 36 37 38 39 3A 3B 3C 3D
            3E 3F
    result  41 20 20 20 57 20 57 20 58 59 5A 30 31 32 33 34 35 36 37 38 39 3A 3B 3C 3D 3E 3F

### SC_LENNUS_2 (180)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | 0x59 |
| 1 | `u8` | 0x50 or 0x51: the variant; any other signature is rejected |
| 2 | `u24` | size (0 = empty) |
| 5 | `u24` | number of bytes that follow the header (not needed) |
| 8 | | flags and commands, MSB first |

A flag of `0` is followed by a `u8` literal. A flag of `1` is followed by a copy. LEN is the table 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14,
16, 24, 32, 64, 128.

| Variant | Copy | Meaning |
|---|---|---|
| 0x50 | `u16` *w* | copy(*w* >> 4, LEN[*w* & 15]); a distance field of 0 means 0x1000 |
| 0x51 | `u8` `%1ooooooo` | copy(*o*, 2); 0 means 0x800 |
| 0x51 | `u8` `%0hhhhhhh`, `u8` `%llllnnnn` | copy(*h* x 16 + *l*, LEN[*n*]); 0 means 0x800 |

Note that the two bytes of a long copy are in opposite orders in the two variants. All the bytes that precede the result are zeros. The
end is reached when the result has *size* bytes.

Example, variant 0x50:

    block   59 50 12 00 00 0B 00 00 84 11 00 41 42 43 44 45 00 58 59
    result  00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59

Example, variant 0x51:

    block   59 51 14 00 00 10 00 00 09 41 42 43 44 84 58 59 86 C8 84 00 81 45 46 90
    result  41 42 43 44 41 42 58 59 43 44 58 59 41 42 58 59 45 46 43 44

### SC_MUJINTOU_MONOGATARI (186)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | not used by the decoder; the library writes 0x0C |
| 1 | `u16` | size; 0 means 65536 |
| 3 | | flags and commands, MSB first |

| Command | Meaning |
|---|---|
| `0`, `u8` | literal |
| `1`, `u16` *w* | *n* = *w* & 15; if *n* = 15, read `u8` and add it to *n*. copy(*w* >> 4, *n* + 3): distances 1 to 0xFFF, lengths 3 to 273 |

The end is reached when the result has *size* bytes. Limit: 65535 bytes.

Example:

    block   0C 26 00 14 41 42 43 36 00 30 1F 00 05 59 5A
    result  41 42 43 41 42 43 41 42 43 41 42 43 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30
            30 30 30 30 59 5A

### SC_SD_GUNDAM_GNEXT (204)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u16` | bits 14-0: size - 1; bit 15: 1 = compressed, 0 = stored |
| 2 | | the *size* bytes if stored, otherwise flags and commands, LSB first |

| Command | Meaning |
|---|---|
| `1`, `u8` | literal |
| `0`, `u16` *w* | copy of (*w* >> 12) x 2 + 3 bytes (odd lengths from 3 to 33) from index *v* = *w* & 0xFFF of a ring |

The ring has 0x1000 bytes, all zeros at the start, and the result is written from index 0 on. The distance is (position - *v*) mod 0x1000,
and 0x1000 when this is 0. The end is reached when the result has *size* bytes. Limit: 32768 bytes, which is also what the header can
express.

For a compressor: the library never starts a copy more than 34 bytes before the result.

Example:

    block   14 80 3E FF 1F 41 42 43 44 41 06 40
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 41 42 43 44

Example, stored data:

    block   03 00 41 42 43 44
    result  41 42 43 44

### SC_SOTSUGYOU_BANGAI_HEN (215)

There is no header, and no byte is aligned: the whole block is one stream of bits, MSB first. Format2 = size of the result; 0 =
MaxDataSize.

| Command | Meaning |
|---|---|
| `1`, `bits(8)` | literal |
| `0`, `bits(8)` *v*, `bits(4)` *n* | copy of *n* + 2 bytes (2 to 17) from index *v* of a ring |

The ring has 256 bytes, all 0x20 at the start, and the result is written from index 0xEF on. The distance is (position + 0xEF - *v*) mod
256, and 256 when this is 0. The end is reached when the result has its full size; the block ends after the last byte of which a bit was
used.

For a compressor: the library never starts a copy more than 17 bytes before the result.

Example (Format2 = 21):

    block   77 05 06 85 43 A2 3C 5A B1 59 AD 3C 48
    result  20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_SUPER_ROBOT_WARS (225)

No header: the block starts with a flag byte. Flags are MSB first.

| Command | Meaning |
|---|---|
| `1`, `u8` | literal |
| `00`, `bits(2)` *n*, `u8` *o* | copy(0x100 - *o*, *n* + 2): distances 1 to 0x100, lengths 2 to 5 |
| `01`, `u16be` *w*, with *w* & 7 not 0 | copy(0x2000 - (*w* >> 3), (*w* & 7) + 2): distances 1 to 0x2000, lengths 3 to 9 |
| `01`, `u16be` *w*, with *w* & 7 = 0, `u8` *m* | *m* = 0: end of the block; otherwise copy(0x2000 - (*w* >> 3), *m* + *B*) |

*B* is 1: long lengths go from 2 to 256. In the end mark, the 13 high bits of *w* have no meaning; the library writes 0. Nothing can be
read before the result.

Example:

    block   E3 41 42 43 FD 30 7A FF F8 12 58 59 5A 00 00 00
    result  41 42 43 41 42 43 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 58 59 5A

### SC_TACTICS_OGRE_2 (229)

Same as `SC_SUPER_ROBOT_WARS`, with *B* = 9: long lengths go from 10 to 264.

Example:

    block   E3 41 42 43 FD 30 7A FF F8 0A 58 59 5A 00 00 00
    result  41 42 43 41 42 43 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 58 59 5A

### SC_TALES_OF_PHANTASIA (230)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | type: 0x80, 0x81 or 0x83; any other value is rejected |
| 1 | `u32` | number of bytes that follow the header (not needed) |
| 5 | `u32` | size (0 = empty) |
| 9 | | data |

Type 0x80: the *size* bytes, stored without compression. Types 0x81 and 0x83: flags and commands, LSB first. A flag of `1` is followed by
a `u8` literal, a flag of `0` by a `u16` *w*:

| *w* | Meaning |
|---|---|
| `%nnnndddd dddddddd`, any *n* if the type is 0x81, *n* < 15 if it is 0x83 | copy(*d*, *n* + 3): distances 1 to 0xFFF, lengths 3 to 18 (17 for type 0x83) |
| `%1111nnnn bbbbbbbb`, *n* not 0, type 0x83 | write *b* *n* + 3 times (4 to 18) |
| `%11110000 nnnnnnnn`, then `u8` *b*, type 0x83 | write *b* *n* + 19 times (19 to 274) |

Here *w* is shown with its most significant byte first; in the block, the least significant byte comes first. Nothing can be read before
the result. The end is reached when the result has *size* bytes.

Example, type 0x83:

    block   83 0B 00 00 00 27 00 00 00 07 41 42 43 03 30 06 F0 30 31 F2
    result  41 42 43 41 42 43 41 42 43 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30
            30 30 31 31 31 31 31

Example, type 0x81:

    block   81 07 00 00 00 0C 00 00 00 0F 41 42 43 44 04 50
    result  41 42 43 44 41 42 43 44 41 42 43 44

Example, stored data:

    block   80 04 00 00 00 04 00 00 00 41 42 43 44
    result  41 42 43 44

### SC_TENCHI_SOUZOU (232)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | not used by the decoder; the library writes 0 |
| 1 | `u16` | size modulo 65536 (not needed) |
| 3 | `u8` | first byte of the result, without a flag |
| 4 | | flags and commands of `SC_SUPER_ROBOT_WARS`, with *B* = 1, up to the end mark |

Example:

    block   00 1D 00 41 C6 42 43 FD 30 F4 FF F8 12 58 59 5A 00 00 00
    result  41 42 43 41 42 43 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 58 59 5A
