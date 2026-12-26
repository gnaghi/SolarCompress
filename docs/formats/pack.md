# Compressors that come from the PC

DIET, Rob Northen (method 2) and relatives mix literals and copies, with fixed codes for lengths and for the high part of distances. There is
a single position in the data: the bits come from a reservoir, and the bytes of literals and the low bytes of distances are read
directly, between the units of the reservoir. The exact moment of each refill therefore matters.

## Shared mechanisms

### Code tables

| Column | Meaning |
|---|---|
| code | the bits in reading order; `0` and `1` are fixed, each `x` is a free bit; *byte* = one whole byte, read at the current position after them |
| X | the free bits as one number, the first one read being the most significant (for *byte*, the byte is the low 8 bits); the values allowed for it |
| value | the number coded, computed from X |
| range | all the values the row can give |

Read bits until they match a row, X included. A sequence that matches no row at all is an error.

### Reservoirs

| Format | Unit | Bit order | Refill |
|---|---|---|---|
| `SC_ROB_NORTHEN_2`, `SC_SPIROU`, `SC_SMURFS` | byte | MSB first | late |
| `SC_DIET`, `SC_PAC_IN_TIME` | `u16` | LSB first | early |
| `SC_TAMOLYMPIC` | `u16` | MSB first | early, with exceptions given there |

- **Late**: the next unit is read when a bit is needed and none is left.
- **Early**: the first unit is read just after the header, and each following one as soon as the last bit of the previous one has been taken,
  before anything else is read. So a byte that comes after the 16th bit of a word is found *after* the next word.

With an early refill the last word may have been read for nothing. If none of its bits was used and nothing was read after it, it does not
belong to the block, whose end is then 2 bytes earlier. Otherwise the block ends after the last unit or byte read. The unused bits of the
last unit are ignored. If the file has no whole word left at a refill, nothing is read, and it is an error only if one of those bits is
needed.

### Errors

The window is empty at the start: reading before position 0 is an error, and so is a distance of 0. A result of more than 65536 bytes is an
error in the formats that do not give the size. The library compresses up to 65536 bytes, except where noted, and refuses when the block itself
would not fit in 65536 bytes. Format2 is not used.

### Lengths of DIET

`SC_DIET`, `SC_TAMOLYMPIC` and the first method of `SC_PAC_IN_TIME` share this table of lengths:

| code | X | value | range |
|---|---|---|---|
| `1` | | 3 | 3 |
| `01` | | 4 | 4 |
| `001` | | 5 | 5 |
| `0001` | | 6 | 6 |
| `00001x` | 0 to 1 | X + 7 | 7 to 8 |
| `000000xxx` | 0 to 7 | X + 9 | 9 to 16 |
| `000001` byte | 0 to 255 | X + 17 | 17 to 272 |

## DIET

### SC_DIET (147)

| Offset | Type | Meaning |
|---|---|---|
| 0 | 6 bytes | `b4 4c cd 21 9d 89`; not checked |
| 6 | 3 bytes | `64 6c 7a` ("dlz"); anything else is an error |
| 9 | `u8` | bits 16 to 19 of the compressed size, in bits 0 to 3; not checked |
| 10 | `u16` | low 16 bits of the compressed size (everything after the header); not checked |
| 12 | `u16` | CRC-16 of the compressed data (everything after the header); not checked |
| 14 | `u8` | bits 16 to 21 of the size, in bits 2 to 7; bits 0 and 1 are ignored |
| 15 | `u16` | low 16 bits of the size |
| 17 | | words and bytes |

The CRC starts at 0; for each byte B: CRC = CRC XOR B, then 8 times: shift right by one bit and, if the bit shifted out was 1, XOR 0xa001. The
library writes all the fields; a size of more than 65536 is an error.

`u16` words, LSB first, early refill.

