# Base formats

The 25 formats `SC_LZ1` to `SC_LZ21` and `SC_RLE1` to `SC_RLE4`. They fall into four groups: byte commands with a type and a length (LZ1 to
LZ5, LZ7, LZ12, LZ19, LZ20, RLE), LZSS with flag bits (LZ8 to LZ11, LZ13, LZ14, LZ17, LZ21), sparse tiles (LZ6, LZ18) and two formats of
their own (LZ15, read backwards; LZ16, a picture coded line by line).

The numbers 50, 51 and 60 are accepted as other names of `SC_LZ17`, `SC_LZ18` and `SC_LZ13`.

## Common rules

**Result buffer.** The result is built in a buffer of 65536 bytes filled with zeros. A copy may name a position that has not been written
yet; it then reads 0. In particular, copy(0, *n*) appends *n* zeros.

**End of decoding.** Two words are used below:

- *stops*: decoding ends there, and what has been produced so far is the result;
- *refused*: the result is empty (size 0).

These cases stop decoding in every format, except where the format says that the block is then refused:

- a copy whose source starts before position 0 (except in a window, see below), or whose *n* source bytes do not all lie below position
  65536; nothing is copied;
- a result that would pass 65536 bytes. A literal command or a run of one byte that would pass this limit produces nothing at all; any other
  command writes the bytes that fit.

**Copies.** "copyabs(*p*, *n*)" appends *n* bytes, one at a time, read at positions *p*, *p*+1, *p*+2... of the result, counted from its
first byte. It may overlap what it writes. "copy(*d*, *n*)" is copyabs(size - *d*, *n*), where size is the size of the result before the
command.

**Window.** In LZ10, LZ11, LZ12 and LZ21 a copy names an index in a circular window of *W* bytes. The window is first filled with one value,
the first byte of the result goes to index *S*, the next one to *S*+1, and so on, modulo *W*. A copy reads the window at the index, the
index + 1... modulo *W*, while each byte it produces is also written to the window. To decode without keeping a window, use a copy at
distance `d = (S + size - index) mod W`, or *W* if this is 0; the bytes read before position 0 of the result have the filling value. The
rule above about position 65536 applies to the source size - *d* when it is not before position 0.

| Format | *W* | *S* | Filling | Index | Length |
|---|---|---|---|---|---|
| `SC_LZ10` | 0x100 | 0xEF | 0x20 | 8 bits | 2 to 17 |
| `SC_LZ11` | 0x800 | 0x7DE | 0 | 11 bits | 3 to 34 |
| `SC_LZ12` | 0x400 | 0x3DF | 0 | 10 bits | 2 to 33 |
| `SC_LZ21` | 0x400 | 0x3BE | 0 | 10 bits | 3 to 66 |

**Flag bits.** Unless stated otherwise, flags are taken from a reservoir of one byte, read only when a flag is needed and the reservoir is
empty. The reservoir is empty at the beginning.

**Total size.** In LZ10, LZ11, LZ14 and LZ21, decoding ends when the size reaches the total exactly, tested after each item. If a copy goes
past the total, the block is refused (with a total of 65536, the limit of the buffer applies instead: decoding stops). LZ7 and LZ9 accept
such a copy: the result is then longer than the total.

**Format2** is 0 except for LZ1, LZ2, LZ5, LZ12, LZ16, LZ21, RLE3 and RLE4. When compressing, `SC_SMALLEST` (0x80000000) may be added to it
in all 25 formats; it asks for the smallest block and does not change the format. It is ignored when decompressing.

### Commands of the LZ1 family

LZ1, LZ2, LZ3, LZ5, LZ19 and LZ20 share the same command byte:

| Bytes | Meaning |
|---|---|
| `%tttlllll`, *t* from 0 to 6 | type *t*, length *n* = *l* + 1 (1 to 32) |
| `%111tttll` `%LLLLLLLL` | type *t* (0 to 7), length *n* = (*l* << 8 \| *L*) + 1 (1 to 1024) |
| `FF` | end of the block |

`FF` is always the end mark. Type 7 therefore only exists in the long form, with *l* from 0 to 2 (`FC`, `FD`, `FE`), so *n* is at most 768.
There is no header. The parameters of the command follow it, and depend on the type:

| Type | LZ1 | LZ2, LZ20 | LZ3 | LZ5 | LZ19 |
|---|---|---|---|---|---|
| 0 | literals | literals | literals | literals | literals |
| 1 | run | run | run | run | run |
| 2 | pair | pair | pair | pair | pair, 2*n* bytes |
| 3 | ramp | ramp | *n* zeros | ramp | ramp |
| 4 | copyabs `u16` | copyabs `u16be` | copy, source as below | copyabs `u16` | copyabs `u16be` |
| 5 | copyabs `u16` | copyabs `u16be` | same, bits reversed | copyabs `u16`, inverted | copyabs `u16be`, bits reversed |
| 6 | copyabs `u16` | copyabs `u16be`; LZ20 short form: 16-bit length | same, backwards | copy(`u8`) | `u16be`, backwards |
| 7 | copyabs `u16` | copyabs `u16be` | same as 6 | copy(`u8`), inverted | same as 4 |

- literals: *n* bytes follow and are copied to the result.
- run: one byte follows, repeated *n* times.
- pair: two bytes *a* and *b* follow; the result is *a b a b*..., *n* bytes in all. If *n* is odd, the last one is *a*.
- ramp: one byte *a* follows; the result is *a*, *a*+1, *a*+2..., *n* bytes, modulo 256.
- bits reversed: a copy in which bit 7 of every byte read is exchanged with bit 0, bit 6 with bit 1, and so on.
- inverted: a copy in which every byte read is exclusive-ored with 0xFF.
- backwards: a copy that reads positions *p*, *p*-1, *p*-2... If *p* + 1 < *n*, decoding stops and nothing is copied.

A bits reversed or inverted copy transforms the bytes of the result as they are when it reads them, even those that it has just written.

### 3bpp mode of LZ1 and LZ2

If Format2 is not 0, the block holds tiles of 24 bytes (three bitplanes) and the result is made of 4bpp tiles of 32 bytes, whose fourth
plane is empty. The block is first decoded as usual. Then each group of 24 bytes *b0*...*b23* becomes:

- bytes *b0* to *b15*, unchanged;
- *b16* 0 *b17* 0 *b18* 0 ... *b23* 0.

The end position does not change. If more than 65536 bytes would result, only the first 2048 tiles are kept.

This mode is meant for sizes that are multiples of 24. For any other size *s*, a result of 16 bytes or less is left alone, and otherwise,
with *r* = *s* mod 24, the final size is *t* = floor(*s* / 24) * 32 + *r* + (*r* & 15), limited to 65536 as above. The positions from *t* -
1 down to 16 are filled in descending order: at a position *i* with *i* & 16 set, 0 goes to *i* and the next byte to *i* - 1; at any other
position the next byte goes to *i*. "Next byte" goes through the decoded data backwards, from its last byte. The first 16 bytes do not
change. When *r* is from 1 to 15 the bytes are thus misplaced.

When compressing with Format2 not 0, the fourth plane is lost.

Example (`SC_LZ1` or `SC_LZ2`, Format2 = 1): `77 01 FF` -> `01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10 11 00 12 00 13 00 14 00 15 00 16 00 17 00 18 00`

## Byte commands

### SC_LZ1 (0)

Commands of the LZ1 family; the addresses of the copies are `u16`. Types 4 to 7 are the same command, but `FF` stays the end mark.

