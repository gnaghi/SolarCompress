# RLE and other simple formats

Small formats without any common structure, mostly made of commands whose first byte gives the kind and the length. Two are LZSS formats
with flag bits (`SC_DOOM_TROOPERS`, `SC_METAL_MARINES`). Several separate the even and the odd bytes of the data before compressing them.

| Format | Number | Header | End |
|---|---|---|---|
| [SC_ARDY_LIGHTFOOT](#sc_ardy_lightfoot-240) | 240 | depends on Format2 | compressed or decompressed size |
| [SC_BUBSY_2](#sc_bubsy_2-241) | 241 | none | size given by Format2, or command `80` |
| [SC_BUGS_BUNNY](#sc_bugs_bunny-242) | 242 | none | second command `C0` |
| [SC_CLAYMATES](#sc_claymates-243) | 243 | none | command `80` |
| [SC_DOOM_TROOPERS](#sc_doom_troopers-244) | 244 | none | copy `00 00` |
| [SC_METAL_MARINES](#sc_metal_marines-246) | 246 | none | flag byte `00` |
| [SC_SEPARATION_ANXIETY](#sc_separation_anxiety-248) | 248 | mark | repetition with the count 0 |
| [SC_SKY_BLAZER](#sc_sky_blazer-249) | 249 | three frequent values | size given by Format2 |
| [SC_SMART_BALL](#sc_smart_ball-250) | 250 | mark | repetition with the count 0 |
| [SC_SPACE_MEGAFORCE](#sc_space_megaforce-251) | 251 | none | command `00` |

## Shared rules

- In the command tables, `L` is a length field and `d` a distance field; a field spread over several bytes is written with the same letter,
  its most significant bits first. *n* literals means: the next *n* bytes of the block are appended unchanged.
- A distance of 0 and a copy that starts before the first byte of the result are invalid.
- A result longer than 65536 bytes is an error, except where the size is given by Format2.
- **Separated bytes.** Some formats produce the bytes of even offset first, then those of odd offset. For a result of n bytes, the first
  part has (n + 1) / 2 bytes (rounded down) and the second one n / 2; any other share is invalid. The final result takes one byte from
  each part in turn, starting with the first part. Copies and runs are done before this rearrangement.
- In the examples, two spaces separate the header fields and the commands.

All these formats accept data of 1 to 65536 bytes when compressing.

### SC_ARDY_LIGHTFOOT (240)

The data are one or two streams of commands. Each command starts with a byte `%tLLLLLLL`; L = 0 means 256:

| t | Following bytes | Meaning |
|---|---|---|
| 0 | literals | L literals (1 to 127, or 256) |
| 1 | v | run of L bytes v (1 to 127, or 256) |

A stream has no end mark. Format2 gives the layout of the block:

| Format2 | Layout |
|---|---|
| 0 | u32 compressed size of the stream (these four bytes not included), then the stream |
| 1 | two such streams, each one with its own u32: the even bytes, then the odd ones |
| 2 or more | Format2 is the size; two streams without any header: the even bytes, then the odd ones |

With a compressed size, the stream ends when this number of bytes has been read. Without it, each stream ends when it has produced its part:
(size + 1) / 2 bytes, rounded down, for the first one, and size / 2 for the second one. In both cases a command that goes past the end is
invalid. With one stream, the result is the stream itself; with two, see *separated bytes*.

Example:

```
block:  06 00 00 00  03 41 42 43  85 2E
result: 41 42 43 2E 2E 2E 2E 2E
```

Example (Format2 = 9):

```
block:  85 00  04 11 22 33 44
result: 00 11 00 22 00 33 00 44 00
```

### SC_BUBSY_2 (241)

No header.

| First byte | Following bytes | Meaning |
|---|---|---|
| `00`-`3F` `%00LLLLLL` | v | run of L + 1 bytes v (1 to 64) |
| `40`-`7F` `%01LLLLLL` | literals | L + 1 literals (1 to 64) |
| `80`-`BF` `%10LLLLLL` | u8 d | copy(d, L + 1): distance 1 to 255 |
| `C0`-`FF` `%11LLLLLL` | u16 d | copy(d, L + 1): distance 1 to 65535 |

The end depends on Format2:

- Format2 = 0: the byte `80` in place of a command is the end; no distance follows it.
- Otherwise Format2 is the size. Decoding stops when it is reached; what the last command produces in excess is dropped, but all its bytes
  are read. The byte `80` is then a normal command, copy(d, 1), and there is no end mark.

Example:

```
block:  42 41 42 43  85 03  C2 09 00  03 2E  80
result: 41 42 43 41 42 43 41 42 43 41 42 43 2E 2E 2E 2E
```

### SC_BUGS_BUNNY (242)

No header. The bytes are separated (see *separated bytes*): the commands of the even bytes, `C0`, the commands of the odd bytes, `C0`.
Except for `C0`, the commands have the same meaning in both parts.

| First byte | Following bytes | Meaning |
|---|---|---|
| `00`-`1F` `%000LLLLL` | literals | L + 1 literals (1 to 32) |
| `20`-`3F` `%001LLLLL` | | L + 1 bytes 00 |
| `40`-`5F` `%010LLLLL` | v | run of L + 1 bytes v |
| `60`-`7F` `%011LLLLL` | a, b | L + 1 times the pair a, b (2 to 64 bytes) |
| `80`-`9F` `%100LLLLL` | v | L + 1 bytes v, v + 1, v + 2... modulo 256 |
| `A0`-`BF` `%101LLLLL` | v | L + 1 bytes v, v - 1, v - 2... modulo 256 |
| `C0` | | end of the part |
| `C1`-`FF` `%11vvvvvv` | | one byte of value v (01 to 3F) |

Example:

```
block:  82 10  C5  C0  60 AA BB  21  C0
result: 10 AA 11 BB 12 00 05 00
```

### SC_CLAYMATES (243)

No header.

| First byte | Following bytes | Meaning |
|---|---|---|
| `00`-`7F` `%0LLLLLLL` | literals | L + 1 literals (1 to 128) |
| `80` | | end |
| `81`-`FF` `%1LLLLddd` | `dddddddd` | copy(d, L + 1): 1 to 16 bytes, distance 1 to 2047 |

The end mark takes the place of the copies of 1 byte whose distance is less than 256; those do not exist.

Example:

```
block:  02 41 42 43  A8 03  80
result: 41 42 43 41 42 43 41 42 43
```

### SC_DOOM_TROOPERS (244)

LZSS without a header. Flag bits come from a reservoir of 8 bits, LSB first, refilled when a flag is needed and the reservoir is empty.

| Flag | Following data | Meaning |
|---|---|---|
| 1 | u8 | one literal |
| 0 | `00 00` | end |
| 0 | `dddddddd DDDDLLLL` | copy(D × 256 + d, L + 3): 3 to 18 bytes, distance 1 to 4095 |

A distance of 0 with L other than 0 is invalid.

Example:

```
block:  07  41  42  43  03 04  00 00
result: 41 42 43 41 42 43 41 42 43 41
```

### SC_METAL_MARINES (246)

No header. The data are groups of a flag byte followed by at most seven items. The highest bit at 1 of the flag byte is only a marker;
the bits below it are the flags, used from bit 0 up: `%1fffffff` gives seven items, `%01ffffff` six, `%00000001` none. A flag byte `00` is
the end.

| Flag | Following bytes | Meaning |
|---|---|---|
| 1 | u8 | one literal |
| 0 | u8 n, u8 e | copy(0x100 - e, n): distance 1 to 256; n = 0 means 256 |

The library does not write copies of 256 bytes.

Example:

```
block:  37  41  42  43  09 FD  5A  00
result: 41 42 43 41 42 43 41 42 43 41 42 43 5A
```

### SC_SEPARATION_ANXIETY (248)

| Offset | Size | Content |
|---|---|---|
| 0 | 2 | mark: two bytes |
| 2 | | data |

At each step, look at the next two bytes:

- they are not the mark, or fewer than two bytes remain in the file: append the next byte alone and move forward by one;
- they are the mark: skip it, then read a pair a, b and a count u8 n. If n is 0, it is the end. Otherwise append n times a, b
  (2 to 510 bytes).

The pair must therefore be present, and is ignored, in the end sequence. There is no way to write the mark as data: the compressor chooses
two different bytes that never follow each other in the data. Two equal bytes could be confused with a literal that precedes a mark.

Example:

```
block:  FE FF  41  42  FE FF 10 20 05  43  FE FF 00 00 00
result: 41 42 10 20 10 20 10 20 10 20 10 20 43
```

### SC_SKY_BLAZER (249)

The size is not in the block: it comes from Format2, or from MaxDataSize if Format2 is 0.

| Offset | Size | Content |
|---|---|---|
| 0 | 3 | three frequent values: V1, V2, V3 |
| 3 | (size + 3) / 4, rounded down | codes: 2 bits per byte of the result, MSB first |
| next | | other values |

For each byte of the result, read a code: 1, 2 or 3 gives V1, V2 or V3; 0 gives the next byte of the other values. The block ends after
the last of these bytes; the unused bits of the last code byte are ignored.

Example (Format2 = 11):

```
block:  00 FF 20  58 F4 A8  41 42
result: 00 00 FF 41 20 20 00 42 FF FF FF
```

### SC_SMART_BALL (250)

Same as `SC_SEPARATION_ANXIETY`, but after the mark the count comes first: u8 n, then the pair a, b. If n is 0, it is the end, and no pair
follows.

Example:

```
block:  FE FF  41  42  FE FF 05 10 20  43  FE FF 00
result: 41 42 10 20 10 20 10 20 10 20 10 20 43
```

### SC_SPACE_MEGAFORCE (251)

No header.

| First byte | Following bytes | Meaning |
|---|---|---|
| `00` | | end |
| `01`-`7F` `%0LLLLLLL` | literals | L literals (1 to 127) |
| `80`-`FF` `%1LLLLLLL` | u8 d | copy(d + 1, L + 3): 3 to 130 bytes, distance 1 to 256 |

When all the commands are done, each complete group of 16 bytes of the result is rearranged: from a0 ... a7 b0 ... b7 to
a0 b0 a1 b1 ... a7 b7. An incomplete last group stays as it is.

Example:

```
block:  08 00 01 02 03 04 05 06 07  85 07  03 61 62 63  00
result: 00 00 01 01 02 02 03 03 04 04 05 05 06 06 07 07 61 62 63
```
