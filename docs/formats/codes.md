# Fixed variable-length codes

These formats mix literals and copies like LZSS, but write lengths and distances (or addresses) with short codes for small numbers and long
codes for large ones. The codes are fixed: they are given here, never in the data. Many formats split the data into two or three streams, so
that bytes copied as they are stay aligned.

## Shared mechanisms

### Code tables

| Column | Meaning |
|---|---|
| code | the bits in reading order; `0` and `1` are fixed, each `x` is a free bit; *byte* = one whole byte, from the stream named in the text |
| X | the free bits as one number, the first one read being the most significant (for *byte*, the byte is the low 8 bits); the values allowed for it |
| value | the number coded, computed from X |
| range | all the values the row can give |

Read bits until they match a row, X included: a row whose X is out of its range does not match, and another row of the table then takes
those bits. A sequence that matches no row at all is an error.

### Bit streams

Unless a format says otherwise, bits come MSB first from a reservoir of one byte, refilled only when a bit is needed and none is left.
Streams that have separate positions each have their own reservoir. In a format with a single stream, "8 bits" of a literal are taken from the
reservoir like any others and are not aligned.

The end of the block is just after the last byte taken by any of the streams (the furthest position, when there are several). Unused bits of
the last byte are ignored; the library writes them as 0.

### Size and errors

- *size16* is a `u16` that gives the size, 0 meaning 65536. Every size field, *size16* or not, works alike: decoding stops as soon as the
  result has that size, so there is no end mark. If the last command goes past it, the surplus is dropped; the bytes of a run of
  literals are nevertheless all read, and count for the end of the block.
- Formats without a size field stop at an end mark (`SC_OSCAR`: after a number of commands). A result of more than 65536 bytes is then an error.
- The window is empty at the start: reading before position 0 is an error, and so is a distance of 0.
- *width(v)* is the number of bits needed to write *v*: 0 for 0, 1 for 1, 2 for 2 and 3, 3 for 4 to 7...

### Overview

"Largest input" is the most the library compresses; the block it makes must also fit in 65536 bytes, or it refuses. Where it is
0xffff, the decoder still reads a size field of 0 as 65536. Format2 is not used by any of these formats.

| Format | Size | Streams | Literal | Copy source | Largest input |
|---|---|---|---|---|---|
| `SC_ADDAMS_FAMILY`, `SC_JURASSIC_PARK` | end mark | 1 | flag 0, 8 bits | distance, 0x400 | 0x10000 |
| `SC_SKY_MISSION` | end mark | 1 | flag 0, 8 bits | distance, 0x6a0 | 0x10000 |
| `SC_RIDDICK_BOWE` | end mark | bits, bytes | flag 0, byte | distance, 0x6a0 | 0x10000 |
| `SC_KOEI` | end mark | 1, with two reservoirs | flag 1, byte | distance, 0x1000 | 0x10000 |
| `SC_BATTLE_CROSS` | end mark | flags, bytes, codes | flag 1, byte | distance, 0x1000 | 0x10000 |
| `SC_DERBY_STALLION_2` | end mark | bytes, bits | flag 1, byte | distance, 0x8ff | 0x10000 |
| `SC_LEGEND` | `u32be` | bytes, bits | flag 0, byte | distance, 0x1000 | 0x10000 |
| `SC_ASUKA_KENZAN_2` | end mark | 1 | flag 0, 8 bits | distance, 0x1000 | 0x10000 |
| `SC_DER_LANGRISSER` | end mark | 1 | flag 1, 4 to 9 more bits | distance, 0x100 | 0x10000 |
| `SC_POWER_PIGGS` | end mark | 1 | flag 1, 8 bits | position, 0x7ffe | 0x8000 |
| `SC_WIZARDRY_5_1` | end mark | 1 | flag 0, 8 bits | distance, 0x200 | 0x10000 |
| `SC_OSCAR` | number of commands | bits, bytes | runs | distance, 0x7fff | 0x10000 |
| `SC_SOUL_AND_SWORD` | *size16* | bits, bytes | runs | distance, 0xfff | 0x10000 |
| `SC_DANZARB` | *size16* | 1 | runs | any position | 0x10000 |
| `SC_SMASH_TV`, `SC_BATTLETECH` | *size16* | bytes, bits | runs | any position | 0x10000 |
| `SC_STARGATE`, `SC_SHADOWRUN` | *size16* | bytes, bits | runs | any position | 0xffff |
| `SC_ASAMESHIMAE_NYANKO`, `..._4BPP` | *size16* | bytes, bits | runs | distance, 0xffff | 0xffff, 0xffe0 |
| `SC_MAHOUJIN_GURU_GURU` | *size16* | bits, bytes | flag 0, byte | the byte at distance 2 | 0xffff |
| `SC_SYNDICATE` | end mark | 1 | flag 1, 8 bits | distance, 0xffff | 0x10000 |
| `SC_CANNON_FODDER` | `u32be` | 1 | flag 0, 8 bits | distance, 0x4000 | 0x10000 |

