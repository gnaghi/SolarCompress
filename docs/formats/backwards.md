# Formats read backwards

These blocks were compressed starting from the last byte of the data, so that a block can be decompressed over itself. The decompressor
produces the result from its last byte to its first one. In five of them the compressed bytes are also read from the end towards the
beginning; the byte-oriented methods of `SC_DOOM_1` and `SC_DOOM_2` are read forwards and only *write* backwards.

## Shared rules

### Addresses

**`AddressToStart` always designates the first byte of the block, that is, the first byte of its header**, never its end. The header tells
where the compressed data end, and what follows them (size, checksum...). (`SC_LZ15`, in [solar.md](solar.md), is the only format of the
library that is given the address of its end.)

**`LastROMPosition` receives the address of the first byte after the whole block**, trailing fields included: `AddressToStart` + the "end"
given for each format. It is not the place where the decompressor read its last byte, which is near the start of the block. If the block is
invalid, the function returns 0 and `LastROMPosition` receives `AddressToStart`.

The whole block must lie in the file, and within 0x20000 bytes of its start.

| Format | Compressed data | Read | After the data | End |
|---|---|---|---|---|
| `SC_SUPER_4WD_THE_BAJA` | 2 to L + 1 | downwards, `u16` | size | L + 4 |
| `SC_SOCCER_KID` | 4 to E - 5 | downwards, bytes | checksum, size | E + 4 |
| `SC_DOOM_1`, method 4 | 6 to L + 3 | downwards, `u16` | nothing | L + 4 |
| `SC_DOOM_1`, methods 8 and 12 | from 5 | upwards, bytes | nothing | after the 0 command |
| `SC_DOOM_2` | from 3 | upwards, bytes | nothing | after the 0 command |
| `SC_SUPER_LOOPZ` | 14 to N + 11 | downwards, bytes | number of valid bits | N + 14 |
| `SC_NBA_JAM` | 2 to E - 2 | downwards, bytes | number of valid bits, size | E + 2 |

### Writing backwards

In this document, "the result" is built in the order in which it is produced: its first byte is the *last* byte of the decompressed block.
literal and copy(*d*, *n*) work on it as usual, and **the finished result is reversed**. The equivalent without a final reversal: *p*
starts at size - 1; a literal does `out[p] = byte; p = p - 1`; a copy does *n* times `out[p] = out[p + d]; p = p - 1`.

Unless stated otherwise:

- commands are read until the result holds *size* bytes; nothing marks the end. If the last command produces more, the excess is dropped;
- *d* = 0, or a copy that starts before the first byte produced, is an error; so is running out of compressed data;
- *size* = 0 is a valid header that gives an empty result (the function returns 0). The compressor accepts 1 to 65535 bytes.

### Reading downwards

The compressed data occupy the offsets *lo* to *hi* - 1. The first unit read is the one that ends at *hi*, then the one just below, and so
on down to *lo*. A unit of 16 bits remains a normal `u16` (its low byte is at the lower address): only the order of the units is reversed. A
unit is fetched when a bit is needed and none remains. Inside a unit, bits are taken LSB first or MSB first as the format says.

`bits(n)` is defined in the conventions (first bit = most significant). `low(n)` reads *n* bits the other way round: the first bit read is
the **least** significant.

## The marked bit stream (4WD, Soccer Kid, Doom method 4)

These three formats share their commands. All data, literals included, go through one bit stream, read downwards, LSB first.

| | `SC_SUPER_4WD_THE_BAJA` | `SC_SOCCER_KID` | `SC_DOOM_1` method 4 |
|---|---|---|---|
| units after the first | `u16` | bytes | `u16` |
| first unit | `u16` | the last 4 bytes, as a `u32be` | `u16` |
| `lenbase` | 5 | 1 | 5 |
| distance of command `110` | `byte()` | `bits(12)` | `bits(12)` |
| `byte()` | see below | `bits(8)` | `bits(8)` |

**First unit.** The number of useful bits is not stored: the highest bit equal to 1 in the first unit is a mark. The bits below it are the
beginning of the stream, taken from bit 0 upwards; the mark and the zeros above it are discarded. A first unit equal to 0 is an error. If the
mark is bit 0, the unit gives no bit and the next one is fetched.

