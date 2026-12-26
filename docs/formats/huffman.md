# Huffman and Shannon-Fano codes

Here the length of each code is chosen for the block (or for each slice of the block) and the description of the codes is stored with the
data. Most of these formats have one alphabet for the literals and the lengths of the copies. They differ by the way they describe the
codes: a tree given branch by branch, a list of nodes, groups, or a list of code lengths.

| Format | No. | Description of the codes | Bits | Distances | Maximum |
|---|---:|---|---|---|---:|
| `SC_BOUNTY_SWORD` | 138 | tree, branch by branch | bytes, MSB first | no copies | 65535 |
| `SC_GOKINJO_BOUKENTAI` | 164 | the same, or no codes at all | bytes, MSB first | no copies | 65535 |
| `SC_ROYAL_CONQUEST` | 201 | tree, branch by branch; symbols apart | bytes, MSB first then LSB first | fixed prefixes | 65535 |
| `SC_SD_GUNDAM_X` | 206 | list of nodes | bytes, MSB first | fixed prefixes | 65535 |
| `SC_SD_GUNDAM_GX` | 205 | groups (Shannon-Fano) | `u16`, MSB first | fixed prefixes | 65535 |
| `SC_SLAYERS` | 211 | groups (Shannon-Fano) | `u16`, MSB first | fixed prefixes | 65535 |
| `SC_DORAEMON` | 151 | code lengths | bytes, MSB first | Huffman | 65536 |
| `SC_OLIVIAS_MYSTERY` | 189 | code lengths | bytes, MSB first | Huffman | 65536 |
| `SC_SHIMA_KOUSAKU` | 208 | code lengths | bytes, MSB first | Huffman | 65536 |
| `SC_TIME_COP` | 234 | code lengths | bytes, MSB first | Huffman | 65536 |
| `SC_YATTERMAN` | 239 | code lengths | `u16`, MSB first | Huffman | 65536 |
| `SC_ROB_NORTHEN_1` | 199 | code lengths | `u16`, LSB first | Huffman | 65536 |

Maximum: largest number of bytes that the compressor accepts (1 at least).

## Shared rules

**Bits.** A unit (byte or `u16`) is fetched when a bit is needed and none remains, never in advance. Unless stated otherwise the end of the
block is the end of the last unit fetched; its unused bits are ignored. `low(n)` reads *n* bits with the first one as the **least**
significant bit, unlike `bits(n)`.

**Codes.** A code is always read bit by bit, starting from its first bit: the top of the tree, or the most significant bit of a canonical
code. That is independent from the order of the bits in the bytes.

**Canonical codes.** Some formats store only the length of the code of each symbol; 0 means that the symbol is not used. The codes are then
assigned by increasing length and, for equal lengths, by increasing symbol:

```
code = 0
for length = 1, 2, 3, ... longest:
    code = code * 2
    for each symbol s, in increasing order, whose length is `length`:
        the code of s is `code`, written on `length` bits, most significant bit first
        code = code + 1
```

Lengths that would need a code larger than 2^length - 1 are an error. Incomplete codes are accepted; reading a code that belongs to no symbol
is an error. For example the lengths A = 2, B = 1, C = 3, D = 3 give B = `0`, A = `10`, C = `110`, D = `111`.

**Common alphabet.** Symbols are 9-bit numbers. 0 to 0xff are literals; a symbol *s* from 0x100 to 0x1ff is a copy of *s* - 0x100 + 3 bytes
(3 to 258), and is followed by its distance.

**Size.** Commands are read until the result holds *size* bytes. If the last one produces more, the excess is dropped. A copy that starts
before the beginning of the result is an error, except in `SC_ROYAL_CONQUEST`.

## Trees

A tree given **branch by branch** is described recursively, with bits read MSB first:

```
branch:  1  then the branch for bit 0, then the branch for bit 1
         0  this is a leaf (its symbol may follow)
```

To read a symbol, start from the top, and take one bit of the data per node until a leaf is reached. If the tree is a single leaf (one bit,
`0`), its symbol takes no bits at all. The library refuses more than 512 leaves.

