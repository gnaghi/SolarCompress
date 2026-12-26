# LZSS: one flag per item, 16-bit copies

The block is a list of items. One flag bit announces each item: a literal byte, or a copy written on two bytes that hold a length and
the origin of the copy. The formats differ only by their header, the way the 16 bits are shared, the way the origin is expressed, and what
can be read before the first byte of the result; everything is in the tables below.

## Common decoder

1. Read the header (see [Headers](#headers)); the items start right after it.
2. Read one flag. Flags come in bytes, least significant bit first unless the table says MSB. The byte is taken at the current position of
   the block when a flag is needed and none is left, so it always sits just before the first item it describes. Flags left over at the
   end of the block are ignored.
3. If the flag is the *literal* value of the table, append the next byte of the block.
4. Otherwise read two bytes and split them as shown by the *layout*; append the copy.
5. Go back to 2 until the end condition of the header is met.

### Layouts of a copy

First byte, then second byte. `n` is the length field; `H` (high bits) followed by `L` (low bits) forms the origin field *v*.
Length = *n* + 3, except for layout G: *n* + 2.

| Layout | Bytes | Bits of *v* | Lengths |
|---|---|---:|---|
| A | `%LLLLLLLL %HHHHnnnn` | 12 | 3 to 18 |
| B | `%LLLLLLLL %HHHnnnnn` | 11 | 3 to 34 |
| C | `%LLLLLLLL %nnnnnHHH` | 11 | 3 to 34 |
| D | `%LLLLnnnn %HHHHHHHH` | 12 | 3 to 18 |
| E | `%LLLLLLLL %nnnnHHHH` | 12 | 3 to 18 |
| F | `%LLLLLLLL %nnnnnnHH` | 10 | 3 to 66 |
| G | `%nnnnnHHH %LLLLLLLL` | 11 | 2 to 33 |

### Origin of a copy

| Origin | Distance |
|---|---|
| ring *W*, *S* | *v* is an index in a circular buffer of *W* bytes, where the first byte of the result is written at index *S*. Distance = (position + *S* - *v*) mod *W*, and *W* when this is 0. |
| back + *k* | *v* + *k* |
| complement | 0x800 - *v* |
| sliding *W* | *v* counts from the start of a window that holds the last *W* bytes of the result: address of the source = max(position - *W*, 0) + *v* |

*Position* is that of the first byte the copy writes. With a ring, every byte written to the result is also written to the buffer, so a
copy may read bytes that the same copy has just produced: the copy(distance, length) of the conventions gives the same result.

A ring is full from the start: all the bytes that precede the result have the value given in the column *Before*. "none" means that
nothing can be read before the first byte of the result: the library rejects the block, as it does for a distance of 0, or for a sliding
origin that is not before the position.

### Headers

| Header | Bytes | End of the block |
|---|---|---|
| size | `u16` size; 0 means 65536 | the result has *size* bytes |
| size-be | `u16be` size; 0 means 65536 | the result has *size* bytes |
| size32 | `u32` size; 0 means 65536, more than 65536 is rejected | the result has *size* bytes |
| size+packed | `u16` size (0 means 65536), `u16` number of bytes that follow the header | the result has *size* bytes; the second field is not needed |
| packed | `u16` *p*: the items end at offset *E* = *p* + 2 | the items reach *E* |
| packed-all | `u16` *p*: size of the whole block, header included, so *E* = *p* | the items reach *E* |
| packed24 | `u24` *p*: *E* = *p* + 3 | the items reach *E* |
| none | nothing | the result has Format2 bytes, or MaxDataSize when Format2 is 0 (65536 at most); a Format2 above 65536 is rejected |

**Size known.** The decoder stops as soon as the result has *size* bytes. A copy that would go further is cut. The block ends after the
last item read.

**Compressed size known.** Before each flag, stop if the current offset is *E* or more. After reading a flag, test again: if the flag byte
just taken was the last one before *E*, there is no item left, stop. An item is always read whole: a copy that starts on the last byte
before *E* takes one byte after *E*, and the block then ends at *E* + 1. The result cannot exceed 65536 bytes: the decoder stops, wherever
it is, when it has exactly that many, and a copy that would cross the limit is an error.

A block that ends too early (no byte left in the file) is an error in both cases.

### Parameters

| Format | Number | Header | Literal flag | Layout | Origin | Before |
|---|---:|---|---:|---|---|---|
| `SC_ACTION_PACHIO` | 128 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_DEKITATE_HIGH_SCHOOL_1` | 143 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_DEKITATE_HIGH_SCHOOL_2` | 144 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_DOKAPON` | 148 | own | 1 | variable | back + 1 | 0x00 |
| `SC_DQ12` | 152 | size-be | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_DQ5_2` | 153 | size | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_DRAGON_KNIGHT_4` | 154 | own | 0, MSB | G | complement | none |
| `SC_DRAGON_KNIGHT_4_4BPP` | 155 | own | 0, MSB | G | complement | none |
| `SC_FF5` | 157 | size | 1 | B | ring 0x800, 0x7DE | 0x00 |
| `SC_FF6` | 158 | packed-all | 1 | C | ring 0x800, 0x7DE | 0x00 |
| `SC_FINAL_STRETCH` | 160 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_GIONBANA` | 163 | packed24 | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_HANJUKU_HERO` | 166 | own | 1 | A | ring 0x1000, 0xFEE | own |
| `SC_IHATOVO_MONOGATARI` | 168 | size32 | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_KEIBA_EIGHT_SPECIAL_2` | 171 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_KEIRIN_OU` | 172 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_KIKI_KAIKAI` | 173 | own | 0, 16-bit | C | back + 1 | none |
| `SC_LEMMINGS` | 179 | packed | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_LOVE_QUEST` | 181 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_MAKA_MAKA` | 184 | packed | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_MARIOS_SUPER_PICROSS` | 185 | size | 1 | D | ring 0x1000, 0xFEE | 0x00 |
| `SC_ODEKAKE_LESTER` | 188 | size | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_PICROSS_NP` | 193 | size | 1 | D | ring 0x1000, 0 | 0x00 |
| `SC_RS3_1` | 202 | packed | 1 | A | back + 0 | none |
| `SC_SUPER_DUNK_STAR` | 222 | size+packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_SUPER_JINSEI_GAME` | 223 | none | 1 | A | ring 0x1000, 0xFEE | 0x00 |
| `SC_SUPER_SOUKOBAN` | 226 | own | 1 | variable | ring, variable | 0x00 |
| `SC_TENCHI_WO_KURAU` | 233 | size | 1 | E | back + 0 | none |
| `SC_WILD_GUNS` | 235 | own | 0, 16-bit | C | back + 1 | none |
| `SC_WIZARDRY_5_2` | 237 | none | 0 | F | sliding 0x400 | none |
| `SC_WIZARDRY_6` | 238 | packed | 0 | C | sliding 0x800 | none |
| `SC_GHOUL_PATROL` | 245 | packed | 1 | A | ring 0x1000, 0xFEE | 0x20 |
| `SC_PITFALL` | 247 | size | 1 | E | ring 0x1000, 0 | 0x00 |

### Annotated example

The block of [`SC_LEMMINGS`](#sc_lemmings-179), ring 0x1000, 0xFEE filled with zeros:

| Offset | Bytes | Meaning |
|---:|---|---|
| 0 | `0F 00` | 15 bytes follow: the block ends at offset 17 |
| 2 | `DE` | flags, in reading order: 01111011 |
| 3 | `ED F2` | *v* = 0xFED, *n* = 2; position 0, distance (0 + 0xFEE - 0xFED) mod 0x1000 = 1: copy(1, 5) |
| 5 | `41` | literal, position 5 |
| 6 | `42` | literal, position 6 |
| 7 | `43` | literal, position 7 |
| 8 | `44` | literal, position 8 |
| 9 | `F3 F5` | *v* = 0xFF3, *n* = 5; position 9, distance (9 + 0xFEE - 0xFF3) mod 0x1000 = 4: copy(4, 8) |
| 11 | `58` | literal, position 17 |
| 12 | `59` | literal, position 18 |
| 13 | `01` | flags, in reading order: 10000000 |
| 14 | `5A` | literal, position 19 |
| 15 | `F3 F1` | *v* = 0xFF3, *n* = 1; position 20, distance (20 + 0xFEE - 0xFF3) mod 0x1000 = 15: copy(15, 4) |

### Advice for a compressor

Not every decompressor of these formats fills the whole buffer, or accepts every distance. The library therefore never writes:

| Format | Never written |
|---|---|
| `SC_SUPER_DUNK_STAR`, `SC_ACTION_PACHIO`, `SC_KEIBA_EIGHT_SPECIAL_2`, `SC_DEKITATE_HIGH_SCHOOL_1`, `SC_KEIRIN_OU` | a copy that starts more than 1, 4, 6, 12 and 16 bytes (in this order) before the result |
| the other rings, except those below | a copy that starts more than 18 bytes (34 for `SC_FF5` and `SC_FF6`) before the result |
| `SC_HANJUKU_HERO` | a copy that starts more than 4078 bytes before the result |
| `SC_PICROSS_NP`, `SC_PITFALL` | a copy that starts before the result |
| `SC_DOKAPON` | a copy that starts more than 257 bytes before the result |
| `SC_SUPER_SOUKOBAN` | a copy that starts more than its longest length (18, 34, 66 or 130 bytes) before the result |
| `SC_MAKA_MAKA`, `SC_ODEKAKE_LESTER` | a distance of 0x1000 |
| `SC_FF5` | a distance of 0x800 |

The largest size that `SolarRecompress` accepts is given with each format ("Limit"); without a limit, it is 65536 bytes. All sizes of 1
byte or more are possible, except where a multiple is required.

## Formats

### SC_ACTION_PACHIO (128)

Header size+packed, layout A, ring filled with spaces (0x20).

Limit: 32768 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_DEKITATE_HIGH_SCHOOL_1 (143)

Same format as `SC_ACTION_PACHIO`: the decoders are identical. Only the part of the ring that a compressor may use differs (see the advice
above).

Limit: 32768 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_DEKITATE_HIGH_SCHOOL_2 (144)

Same format as `SC_ACTION_PACHIO`: the decoders are identical. Only the part of the ring that a compressor may use differs (see the advice
above).

Limit: 32768 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_DOKAPON (148)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u16` | size; 0 means 65536 |
| 2 | `u8` | split *s*, 1 to 8 (only the three low bits of *s* - 1 are used) |
| 3 | | items |

A flag of 1 is a literal, LSB first. A copy is a `u16be` (high byte first) divided by *s*:

| Bits, most significant first | Meaning |
|---|---|
| *s* bits | length - 2, so 2 to 2^*s* + 1 bytes |
| 16 - *s* bits | distance - 1, so 1 to 2^(16 - *s*) |

All the bytes before the result are zeros. The decoder stops when the result has *size* bytes.

Limit: 32768 bytes.

Example:

    block   18 00 03 DE 60 00 41 42 43 44 C0 03 58 59 01 5A 40 0E
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_DQ12 (152)

Header size-be, layout A, ring filled with zeros. The size is the only big-endian field.

Example:

    block   00 18 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_DQ5_2 (153)

Header size, layout A, ring filled with zeros.

Example:

    block   18 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_DRAGON_KNIGHT_4 (154)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u16` | *t* |
| 2 | | *t* <= 0x8000: items, for a result of *t* bytes (0 = empty). *t* > 0x8000: 0x10001 - *t* bytes stored without compression |

The items follow the common decoder: flags MSB first, 0 = literal, layout G. The distance is 0x800 - *v* (1 to 0x800), the length *n* + 2
(2 to 33). Nothing can be read before the result.

Limit: 32768 bytes.

Example:

    block   13 00 08 41 42 43 44 37 FC 58 59 5A 80 17 F1
    result  41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

Example, stored data:

    block   FB FF 41 42 43 44 45 46
    result  41 42 43 44 45 46

### SC_DRAGON_KNIGHT_4_4BPP (155)

The block is read exactly as `SC_DRAGON_KNIGHT_4`, stored data included; the result is then converted, in groups of 32 bytes (an
incomplete last group is left as it is). Each group is an 8x8 tile of 4-bit pixels, arranged by pairs of columns:

- before: byte 8*k* + *r* (*k* = 0 to 3, *r* = 0 to 7) holds two pixels of row *r*: *x* = 2*k* in bits 7-4, and *x* = 2*k* + 1 in bits
  3-0;
- after: the usual 4bpp planar tile. Bits 0, 1, 2 and 3 of the pixel (*x*, *r*) go to bit 7 - *x* of bytes 2*r*, 2*r* + 1, 2*r* + 16 and
  2*r* + 17.

Limit: 32768 bytes, multiple of 32.

Example:

    block   20 00 49 22 1F FF E6 E6 27 F8 66 66 67 F8 00 6E 6E
    result  00 FF 00 FF 00 FF 00 FF 00 FF 00 FF 00 FF 00 FF 00 00 00 00 00 00 00 00 00 00 00 00 FF 81 FF 81

### SC_FF5 (157)

Header size, layout B, ring of 2 KB filled with zeros.

Example:

    block   18 00 DE DD E2 41 42 43 44 E3 E5 58 59 01 5A E3 E1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_FF6 (158)

Header packed-all: the compressed size counts its own two bytes. Layout C, ring of 2 KB filled with zeros. The whole
block is thus limited to 65535 bytes.

Example:

    block   11 00 DE DD 17 41 42 43 44 E3 2F 58 59 01 5A E3 0F
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_FINAL_STRETCH (160)

Header size+packed, layout A, ring filled with zeros.

Limit: 65535 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_GIONBANA (163)

Header packed24, layout A, ring filled with zeros.

Limit: 32768 bytes.

Example:

    block   0F 00 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_HANJUKU_HERO (166)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u32` | number of bytes that follow the header (not needed) |
| 4 | `u32` | size; 0 means 65536, more than 65536 is rejected |
| 8 | | items |

Flags LSB first, 1 = literal, layout A, ring 0x1000, 0xFEE. The decoder stops when the result has *size* bytes. The ring is not uniform;
at the start it contains:

| Index | Content |
|---|---|
| 0x000 to 0xCFF | 13 times 0x00, 13 times 0x01, and so on up to 13 times 0xFF |
| 0xD00 to 0xDFF | 0x00, 0x01, ... 0xFF |
| 0xE00 to 0xEFF | 0xFF, 0xFE, ... 0x00 |
| 0xF00 to 0xF7F | 0x00 |
| 0xF80 to 0xFED | 0x20 |
| 0xFEE to 0xFFF | undefined: reading one of these bytes before it is written is an error |

As in the other formats, the bytes of the result replace this content from index 0xFEE on, then from index 0.

Example:

    block   09 00 00 00 24 00 00 00 0C 41 0A 30 DD 41 42 E9 F2
    result  05 05 05 05 05 05 05 05 05 05 05 05 05 30 31 32 33 34 35 36 37 38 39 3A 3B 3C 3D 3E 3F 41 42 20
            20 20 20 20

### SC_IHATOVO_MONOGATARI (168)

Header size32, layout A, ring filled with zeros.

Example:

    block   18 00 00 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_KEIBA_EIGHT_SPECIAL_2 (171)

Same format as `SC_ACTION_PACHIO`: the decoders are identical. Only the part of the ring that a compressor may use differs (see the advice
above).

Limit: 32768 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_KEIRIN_OU (172)

Same format as `SC_ACTION_PACHIO`: the decoders are identical. Only the part of the ring that a compressor may use differs (see the advice
above).

Limit: 32768 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_KIKI_KAIKAI (173)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | type |
| 1 | `u16` | size; 0 means 65536 |
| 3 | | data |

| Type | Data |
|---:|---|
| 0 | the *size* bytes, stored without compression |
| 1 | items |
| 2 | words, see [`SC_WILD_GUNS`](#sc_wild_guns-235). The library decodes them here too, but never writes them |
| others | error |

Type 1: the flags are read by 16-bit words (`u16`, bit 0 first), not by bytes. A word is taken at the current position when a flag is
needed and none of the 16 is left. A flag of 0 is a literal. Layout C: distance = *v* + 1 (1 to 0x800), length = *n* + 3 (3 to 34).
Nothing can be read before the result.

Example:

    block   01 25 00 10 81 41 42 43 44 03 28 58 59 5A 06 08 45 46 47 48 49 4A 18 48
    result  41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44 45 46 47 48 49 4A 41 42 43 44 41 42 43
            44 41 42 43 44

Example, stored data:

    block   00 04 00 41 42 43 44
    result  41 42 43 44

### SC_LEMMINGS (179)

Header packed, layout A, ring filled with zeros.

Example:

    block   0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_LOVE_QUEST (181)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u16` | size; 0 means 65536 |
| 2 | `u16` | number of bytes that follow the header |
| 4 | | data |

If the two fields are equal, the data is the result, stored without compression. Otherwise the block is one of
`SC_DEKITATE_HIGH_SCHOOL_2`. A compressor must therefore never write items whose size equals that of the result; the library stores the
data as soon as the items would take as many bytes.

Limit: 32768 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

Example, stored data:

    block   06 00 06 00 41 42 43 44 45 46
    result  41 42 43 44 45 46

### SC_MAKA_MAKA (184)

Same decoder as `SC_LEMMINGS`.

Limit: 32768 bytes.

Example:

    block   0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_MARIOS_SUPER_PICROSS (185)

Header size, layout D, ring filled with zeros. In other words, with *w* the `u16` of the copy: *v* = *w* >> 4, length = (*w* & 15) + 3.

Example:

    block   18 00 DE D2 FE 41 42 43 44 35 FF 58 59 01 5A 31 FF
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_ODEKAKE_LESTER (188)

Same decoder as `SC_DQ5_2`.

Limit: 65535 bytes.

Example:

    block   18 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_PICROSS_NP (193)

Same as `SC_MARIOS_SUPER_PICROSS`, but the first byte of the result is written at index 0 of the ring: as long as the position is below
0x1000, *v* is simply the position of the source.

Limit: 65535 bytes.

Example:

    block   18 00 BD 00 01 00 41 42 43 44 55 00 58 03 59 5A 51 00
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_RS3_1 (202)

Header packed, layout A; *v* is the distance itself, from 1 to 0xFFF. Nothing can be read before the result.

Example:

    block   0D 00 EF 41 42 43 44 04 05 58 59 5A 00 0F 01
    result  41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_SUPER_DUNK_STAR (222)

Same format as `SC_ACTION_PACHIO`: the decoders are identical. Only the part of the ring that a compressor may use differs (see the advice
above).

Limit: 32768 bytes.

Example:

    block   18 00 0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_SUPER_JINSEI_GAME (223)

No header: the block starts with a flag byte. Format2 = size of the result; 0 = MaxDataSize. Otherwise the same as `SC_DQ5_2`.

Example (Format2 = 24):

    block   DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_SUPER_SOUKOBAN (226)

| Offset | Size | Field |
|---:|---|---|
| 0 | `u8` | type *t* |
| 1 | | data |

Format2 = size of the result; 0 = MaxDataSize. If *t* is 4 or more, the data is the result, stored without compression (the library writes
4). Otherwise the common decoder applies, with flags LSB first, 1 = literal, and a ring filled with zeros:

| *t* | Bytes of a copy | Lengths (*n* + 3) | Ring *W* | Start *S* |
|---:|---|---|---|---|
| 0 | `%LLLLLLLL %HHHHnnnn` | 3 to 18 | 0x1000 | 0xFEE |
| 1 | `%LLLLLLLL %HHHnnnnn` | 3 to 34 | 0x800 | 0x7DE |
| 2 | `%LLLLLLLL %HHnnnnnn` | 3 to 66 | 0x400 | 0x3BE |
| 3 | `%LLLLLLLL %Hnnnnnnn` | 3 to 130 | 0x200 | 0x17E |

Limit: 65535 bytes.

Example (Format2 = 24):

    block   00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

Example, type 1 or more (Format2 = 38):

    block   01 0E DD E2 41 42 43 E3 FB
    result  00 00 00 00 00 41 42 43 41 42 43 41 42 43 41 42 43 41 42 43 41 42 43 41 42 43 41 42 43 41 42 43
            41 42 43 41 42 43

### SC_TENCHI_WO_KURAU (233)

Header size, layout E; *v* is the distance itself, from 1 to 0xFFF. Nothing can be read before the result.

Example:

    block   13 00 EF 41 42 43 44 04 50 58 59 5A 00 0F 10
    result  41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_WILD_GUNS (235)

Same block as `SC_KIKI_KAIKAI`: type, size, then data of type 0 (stored) or 1 (items). Only the compressor differs: it may choose type 2.

Type 2 is a run-length code on 16-bit words. If the size is odd, the data starts with one byte, which is the **last** byte of the result;
put it aside. The commands then produce the size - 1 (or size) other bytes:

| Bits | Meaning |
|---|---|
| `%00nnnnnn` | copy the 2 x (*n* + 1) bytes that follow |
| `%01nnnnnn`, `u16` *w* | write *w* *n* + 2 times |
| `%10nnnnnn`, `u16` *w* | write *w*, *w* + 1, *w* + 2...: *n* + 2 words |
| `%11nnnnnn`, `u16` *w* | write *w*, *w* - 1, *w* - 2...: *n* + 2 words |

Words are written least significant byte first, and computed modulo 65536. There is no end mark and there are no flag bits: the commands
stop when they have produced the expected bytes, which the last one must do exactly. (If it goes further, the library reads the whole
command and drops the excess, except that, for an odd size, the first excess byte replaces the byte put aside.)

Example, type 1:

    block   01 25 00 10 81 41 42 43 44 03 28 58 59 5A 06 08 45 46 47 48 49 4A 18 48
    result  41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44 45 46 47 48 49 4A 41 42 43 44 41 42 43
            44 41 42 43 44

Example, type 2, odd size:

    block   02 19 00 99 42 34 12 82 FF 20 C1 01 80 00 78 56
    result  34 12 34 12 34 12 34 12 FF 20 00 21 01 21 02 21 01 80 00 80 FF 7F 78 56 99

### SC_WIZARDRY_5_2 (237)

No header: the block starts with a flag byte. Format2 = size of the result; 0 = MaxDataSize. A flag of 0 is a literal. Layout F, sliding
origin: *v* counts from the start of the result as long as the position is 0x400 at most, then from 0x400 bytes before the position.

Example (Format2 = 19):

    block   10 41 42 43 44 00 14 58 59 5A 01 00 04
    result  41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_WIZARDRY_6 (238)

Header packed. A flag of 0 is a literal. Layout C, sliding origin: *v* counts from the start of the result as long as the position is
0x800 at most, then from 0x800 bytes before the position.

Example:

    block   0D 00 10 41 42 43 44 00 28 58 59 5A 01 00 08
    result  41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_GHOUL_PATROL (245)

Same as `SC_LEMMINGS`, with a ring filled with spaces (0x20).

Example:

    block   0F 00 DE ED F2 41 42 43 44 F3 F5 58 59 01 5A F3 F1
    result  20 20 20 20 20 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44

### SC_PITFALL (247)

Header size, layout E, ring filled with zeros; the first byte of the result is written at index 0 of the ring.

Limit: 65535 bytes.

Example:

    block   18 00 BD 00 00 10 41 42 43 44 05 50 58 03 59 5A 05 10
    result  00 00 00 00 00 41 42 43 44 41 42 43 44 41 42 43 44 58 59 5A 41 42 43 44