| Bits and bytes | Meaning |
|---|---|
| `1`, byte | literal |
| `00`, byte B, `0` | copy(0x100 - B, 2); B = 0xff: end |
| `00`, byte B, `1`, bits(3) = H | copy(0x900 - (H * 256 + B), 2) |
| `01`, byte B, high code, length code | copy(top - (H * 256 + B), length), 3 to 272 bytes |

High code; it gives both *top* and H = X:

| code | X | top | distances |
|---|---|---|---|
| `x1` | 0 to 1 | 0x200 | 1 to 0x200 |
| `x01` | 0 to 1 | 0x400 | 0x201 to 0x400 |
| `x00x1` | 0 to 3 | 0x800 | 0x401 to 0x800 |
| `x00x0x1` | 0 to 7 | 0x1000 | 0x801 to 0x1000 |
| `x00x0x0x` | 0 to 15 | 0x2000 | 0x1001 to 0x2000 |

End: `00`, byte 0xff, `0`. The size of the header does not replace this mark: what comes after the size is reached is read but adds
nothing to the result, and a mark that comes too early gives a shorter result.

Example:

```
b4 4c cd 21 9d 89 64 6c 7a 00 11 00 8e ce 00 18 00 df e1 41 42 43 44 45 fc 1d 3d 10 00 ff eb 00 00 ff
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_PAC_IN_TIME (191)

A `u16` signature chooses one of three methods; any other value is an error. There is no size. In all three, bits come from `u16` words, LSB
first, with an early refill, the first word being at offset 2. The library tries the three methods and keeps the smallest block (the
first one among equals, in the order 0xa55a, 0xa44a, 0x3439).

| Signature | First bytes | Method |
|---|---|---|
| 0x3439 | `39 34` | the data of `SC_DIET`, without its header |
| 0xa44a | `4a a4` | even distances only |
| 0xa55a | `5a a5` | 7 bits of distance in a byte |

For 0x3439 the library only writes copies that do not overlap what they write (distance not less than the length). The decoder needs no such rule.

#### Method 0xa44a

Each command starts with this code:

| code | X | value | range |
|---|---|---|---|
| `11` | | literal | |
| `100` | | 2 | 2 |
| `101` | | 3 | 3 |
| `00xx` | 0 to 3 | X + 4 | 4 to 7 |
| `010xxx` | 0 to 7 | X + 8 | 8 to 15 |
| `0111xxxx` | 0 to 15 | X + 16 | 16 to 31 |
| `01100xxxxx` | 0 to 31 | X + 32 | 32 to 63 |
| `01101xxxxxx` | 0 to 63 | X + 64 | 64 to 127 |

A literal is followed by its byte. A length is followed by a distance: a prefix, then a number V.

| prefix | V | distance | range (even numbers) |
|---|---|---|---|
| `100` | bits(3) | 0x10 - 2V | 2 to 0x10 |
| `11111` | bits(3) | 0x20 - 2V | 0x12 to 0x20 |
| `1010` | bits(4) | 0x40 - 2V | 0x22 to 0x40 |
| `1011` | bits(5) | 0x80 - 2V | 0x42 to 0x80 |
| `00` | bits(6) | 0x100 - 2V | 0x82 to 0x100 |
| `110` | bits(7) | 0x200 - 2V | 0x102 to 0x200 |
| `1110` | byte | 0x400 - 2V | 0x202 to 0x400 |
| `011` | byte * 2 + bits(1) | 0x800 - 2V | 0x402 to 0x800 |
| `010` | byte * 4 + bits(2) | 0x1000 - 2V | 0x802 to 0x1000 |
| `11110` | byte * 8 + bits(3) | 0x2000 - 2V | 0x1002 to 0x1ffe |

The byte is read first, then the bits. End: any length, then the last row with V = 0 (the library writes a length of 2).

Example:

```
4a a4 7f f2 41 42 44 9b 71 44 9a 07 00
-> 41 42 44 42 44 44 44 42 44 42 44 44 44 42 44 42
```

#### Method 0xa55a

| Bits and bytes | Meaning |
|---|---|
| `1`, byte | literal |
| `0`, length code, byte 0xfe | end (the library writes a length of 2) |
| `0`, length code, byte B even | copy(0x80 - B / 2, length); distance 2 to 0x80 |
| `0`, length code, byte B odd, distance code | copy(distance, length) |

Length:

| code | X | value | range |
|---|---|---|---|
| `0` | | 2 | 2 |
| `1111` | | 3 | 3 |
| `100xx` | 0 to 3 | X + 4 | 4 to 7 |
| `101xxx` | 0 to 7 | X + 8 | 8 to 15 |
| `110xxxx` | 0 to 15 | X + 16 | 16 to 31 |
| `11100xxxxx` | 0 to 31 | X + 32 | 32 to 63 |
| `11101xxxxxx` | 0 to 63 | X + 64 | 64 to 127 |

Distance when B is odd, with C = (B - 1) / 2, from 0 to 127:

| prefix | then | distance | range |
|---|---|---|---|
| `00` | | 0x100 - C | 0x81 to 0x100 |
| `01` | bits(1) = X | 0x200 - (C * 2 + X) | 0x101 to 0x200 |
| `100` | bits(2) = X | 0x400 - (C * 4 + X) | 0x201 to 0x400 |
| `101` | bits(3) = X | 0x800 - (C * 8 + X) | 0x401 to 0x800 |
| `110` | bits(4) = X | 0x1000 - (C * 16 + X) | 0x801 to 0x1000 |
| `111` | bits(5) = X | 0x2000 - (C * 32 + X) | 0x1001 to 0x2000 |

A distance of 1 cannot be written: B = 0xfe is the end mark.

Example:

```
5a a5 c7 57 42 41 44 fc fa 43 00 00 f6 fe
-> 42 41 44 41 44 44 41 44 43 44 44 41 44 43 44 44 41
```

### SC_TAMOLYMPIC (231)

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u16` | size, 0 meaning 65536 |
| 2 | | words and bytes |