Format2: 0, or any other value for the [3bpp mode](#3bpp-mode-of-lz1-and-lz2).

Example: `03 41 42 43 44 24 30 45 58 59 63 10 84 01 00 FF` -> `41 42 43 44 30 30 30 30 30 58 59 58 59 58 59 10 11 12 13 42 43 44 30 30`

### SC_LZ2 (1)

Same as LZ1, except that the addresses of the copies are `u16be`.

Format2: 0, or any other value for the [3bpp mode](#3bpp-mode-of-lz1-and-lz2).

Example: `03 41 42 43 44 24 30 45 58 59 63 10 84 00 01 FF` -> `41 42 43 44 30 30 30 30 30 58 59 58 59 58 59 10 11 12 13 42 43 44 30 30`

### SC_LZ3 (2)

Commands of the LZ1 family. Type 3 has no parameter and gives *n* zeros. The source *p* of types 4 to 7 takes one or two bytes:

| Bytes | Source |
|---|---|
| `%1ddddddd` | *p* = size - *d* - 1: distance from 1 to 128 |
| `%0ppppppp` `%PPPPPPPP` | *p* = *p* << 8 \| *P*: absolute position, 0 to 0x7FFF |

The size is the one before the command. In a backwards copy, *p* is the first position read.

Example: `03 01 02 03 04 62 82 00 01 A2 87 C2 00 03 FF` -> `01 02 03 04 00 00 00 02 03 04 C0 20 00 04 03 02`

### SC_LZ19 (18)

Commands of the LZ1 family. The source of the copies is always an absolute position, `u16be`, from 0 to 0xFFFF. The length of type 2 counts
pairs: the result has 2*n* bytes, up to 2048.

Example: `02 01 02 03 41 AA BB 63 10 82 00 01 A2 00 00 C2 00 02 FF` -> `01 02 03 AA BB AA BB 10 11 12 13 02 03 AA 80 40 C0 03 02 01`

### SC_LZ20 (19)

Same as LZ2, with a third form of command, which takes the place of type 6 in its short form (`C0` to `DF`):

| Bytes | Meaning |
|---|---|
| `%110ttt--` `u16be` *L* | type *t* (0 to 7), length *n* = *L* + 1 (1 to 65536); the two low bits are ignored |

The parameters of type *t* follow the length. Types 4 to 7 are all plain copies, `copyabs(u16be, n)`. `F8` to `FB` are still type 6 with a
10-bit length. There is no 3bpp mode: Format2 is ignored.

Example: `01 0A 0B C4 00 04 55 82 00 01 FF` -> `0A 0B 55 55 55 55 55 0B 55 55`

### SC_LZ5 (4)

Commands of the LZ1 family. Types 6 and 7 have a one-byte distance *d*, 0 to 255, without bias: copy(*d*, *n*). A distance of 0 reads bytes
that are not written yet: it gives *n* bytes 0 with type 6 and *n* bytes 0xFF with type 7.

Format2 only matters when compressing: 1 allows absolute copies as soon as they are one byte longer than a relative one, instead of two.

Example: `02 01 02 03 82 00 00 A2 01 00 C2 03 FC 02 06 FF` -> `01 02 03 01 02 03 FD FC FE FD FC FE 02 03 01`

### SC_LZ4 (3)

No header. A command byte *c* below 0xF0 is followed by *c* + 1 literals (1 to 240). The others have the parameters below, in this order.
*N*, *A*, *B* and *C* are bytes. Every variable byte *x* is read from the block at the moment it is written to the result.

| Command | Parameters | Result |
|---|---|---|
| `F0` | `%vvvvnnnn` | byte *v* (0 to 15), *n* + 3 times |
| `F1` | *N A* | byte *A*, *N* + 4 times |
| `F2` | *N* `%hhhhllll` | bytes *l h* (0 to 15 each), *N* + 2 times |
| `F3` | *N A B* | bytes *A B*, *N* + 2 times |
| `F4` | *N A B C* | bytes *A B C*, *N* + 2 times |
| `F5` | *N A*, then *N* + 4 bytes *x* | bytes *A x*, *N* + 4 times |
| `F6` | *N A B*, then *N* + 3 bytes *x* | bytes *A B x*, *N* + 3 times |
| `F7` | *N A B C*, then *N* + 2 bytes *x* | bytes *A B C x*, *N* + 2 times |
| `F8` | *N A* | *A*, *A*+1, *A*+2...: *N* + 4 bytes |
| `F9` | *N A* | *A*, *A*-1, *A*-2...: *N* + 4 bytes |
| `FA` | *N A B* | *A*, *A*+*B*, *A*+2*B*...: *N* + 5 bytes, modulo 256 |
| `FB` | *N A B C* | *N* + 3 words `u16`: *v*, *v*+*C*, *v*+2*C*..., modulo 65536, with *v* = *B* << 8 \| *A* and *C* signed (-128 to 127) |
| `FC` | *N* `%lllldddd` | copy((*d* << 8 \| *N*) + 1, *l* + 4): distance 1 to 4096, length 4 to 19 |
| `FD` | *N A* | copy(*N* + 1, *A* + 20): distance 1 to 256, length 20 to 275 |
| `FE` | `%ddddnnnn` | copy((*d* + 1) * 8, *n* + 3): distance 8 to 128, length 3 to 18 |
| `FF` | | end of the block |

The compressor never writes a copy at distance 1, although the format allows it.

Example: `02 0A 0B 0C F0 52 F2 00 21 F5 00 EE 01 02 03 04 FA 00 10 03 FE 01 FF` -> `0A 0B 0C 05 05 05 05 05 01 02 01 02 EE 01 EE 02 EE 03 EE 04 10 13 16 19 1C 03 EE 04 10`

### SC_LZ7 (6)

| Offset | Size | Header |
|---|---|---|
| 0 | `u8` | mode *m*, 0 to 5; refused above 5 |
| 1 | `u8` | 0; refused otherwise |
| 2 | `u16be` | total size |

| Command | Meaning |
|---|---|
| `%0nnnnnnn` | *n* + 1 literals (1 to 128) |
| `%1` + *m* + 2 bits *l* + 5 - *m* bits *d*, then a byte *D* | copy((*d* << 8 \| *D*) + 1, *l* + 3) |

| Mode | Bits of *l* | Length | Distance |
|---|---|---|---|
| 0 | 2 | 3 to 6 | 1 to 0x2000 |
| 1 | 3 | 3 to 10 | 1 to 0x1000 |
| 2 | 4 | 3 to 18 | 1 to 0x800 |
| 3 | 5 | 3 to 34 | 1 to 0x400 |
| 4 | 6 | 3 to 66 | 1 to 0x200 |
| 5 | 7 | 3 to 130 | 1 to 0x100 |

The end is tested after each command: decoding ends when the size is at least the total. At least one command is thus read, even if the
total is 0, and the last command is always executed in full. 65535 bytes at most can be compressed.

Example: `01 00 00 0A 02 01 02 03 C0 02` -> `01 02 03 01 02 03 01 02 03 01`

### SC_LZ12 (11)

Header: `u16`, size of the whole block, these two bytes included. Window: see [Common rules](#common-rules).

| Command | Meaning |
|---|---|
| `%0nnnnnii` `%IIIIIIII` | window copy: index *i* << 8 \| *I*, length *n* + 2 (2 to 33) |
| `%100nnnnn` | *n* literals (0 to 31, without bias) |
| `%101nnnnn` | *n* + 2 bytes *x* follow; the result is 0 *x* 0 *x*..., 2*n* + 4 bytes |
| `%110nnnnn` *x* | byte *x*, *n* + 2 times (2 to 33) |
| `%111nnnnn` | *n* + 2 zeros (2 to 33) |

The end is tested before each command: decoding ends when the position in the block is the size of the header. If a command goes past it,
the block is refused, unless decoding has already stopped for another reason. A size of 0, 1 or 2 therefore holds no command; 0 and 1 are
refused.

Format2 only matters when compressing: 1 has the same effect as `SC_SMALLEST`.

Example: `0D 00 82 41 42 0B DF A0 01 02 C1 55 E0` -> `41 42 41 42 41 42 00 01 00 02 55 55 55 00 00`

## Flag bits

### SC_LZ8 (7)

Header: `u16be`, size of the data that follows, without the header. The end of the data is at 2 + this size.

Flags of one byte, LSB first:

| Flag | Bytes | Meaning |
|---|---|---|
| 1 | *x* | literal |
| 0 | `%dddddddd` `%DDDDllll` | copy(*D* << 8 \| *d*, *l* + 3): distance 0 to 4095 without bias, length 3 to 18 |

The end is tested before each flag, before the first byte of the item and before its second byte. Decoding ends as soon as the end of the
data is reached there; the item, if any, is dropped. The unused flags of the last byte are ignored.

Example: `00 06 07 01 02 03 03 03` -> `01 02 03 01 02 03 01 02 03`

### SC_LZ9 (8)

Header: `u16`, total size. The first byte of flags follows it immediately. Flags are taken MSB first. Items:

| Item | Flag | Meaning |
|---|---|---|
| `%0xxxxxxx` | none | literal (0x00 to 0x7F) |
| `%1xxxxxxx` | 0 | literal (0x80 to 0xFF) |
| `%1ooooooo` `%OOOOllll`, *l* not 0 | 1 | *v* = *o* << 4 \| *O* (11 bits); copy(0x800 - *v*, *l* + 2): distance 1 to 0x800, length 3 to 17 |
| `%1ooooooo` `%OOOO0000` `%ppllllll` | 1 | *v* = *o* << 6 \| *O* << 2 \| *p* (13 bits); copy(0x2000 - *v*, *l* + 3): distance 1 to 0x2000, length 3 to 66 |

The first byte of the item is read before its flag is used.

The end is tested after each item: decoding ends when the size is at least the total; the last copy is executed in full. If decoding goes on
and the eighth flag of the byte has just been used, the next byte of flags is read *at once*, after the item that used the eighth flag, even
if literals below 0x80 come next. 65535 bytes at most can be compressed.

Example: `0A 00 40 41 42 80 FF D4 43` -> `41 42 80 41 42 80 41 42 80 43`

### SC_LZ10 (9)

Header: `u16`, total size; 0 means 65536. The rest is a stream of bits, bytes read MSB first. Window: see [Common rules](#common-rules).

| Bits | Meaning |
|---|---|
| `1` + bits(8) | literal |
| `0` + bits(8) *index* + bits(4) *n* | window copy, length *n* + 2 (2 to 17) |

The compressor fills the last byte with 1 bits. It never reads the initial contents of the window, but the format allows it.

Example: `08 00 A0 D0 9D E4 00 0F` -> `41 42 41 42 41 42 20 20`

### SC_LZ11 (10)

| Offset | Size | Header |
|---|---|---|
| 0 | `u16` | total size; 0 gives an empty result, and the block then ends after its header |
| 2 | `u16` | ignored (0 when compressing) |

Flags of one byte, LSB first. Window: see [Common rules](#common-rules).

| Flag | Bytes | Meaning |
|---|---|---|
| 1 | *x* | literal |
| 0 | `%iiiiiiii` `%IIInnnnn` | window copy: index *I* << 8 \| *i*, length *n* + 3 (3 to 34) |

65535 bytes at most can be compressed.

Example: `09 00 00 00 03 41 42 DE E1 00 00` -> `41 42 41 42 41 42 00 00 00`

### SC_LZ13 (12)

LZSS cut into chained blocks, so that a group of flags can have another size than 8.

| Part | Contents |
|---|---|
| `u16` *e* | the first block ends at offset *e* + 2 |
| first block | groups of items, from offset 2 |
| then, for each following block: `%mmcccccc` | *c* = number of flags of its first group; *c* = 0 is the end of the data, and nothing follows |
| `u16` *e* | the block ends at offset *e* (from the very beginning, without + 2) |
| | groups of items |

The two top bits *m* of the byte that follows the *first* block (at offset *e* + 2) give the shape of all copies of all blocks: 0, or not 0.
Those of the later blocks are ignored. This byte must thus be read before anything is decoded; it exists even if there is only one block,
since it is then the end mark.

| Flag | Bytes | Meaning |
|---|---|---|
| 0 | *x* | literal |
| 1 | `u16` *v*, *m* = 0 | copy(*v* & 0xFFF, (*v* >> 12) + 3): distance 0 to 4095, length 3 to 18 |
| 1 | `u16` *v*, *m* not 0 | copy(*v* & 0x7FF, (*v* >> 11) + 3): distance 0 to 2047, length 3 to 34 |

When a flag is needed and none is left (including at the very beginning):

1. The number of flags is set to 8.
2. If the position is at or after the end of the block, a new block begins. If the position is *past* the end, the data is refused.
   Otherwise the byte `%mmcccccc` is read; *c* = 0 ends decoding; otherwise the number of flags becomes *c*, and *e* is read. If the new end
   is before the position that follows *e*, the data is refused.
3. One byte of flags is read. If it is 0, eight literals follow *whatever the number of flags*, after which no flag is left: go back to
   step 1.
4. Otherwise its bits are used LSB first. If the number of flags is more than 8 (up to 63), those after the eighth are 0: they are literals.

The end of a block is only tested in step 2, so it always falls between two groups. There is always a last block with *c* = 0. The end
position is just after that byte.

Example: `0A 00 08 41 42 43 03 00 44 45 46 47 02 13 00 02 48 01 00 00` -> `41 42 43 41 42 43 44 45 46 47 48 48 48 48`

### SC_LZ14 (13)

Header: `u16`, total size. Flags of one byte, LSB first:

| Flag | Bytes | Meaning |
|---|---|---|
| 1 | *x* | literal |
| 0 | `u16` *v* | copy of *n* = (*v* & 15) + 3 bytes (3 to 18) at distance *d* = *v* >> 4 (0 to 4095, without bias) |

If *d* is greater than the size *s*, the copy starts before the result, in a window filled with zeros: *z* = ((*d* - *s* - 1) mod 256) + 1
zeros are written, but *n* at most; then, if *n* is greater than *z*, the *n* - *z* bytes that remain are copied from position 0 of the
result. The modulo only matters when *d* - *s* is more than 256, and *z* is then smaller than the true distance to position 0.

Since at least one item is read, a total of 0 is always refused. 65535 bytes at most can be compressed.

Example: `09 00 03 41 42 21 00 90 00` -> `41 42 41 42 41 42 00 00 00`

### SC_LZ17 (16)

No header. Flags come from words of 16 bits (`u16`), LSB first. The first word is read at the beginning, and the next one
*as soon as the sixteenth bit has been taken*, thus before the bytes of the item that this bit completes.

| Flags, in the order they are read | Bytes | Meaning |
|---|---|---|
| `1` | *x* | literal |
| `0` `0` + bits(2) *l* | *D* | copy(0x100 - *D*, *l* + 2): distance 1 to 0x100, length 2 to 5 |
| `0` `1` | `%oooooooo` `%OOOOOlll`, *l* not 0 | copy(0x2000 - *v*, *l* + 2): distance 1 to 0x2000, length 3 to 9 |
| `0` `1` | `%oooooooo` `%OOOOO000` *C*, *C* at least 2 | copy(0x2000 - *v*, *C* + 1): length 3 to 256 |
| `0` `1` | `%oooooooo` `%OOOOO000` `01` | no effect |
| `0` `1` | `%oooooooo` `%OOOOO000` `00` | end of the block |

*v* = *O* << 8 | *o* (13 bits). In the last two cases *v* is ignored; the compressor writes `00 F0 00` as the end.

Because of the early refill, a block whose end mark uses the sixteenth bit of a word has one more word of flags before the bytes of the end
mark.

Example: `93 02 41 42 FE FA F9 00 F0 00` -> `41 42 41 42 41 42 41 42 41`

### SC_LZ21 (20)

No header. Format2 is the total size, and is mandatory: with 0 the result is empty and nothing is read. When compressing, a Format2 other
than 0 replaces the size of the source, which is cut or completed with zeros.

Flags of one byte, LSB first. Window: see [Common rules](#common-rules).

| Flag | Bytes | Meaning |
|---|---|---|
| 1 | *x* | literal |
| 0 | `%iiiiiiii` `%IInnnnnn` | window copy: index *I* << 8 \| *i*, length *n* + 3 (3 to 66) |

Example (Format2 = 9): `03 41 42 BE C1 00 00` -> `41 42 41 42 41 42 00 00 00`

## Sparse tiles

### SC_LZ6 (5)

The result is made of blocks of 16 bytes.

| Part | Contents |
|---|---|
| `u8` *b* | number of blocks - 1 (1 to 256 blocks) |
| floor(*b* / 4) + 1 bytes | one code of 2 bits per block; the first block of each byte is in bits 7 and 6, the last one in bits 1 and 0 |
| | data of the blocks, one after the other |

| Code | Data | Meaning |
|---|---|---|
| 0 | none | 16 zeros |
| 1 | 16 bytes | literals |
| 2 | `u16` mask, then bytes | 16 bytes; bit 15 of the mask is for the first one. Bit set: read a byte; bit clear: 0 |
| 3 | same as 2 | as 2, then for *k* = 2 to 15 in ascending order: byte *k* ^= byte *k* - 2 |

There is no end mark: decoding ends after the last block. When compressing, the source is completed with zeros to a multiple of 16, and
whatever exceeds 4096 bytes is ignored without an error.

Example: `01 B0 01 80 AA BB 00 C0 01 02` -> `AA 00 00 00 00 00 00 00 00 00 00 00 00 00 00 BB 01 02 01 02 01 02 01 02 01 02 01 02 01 02 01 02`

### SC_LZ18 (17)

| Offset | Size | Header |
|---|---|---|
| 0 | `u8` | `%000xssss`: mode; tile size 16 << *s*, *s* from 0 to 2; *x* gives the meaning of tag 3 |
| 1 | `u16` | number of tiles |
| 3 | `u16` | offset of the table of tags |
| 5 | | data of the tiles |

If one of the three top bits of the mode is set, or if *s* is more than 2, the block is refused. The table of tags comes after the data. Its
offset is only known modulo 65536: its position in the file is in the same 64 KB bank (aligned on a multiple of 0x10000 in the file) as
offset 5 of the block. With tiles of 16 bytes it holds one bit per tile, LSB first, in ceil(count / 8) bytes; otherwise two bits per tile,
the first tile in bits 1 and 0, in ceil(count / 4) bytes.

| Tag, tiles of 16 bytes | Tag, other tiles | Meaning |
|---|---|---|
| | 0 | tile of zeros, no data |
| 1 | 1 | sparse tile |
| 0 | 2 | sparse tile, then XOR of the rows |
| | 3, *x* = 0 | the bytes of the tile, literally |
| | 3, *x* = 1 | sparse tile, then for *k* = 1 to the end in ascending order: byte *k* ^= byte *k* - 1 |

A sparse tile is a mask of (tile size / 8) bytes, then the bytes that are not 0. Byte *i* of the tile is described by bit *i* mod 8 (bit 0
is the least significant) of byte *i* / 8 of the mask: set, a byte is read; clear, it is 0.

XOR of the rows: for *k* = 0 to 13 in ascending order, byte *k* + 2 ^= byte *k*. The same is done on bytes 16 to 31 in a tile of 32 bytes,
and on bytes 48 to 63 in a tile of 64 bytes. Bytes 16 to 47 of a tile of 64 bytes do not change.

*x* has no effect with tiles of 16 bytes. Decoding ends after the last tile; the end position is after the table of tags. If the data goes
past the beginning of the table, the block is refused. The size to compress must be a multiple of 16, and not 0.

Example: `00 02 00 0D 00 01 80 AA BB 03 00 01 02 01` -> `AA 00 00 00 00 00 00 00 00 00 00 00 00 00 00 BB 01 02 01 02 01 02 01 02 01 02 01 02 01 02 01 02`

## Other formats

### SC_LZ15 (14)

The block is read from its end, by descending addresses, and the result is also produced from its last byte to its first one.

`AddressToStart` is the offset *after the last byte* of the block; 0 means the end of the file. `LastROMPosition` receives `AddressToStart`
plus the size of the block, although the block extends in the other direction: the block begins at 2 * `AddressToStart` - `LastROMPosition`
(or, if `AddressToStart` is 0, at the size of the file - `LastROMPosition`).

The last four bytes of the block are a header, two `u16be`:

| Offset from the end | Contents |
|---|---|
| -4 | 0; refused otherwise |
| -2 | total size; 0 means 65536 |

Before them come words of 32 bits, each stored most significant byte first, and taken by descending addresses: the first word is at -8, the
second one at -12, and so on. In each word, bits are taken LSB first.

The first word is special: its highest 1 bit is not data, it marks the end of the word. Only the bits below it are used (31 at most). All
other words have 32 bits. The last word (lowest address) may be stored without its unused high bytes, which would come first: they are never
used, whatever the bytes found at their place.

Decoding alternates two steps, starting with the literals:

**1. Literals.** A count (0 is allowed), then as many bytes, bits(8) each. Every byte is written just *before* the previous one.

| Bits | Count |
|---|---|
| bits(3) = 0 to 6 | the same |
| bits(3) = 7, `0`, bits(4) | value + 7 (7 to 22) |
| bits(3) = 7, `1`, bits(10) not 0 | the same (1 to 1023) |
| bits(3) = 7, `1`, bits(10) = 0, bits(18) | value & 0xFFFF; 0 means 65536 |

If the total size is reached, decoding ends here. This is the only place where the end is tested, so a block that ends with a copy has a
count of 0 after it.

**2. Copy.** A length *n*, then a distance *D*:

| Bits | *n* | Bits of the distance |
|---|---|---|
| `00` | 2 | 8 |
| `01` | 3 | `1`: 8; `0`: 14 |
| `10` | 4 | as below |
| `11` `00` | 5 | as below |
| `11` `01` | 6 | as below |
| `11` `10` bits(2) | value + 7 (7 to 10) | as below |
| `11` `11` bits(8) | the same; 0 means 1 | as below |

"As below": `0` for 16 bits, `10` for 12, `11` for 8. Then *D* is bits(8, 12, 14 or 16). *n* bytes are written, each one just before the
previous one; the byte written at a position is equal to the byte that is *D* positions *after* it. *D* = 0 gives zeros. A copy that would
read after the end of the result is an error.

After an error, or if the size is not exactly the total at the end, the block is refused.

**Size of the block.** The bytes of the last word that has been used only count if at least one of their bits was taken. If the first word
is the only one, its bytes count up to, and including, the first one that has a bit set among those not taken yet, going from the least
significant byte to the most significant one: this is normally the byte of the end bit.

Example: `10 13 03 DA 06 01 06 00 00 00 0A` -> `01 02 03 04 02 03 04 02 03 04`

### SC_LZ16 (15)

A 4bpp picture, 128 pixels wide (16 tiles). Format2 is its height in rows of tiles, and is mandatory when decompressing. The result has
Format2 * 512 bytes. When decompressing, Format2 is at most 42 (0 gives an empty result, more is refused). When compressing, it is at most
32, and 0 takes the height from the size of the source (one line per 64 bytes).

**Header.** Seven colours of 4 bits, *p0* to *p6*, in 3 bytes and a half:

| Offset | Contents |
|---|---|
| 0, 1, 2 | `%bbbbaaaa`: *a* = *p0*, *b* = *p1*; then *p2*, *p3*; then *p4*, *p5* |
| 3 | `%bbbbaaaa`: *a* = *p6*; *b* = the first four bits of the stream |

The rest is a stream of bits, LSB first; it begins with bit 4 of the byte at offset 3.

**Lines.** There are Format2 * 8 lines, from top to bottom. Each line of 128 pixels is first a copy of the line above it (colour 0 above the
first one), and is then modified from right to left. *x* is the current pixel, first 127. The line ends when *x* becomes negative.

A line starts with one bit, *follow*. Then commands come until its end. Each one starts with a number *n*, 1 to 255:

- *n* = 0 and *bit* = 1; then, while a bit `1` is read: read another bit, and if it is `1`, *n* += *bit*; *bit* is doubled;
- after the `0` that ends the number, *n* += *bit*. If *bit* becomes greater than 128, it is an error.

Then, if *follow* is 1, bits(2) gives the mode; if it is 0, the mode is always 1 and is not stored.

In what follows, "skip the run" means: with *v* the colour of pixel *x*, decrease *x* as long as it is not negative and its pixel has colour
*v*. The line is read as it is at that moment, with the changes already made.

| Mode | Action |
|---|---|
| 0 | keep *n* runs: skip the run, *n* times. Error if the line ends before the last one |
| 1 | new run: bits(3) *i*; the colour is colour *i* of the header, or bits(4) if *i* is 7. The *n* pixels *x*, *x*-1, ..., *x*-*n*+1 take this colour; *x* -= *n* |
| 2 | longer run: *v* = colour of pixel *x*; skip the run; *w* = colour of pixel *x*. The *n* pixels *x*, ..., *x*-*n*+1 take colour *v*; *x* -= *n*; if *x* is not negative, pixel *x* takes colour *w* |
| 3 | shorter run: skip the run; *w* = colour of pixel *x*, or 0 if *x* is negative (then -1); *x* += *n*; pixel *x* takes colour *w* |

Mode 3 only changes one pixel, even if *n* is more than 1. In modes 1 and 2 it is an error if there are fewer than *n* pixels left; in mode
2, also if the line has ended after the run is skipped; in mode 3, if *x* is more than 127. After an error the block is refused.

**Result.** The picture is stored as 4bpp tiles of 8 x 8 pixels, from left to right, then from top to bottom. A tile has 32 bytes: for each
of its 8 lines, plane 0 then plane 1 (16 bytes), then for each line plane 2 then plane 3. Plane *k* holds bit *k* of the colours; bit 7 is
the leftmost pixel. The end position is after the last byte from which a bit was taken.

Example (Format2 = 1): `21 00 00 A0 AA A0 AA 70 18 86 61 18 96 00` -> a picture whose 64 left columns have colour 2 and whose 64 right
columns have colour 1, except in the last line, where colour 1 starts 4 pixels earlier. In the 512 bytes, tiles 0 to 6 are 8 times `00 FF`
then 16 zeros; tile 7 is 7 times `00 FF`, then `0F F0`, then 16 zeros; tiles 8 to 15 are 8 times `FF 00` then 16 zeros.

## Runs

### SC_RLE1 (100)

No header.

| Command | Meaning |
|---|---|
| `%0nnnnnnn` | *n* + 1 literals (1 to 128) |
| `%1nnnnnnn` *x* | byte *x*, *n* + 1 times (1 to 128) |
| `FF FF` | end of the block, except if the result is still empty: it is then 128 times the byte 0xFF |

Example: `02 01 02 03 84 55 FF FF` -> `01 02 03 55 55 55 55 55`

### SC_RLE2 (101)

Same commands as RLE1, but `FF FF` is always 128 bytes 0xFF, and there is no end mark. `MaxDataSize` gives the size: decoding ends when the
size is at least `MaxDataSize`, tested after each command. The last command is executed in full, so the size returned may be greater than
`MaxDataSize`; only `MaxDataSize` bytes are given to the caller. One command is always read.

Example (`MaxDataSize` = 8): `02 01 02 03 84 55` -> `01 02 03 55 55 55 55 55`

### SC_RLE3 (102)

No header. The total size is Format2, or `MaxDataSize` if Format2 is 0. The result is made of groups of 8 bytes:

| Bytes | Meaning |
|---|---|
| `u8` mask, `u8` *c*, then one byte for each bit set in the mask | 8 bytes; bit 7 of the mask is for the first one. Bit set: read a byte; bit clear: *c* |

The end is tested before each group: decoding ends when the size is at least the total. The size returned is thus rounded up to a multiple
of 8, but the bytes after the total are not given to the caller. When compressing, a Format2 other than 0 replaces the size of the source,
which is cut or completed with zeros; the last group is completed with zeros too.

Example (Format2 = 8): `24 00 41 42` -> `00 00 41 00 00 42 00 00`

### SC_RLE4 (103)

No header. The total size is Format2, or `MaxDataSize` if Format2 is 0, and 65536 at most.

Each byte *x* read is written to the result, except when it is equal to the byte read just before it and this one was written as a plain
byte. In that case *x* is not written; a count `u8` *n* follows, and *x* is written *n* more times (0 means 65536). So `x x n` gives *n* + 1
bytes. The byte after the count is always a plain byte, even if it is equal to *x*.

Decoding ends when the size is at least the total, tested before each byte *x*; the result is then cut to the total.

Example (Format2 = 7): `01 02 02 03 02 05` -> `01 02 02 02 02 02 05`