### SC_BOUNTY_SWORD (138)

| Offset | Type | Content |
|---|---|---|
| 0 | 6 bytes | signature `59 41 4d 43 52 4d` ("YAMCRM") |
| 6 | 10 bytes | ignored; the compressor writes 0 |
| 16 | `u16` | size |
| 18 | 2 bytes | ignored; the compressor writes 0 |
| 20 | | tree, then data, in one bit stream, bytes, MSB first |

In the tree, the `0` of a leaf is followed by its symbol, `bits(8)`, a byte value. The data follow the last bit of the tree without any
alignment: *size* codes, each giving one literal. There are no copies.

Example:

```
59 41 4d 43 52 4d 00 00 00 00 00 00 00 00 00 00 0f 00 00 00 90 64 29 0c 88 01 55 b7
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

Tree: `1` node, `0 01000001` leaf 41; `1` node, `0 01000010` leaf 42; `1` node, `0 01000011` leaf 43, `0 01000100` leaf 44. The codes are
41 = `0`, 42 = `10`, 43 = `110`, 44 = `111`, and the data `00000000 10101010 110110 111`.

### SC_GOKINJO_BOUKENTAI (164)

| Offset | Type | Content |
|---|---|---|
| 0 | 6 bytes | signature `59 41 4d 43 52 4d` ("YAMCRM") |
| 6 | `u8` | method: 1, 2 or 3; anything else is an error |
| 7 | `u16` | size |
| 9 | 7 bytes | ignored; the compressor writes 0 |
| 16 | | data |

**Method 1**: tree and data exactly as in `SC_BOUNTY_SWORD`, from offset 16.

**Method 2**: runs of bytes. Read a byte *v* and append it. When *v* is equal to the byte value read just before, it is followed by a byte
*k*: the pair stands for *k* + 1 bytes *v* in all (one is already written, *k* are added). After such a pair the "value read just before" is
forgotten: the next value starts afresh, even if it is equal to *v*. If *k* = 0, the block is finished, and the single *v* already written
for this pair is **removed**. This end mark is the only way to finish: reading goes on until it is found, even when *size* bytes have been
produced; the excess is dropped.

**Method 3**: runs of words. The same with *v* a `u16`, written low byte first, and *k* a byte that counts words. *k* = 0 is no end mark: the
pair stands for one word. Reading stops as soon as *size* bytes are produced; if *size* is odd, only the low byte of the last word is kept.
If the last value read was single, that is, not the second one of a pair, a `u16` follows it and belongs to the block: the original
decompressor writes a single word only after having read the next one. The compressor writes there a word different from the last one. (If
fewer than two bytes remain in the file, the library does without it.)

End: methods 2 and 3 end right after the bytes read, including that additional word.

Example (method 1):

```
59 41 4d 43 52 4d 01 0f 00 00 00 00 00 00 00 00 90 64 29 0c 88 01 55 b7
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

Example (method 2):

```
59 41 4d 43 52 4d 02 0a 00 00 00 00 00 00 00 00 41 41 04 42 43 43 03 00 00 00
-> 41 41 41 41 41 42 43 43 43 43
```

`41 41 04`: five times 41. `42`: single. `43 43 03`: four times 43. `00 00 00`: end.

Example (method 3):

```
59 41 4d 43 52 4d 03 0e 00 00 00 00 00 00 00 00 10 20 10 20 04 30 40 50 60 00 00
-> 10 20 10 20 10 20 10 20 10 20 30 40 50 60
```

`10 20 10 20 04`: five times the word 10 20. Then two single words, and `00 00`, the additional word.

### SC_ROYAL_CONQUEST (201)

| Offset | Type | Content |
|---|---|---|
| 0 | `u32` | size; the library refuses more than 65536 |
| 4 | 79 bytes | tree, bits MSB first |
| 0x53 | 40 bytes | bit 8 of each symbol, MSB first: symbol *k* is bit 7 - (*k* mod 8) of byte 0x53 + *k* / 8 |
| 0x7b | 314 bytes | bits 0 to 7 of each symbol, one byte per symbol |
| 0x1b5 | | data, bits by bytes, **LSB first** |