| Bits read, in order | Meaning |
|---|---|
| `00` `nnn` | *n* = `bits(3)` + 1 literals (1 to 8), each a `byte()` |
| `01` | copy(`byte()`, 2) |
| `100` | copy(`bits(9)`, 3) |
| `101` | copy(`bits(10)`, 4) |
| `110` | *n* = `byte()` + `lenbase`, then the distance *d* (see the table above): copy(*d*, *n*) |
| `111` | *n* = `byte()` + 9 literals (9 to 264), each a `byte()` |

The distances are stored without bias: the value is the distance, and 0 is an error.

**`byte()` in `SC_SUPER_4WD_THE_BAJA`.** Let *r* be the number of unread bits left in the current unit. If *r* = 0 or *r* >= 8, the byte is
contained in one unit and is `low(8)`; otherwise (*r* = 1 to 7) it straddles two units and is `bits(8)`. The rule applies to every `byte()`:
literals, counts, and the distances of `01` and `110`. It never applies to `bits(3)`, `bits(9)` and `bits(10)`.

### SC_SUPER_4WD_THE_BAJA (219)

| Offset | Type | Content |
|---|---|---|
| 0 | `u16` | L = number of bytes of the stream (even) |
| 2 | L bytes | bit stream, read from the `u16` at offset L down to the one at offset 2 |
| L + 2 | `u16` | size |

End: L + 4. Command `110` copies 5 to 260 bytes, at a distance of at most 255.

Example:

```
0c 00 02 00 09 00 82 a0 50 00 f0 90 98 c8 0f 00
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

L = 12 and size = 15. The first unit is the `u16` at offset 12: 0xc898, whose mark is bit 15. The stream is then:

| Bits | Meaning |
|---|---|
| `00` `011` | 4 literals |
| `00100010` | *r* = 10: `low(8)` = 44 |
| `01000011` | *r* = 2: `bits(8)` = 43 |
| `11000010` | *r* = 10: `low(8)` = 43 |
| `01000010` | *r* = 2: `bits(8)` = 42 |
| `100` `000000001` | copy(1, 3) |
| `00` `000` `10000010` | 1 literal, 41 |
| `110` `01000000` `00000001` | `low(8)` = 2, so 7 bytes; `bits(8)` = 1: copy(1, 7) |

### SC_SOCCER_KID (214)

| Offset | Type | Content |
|---|---|---|
| 0 | `u32be` | E = offset of the size; at least 8 |
| 4 | E - 8 bytes | bit stream, read from offset E - 5 down to offset 4 |
| E - 4 | `u32be` | checksum, not verified by the library |
| E | `u32be` | size; the library refuses more than 65536 |

End: E + 4. Command `110` copies 1 to 256 bytes, at a distance of at most 4095.

The checksum is the XOR of the stream cut into `u32be` starting from its end (offsets E - 8, E - 12, ...); if the last group is incomplete,
its missing high bytes count as 0. The first of these numbers is the first unit of the stream, mark included.

Example:

```
00 00 00 13 20 01 81 c1 02 00 50 d8 58 44 58 19 7a 45 89 00 00 00 0f
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

E = 0x13, so the first unit is the `u32be` at offset 11, 0xd8584458, whose mark is bit 31. Bits: `00 011` 4 literals `01000100` 44,
`01000011` 43, `01000011` 43, `01000010` 42; `100 000000001` copy(1, 3); `00 000` 1 literal `01000001` 41;
`110 00000110 000000000001` copy(1, 7).

## Doom

The size is limited to 65535 bytes. The method number is 4, 8 or 12 in `SC_DOOM_1`; `SC_DOOM_2` has the last two methods, recognised by the
kind byte.

**Kinds 1 and 2: byte commands.** The commands are read *upwards*, from the byte that follows the kind. They produce *size* bytes, then a
command 0 must follow; a 0 before that, or another value in its place, is an error.

| Command | Kind 1 (whole) | Kind 2 (planes) |
|---|---|---|
| `%00000000` | end | end |
| `%000nnnnn` *v* | *n* + 2 times the byte *v* (3 to 33) | the same |
| `%001nnnnn` | copy(*n* + 1, 1): one byte, distance 1 to 32; no other byte | |
| `%001nnnnn` *v* | | *n* + 3 bytes (3 to 34): *v*, *v* - 1, *v* - 2, ... modulo 256 |
| `%01nnnnnn` | *n* + 1 literals (1 to 64), **stored in their final order** | the same |
| `%1nnnnddd` `dddddddd` | copy(*d* + 1, *n* + 3): 3 to 18 bytes, distance 1 to 2048, *d* = 11 bits | the same |