## One literal or one copy at a time

### SC_ADDAMS_FAMILY (129)

No header; a single stream of bits.

| Bits | Meaning |
|---|---|
| `0`, bits(8) | literal |
| `1`, length code, bits(10) = D | copy(D + 1, length) |

Length:

| code | X | value | range |
|---|---|---|---|
| `0` | | 2 | 2 |
| `1xxx` | 1 to 7 | X + 2 | 3 to 9 |
| `1000xxxxxxxx` | 1 to 255 | X + 9 | 10 to 264 |
| `100000000000` | | end | |

End: the last row, after the flag `1`; no distance follows.

Example:

```
20 90 88 64 42 2f 80 30 80 03 80 06 41 4c 00 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_JURASSIC_PARK (169)

`SC_ADDAMS_FAMILY` with the bytes of each pair swapped: byte *i* of the stream is at offset *i* XOR 1 of the block. In other words bits come
MSB first from `u16` words. The block always has an even length: its end is rounded up to an even offset.

Example:

```
90 20 64 88 2f 42 30 80 03 80 06 80 4c 41 00 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_SKY_MISSION (210)

No header; a single stream of bits.

| Bits | Meaning |
|---|---|
| `0`, bits(8) | literal |
| `1`, length code, distance code | copy(distance, length) |

Length:

| code | X | value | range |
|---|---|---|---|
| `0` | | 2 | 2 |
| `1xx` | 1 to 3 | X + 2 | 3 to 5 |
| `100xxxx` | 1 to 15 | X + 5 | 6 to 20 |
| `1000000xxxxxxxx` | 1 to 255 | X + 20 | 21 to 275 |
| `100000000000000` | | end | |

Distance:

| code | X | value | range |
|---|---|---|---|
| `00xxxxx` | 0 to 0x1f | X + 1 | 1 to 0x20 |
| `01xxxxxxx` | 0 to 0x7f | X + 0x21 | 0x21 to 0xa0 |
| `10xxxxxxxxx` | 0 to 0x1ff | X + 0xa1 | 0xa1 to 0x2a0 |
| `11xxxxxxxxxx` | 0 to 0x3ff | X + 0x2a1 | 0x2a1 to 0x6a0 |

End: the last row of the length table, after the flag `1`; no distance follows.

Example:

```
20 90 88 64 42 2e 18 30 80 03 04 06 94 c0 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_RIDDICK_BOWE (198)

Same bits as `SC_SKY_MISSION`, except that the 8 bits of a literal are replaced by a byte of a second stream.

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u16` | offset, in the block, of the literal bytes |
| 2 | | stream of bits |

Example:

```
0a 00 06 18 33 04 06 94 c0 00 41 42 43 44 45 10 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_KOEI (175)

No header. A single position, but two reservoirs that both take their units from it:

- the *flags*: one byte, MSB first, refilled when a flag is needed and none is left;
- the *codes*: a `u16` word, MSB first, **always read one word ahead**. The word at offset 0 is put aside before anything else. When a bit of a
  code is needed and none is left, the word put aside becomes the reservoir, and the word at the current position is put aside
  at once in its turn (position + 2).

| Bits | Meaning |
|---|---|
| flag `1` | literal: the byte at the current position |
| flag `0`, then from the codes: length code, distance code | copy(distance, length) |

Length:

| code | X | value | range |
|---|---|---|---|
| `1` | | 2 | 2 |
| `01x` | 0 to 1 | X + 3 | 3 to 4 |
| `001xx` | 0 to 3 | X + 5 | 5 to 8 |
| `0001xxx` | 0 to 7 | X + 9 | 9 to 16 |
| `00001xxxx` | 0 to 15 | X + 17 | 17 to 32 |
| `000001xxxxx` | 0 to 31 | X + 33 | 33 to 64 |
| `0000001xxxxxx` | 0 to 63 | X + 65 | 65 to 128 |
| `0000000xxxxxxx` | 0 to 126 | X + 129 | 129 to 255 |
| `00000001111111` | | end | |

Distance:

| code | X | value | range |
|---|---|---|---|
| `0000xx` | 0 to 3 | X + 1 | 1 to 4 |
| `00010xx` | 0 to 3 | X + 5 | 5 to 8 |
| `00011xxx` | 0 to 7 | X + 9 | 9 to 0x10 |
| `0010xxxx` | 0 to 15 | X + 0x11 | 0x11 to 0x20 |
| `0011xxxxx` | 0 to 0x1f | X + 0x21 | 0x21 to 0x40 |
| `010xxxxxx` | 0 to 0x3f | X + 0x41 | 0x41 to 0x80 |
| `011xxxxxxx` | 0 to 0x7f | X + 0x81 | 0x81 to 0x100 |
| `100xxxxxxxx` | 0 to 0xff | X + 0x101 | 0x101 to 0x200 |
| `101xxxxxxxxx` | 0 to 0x1ff | X + 0x201 | 0x201 to 0x400 |
| `110xxxxxxxxxx` | 0 to 0x3ff | X + 0x401 | 0x401 to 0x800 |
| `111xxxxxxxxxxx` | 0 to 0x7ff | X + 0x801 | 0x801 to 0x1000 |

End: the last row of the length table, after the flag `0`; no distance follows. The word put aside at that moment does not belong to the block
if nothing was read after it: the end of the block is then 2 bytes earlier. If flags or literals were read after it, it lies inside the
block. When no whole word is left to put aside at the end of the file, this is an error only if its bits are needed.

Example:

```
65 38 fb 41 42 43 44 45 12 01 10 00 00 fe 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_BATTLE_CROSS (136)