The three tables always occupy their full size, whatever the number of symbols; unused bytes are 0.

The tree is given branch by branch, but here nothing follows the `0` of a leaf. The leaves are numbered 0, 1, 2... in the order in which they
appear, and leaf *k* has the symbol *k* of the two tables. At most 314 (0x13a) leaves; more is an error.

The data use the common alphabet. They are read LSB first inside the bytes, but remember that `bits(n)` still makes the first bit read the
most significant one. The distance of a copy is made of *t* = `bits(8)`, then *e* = `bits(k)`:

| *t* | *k* | Distance |
|---|---:|---|
| 0x00 to 0x1f | 1 | *t* * 2 + *e* + 1: 1 to 0x40 |
| 0x20 to 0x4f | 2 | (*t* - 0x20) * 4 + *e* + 0x41: 0x41 to 0x100 |
| 0x50 to 0x8f | 3 | (*t* - 0x50) * 8 + *e* + 0x101: 0x101 to 0x300 |
| 0x90 to 0xbf | 4 | (*t* - 0x90) * 16 + *e* + 0x301: 0x301 to 0x600 |
| 0xc0 to 0xef | 5 | (*t* - 0xc0) * 32 + *e* + 0x601: 0x601 to 0xc00 |
| 0xf0 to 0xff | 6 | (*t* - 0xf0) * 64 + *e* + 0xc01: 0xc01 to 0x1000 |

Copies can start before the beginning of the result: the bytes found there are 0. The compressor uses this, and avoids the distance 0x1000,
which the original decompressor cannot handle; the library reads it.

End: the byte after the last data byte used (0x1b5 if the tree is a single leaf without a distance to read: no data at all).

Example (each line starts with an offset; all the bytes not shown, up to offset 0x1b4, are 0):

```
000: 10 00 00 00 a8
053: 40
07b: 30 07 10 20
1b5: 7b 00 01
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

Tree `1 0 1 0 1 0 0`: leaf 0 = `0`, leaf 1 = `10`, leaf 2 = `110`, leaf 3 = `111`. Symbols: 0x030, 0x107 (bit 8 comes from 40), 0x010, 0x020.
Data: `110` 10, `111` 20, `10` a copy of 10 bytes, `00000000` `1` *t* = 0, *e* = 1: distance 2; then four times `0`, 30.

### SC_SD_GUNDAM_X (206)

Everything is in one stream of bits, bytes, MSB first:

| Bits | Content |
|---|---|
| `bits(16)` | size; 0 is an error |
| `bits(9)` | S = number of symbols; 0 is an error |
| S times `bits(9)` | the symbols (common alphabet), numbered 0 to S - 1 |
| S - 1 nodes | see below |
| | data |

The items of the tree have numbers: 0 to S - 1 are the leaves, S + *k* is the node *k*. The nodes 0, 1, 2... are given in turn, each by the
numbers of its two branches: first the one for bit 0, then the one for bit 1. A number is:

| Bits | Number |
|---|---|
| `0` | the previous number + 1; for the first branch of the first node, 0 |
| `1` `bits(10)` | the value read |

"The previous number" is the last one obtained, in either way. A branch can only designate a leaf or a node already complete: a number of
S + *k* or more in node *k* is an error. The last node is the top of the tree. With S = 1 there is no node, and the only symbol takes no bits;
the compressor always writes at least two symbols.

The data use the common alphabet. The distance of a copy is:

| Bits | Distance |
|---|---|
| `0` `bits(7)` | value + 1: 1 to 0x80 |
| `1` `bits(10)` | value + 1: 0x81 to 0x400; a value less than 0x80 is an error |

Example:

```
00 0f 02 11 08 64 22 08 80 88 07 fe 00 da
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