Final order: since the result is built backwards, the group of literals is appended starting from its last byte. The next command follows
the group. The sequence *v*, *v* - 1... is in the order of production: in the decompressed data it increases.

**Kind 2: planes.** The bytes produced are not the reversed block, but all the bytes at odd positions of the block, from the last one to the
first one (size / 2 of them, rounded down), then all the bytes at even positions, from the last one to the first one. In other words, after
the usual reversal, the result holds the even bytes (size / 2 of them, rounded up) followed by the odd bytes, which must be interleaved. The
two parts form one sequence for the commands: copies made in the second part can take bytes from the first, and nothing prevents a command
from going across the limit (the library's compressor never writes such a command).

### SC_DOOM_1 (149)

| Offset | Type | Content |
|---|---|---|
| 0 | `u16` | method: 4, 8 or 12; anything else is an error |
| 2 | `u16` | size |

Method 4 continues with:

| Offset | Type | Content |
|---|---|---|
| 4 | `u16` | L = number of bytes of the stream + 2 (this field is counted) |
| 6 | L - 2 bytes | marked bit stream, read from the `u16` at offset L + 2 down to the one at offset 6 |

End: L + 4. Command `110` copies 5 to 260 bytes, at a distance of at most 4095.

Methods 8 and 12 continue with:

| Offset | Type | Content |
|---|---|---|
| 4 | `u8` | kind: 1 for method 8, 2 for method 12; anything else is an error |
| 5 | | byte commands, up to the command 0 |

End: the byte after the command 0. The compressor tries the three methods and keeps the shortest block.

Example (method 4):

```
04 00 17 00 10 00 03 18 04 03 01 07 a0 70 a0 88 92 90 4c d0
-> 41 42 52 41 43 41 44 41 42 52 41 20 41 42 52 41 43 41 44 41 42 52 41
```

L = 16, so the first unit is at offset 18: 0xd04c, whose mark is bit 15. Bits: `00 110` 7 literals 41 52 42 41 44 41 43;
`101 0000000111` copy(7, 4); `00 000` 1 literal 20; `110 00000110 000000001100` copy(12, 11).

Example (method 8):

```
08 00 10 00 01 02 30 41 10 20 b8 01 00
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

`02 30`: four times 30. `41 10 20`: two literals, 20 then 10 in the order of production. `b8 01`: copy(2, 10). `00`: end.

Example (method 12):

```
0c 00 10 00 02 06 80 25 17 00
-> 10 80 11 80 12 80 13 80 14 80 15 80 16 80 17 80
```

`06 80`: the 8 odd bytes, all equal to 80. `25 17`: the 8 even bytes, 17 down to 10.

### SC_DOOM_2 (150)

| Offset | Type | Content |
|---|---|---|
| 0 | `u16` | size |
| 2 | `u8` | kind: 1 (whole) or 2 (planes) |
| 3 | | byte commands, up to the command 0 |

End: the byte after the command 0. These are methods 8 and 12 of `SC_DOOM_1` without the method number.

Examples:

```
0f 00 01 41 43 44 20 02 42 06 41 00
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

`41 43 44`: two literals. `20`: copy(1, 1), one more 43. Then four times 42, eight times 41.

```
10 00 02 06 80 25 17 00
-> 10 80 11 80 12 80 13 80 14 80 15 80 16 80 17 80
```

## Others

### SC_SUPER_LOOPZ (224)

| Offset | Type | Content |
|---|---|---|
| 0 | 4 bytes | signature `43 72 4d 21` ("CrM!") |
| 4 | 2 bytes | ignored; the compressor writes 0 |
| 6 | `u32be` | size; the library refuses more than 65536 |
| 10 | `u32be` | N = number of bytes that follow offset 13: stream + 2; at least 2 |
| 14 | N - 2 bytes | bit stream, read from offset N + 11 down to offset 14 |
| N + 12 | `u16be` | V = number of valid bits in the first two bytes read, 0 to 16 |

End: N + 14. The bits are read downwards, by bytes, LSB first. The first 16 - V bits of the stream are discarded before the first command
(the compressor always writes V = 15, and one unused bit).

All values below are `low(n)`, first bit read = least significant.

| Bits read, in order | Meaning |
|---|---|
| `1` | literal `low(8)` |
| `0` `0` | copy of `low(1)` + 2 bytes (2 or 3) |
| `0` `10` | copy of `low(2)` + 4 bytes (4 to 7) |
| `0` `110` | *x* = `low(4)`; if *x* < 15, copy of *x* + 8 bytes (8 to 22) |
| `0` `110` `1111` `1` | `low(5)` + 15 literals (15 to 46), each `low(8)` |
| `0` `110` `1111` `0` | `low(14)` + 15 literals (15 to 16398), each `low(8)` |
| `0` `111` | copy of `low(8)` + 23 bytes (23 to 278) |

A copy is followed by its distance:

| Bits read, in order | Distance |
|---|---|
| `10` | `low(5)`: 1 to 31; 0 is an error |
| `0` | `low(9)` + 0x20: 32 to 543 |
| `11` | `low(14)` + 0x220: 544 to 16927 |

Example:

```
43 72 4d 21 00 00 00 00 00 0f 00 00 00 0b 00 ba 41 85 88 54 3a 1d 12 00 0f
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

N = 11: the first byte read is 0x12, at offset 22; its bit 0 is discarded. Bits: `1 00100010` 44; `1 11000010` 43; `1 11000010` 43;
`1 01000010` 42; `0 0 1` 3 bytes, `10 10000` distance 1; `1 10000010` 41; `0 10 11` 7 bytes, `10 10000` distance 1.

### SC_NBA_JAM (187)

| Offset | Type | Content |
|---|---|---|
| 0 | `u16` | E = offset of the size; at least 3 |
| 2 | E - 3 bytes | bit stream and literals, read from offset E - 2 down to offset 2 |
| E - 1 | `u8` | V = number of valid bits in the first byte read, 0 to 8 |
| E | `u16` | size |

End: E + 2. The bits are read downwards, by bytes, MSB first. Of the first byte (offset E - 2) only the V **high** bits are used, from bit 7
downwards; the others are discarded. The compressor always writes V = 8.

Literals are not in the bit stream: each one is the whole byte at the current position, that is, just below the last byte taken by either
the bits or the literals. The unread bits of the current byte remain available for what follows.

Groups of literals and copies alternate, starting with literals:

1. read the number of literals, then the literals; if the result is complete, stop;
2. read the length *n* of the copy, then its gap *g*: copy(*g* + *n* - 1, *n*); if the result is complete, stop; go back to 1.

*g* is the space between the end of the source and the destination, plus 1: with *g* >= 1 a copy never overlaps what it writes, and *g* = 1
designates the *n* bytes that have just been produced.

| Bits read, in order | Number of literals |
|---|---|
| `0` | 0 |
| `100`, `101`, `110` | 1, 2, 3 |
| `1110` *x* = `bits(4)` | *x* + 4: 4 to 19 |
| `11110` *x* = `bits(8)` | *x* + 4: 20 to 259; *x* < 0x10 is an error |
| `11111` *x* = `bits(16)` | *x* + 4: 260 to 65535; *x* < 0x100 or > 0xfffb is an error |

| Bits read, in order | Length *n* |
|---|---|
| `1` | 2 |
| `00` | 3 |
| `010` *x* = `bits(4)` | *x* + 4: 4 to 19 |
| `011` *x* = `bits(8)` | *x* + 4: 20 to 259; *x* < 0x10 is an error |

| Bits read, in order | Gap *g* |
|---|---|
| if *n* = 2: `bits(8)`, without prefix | 0 to 255 |
| else `0` `bits(8)` | 1 to 255; 0 is an error |
| else `1` `bits(16)` | 256 to 65535; less than 256 is an error |

With *n* = 2, *g* = 0 is accepted by the decompressor and gives copy(1, 2); the compressor does not use it.

Example:

```
10 00 04 00 09 41 41 d8 80 42 42 43 43 44 e1 08 0f 00
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

E = 0x10, V = 8, first byte read e1 at offset 14.

| Bits, and bytes between angle brackets | Meaning |
|---|---|
| `1110` `0001` | 5 literals |
| `<44> <43> <43> <42> <42>` | offsets 13 down to 9 |
| `1` `00000001` | *n* = 2, *g* = 1: copy(2, 2) (bits: offset 8, then the first bit of offset 7) |
| `101` | 2 literals (next bits of offset 7) |
| `<41> <41>` | offsets 6 and 5 |
| `1` `00000001` | copy(2, 2) (the rest of offset 7, then offset 4) |
| `0` | no literal |
| `010` `0000` | *n* = 4 |
| `0` `00000001` | *g* = 1: copy(4, 4) |