Same flags and codes as `SC_KOEI`, in three separate streams, and no word is read ahead.

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u16` | offset, in the block, of the literal bytes |
| 2 | `u16` | offset of the codes, counted from offset 2 (in the block: value + 2) |
| 4 | | flags, bytes read MSB first |

The codes are `u16` words read MSB first, each one taken when a bit is needed and none is left. They need not start at an even offset. The
library writes the streams in the order flags, literals, codes.

Example:

```
06 00 0b 00 fb 00 41 42 43 44 45 10 00 65 38 12 01 fe 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_DERBY_STALLION_2 (146)

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u16` | offset of the bits, counted from offset 2 (in the block: value + 2) |
| 2 | | stream of bytes |

The bits come from bytes read **LSB first**; codes are written below in reading order as everywhere, and X still starts with its most
significant bit.

| Bits | Meaning |
|---|---|
| `1` | literal, from the stream of bytes |
| `0`, distance code, length code | copy(distance, length); the distance comes **first** |

Distance; *byte* comes from the stream of bytes:

| code | X | value | range |
|---|---|---|---|
| `0` byte | 1 to 0xff | X | 1 to 0xff |
| `1xxx` byte | 0 to 0x7ff | X + 0x100 | 0x100 to 0x8ff |
| `0` byte = 0 | | end | |

Length:

| code | X | value | range |
|---|---|---|---|
| `1` | | 2 | 2 |
| `01` | | 3 | 3 |
| `001xx` | 0 to 3 | X + 4 | 4 to 7 |
| `0001xxx` | 0 to 7 | X + 8 | 8 to 15 |
| `0000xxxxx` | 0 to 31 | X + 16 | 16 to 47 |

End: bits `0`, `0` and a byte 0; no length follows.

Example:

```
0b 00 41 42 43 44 45 04 10 00 01 15 00 1f c4 30 04
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_LEGEND (178)

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u32be` | size (more than 65536: error) |
| 4 | `u32be` | offset of the bits, counted from offset 8 (in the block: value + 8) |
| 8 | | stream of bytes |

| Bits | Meaning |
|---|---|
| `0` | literal, from the stream of bytes |
| `1`, length code, then a byte H of the stream of bytes, bits(4) = L | copy(H * 16 + L + 1, length); distance 1 to 0x1000 |

Length; *byte* comes from the stream of bytes, before H:

| code | X | value | range |
|---|---|---|---|
| `1` | | 2 | 2 |
| `01xxx` | 0 to 7 | X + 3 | 3 to 10 |
| `001xxx` | 0 to 7 | X + 11 | 11 to 18 |
| `000` byte | 0 to 237 | X + 19 | 19 to 256 |

A byte of 238 or more after `000` is an error.

Example:

```
00 00 00 18 00 00 00 0a 41 42 43 44 45 00 10 00 00 01 05 a6 56 14 20
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_ASUKA_KENZAN_2 (134)

| Offset | Type | Meaning |
|---|---|---|
| 0 | 2 bytes | signature `00 06`; anything else is an error |
| 2 | | stream of bits |

Bits come from bytes read **LSB first**. *low(n)* is a number of *n* bits whose first bit read is the **least** significant.

| Bits | Meaning |
|---|---|
| `0`, low(8) | literal |
| `1`, length code, distance code | copy(distance, length) |

Length:

| code | then | length |
|---|---|---|
| `11` | | 3 |
| `101` | | 2 |
| `100` | | 4 |
| `011` | | 5 |
| `0101` | | 6 |
| `0100` | | 7 |
| `0011` | | 8 |
| `00101` | | 9 |
| `00100` | low(1) | 10 + low = 10 to 11 |
| `00011` | low(2) | 12 + low = 12 to 15 |
| `00010` | low(3) | 16 + low = 16 to 23 |
| `000011` | low(4) | 24 + low = 24 to 39 |
| `000010` | low(5) | 40 + low = 40 to 71 |
| `000001` | low(6) | 72 + low = 72 to 135 |
| `0000001` | low(7) | 136 + low = 136 to 263 |
| `0000000` | low(8) | 264 + low = 264 to 518; low = 255: end |

Distance: a code gives a number K from 0 to 63, larger codes giving smaller numbers. P is the whole code as a number, first bit most
significant.

| code | P | K | range of K |
|---|---|---|---|
| `11` | 3 | 0 | 0 |
| `101x` | 11 to 10 | 12 - P | 1 to 2 |
| `100xx` | 19 to 16 | 22 - P | 3 to 6 |
| `011111` to `010001` | 31 to 17 | 38 - P | 7 to 21 |
| `0100001` to `0001000` | 33 to 8 | 55 - P | 22 to 47 |
| `0000xxxx` | 15 to 0 | 63 - P | 48 to 63 |