| Bits | Meaning |
|---|---|
| `0000000000001111` | size 15 |
| `000000100` | S = 4 |
| `001000100` `001000011` `001000010` `001000001` | leaves 0 = 44, 1 = 43, 2 = 42, 3 = 41 |
| `0` `0` | node 0 (number 4): branches 0 and 1 |
| `0` `1 0000000100` | node 1 (number 5): branches 2 and 4 |
| `0` `1 0000000011` | node 2 (number 6, the top): branches 5 and 3 |
| `1` eight times | 41 |
| `00` four times, `011` twice, `010` | 42, 43, 44 |

## Groups

`SC_SD_GUNDAM_GX` and `SC_SLAYERS` arrange the symbols in one list, cut into 4 or 8 groups whose sizes are powers of two. The code of a symbol
is the number of its group, then its rank in the group.

Everything is in one stream of bits: units `u16`, MSB first (bit 15 of the word is read first). The header fields of 16 bits are thus
ordinary `u16`, and the length of a block is always even.

| Bits | Content |
|---|---|
| `bits(16)` | size; **only in `SC_SLAYERS`** |
| `bits(16)` | S = number of symbols, at most 0x200 |
| `bits(16)` | C = number of commands |
| S symbols | the list, see below |
| `bits(1)` | 0: 4 groups, numbers of 2 bits; 1: 8 groups, numbers of 3 bits |
| 4 or 8 times `bits(3)` | value + 1 = *w*, the number of bits of the rank in each group (1 to 8) |
| C commands | data |

The symbols of the list belong to the common alphabet. Each is given by its difference with the previous one, or as a whole:

| Bits | Symbol |
|---|---|
| `01` | previous + 1 |
| `10` `bits(1)` | previous + 2 + value: 2 or 3 more |
| `11` `bits(4)` | previous + 4 + value: 4 to 19 more |
| `00` `bits(9)` | the value read |

The first symbol must use the last form. A symbol greater than 0x1ff is an error.

Group *g* takes the next 2^*w* symbols of the list, from where group *g* - 1 stopped. The groups can cover more than S places; a code that
designates a place beyond the end of the list is an error. A command is *g* = `bits(2)` or `bits(3)`, then *r* = `bits(w)` with the *w* of group
*g*: the symbol is number (first place of group *g*) + *r*.

After a symbol of 0x100 or more comes the distance:

| Bits | `SC_SD_GUNDAM_GX` | `SC_SLAYERS` |
|---|---|---|
| `0`, then `bits(8)` / `bits(9)` | value + 1: 1 to 0x100 | value + 1: 1 to 0x200 |
| `1`, then `bits(12)` / `bits(13)` | value + 1: 0x101 to 0x1000 | value + 1: 0x201 to 0x2000 |

In the second line, a value that the first line could give (less than 0x100, or 0x200) is an error.

The data stop after C commands, not when a size is reached.

### SC_SD_GUNDAM_GX (205)

No size: the result is what the C commands produce, and more than 65536 bytes is an error.

Example:

```
04 00 07 00 1e 02 41 78 00 c0 00 0b 90 a4
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

| Bits | Meaning |
|---|---|
| `0000000000000100` | S = 4 |
| `0000000000000111` | C = 7 |
| `00 000010000` | symbol 0x010 |
| `11 1100` | + 16: 0x020 |
| `11 1100` | + 16: 0x030 |
| `00 100000111` | 0x107: a copy of 10 bytes |
| `0` | 4 groups |
| `000 000 000 000` | 2 symbols in each: group 0 = 10 and 20, group 1 = 30 and the copy |
| `00 0`, `00 1` | 10, 20 |
| `01 1`, `0 00000001` | copy(2, 10) |
| `01 0` four times | 30 |

### SC_SLAYERS (211)

The same as `SC_SD_GUNDAM_GX`, with the size first and other distances. All the C commands are read, but the bytes beyond *size* are dropped;
if they produce fewer, the result is shorter than *size*, without an error.

Example:

```
10 00 04 00 07 00 1e 02 41 78 00 c0 00 0b 48 52
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

The bits are those of the previous example, after the size and with the distance `0 000000001`.

## LHA (-lh5-) and its variants

Five formats use the compression of LHA; they differ by the header and by details of the codes.