Decoding stops as soon as the result has the size given; there is no end mark. If the last command goes past it, the surplus is dropped, but all
the bytes of a run of literals are read. The library compresses up to 65535 bytes.

`u16` words, **MSB first**, early refill, with two exceptions: when the bit just read was the last one of its word, the byte of a **literal**
(command `1`) and the byte of a **length** (code `000001`) are read *before* the next word. All the other bytes are read after it.

| Bits and bytes | Meaning |
|---|---|
| `1`, byte | literal |
| `0`, byte B not 0, `00` | copy(B, 2) |
| `0`, byte B = 0, `00`, length code | that many bytes 0 |
| `0`, byte B, `01`, bits(3) = H | copy(0x100 + H * 256 + B, 2) |
| `0`, byte B, `1`, high code H, length code | copy(H * 256 + B, length), if H and B are not both 0 |
| `0`, byte B = 0, `1`, high code H = 0, byte C, `0`, length code | that many bytes C |
| `0`, byte B = 0, `1`, high code H = 0, byte C, `1`, C + 20 bytes | C + 20 literals (20 to 275) |

The length code is the table of DIET above. High code:

| code | X | value | range |
|---|---|---|---|
| `0` | | 0 | 0 |
| `1x0` | 0 to 1 | X + 1 | 1 to 2 |
| `1x1x0` | 0 to 3 | X + 3 | 3 to 6 |
| `1x1x1x0` | 0 to 7 | X + 7 | 7 to 0xe |
| `1x1x1x1x0` | 0 to 0xf | X + 0xf | 0xf to 0x1e |
| `1x1x1x1x1x0` | 0 to 0x1f | X + 0x1f | 0x1f to 0x3e |
| `1x1x1x1x1x1xx` | 0 to 0x7f | X + 0x3f | 0x3f to 0xbe |

The largest distance is thus 0xbeff.

Example:

```
18 00 0e fa 41 42 43 44 45 04 10 50 02 00 15
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

## Rob Northen, method 2

### SC_ROB_NORTHEN_2 (200)

| Offset | Type | Meaning |
|---|---|---|
| 0 | 4 bytes | `52 4e 43 02` ("RNC", 2); anything else is an error |
| 4 | `u32be` | size (more than 65536: error) |
| 8 | `u32be` | size of the compressed data, from offset 18; not checked |
| 12 | `u16be` | CRC-16 of the result; not checked |
| 14 | `u16be` | CRC-16 of the compressed data, from offset 18; not checked |
| 16 | `u8` | margin for unpacking in place, see below; not read |
| 17 | `u8` | number of parts; not read, the library writes 1 |
| 18 | | bits and bytes |

The CRC is the one of `SC_DIET`. Bits come from bytes, MSB first, late refill. The first two bits must be 0 (the file is neither locked nor
encrypted); otherwise it is an error. Then:

| Bits and bytes | Meaning |
|---|---|
| `0`, byte | literal |
| `110`, byte B | copy(B + 1, 2) |
| `10111`, bits(4) = N, then N * 4 + 12 bytes | N * 4 + 12 literals (12 to 72) |
| `1`, length code, distance code | copy(distance, length) |
| `1111`, byte 0, `0` | end |
| `1111`, byte 0, `1` | end of a part; the commands go on, with the same window and the same reservoir |

Length, after the first `1`:

| code | X | value | range |
|---|---|---|---|
| `0x0` | 0 to 1 | X + 4 | 4 to 5 |
| `110` | | 3 | 3 |
| `0x1x` | 0 to 2 | X + 6 | 6 to 8 |
| `111` byte | 1 to 247 | X + 8 | 9 to 255 |

After `111`, only the byte 0 is the end mark. The original packer stops at the length 255 (byte 247), so the bytes 248 to 255 are never found in
its files, and the original unpackers do not agree on them: those for the 68000 and the PC copy 256 to 263 bytes, those for the Super Nintendo
and the Game Boy add 8 on 8 bits and overflow. The library reads them as 256 to 263, and never writes them.

The margin is for programs that put the block at the end of the output buffer and unpack over it: the last byte of the block must be at
least that many bytes after the end of the result. The library writes the smallest safe value plus 2, like the original packer, or 255 if it
is greater.

Distance; the byte is read after the bits:

| code | X | value | range |
|---|---|---|---|
| `0` byte | 0 to 0xff | X + 1 | 1 to 0x100 |
| `110` byte | 0 to 0xff | X + 0x101 | 0x101 to 0x200 |
| `100x` byte | 0 to 0x1ff | X + 0x201 | 0x201 to 0x400 |
| `1x1x1` byte | 0 to 0x3ff | X + 0x401 | 0x401 to 0x800 |
| `1x1x0x` byte | 0 to 0x7ff | X + 0x801 | 0x801 to 0x1000 |

The size of the header does not replace the end mark: what comes after the size is reached is read but adds nothing to the result, and a
mark that comes too early gives a shorter result.

Example:

```
52 4e 43 02 00 00 00 18 00 00 00 0f e2 3c 80 21 03 01 01 41 42 43 44 45 61 03 10 00 27 00 3c 14 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_SPIROU (217)

The data of `SC_ROB_NORTHEN_2` with a shorter header, that does not give the size:

| Offset | Type | Meaning |
|---|---|---|
| 0 | 2 bytes | `52 4e` ("RN"); anything else is an error |
| 2 | | bits and bytes, starting with the two bits 0 |

Example:

```
52 4e 01 41 42 43 44 45 61 03 10 00 27 00 3c 14 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_SMURFS (213)

`SC_SPIROU` without the last two rows of the distance table: the distance is 0x400 at most, and the codes that start with `1x1` are errors.

Example:

```
52 4e 01 41 42 43 44 45 61 03 10 00 27 00 3c 14 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```
