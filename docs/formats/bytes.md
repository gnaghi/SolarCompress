# Byte-aligned commands

The compressed data is a list of commands made of whole bytes. The value of the first byte selects the command and holds a part of its
length; there are no flag bits. (`SC_RAREWARE` follows the same principle with 4-bit units.)

| Format | Number | Header | Size limit when compressing | End |
|---|---|---|---|---|
| [SC_FE4](#sc_fe4-156) | 156 | none | 65536 | command `FF` |
| [SC_FFUSA](#sc_ffusa-159) | 159 | offset of the literals | 65536 | command `00` |
| [SC_HEBEREKES_POPOON](#sc_heberekes_popoon-167) | 167 | size, two tables | 65536 | size reached |
| [SC_KONAMI_2](#sc_konami_2-176) | 176 | compressed size | 32768 | compressed size reached |
| [SC_KONAMI_2_R](#sc_konami_2_r-177) | 177 | compressed size | 32768, multiple of 16 | compressed size reached |
| [SC_MADARA_2](#sc_madara_2-182) | 182 | compressed size | 65536 | compressed size reached |
| [SC_PAPUWA](#sc_papuwa-192) | 192 | size | 65535 | size reached |
| [SC_POPFUL_MAIL](#sc_popful_mail-194) | 194 | compressed size, not needed | 65536 | command `00` |
| [SC_RAREWARE](#sc_rareware-196) | 196 | frequent values | 65536 | command `00` |
| [SC_RAYEARTH](#sc_rayearth-197) | 197 | size | 65535 | size reached |
| [SC_SANSARA_NAGA_2](#sc_sansara_naga_2-203) | 203 | signature, two sizes | 65535 | size reached |
| [SC_SHIN_MEGAMI_TENSEI_2](#sc_shin_megami_tensei_2-209) | 209 | none | 65536 | command `7F FF` |
| [SC_SUPER_BOMBERMAN_5](#sc_super_bomberman_5-220) | 220 | none | 33024 | size given by Format2 |
| [SC_SUPER_DONKEY_KONG](#sc_super_donkey_kong-221) | 221 | frequent pairs | 65536 | command `00` |
| [SC_TACTICS_OGRE_1](#sc_tactics_ogre_1-228) | 228 | size | 65535 | size reached |

## Shared rules

These rules hold for every format of this document unless its section says otherwise.

- In the command tables, the first column gives the bits or the hexadecimal range of the first byte, then the bytes that follow. A field
  spread over several bytes is written with the same letter; its bits are joined in reading order, the first ones being the most
  significant. `L` is a length field, `d` a distance field.
- *n* literals means: the next *n* bytes of the block are appended unchanged.
- A distance of 0 is invalid. So is a copy that starts before the first byte of the result, except in the formats that say the result is
  preceded by zeros: there, such positions read as `00`.
- **Known size.** When the size is known in advance (from the header or Format2), decoding stops as soon as the result has that size, a
  check made before each command. If the last command produces more, the excess is dropped, but the bytes of the command are still all read,
  dropped literals included. A 16-bit size of 0 means 65536.
- **Unknown size.** In the other formats, a result longer than 65536 bytes is an error.
- In the examples, two spaces separate the header fields and the commands.

### SC_FE4 (156)

No header. The end is the command `FF`.

One group of commands refers to the *compressed* data: it makes the decoder read again some bytes of the block it has already read. The
reader therefore has two sources:

- the **main position**, which advances by one at each byte read from the block;
- a **replay**: an address in the block and a number of remaining bytes. While that number is not 0, every byte asked by a command
  (its first byte, its parameters, its literals) comes from the replay; the main position does not move. When the number reaches 0, reading
  goes on at the main position, even in the middle of a command.

| First byte | Following bytes | Meaning |
|---|---|---|
| `00`-`3F` `%00LLLLLL` | literals | L + 1 literals (1 to 64) |
| `40`-`4F` `%0100LLLL` | mode, nibbles | bytes with a constant half, see below |
| `50`-`5F` `%0101LLLL` | L + 1 bytes | each byte read is written twice |
| `60`-`6F` `%0110LLLL` | v, then L + 2 bytes | for each byte x read after v: write v, x |
| `70`-`7F` `%0111LLLL` | v, then L + 2 bytes | for each byte x read after v: write x, v |
| `80`-`BF` `%10LLLLdd` | `dddddddd` | copy(d, L + 2): 2 to 17 bytes, distance 1 to 1023 |
| `C0`-`DF` `%110LLLLL` | `Lddddddd dddddddd` | copy(d, L + 2): 6-bit L, 2 to 65 bytes, distance 1 to 32767 |
| `E0`-`EF` `%1110LLLL` | `LLLLLLLL`, v | run of L + 3 bytes v: 12-bit L, 3 to 4098 bytes |
| `F0`-`F7` `%11110LLL` | v | run of L + 3 bytes v (3 to 10) |
| `F8`-`FB` `%111110LL` | `LLLddddd dddddddd` | replay L + 3 bytes: 5-bit L, 3 to 34 bytes, 13-bit d |
| `FC`-`FD` `%1111110L` | `LLdddddd` | replay L + 3 bytes: 3-bit L, 3 to 10 bytes, 6-bit d |
| `FE` | | invalid |
| `FF` | | end |

**Constant half** (`40`-`4F`). The mode byte is `%zcx0ffff` or `%zcx1ffff`:

- bit 4 tells which half of the result varies: 1 = the high nibble, 0 = the low nibble. The other half is constant;
- z = 0: the constant half is f (c is ignored). The command writes L + 2 bytes;
- z = 1: the constant half is 0 if c = 0, 15 if c = 1. The command first writes one byte whose varying half is f, then L + 2 more
  (L + 3 in all);
- x is ignored.

The L + 2 varying halves are then read two per byte, high nibble first. When L is odd, the low nibble of the last byte is unused.

**Replay** (`F8`-`FD`). Its two or three bytes are read from the main position. Let *a* be the address of the command byte; the replay
starts at a - d and has L + 3 bytes. d must be at least L + 3 (the replay never reaches the command itself) and at most a. The bytes
replayed are those of the block, not those of the commands as they were executed, and they may begin or stop anywhere in a command.
A command `F8`-`FD` met while replayed bytes remain is invalid. If it is the very last byte of a replay, it is accepted; its parameters
come from the main position, and *a* is then the address of the last byte read at the main position before those parameters.

Example:

```
block:  03 41 42 43 44  F1 20  FC 47  45  FF
result: 41 42 43 44 20 20 20 20 41 42 43 45
```

`FC 47` is at the address 7, with L = 1 and d = 7: four bytes are replayed from the address 0. They are a command of four literals
(`03`) and its first three bytes; the fourth one, `45`, comes from the main position.

### SC_FFUSA (159)

Commands and literals are in two separate streams.

| Offset | Size | Content |
|---|---|---|
| 0 | u16 | s: offset of the literals, counted from offset 2 |
| 2 | s | commands, up to and including a byte `00` |
| 2 + s | | literals |

Each command is one byte `%LLLLnnnn`, followed by a byte d only when L is not 0:

1. append the next n bytes (0 to 15) of the literal stream;
2. if L is not 0, read the byte d in the command stream, then copy(d + 1, L + 2): 3 to 17 bytes, distance 1 to 256.

A command byte `00` is the end. The block ends after the last byte used of either stream; the library puts the literals right after the
final `00`.

Example:

```
block:  04 00  73 02  02  00  41 42 43 44 45
result: 41 42 43 41 42 43 41 42 43 41 42 43 44 45
```

### SC_HEBEREKES_POPOON (167)

| Offset | Size | Content |
|---|---|---|
| 0 | u32 | size, at most 65536 (0 = empty result here, not 65536) |
| 4 | 14 | distance table: distance - 1, for the codes 0 to 13 |
| 0x12 | 15 | length table: length, for the codes 0 to 14; 0 = 256 |
| 0x21 | | commands |

Each command starts with a byte `%kkkknnnn`:

| k | n | Following bytes | Meaning |
|---|---|---|---|
| 14 | 0-14 | literals | n + 1 literals |
| 14 | 15 | u8 c, literals | c literals, 0 = 256 |
| 0-13 | 0-14 | | copy(distance k, length n), both from the tables |
| 0-13 | 15 | u8 c | copy(distance k of the table, c), c = 0 meaning 256 |
| 15 | 0-14 | u8 e | copy(e + 1, length n of the table) |
| 15 | 15 | u8 e, u8 c | copy(e + 1, c), c = 0 meaning 256; the distance byte comes first |

Decoding stops when the size is reached.

Example:

```
block:  10 00 00 00  02 00 00 00 00 00 00 00 00 00 00 00 00 00  06 00 00 00 00 00 00 00 00 00 00 00 00 00 00
        E2 41 42 43  00  F0 00  E0 5A
result: 41 42 43 41 42 43 41 42 43 43 43 43 43 43 43 5A
```

### SC_KONAMI_2 (176)

| Offset | Size | Content |
|---|---|---|
| 0 | u16 | bits 0-14: compressed size, these two bytes included; bit 15: even and odd bytes are separated (see `SC_KONAMI_2_R`) |
| 2 | | commands |

Decoding stops when the position in the block reaches the compressed size, a check made before each command. The result is preceded by
zeros.

| First byte | Following bytes | Meaning |
|---|---|---|
| `00`-`7F` `%0LLLLLpp` | `pppppppp` | copy of L + 2 bytes (2 to 33) from the 10-bit window address p |
| `80`-`9F` `%100LLLLL` | literals | L literals (0 to 31; 0 does nothing) |
| `A0`-`BF` `%101LLLLL` | L + 2 bytes | for each byte x read: write 00, x (4 to 66 bytes in all) |
| `C0`-`DF` `%110LLLLL` | v | run of L + 2 bytes v (2 to 33) |
| `E0`-`FE` `%111LLLLL` | | L + 2 bytes 00 (2 to 32) |
| `FF` | u8 c | c + 2 bytes 00 (2 to 257) |

The copy uses the address in a 1024-byte ring buffer where the position 0 of the result is stored at 0x3DF:
distance = (position - p - 0x21) mod 0x400, and 0 stands for 0x400, where *position* is that of the first byte written by the command.

The value of the bit 15, and not the format number, tells whether the bytes are separated: the decoder is the same for both formats. The
library writes 0 there for `SC_KONAMI_2`.

Example:

```
block:  0E 00  83 41 42 43  13 DF  A0 11 22  C3 FF  E1
result: 41 42 43 41 42 43 41 42 43 00 11 00 22 FF FF FF FF FF 00 00 00
```

### SC_KONAMI_2_R (177)

Same as `SC_KONAMI_2`, with bit 15 of the header set. When all the commands are done, each complete group of 16 bytes of the result
is rearranged: from a0 ... a7 b0 ... b7 to a0 b0 a1 b1 ... a7 b7. (The first 8 bytes go to the even offsets of the group, the other 8 to
the odd ones.) An incomplete last group stays as it is. Copies refer to the result before this rearrangement.

Example:

```
block:  0D 80  88 00 01 02 03 04 05 06 07  C6 FF
result: 00 FF 01 FF 02 FF 03 FF 04 FF 05 FF 06 FF 07 FF
```

### SC_MADARA_2 (182)

| Offset | Size | Content |
|---|---|---|
| 0 | u16 | compressed size, these two bytes included |
| 2 | | commands |

Decoding stops when the position in the block reaches the compressed size, a check made before each command. The result is preceded by
zeros.

| First byte | Following bytes | Meaning |
|---|---|---|
| `00`-`3F` `%00LLLLdd` | `dddddddd` | copy(d, L + 2): 2 to 17 bytes; d = 0 means 1024 |
| `40`-`5F` `%010LLLLL` | literals | L + 1 literals (1 to 32) |
| `60`-`7F` `%011LLLLL` | | L + 1 bytes 00 (1 to 32) |
| `80`-`8F` `%1000LLLL` | L + 1 bytes | 2L + 2 bytes `x0`: the nibbles read are the high halves, the low halves are 0 |
| `90`-`9F` `%1001LLLL` | L + 1 bytes | 2L + 2 bytes `0x`: the nibbles read are the low halves, the high halves are 0 |
| `A0`-`AF` `%1010LLLL` | L + 1 bytes | 2L + 2 bytes `xF` |
| `B0`-`BF` `%1011LLLL` | L + 1 bytes | 2L + 2 bytes `Fx` |
| `C0`-`CF` `%1100LLLL` | L + 1 bytes | for each byte x read: write 00, x |
| `D0`-`DF` `%1101LLLL` | v | run of L + 2 bytes v (2 to 17) |
| `E0`-`EF` `%1110LLLL` | v, then L + 2 bytes | for each byte x read after v: write v, x |
| `F0`-`F7` `%11110LLL` | | L + 1 bytes FF (1 to 8) |
| `F8`-`FB` `%111110LL` | `LLLLLLLL`, v | run of L bytes v: 10-bit L, 0 to 1023, no bias |
| `FC`-`FF` `%111111LL` | `LLLLLLLL` | L bytes 00: 10-bit L, 0 to 1023, no bias |

In the commands `80` to `BF`, each byte read gives two bytes, its high nibble first.

Example:

```
block:  13 00  42 41 42 43  0C 03  91 12 34  C1 55 66  F3  E0 AA 01 02
result: 41 42 43 41 42 43 41 42 01 02 03 04 00 55 00 66 FF FF FF FF AA 01 AA 02
```

### SC_PAPUWA (192)

| Offset | Size | Content |
|---|---|---|
| 0 | u16 | size |
| 2 | | commands |

| First byte | Following bytes | Meaning |
|---|---|---|
| `00`-`3F` `%00ddddLL` | | copy(d + 1, L + 3): 3 to 6 bytes, distance 1 to 16 |
| `40`-`7F` `%01ddddLL` | `dddddddd` | copy(d + 1, L + 3): 3 to 6 bytes, distance 1 to 4096 |
| `80`-`BF` `%10LLLLdd` | `dddddddd` | copy(d + 1, L + 7): 7 to 22 bytes, distance 1 to 1024 |
| `C0`-`DF` `%110hllll` | `mmmmdddd dddddddd` | copy(d + 1, L + 7): 7 to 518 bytes, distance 1 to 4096; L = h × 256 + m × 16 + l |
| `E0`-`EF` `%1110LLLL` | literals | L + 1 literals (1 to 16) |
| `F0`-`F7` `%11110hhh` | `llllllll mmmmdddd dddddddd` | copy(d + 1, L + 0x207), see below |
| `F8`-`FF` `%11111xLL` | `LLLLLLLL`, literals | L + 0x11 literals (17 to 1040): 10-bit L; x is ignored |

The longest copy has 519 to 33286 bytes, a distance of 1 to 4096, and L = h × 4096 + m × 256 + l.
In the two longest copies the bits of the length are **not** in reading order: h is the most significant part, m the middle one, l
the least significant one.

Decoding stops when the size is reached.

Example:

```
block:  21 00  E2 41 42 43  0B  C1 10 00
result: 41 42 43 41 42 43 41 42 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43
```

### SC_POPFUL_MAIL (194)

| Offset | Size | Content |
|---|---|---|
| 0 | u16 | compressed size, these two bytes not included; the decoder does not use it |
| 2 | | commands |

| First byte | Following bytes | Meaning |
|---|---|---|
| `00` | | end |
| `01`-`1F` `%000LLLLL` | literals | L literals (1 to 31) |
| `20`-`3F` `%001LLLLL` | `LLLLLLLL`, literals | L literals: 13-bit L, 0 to 8191 |
| `40`-`4F` `%0100LLLL` | v | run of L + 4 bytes v (4 to 19) |
| `50`-`5F` `%0101LLLL` | `LLLLLLLL`, v | run of L + 4 bytes v: 12-bit L, 4 to 4099 |
| `60`-`7F` `%011LLLLL` | | copy(D, L): L bytes more (0 to 31) at the distance D of the last copy |
| `80`-`FF` `%1LLddddd` | `dddddddd` | copy(d, L + 4): 4 to 7 bytes, distance 1 to 8191; D becomes d |

A long copy is thus a copy of 4 to 7 bytes followed by any number of bytes `60`-`7F`. The decoder accepts such a byte even after
a command that is not a copy: D keeps its value. It is invalid before the first copy.

Example:

```
block:  0B 00  03 41 42 43  E0 03  65  42 2E  00
result: 41 42 43 41 42 43 41 42 43 41 42 43 41 42 43 2E 2E 2E 2E 2E 2E
```

### SC_RAREWARE (196)

The commands are made of 4-bit units; in each byte the high nibble comes first. A value of 8, 12 or 16 bits is two, three or four units,
the most significant first, and may straddle bytes.

| Offset | Size | Content |
|---|---|---|
| 0 | u8 | not used by the decoder; the library writes 0 |
| 1 | 2 | R0, R1: two frequent run values |
| 3 | 2 | B0, B1: two frequent bytes |
| 5 | 34 | W0 to W16: seventeen frequent pairs, in the order of their two bytes |
| 0x27 | | commands |

| Code | Following units | Meaning |
|---|---|---|
| 0 | n (1 unit), n bytes | n literals (1 to 15); **n = 0 is the end** |
| 1 | 1 byte | 1 literal |
| 2 | 2 bytes | 2 literals |
| 3 | n (1 unit), v (1 byte) | run of n + 3 bytes v (3 to 18) |
| 4 | n (1 unit) | run of n + 3 bytes R0 |
| 5 | n (1 unit) | run of n + 3 bytes R1 |
| 6 | | the pair W0 |
| 7 | | the byte B0 |
| 8 | | the byte B1 |
| 9 | d (1 unit) | copy(d + 2, 2): distance 2 to 17 |
| 10 | n (1 unit), d (2 units) | copy(d + n + 3, n + 3): never overlaps itself; distance 3 to 273 |
| 11 | n (1 unit), d (3 units) | copy(d + 0x103, n + 3): distance 259 to 4354 |
| 12 | n (1 unit), d (4 units) | copy(d, n + 3): distance 1 to 65535, no bias |
| 13 | | copy(1, 1) |
| 14 | | copy(2, 2) |
| 15 | k (1 unit) | the pair W(k + 1): W1 to W16 |

If the end falls in the middle of a byte, its low nibble is ignored and the block includes that byte.

Example:

```
block:  00  00 FF  20 2E  41 42  43 44 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
        00 00 00 00  6F 07 93 42 15 A0 00
result: 41 42 43 44 20 41 42 00 00 00 00 00 5A
```

### SC_RAYEARTH (197)

| Offset | Size | Content |
|---|---|---|
| 0 | u8 | not used by the decoder; the library writes 0 |
| 1 | u16 | size |
| 3 | | commands |

Each command starts with a byte `%ddLLLLLL`. If L is 63, the next byte is read at once and added to it: L = 63 to 318. Then:

| dd | Following bytes | Meaning |
|---|---|---|
| 0 | literals | L + 1 literals (1 to 319) |
| 1-3 | u8 e, sometimes u8 f | copy of L + 3 bytes (3 to 321) |

The distance of a copy is given by v = dd × 256 + e, from 0x100 to 0x3FF:

- v < 0x3FF: distance = v - 0x100 (0 to 766; 0 is invalid);
- v = 0x3FF: one more byte f is read, distance = f + 0x2FF (767 to 1022).

The order of a copy with all its extensions is: command, length extension, e, f. Decoding stops when the size is reached. The library
never writes a length above 255.

Example:

```
block:  00 0D 00  03 41 42 43 44  45 04  00 5A
result: 41 42 43 44 41 42 43 44 41 42 43 44 5A
```

### SC_SANSARA_NAGA_2 (203)

| Offset | Size | Content |
|---|---|---|
| 0 | 2 | signature `50 32` ("P2"); any other value is refused |
| 2 | u16 | size |
| 4 | u16 | compressed size, the 6 bytes of the header not included; the decoder does not use it |
| 6 | | commands |

| First byte | Following bytes | Meaning |
|---|---|---|
| `00` | `LLLLLLLL LLLLLLdd dddddddd` | copy(d + 1, L + 1): 14-bit L, 1 to 16384 bytes, distance 1 to 1024 |
| `01`-`3F` `%00LLLLLL` | literals | L literals (1 to 63) |
| `40`-`7F` `%01LLdddd` | | copy(d + 1, L + 2): 2 to 5 bytes, distance 1 to 16 |
| `80`-`FF` `%1LLLLLdd` | `dddddddd` | copy(d + 1, L + 1): 1 to 32 bytes, distance 1 to 1024 |

Decoding stops when the size is reached.

Example:

```
block:  50 32 12 00 07 00  03 41 42 43  72  A4 00
result: 41 42 43 41 42 43 41 42 42 42 42 42 42 42 42 42 42 42
```

### SC_SHIN_MEGAMI_TENSEI_2 (209)

No header.

| First byte | Following bytes | Meaning |
|---|---|---|
| `7F` | `FF` | end |
| `00`-`7F` `%0LLLLLpp` | `pppppppp` | copy(0x400 - p, L + 2): 2 to 33 bytes, distance 1 to 1024 |
| `80`-`9F` `%100LLLLL` | literals | L + 1 literals (1 to 32) |
| `A0`-`BF` `%101LLLLL` | L + 1 bytes | for each byte x read: write 00, x |
| `C0`-`DF` `%110LLLLL` | v | run of L + 2 bytes v (2 to 33) |
| `E0`-`FE` `%111LLLLL` | | L + 1 bytes 00 (1 to 31) |
| `FF` | u8 c | c + 0x20 bytes 00 (32 to 287) |

The end is the code that would mean copy(1, 33); this one copy therefore does not exist.
The library does not use the distance 1 for its copies, whatever their length.

Example:

```
block:  82 41 42 43  13 FD  A1 11 22  C2 2E  E4  7F FF
result: 41 42 43 41 42 43 41 42 43 00 11 00 22 2E 2E 2E 2E 00 00 00 00 00
```

### SC_SUPER_BOMBERMAN_5 (220)

No header and no end mark: the size comes from Format2, or from MaxDataSize if Format2 is 0. The result is preceded by zeros.

Each command starts with a byte `%tttLLLLL` and produces L + 1 bytes (1 to 32):

| t | Following bytes | Meaning |
|---|---|---|
| 0 | literals | L + 1 literals |
| 1 | | increasing run: each byte is the previous byte of the result plus 1, modulo 256 |
| 2 | | copy(1, L + 1) |
| 3 | | copy(2, L + 1) |
| 4 | | copy(4, L + 1) |
| 5 | | copy(16, L + 1) |
| 6 | | copy(32, L + 1) |
| 7 | | copy(64, L + 1) |

An increasing run at the very beginning gives 01, 02, 03...

Example (Format2 = 21):

```
block:  03 10 20 30 40  24  8B
result: 10 20 30 40 41 42 43 44 45 42 43 44 45 42 43 44 45 42 43 44 45
```

### SC_SUPER_DONKEY_KONG (221)

| Offset | Size | Content |
|---|---|---|
| 0 | 0x80 | table of 64 frequent pairs, in the order of their two bytes |
| 0x80 | | commands |

| First byte | Following bytes | Meaning |
|---|---|---|
| `00` | | end |
| `01`-`3F` `%00LLLLLL` | literals | L literals (1 to 63) |
| `40`-`7F` `%01LLLLLL` | v | run of L bytes v |
| `80`-`BF` `%10LLLLLL` | u16 p | copy of L bytes, starting at the absolute position p of the result |
| `C0`-`FF` `%11kkkkkk` | | the two bytes at offset 2k of the block |

For runs and copies, L = 0 means 256. The position p must be smaller than the number of bytes already written.

Example:

```
block:  41 42  43 44 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
        00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
        00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
        00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  C0  C1  02 45 46  86 00 00  44 2E  00
result: 41 42 43 44 45 46 41 42 43 44 45 46 2E 2E 2E 2E
```

### SC_TACTICS_OGRE_1 (228)

| Offset | Size | Content |
|---|---|---|
| 0 | u16 | size |
| 2 | | commands |

| First byte | Following bytes | Meaning |
|---|---|---|
| `00` | | the block goes on in the next bank, see below |
| `01`-`0F` | | invalid |
| `10`-`1F` `%0001llll` | `mmdddddd dddddddd` | copy(d + 1, L + 4): 4 to 67 bytes, distance 1 to 16384; L = m × 16 + l |
| `20`-`3F` `%001LLLLL` | | L + 2 bytes 00 (2 to 33) |
| `40`-`7F` `%01LLLLLL` | literals | L + 1 literals (1 to 64) |
| `80`-`FF` `%1LLLLddd` | `dddddddd` | copy(d + 1, L + 3): 3 to 18 bytes, distance 1 to 2048 |

In the command `10`-`1F`, m is the **most** significant part of the length although it is read last.

**Command `00`.** Reading goes on at the start of the next 32 KB bank, where the next command is. Banks are counted in the file: they start
at the offsets 0x8000 × k + h, where h is 0x200 if the file has a copier header (its size mod 0x8000 is then 0x200), 0 otherwise. The next bank
is the one after the bank that holds the byte `00`.
The library never writes this command.

Decoding stops when the size is reached.

Example:

```
block:  20 00  42 41 42 43  88 02  11 40 06  22
result: 41 42 43 41 42 43 41 41 42 43 41 42 43 41 41 42 43 41 42 43 41 41 42 43 41 42 43 41 00 00 00 00
```