| Format | Header | Data at | Units | Empty code | Longest codes written: symbols, distances, lengths |
|---|---|---:|---|---|---|
| `SC_DORAEMON` | LHA archive | variable | bytes | lone symbol | 16, 16, 16 |
| `SC_OLIVIAS_MYSTERY` | none | 0 | bytes | lone symbol | 16, 16, 16 |
| `SC_SHIMA_KOUSAKU` | size | 2 | bytes | lone symbol | 12, 16, 16 |
| `SC_TIME_COP` | size, CRC | 6 | bytes | no symbol | 16, 16, 16 |
| `SC_YATTERMAN` | size | 2 | `u16` | no symbol | 13, 8, 15 |

All bits are read MSB first. "Longest codes written" is the limit that the compressor observes for each format; the library reads codes of up
to 24 bits.

The data are a sequence of slices, which follow each other in the bit stream without any alignment, until the result holds *size* bytes. The
last slice can thus be left before its count is exhausted. A slice is:

| Bits | Content |
|---|---|
| `bits(16)` | number of commands; 0 = 65536 |
| | code T, for the lengths of the codes of S |
| | code S, for the symbols |
| | code D, for the distances |
| | commands |

The compressor ends a slice every 0x8000 bytes of the result (0x7fff in `SC_TIME_COP`); a decompressor has no need to know it. Copies can
reach the bytes of previous slices.

**Codes T and D** are described in the same way, with *W* = 5 for T and *W* = 4 for D:

1. *n* = `bits(W)`. If *n* = 0, the code is empty: see below.
2. Read the lengths of the symbols 0 to *n* - 1. A length is *v* = `bits(3)`; if *v* = 7, add 1 for each `1` bit that follows, up to and
   including a `0` bit, which adds nothing (7 = `111 0`, 8 = `111 10`, 9 = `111 110`).
3. **In T only**, right after the length of the third symbol (number 2), read `bits(2)`: that many of the following symbols (0 to 3) have
   length 0 and are not described. These two bits are there even when *n* = 3; when *n* < 3, they are not.
4. The codes are canonical.

**Code S**:

1. *n* = `bits(9)`. If *n* = 0, the code is empty: see below.
2. Read codes of T until the lengths of the symbols 0 to *n* - 1 are known:

| Symbol of T | Meaning |
|---|---|
| 0 | 1 symbol of length 0 |
| 1 | `bits(4)` + 3 symbols of length 0 (3 to 18) |
| 2 | `bits(9)` + 20 symbols of length 0 (20 to 531) |
| *t* >= 3 | 1 symbol of length *t* - 2 |

3. The codes are canonical. Zeros that go beyond *n* are ignored.

**Empty code** (*n* = 0). In the three formats marked "lone symbol", *n* is followed by a symbol number on the same width (`bits(5)` for T,
`bits(9)` for S, `bits(4)` for D): every code read from this table gives that symbol **without consuming any bit**. In the two formats marked
"no symbol", nothing follows, and the table contains nothing: using it is an error. A code with one symbol of length 1 is also possible
everywhere; its code is `0`. A slice without copies has an unused D: the compressor writes for it `0001 000` (one symbol, of length 0), or
`0000` in `SC_YATTERMAN`.

**Commands.** A symbol of S belongs to the common alphabet (LHA itself stops at 0x1fd, 256 bytes). After a symbol of 0x100 or more, read a
symbol *k* of D; the distance is:

| *k* | Distance |
|---|---|
| 0 | 1 |
| *k* >= 1 | 2^(*k* - 1) + `bits(k - 1)` + 1: from 2^(*k* - 1) + 1 to 2^*k* |

The compressor uses *k* up to 13 (distance 8192), and up to 14 (16384) in `SC_SHIMA_KOUSAKU` and `SC_YATTERMAN`. The library accepts up to 15
(32768), which only a lone symbol can give.

### SC_DORAEMON (151)

A file of an LHA archive, with its header of level 0, or of level 1 without extended headers:

| Offset | Type | Content |
|---|---|---|
| 0 | `u8` | H = size of the header - 2, at least 0x16 |
| 1 | `u8` | sum of the header bytes from offset 2, modulo 256; not verified |
| 2 | 5 bytes | method: `-lh5-`, `-lh4-` or `-lh0-`; any other is an error |
| 7 | `u32` | P = size of the compressed data; more than what remains in the file is an error |
| 11 | `u32` | size; more than 65536 is an error |
| 15 | | date, attribute, level, name, CRC, system: ignored |
| H + 2 | P bytes | data |

The end is always H + 2 + P, wherever the last bit was read. The library ignores the level byte, so it does not skip the extended headers
that level 1 allows, and does not recognise level 2.

`-lh5-` and `-lh4-` are read in the same way. `-lh0-` is stored data: the result is a copy of the first *size* bytes of the data (P bytes if
P is smaller). The compressor chooses `-lh0-` when compression does not make the data shorter.

The header written by the compressor has 0x20 bytes: level 1 (offset 20), a name of 5 characters (offset 21: 5, then `a.bin`), the CRC of
the decompressed data at offset 27 (`u16`; same CRC as in `SC_TIME_COP`), `M` at offset 29, and a `u16` 0 at offset 30.

Example:

```
1e 51 2d 6c 68 35 2d 0d 00 00 00 10 00 00 00 00 00 00 00 20 01 05 61 2e 62 69 6e 09 8d 4d 00 00
00 10 28 20 48 62 dd 93 31 12 49 27 f8
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

The data, at offset 0x20, are those of the next example.

### SC_OLIVIAS_MYSTERY (189)

No header: the slices start at offset 0 and the size is nowhere in the block. `Format2` gives it; if `Format2` is 0, `MaxDataSize` is used
(65536 at most). A `Format2` greater than 65536 is an error. For compression, `Format2` is ignored.

Example (`Format2` = 16):

```
00 10 28 20 48 62 dd 93 31 12 49 27 f8
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

| Bits | Meaning |
|---|---|
| `0000000000010000` | 16 commands |
| `00101` | T: 5 lengths |
| `000` `001` `000` `00` `010` `010` | lengths 0, 1, 0, no further zeros, 2, 2: 1 = `0`, 3 = `10`, 4 = `11` |
| `000110001` | S: 49 lengths |
| `0` `1101` | 16 zeros (symbols 00 to 0f) |
| `11` | symbol 10: length 2 |
| `0` `1100` | 15 zeros (11 to 1f) |
| `10` | symbol 20: length 1 |
| `0` `1100` | 15 zeros (21 to 2f) |
| `11` | symbol 30: length 2. Codes: 20 = `0`, 10 = `10`, 30 = `11` |
| `0001` `000` | D: one symbol of length 0, unused |
| `10` `0` six times, `11` four times | 10 20 ... 30 30 30 30 |

### SC_SHIMA_KOUSAKU (208)

| Offset | Type | Content |
|---|---|---|
| 0 | `u16` | size; 0 = 65536 |
| 2 | | slices |

Example:

```
10 00 00 10 28 20 48 62 dd 93 31 12 49 27 f8
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

### SC_TIME_COP (234)

| Offset | Type | Content |
|---|---|---|
| 0 | `u32` | size; if it is greater than 65536, only its 16 low bits count |
| 4 | `u16` | CRC of the decompressed data, not verified |
| 6 | | slices |

An empty code contains no symbol. CRC: CRC-16 with initial value 0, reflected polynomial 0xa001 (for each byte: XOR it into the low byte, then
8 times: shift right by one bit, and XOR with 0xa001 if the bit that went out was 1).

Example:

```
10 00 00 00 09 8d 00 10 28 20 48 62 dd 93 31 12 49 27 f8
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

### SC_YATTERMAN (239)

| Offset | Type | Content |
|---|---|---|
| 0 | `u16` | size; 0 = 65536 |
| 2 | | slices, in `u16` units, MSB first |

An empty code contains no symbol. The length of a block is always even.

Example:

```
10 00 10 00 20 28 62 48 93 dd 92 30 3f 49 00 c0
-> 10 20 10 20 10 20 10 20 10 20 10 20 30 30 30 30
```