| Length | after the code | distance | range |
|---|---|---|---|
| 2 | low(2) | K * 4 + low + 1 | 1 to 0x100 |
| others | low(6) | K * 64 + low + 1 | 1 to 0x1000 |

End: `1`, `0000000`, then low(8) = 255; no distance follows.

Example:

```
00 06 82 08 19 42 a4 28 3f 80 00 50 07 3e 15 f0 0f
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_DER_LANGRISSER (145)

No header; a single stream of bits.

| Bits | Meaning |
|---|---|
| `11`, bits(8) | literal |
| `100`, bits(4) | literal, 0x00 to 0x0f |
| `101`, bits(2) = I | literal: 0x10, 0x30, 0x80 or 0xff for I = 0, 1, 2, 3 |
| `00`, bits(4) = D | copy(D, 1) |
| `010`, bits(4) = D | copy(D, 2) |
| `0110`, bits(4) = D | copy(D, 3) |
| `01110`, bits(8) = D | copy(D, 2) |
| `011110`, bits(8) = D | copy(D, 3) |
| `0111110`, bits(8) = D | copy(D, 4) |
| `01111110`, bits(4) = L, bits(8) = D | copy(D, L + 5), 5 to 20 bytes |
| `01111111` | end |

D = 0 means 16 when D has 4 bits, 256 when it has 8.

Example:

```
d0 74 2d 0f 44 d1 5f 8c 12 90 18 58 5e 15 7f
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_POWER_PIGGS (195)

No header; a single stream of bits.

| Bits | Meaning |
|---|---|
| `1`, bits(8) | literal |
| `0`, bits(15) = A, bits(4) = L | A not 0: copy of L + 3 bytes (3 to 18) from position A - 1 |
| `0`, bits(15) = 0 | end; no length follows |

A copy starting at position A - 1 is copy(position + 1 - A, L + 3), *position* being the current size of the result; it may overlap
what it writes. A - 1 must be less than the current position.

Example:

```
a0 d0 a8 74 4a 28 00 12 c4 20 00 01 e6 00 02 00 00 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_WIZARDRY_5_1 (236)

No header; a single stream of bits.

| Bits | Meaning |
|---|---|
| `0`, bits(8) = B, not 0 | literal B |
| `0`, bits(8) = 0 | end |
| `1`, bits(4) = 0 | one byte 0 |
| `1`, bits(4) = L, not 0, bits(9) = D | copy(D + 1, length of L) |

| L | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| length | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 16 | 32 | 64 | 128 | 256 |

Example:

```
20 90 88 64 42 2d c0 61 08 54 01 20 a0 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

## Runs of literals and copies

### SC_OSCAR (190)

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u16be` | offset of the literal bytes, counted from offset 4 (in the block: value + 4) |
| 2 | `u16be` | number of commands |
| 4 | | stream of bits |

Decoding ends after the given number of commands; nothing gives the size. Each command starts with bits(4) = K:

| Bits | Meaning |
|---|---|
| K = 0, number N | N literal bytes (1 to 128) |
| K = 1 to 15, bits(K - 1) = D, number N | copy(2^(K - 1) + D, N + 2): distance 1 to 0x7fff, 3 to 130 bytes |

Number N:

| code | X | value | range |
|---|---|---|---|
| `000` | | 1 | 1 |
| `001` | | 2 | 2 |
| `010x` | 0 to 1 | X + 3 | 3 to 4 |
| `011xx` | 0 to 3 | X + 5 | 5 to 8 |
| `100xxx` | 0 to 7 | X + 9 | 9 to 16 |
| `101xxxx` | 0 to 15 | X + 17 | 17 to 32 |
| `110xxxxx` | 0 to 31 | X + 33 | 33 to 64 |
| `111xxxxxx` | 0 to 63 | X + 65 | 65 to 128 |

Example:

```
00 06 00 05 06 18 d0 22 aa a0 41 42 43 44 45 10 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_SOUL_AND_SWORD (216)