The bits are those of the `SC_OLIVIAS_MYSTERY` example with the bytes swapped two by two, except that the unused D is `0000`.

## Rob Northen Compression, method 1

### SC_ROB_NORTHEN_1 (199)

| Offset | Type | Content |
|---|---|---|
| 0 | 4 bytes | signature `52 4e 43 01` ("RNC", then the method) |
| 4 | `u32be` | size; more than 65536 is an error |
| 8 | `u32be` | size of the data from offset 18; only used to find the end of the block, see below |
| 12 | `u16be` | CRC of the decompressed data, not verified |
| 14 | `u16be` | CRC of the data from offset 18, not verified |
| 16 | `u8` | margin for unpacking in place, as in [`SC_ROB_NORTHEN_2`](pack.md); not read |
| 17 | `u8` | number of chunks |
| 18 | | data |

The CRC is the one of `SC_TIME_COP`.

**Two streams in one.** Bits come from `u16` units, LSB first; numbers are `low(n)`. A unit is fetched at the current position when a bit is
needed and none remains. Literals are whole bytes taken at the current position, that is, just after the last unit or literal taken; the
unread bits of the current unit remain available. The library fetches a unit only when it needs its first bit: when the bits of a unit are
exactly exhausted before literals, the literals come first and the next unit after them.

The data start with `low(2)`, which must be 0 (the first bit marks a locked file, the second an encrypted one: both are refused). Then come
the chunks. A chunk is:

1. three codes, in this order: number of literals (A), distance (B), length (C). Each is *n* = `low(5)`, then *n* times `low(4)`, the lengths
   of the codes of the classes 0 to *n* - 1. The codes are canonical, and their most significant bit is read first;
2. the number of commands *c* = `low(16)`;
3. *c* groups of literals, separated by *c* - 1 copies: literals, copy, literals, copy, ... literals.

Every number is written as a code that gives its class *k*, then the remaining bits:

| *k* | Value |
|---|---|
| 0 | 0 |
| *k* >= 1 | 2^(*k* - 1) + `low(k - 1)` |

A group of literals is a number read with A (0 is possible: no literal). A copy is a distance, read with B, then a length, read with C:
copy(value + 1, value + 2). After the last group of literals, the next chunk starts in the same bit stream, with three new codes; copies can
reach the bytes of previous chunks.

End: after the last chunk, whatever the size. Bytes beyond *size* are dropped (all the chunks are still read); if the chunks produce fewer
bytes, the result is shorter than *size*, without an error. The position reported is the end of the last unit or literal
taken. The original packer writes only the first byte of the last unit when the other one holds no useful bit: the library accepts it, and
the position is then one byte less, if the size at offset 8 says so.

The compressor writes chunks of at most 0x7fff bytes, and codes of at most 15 bits for the classes 0 to 15.

Example:

```
52 4e 43 01 00 00 00 0f 00 00 00 0f c9 fa f4 96 02 01 0c 88 08 41 20 20 06 00 18 06 41 42 43 43 44
-> 41 41 41 41 41 41 41 41 42 42 42 42 43 43 44
```

| Bits in reading order, and bytes between angle brackets | Meaning |
|---|---|
| `00` | neither locked nor encrypted |
| `11000` `0000` `1000` `1000` | A: 3 lengths, 0, 1, 1: class 1 = `0`, class 2 = `1` |
| `10000` `1000` | B: 1 length, 1: class 0 = `0` |
| `00100` `0000` `1000` `0000` `1000` | C: 4 lengths, 0, 1, 0, 1: class 1 = `0`, class 3 = `1` |
| `1100000000000000` | 3 commands |
| `0` `<41>` | class 1: 1 literal |
| `0` | distance 0 + 1 |
| `1` `10` | class 3: 4 + 1 = 5, length 7: copy(1, 7) |
| `0` `<42>` | 1 literal |
| `0` `0` | distance 1; class 1: 1, length 3: copy(1, 3) |
| `1` `1` `<43> <43> <44>` | class 2: 2 + 1 = 3 literals |