| Offset | Type | Meaning |
|---|---|---|
| 0 | *size16* | size |
| 2 | `u16` | offset of the literal bytes, counted from offset 4 (in the block: value + 4) |
| 4 | | stream of bits |

The first two literal bytes are copied to the result before any bit is read. The library therefore refuses to compress a single byte.

| Bits | Meaning |
|---|---|
| `0`, count code N | N literal bytes |
| `1`, bits(W) = D, length code | copy(D, length), with W = min(12, width(position)); D is the distance itself, 0 being an error |

Count of literals:

| code | X | value | range |
|---|---|---|---|
| `xx` | 0 to 2 | X + 1 | 1 to 3 |
| `110` | | 4 | 4 |
| `11101` | | 5 | 5 |
| `111101x` | 0 to 1 | X + 6 | 6 to 7 |
| `1111101xx` | 0 to 3 | X + 8 | 8 to 11 |
| `11111101xxx` | 0 to 7 | X + 12 | 12 to 19 |
| `111111101xxxx` | 0 to 15 | X + 20 | 20 to 35 |
| `1111111101xxxxx` | 0 to 31 | X + 36 | 36 to 67 |
| `11111111101xxxxxx` | 0 to 63 | X + 68 | 68 to 131 |
| `111111111101xxxxxxx` | 0 to 124 | X + 132 | 132 to 256 |

Length of a copy:

| code | X | value | range |
|---|---|---|---|
| `xxx` | 0 to 6 | X + 2 | 2 to 8 |
| `1110` | | 9 | 9 |
| `111101` | | 10 | 10 |
| `1111101x` | 0 to 1 | X + 11 | 11 to 12 |
| `11111101xx` | 0 to 3 | X + 13 | 13 to 16 |
| `111111101xxx` | 0 to 7 | X + 17 | 17 to 24 |
| `1111111101xxxx` | 0 to 15 | X + 25 | 25 to 40 |
| `11111111101xxxxx` | 0 to 31 | X + 41 | 41 to 72 |
| `111111111101xxxxxx` | 0 to 63 | X + 73 | 73 to 136 |
| `1111111111101xxxxxxx` | 0 to 118 | X + 137 | 137 to 255 |

Both tables follow one pattern after their first two rows: *k* ones, `01`, then *k* - 3 (count) or *k* - 4 (length) free bits. The other
sequences, such as `11100`, are errors.

Example:

```
18 00 04 00 59 8c 66 a4 41 42 43 44 45 10 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_DANZARB (142)

| Offset | Type | Meaning |
|---|---|---|
| 0 | *size16* | size |
| 2 | | stream of bits |

| Bits | Meaning |
|---|---|
| `0`, bits(3) = N, then N times bits(8) | N literals; N = 0 means 8 |
| `1`, bits(W) = A, bits(5) = N | copy of N bytes from position A; N = 0 means 32 |

W = width(position - 1): the smallest field that can hold every position already written (0 bits at position 1). A copy at position 0, or an A
that is not less than the current position, is an error. The copy may overlap what it writes.

Example:

```
18 00 54 14 24 34 44 59 41 08 00 78 d0 0c
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_SMASH_TV (212)

| Offset | Type | Meaning |
|---|---|---|
| 0 | *size16* | size |
| 2 | `u16` | offset of the bits, counted from offset 2 (in the block: value + 2) |
| 4 | | stream of bytes |

*gamma* is a number of at least 1, written bit by bit: start with V = 1; read a bit; while it is `0`, read another bit B, set V = V * 2 + B, and
read the next bit; a `1` ends the number.

| gamma | value |
|---|---|
| `1` | 1 |
| `0a1` | %1a = 2 to 3 |
| `0a0b1` | %1ab = 4 to 7 |
| `0a0b0c1` ... | %1abc = 8 to 15, and so on; more than 65535 is an error |

| Bits | Meaning |
|---|---|
| `0`, gamma N | N literals, from the stream of bytes |
| `1`, bits(W) = A, gamma N | copy of N + 2 bytes (at least 3) from position A, with W = width(position) |

A must be less than the current position. The copy may overlap what it writes.

Example:

```
18 00 09 00 41 42 43 44 45 10 00 0e 52 be 0c 10
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_BATTLETECH (137)

`SC_SMASH_TV` with one more field in the header.

| Offset | Type | Meaning |
|---|---|---|
| 0 | *size16* | size |
| 2 | `u16` | length of the block minus 4; ignored when decoding |
| 4 | `u16` | offset of the bits, counted from offset 4 (in the block: value + 4) |
| 6 | | stream of bytes |

Example:

```
18 00 0e 00 09 00 41 42 43 44 45 10 00 0e 52 be 0c 10
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_SHADOWRUN (207)

Same header as `SC_SMASH_TV`, same *gamma*, same copies, but a run of literals is always followed by a copy, and that copy has no flag.
Repeat until the result is complete:

1. At position 0 read no flag: there is always a run of literals. Elsewhere read a flag: `0` announces a run, `1` none.
2. If there is a run: gamma N, then N literals from the stream of bytes.
3. If the result is not complete: a copy, bits(W) = A, gamma N: N + 2 bytes from position A, with W = width(position).

Example:

```
18 00 09 00 41 42 43 44 45 10 00 19 48 f0 60 80
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_STARGATE (218)

`SC_SHADOWRUN` with two kinds of bits inverted: the flag (`1` announces a run of literals, `0` none), and the bits of *gamma* that say
whether to go on (`1` = one more bit follows, `0` = end). The bits of the value itself and the positions A are not inverted.

| gamma | value |
|---|---|
| `0` | 1 |
| `1a0` | %1a = 2 to 3 |
| `1a1b0` ... | %1ab = 4 to 7, and so on |

Example:

```
18 00 09 00 41 42 43 44 45 10 00 b1 e6 75 00 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_ASAMESHIMAE_NYANKO (130)

| Offset | Type | Meaning |
|---|---|---|
| 0 | *size16* | size |
| 2 | `u16` | offset of the bits, counted from offset 5 (in the block: value + 5) |
| 4 | `u8` | not 0: convert the result into tiles (see `SC_ASAMESHIMAE_NYANKO_4BPP`) |
| 5 | | stream of bytes |

Every number is written the same way: *k* ones, a zero, then bits(*k*) = X; its value is 2^k + X, from 1 to 65535 (*k* = 0 to 15; more ones
are an error). So `0` = 1, `10x` = 2 to 3, `110xx` = 4 to 7, `1110xxx` = 8 to 15...

There are no flags. Repeat until the result is complete:

1. number N: N literals, from the stream of bytes;
2. unless the result is complete: number C, then C copies, each one made of a number (distance) and a number (length, 1 or more).
   Stop between two copies if the result is complete.

Example:

```
18 00 07 00 00 41 42 43 44 45 10 00 cb 1c 24 6b cb 40
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_ASAMESHIMAE_NYANKO_4BPP (131)

Decoded exactly like `SC_ASAMESHIMAE_NYANKO`: both numbers read both kinds of blocks, and only byte 4 decides. When compressing, 130 writes 0
there, and 131 converts the tiles and writes 1; 131 needs a multiple of 32 bytes.

When byte 4 is not 0, each group of 32 bytes of the decoded data is a tile of 8x8 pixels stored as nibbles: 8 rows from top to bottom, 4 bytes per
row from left to right, the left pixel of a pair in the high nibble. It is converted, after decompression, into an ordinary 4bpp tile:
for the pixel of value *v* in row *y* and column *x*, bit 7 - *x* of the bytes 2y, 2y + 1, 2y + 16 and 2y + 17 of the tile receives bit 0, 1, 2
and 3 of *v*. An incomplete group at the end is left as it is.

Example:

```
20 00 08 00 01 11 12 22 21 99 9a aa a9 16 03 87 01 60 38 70
-> ff 00 81 7e ff 00 81 7e ff 00 81 7e ff 00 81 7e 00 00 00 00 00 00 00 00 00 ff 00 ff 00 ff 00 ff
```

### SC_MAHOUJIN_GURU_GURU (183)

| Offset | Type | Meaning |
|---|---|---|
| 0 | 4 bytes | signature `4e 4d 50 30`; anything else is an error |
| 4 | `u16` | number of literal bytes; ignored when decoding |
| 6 | `u16` | offset of the literal bytes, counted from offset 10 (in the block: value + 10) |
| 8 | *size16* | size |
| 10 | | stream of bits |

| Bits | Meaning |
|---|---|
| `0` | literal, from the stream of bytes |
| `10` | one byte 0 |
| `110`, *k* ones, a zero, bits(*k*) = X | 2^k + X + 1 bytes 0 (2 or more); *k* of 16 or more is an error |
| `111` | copy(2, 1): the byte before the last one |

The library never writes runs of more than 255 bytes, but reads all of them.

Example:

```
4e 4d 50 30 11 00 04 00 18 00 00 03 68 00 41 42 43 44 45 42 43 44 45 42 43 44 45 10 41 42 43
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

## Fields whose width changes

In these two formats the width W of the length field depends on the previous copies. After each copy, look at the two most significant bits
of the length field V just read (bits W - 1 and W - 2):

- `11`: W becomes W + 1, but no more than the maximum;
- `00`: W becomes W - 1, but no less than the minimum;
- `01` or `10`: W does not change.

### SC_SYNDICATE (227)

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u8` | W at the start, 2 to 16 |
| 1 | `u8` | width D of the distance field, 1 to 16; it never changes |
| 2 | `u8` | ignored; the library writes the shortest length (below) for the starting W, minus 1 |
| 3 | `u8` | maximum of W, up to 16. It must be at least 2 and at least the starting W |
| 4 | | stream of bits |

Values out of the ranges of bytes 0, 1 and 3 (more than 16) are errors. The minimum of W is 2. Bits come from bytes read **LSB first**, and
*low(n)* is a number of *n* bits whose first bit read is the **least** significant.

| Bits | Meaning |
|---|---|
| `1`, low(8) | literal |
| `0`, low(D) = distance, low(W) = V | copy(distance, V + shortest) |
| `0`, low(D) = 0 | end; no length follows |

| W + D | 3 to 8 | 9 to 16 | 17 to 32 |
|---|---|---|---|
| shortest | 1 | 2 | 3 |

*shortest* uses the W with which V was read; W is updated afterwards.

Example:

```
03 05 00 03 83 0a 1d 4a b4 08 79 88 00 42 55 01
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```

### SC_CANNON_FODDER (140)

| Offset | Type | Meaning |
|---|---|---|
| 0 | `u32be` | size (more than 65536: error) |
| 4 | | stream of bits |

The length field has a width W of 4 at the start, minimum 4, maximum 14. The distance field has a width D of 1 at the start.

| Bits | Meaning |
|---|---|
| `0`, bits(8) | literal |
| `1`, bits(W) = V, bits(D) = E | copy(E + 1, V + 1); then update W |

After **every** command, literal or copy: if D is less than 14 and bit D of the new position is 1 (bit 0 = least significant), D becomes D + 1. This
is done once per command, so D can lag behind when a copy jumps over a range of positions. As long as none does, D = min(14, width(position)),
and 1 at position 0.

The library avoids copies that would make D lag behind, except for the last command.

Example:

```
00 00 00 18 20 90 88 64 42 2d d8 40 01 50 95 00
-> 41 42 43 44 45 42 43 44 45 42 43 44 45 10 00 00 00 00 00 00 00 41 42 43
```
