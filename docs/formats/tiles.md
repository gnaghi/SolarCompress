# Several methods, chosen for tiles

These formats hold several compression methods, and the one that suits the data best is chosen: once for the whole block
(`SC_ASSAULT_SUITS_VALKEN`, `SC_BRANDISH`, `SC_GUN_HAZARD`) or for each tile (`SC_FRONT_MISSION_TILES`). Most of the methods are made for
4bpp tiles.

**4bpp tile.** 32 bytes for 8 × 8 pixels of 4 bits. For the row r (0 to 7), the byte 2r holds the bit 0 of the eight pixels, 2r + 1 the
bit 1, 16 + 2r the bit 2 and 17 + 2r the bit 3. In each byte, bit 7 is the leftmost pixel. *Pixel order* below means: tile after tile,
in each tile the rows from top to bottom, in each row the pixels from left to right.

**Shared rules.** The size is known in advance. Decoding stops as soon as it is reached; what the last command produces in excess is
dropped. A distance of 0 and a copy that starts before the first byte of the result are invalid. The unused bits of the last byte of a bit
stream are ignored, and the block includes that byte.

## The three formats with one method per block

| Offset | Size | Content |
|---|---|---|
| 0 | u8 | bits 0-4: method; bits 5-7: ignored by the decoder |
| 1 | u16 | size, 0 = 65536 |
| 3 | | data of the method |

| Format | Number | Methods | First byte written by the library |
|---|---|---|---|
| [SC_ASSAULT_SUITS_VALKEN](#sc_assault_suits_valken-132) | 132 | 0 to 3 | 0xA0 + method |
| [SC_BRANDISH](#sc_brandish-139) | 139 | 0 to 4 | 0xA0 + method |
| [SC_GUN_HAZARD](#sc_gun_hazard-165) | 165 | 0 to 6 | 0x20 + method |

| Method | Content |
|---|---|
| 0 | the data, not compressed |
| 1 | repeated pixels |
| 2 | null pieces of planes |
| 3 | LZSS |
| 4 | LZ with three kinds of copies |
| 5 | method 3 on pixels |
| 6 | method 4 on pixels |

A method that the format does not have is invalid. Methods 1 and 2 require a size that is a multiple of 32. The formats differ in nothing
else, and accept sizes up to 65536 bytes.

### Method 0

*size* bytes, copied unchanged.

### Method 1: repeated pixels

The data are 4-bit values, the high nibble of each byte first. They give the pixels of the tiles, in pixel order:

1. read a value v and append one pixel v;
2. if v is equal to the value read by the *previous* step 1, read a second value c and append c **more** pixels v (0 to 15).

So the first pixel of a run is written alone, and a second identical value is always followed by a count: `5 5 2` gives four pixels 5.
The comparison is made with the last value read by step 1, even if that value was itself followed by a count: after `5 5 F`, another `5`
must be followed by a count too. The very first value has nothing to be compared with. Decoding stops when 2 × size pixels are known; they
are then converted to tiles.

### Method 2: null pieces of planes

| Offset | Size | Content |
|---|---|---|
| 3 | u8 | bits 0-6: h, height of a piece: 1, 2 or 4 rows (other values are invalid); bit 7: a color table follows |
| 4 | 8 | only if bit 7 is set: the table, 16 colors of 4 bits, high nibble first |
| 4 or 12 | | pieces |

For each tile, the planes come in the order **bit 0, bit 2, bit 1, bit 3** of the pixels, and each plane is cut into 8 / h pieces of h rows,
from top to bottom. For each piece, read one flag bit:

- 0: the h bytes of the piece are 00;
- 1: the h bytes follow, read directly from the block. They are the bytes of h consecutive rows of the plane, therefore 2 bytes apart in the
  tile.

The flags come from a reservoir of 8 bits, LSB first, refilled when a flag is needed and the reservoir is empty.

If there is a color table, each pixel of value v is finally replaced by the color v of the table.

### Method 3: LZSS

Flag bits come from a reservoir of 8 bits, LSB first, refilled when a flag is needed and the reservoir is empty.

| Flag | Following data | Meaning |
|---|---|---|
| 1 | u8 | one literal |
| 0 | `dddddddd DDDDLLLL` | copy(D × 256 + d, L + 3): 3 to 18 bytes, distance 1 to 4095 |

### Method 4: LZ with three kinds of copies

Bits come from a reservoir of 8 bits, LSB first, refilled when a bit is needed and the reservoir is empty. The bytes are read directly from
the block, after the bits of their row.

| Bits | Following bytes | Meaning |
|---|---|---|
| 1 | u8 | one literal |
| 0 0 L L | u8 d | copy(d, L + 3): L = bits(2), 3 to 6 bytes, distance 1 to 255 |
| 0 1 | `dddddddd DDDDDLLL`, L not 0 | copy(D × 256 + d, L + 2): 3 to 9 bytes, distance 1 to 8191 |
| 0 1 | `dddddddd DDDDD000`, u8 c | copy(D × 256 + d, c + 1): 1 to 256 bytes, distance 1 to 8191 |

### Methods 5 and 6: on pixels

The data are decompressed by method 3 (for 5) or 4 (for 6). Then each complete group of 32 bytes is converted: it holds the 64 pixels of a
tile in pixel order, two per byte, the left one in the high nibble; it is replaced by the 4bpp tile. An incomplete last group stays as it
is. The copies refer to the data before the conversion.

### SC_ASSAULT_SUITS_VALKEN (132)

Methods 0 to 3. The example uses method 1: the row r of the tile has the plain color r + 1.

Example:

```
block:  A1 20 00  11 62 26 33 64 46 55 66 66 77 68 86
result: FF 00 00 FF FF FF 00 00 FF 00 00 FF FF FF 00 00 00 00 00 00 00 00 FF 00 FF 00 FF 00 FF 00 00 FF
```

### SC_BRANDISH (139)

Methods 0 to 4. The example uses method 4.

Example:

```
block:  A4 18 00  27 41 42 43 03 01 01 00 0F
result: 41 42 43 41 42 43 41 42 42 42 42 42 42 42 42 42 42 42 42 42 42 42 42 42
```

### SC_GUN_HAZARD (165)

Methods 0 to 6. The first example uses method 2 with pieces of 4 rows and a color table, the second one method 6.

Example:

```
block:  22 20 00  84  59 00 00 00 00 00 00 00  03 0F 0F 0F 0F 0F 0F 0F 0F
result: FF 00 FF 00 FF 00 FF 00 FF 00 FF 00 FF 00 FF 00 F0 0F F0 0F F0 0F F0 0F F0 0F F0 0F F0 0F F0 0F
```

Example:

```
block:  26 20 00  0B 12 34 02 00 1D
result: AA 66 AA 66 AA 66 AA 66 AA 66 AA 66 AA 66 AA 66 11 00 11 00 11 00 11 00 11 00 11 00 11 00 11 00
```

## One method per tile

### SC_FRONT_MISSION_TILES (252)

The size is always a multiple of 32, from 32 to 8192.

| Offset | Size | Content |
|---|---|---|
| 0 | u8 | number of tiles, 0 = 256 |
| 1 | | one bit stream for all the tiles |

The bit stream is read byte after byte, LSB first; nothing is read outside of it, and nothing is aligned between two tiles. All the fields
are read by bits(n): their first bit is the **most** significant one.

Each tile starts with:

| Field | Presence | Content |
|---|---|---|
| bits(3) | always | method, 0 to 5; 6 and 7 are invalid |
| bits(16) | methods 0 and 1 | colors used: bit c (bit 0 = least significant) is 1 if the color c is used; 0 is invalid |
| bits(1) | always | 1: pixels by columns, 0: by rows |
| bits(2) | always | s, size of some fields: see k below |
| bits(4) | methods 4 and 5 | u, usual value |
| bits(4) | method 5 | n, number of listed colors; 0 is invalid |
| n × bits(4) | method 5 | the listed colors |

Then come commands, until the tile has 64 pixels. A command that would give more than 64 pixels is invalid. The pixels are in pixel order;
if they are given by columns, they go from top to bottom, and the columns from left to right. The tile is then converted to 4bpp.

**Color list** (methods 0, 1 and 5). A *rank* is an index in the list of the colors of the tile: for methods 0 and 1, the n colors whose bit
is 1 in the field of 16 bits, by increasing number; for method 5, the n listed colors in their order. A rank beyond the list gives the
color 0.

For methods 0 and 1, let b be the number of bits needed to write n - 1, at least 1 (n = 1 or 2: 1; 3 or 4: 2; 5 to 8: 3; 9 to 16: 4).
There is a *spare code* if n < 2^b, that is, if n is not 2, 4, 8 or 16.

All the divisions below are integer divisions, rounded down.

#### Method 0: recent colors

k = s + 1. A table of 16 entries, each holding a rank, is kept for the whole block and is filled with 0 at its start. A tile can only
reach the first 2^k entries, numbered from 0; the number m = 2^k - 1 is an escape code. At the start of each tile that uses this method:

- the entry i receives the rank i for every i < n, even beyond m; the entries from n on keep what the previous tiles left there;
- the entries 0 to m - 1 are all considered equally old.

Repeat:

1. e = bits(k).
2. If e is not m: write one pixel, the color of the rank in the entry e. The entry becomes the most recent one.
3. If e = m: r = bits(b).
   - If there is a spare code and r = 2^b - 1: c = bits(6), then e = bits(k); write c + (3k + b + 5) / k pixels of the color of the rank
     in the entry e, which becomes the most recent one.
   - Otherwise: the oldest entry among 0 to m - 1 (the lowest number if several are equally old) receives the rank r and becomes the most
     recent one; write one pixel of that rank.

The second e, read after c, is never an escape code: e = m designates the entry m. The library never writes this case.

#### Method 1: ranks

k = s + 1. Repeat:

- v = bits(k). Without a spare code, write one pixel of the rank v.
- With a spare code, if v is not 0, write one pixel of the rank v - 1. If v = 0: c = bits(6 - k), then v = bits(k), where 0 is invalid;
  write c + (2k + 5) / k pixels of the rank v - 1.

k does not depend on the number of colors. The library uses this method only when k is at least b.

#### Method 2: marked runs

k = s + 2. The commands are preceded by a mark, bits(4). Repeat:

- c = bits(4). If c is not the mark, write one pixel c.
- If c is the mark, t = bits(k). If t is not 0, write t pixels of the mark color.
- If t = 0: t = bits(k), then c = bits(4); write t + 5 pixels c.

#### Method 3: runs

k = s + 2. Repeat: c = bits(4), t = bits(k); write t + 1 pixels c.

#### Methods 4 and 5: steps

k = s + 2. A current value v starts at 0. Each command changes it, then writes one or more pixels: the color v modulo 16 for method 4,
the color of the rank v for method 5.

| Bits | Meaning |
|---|---|
| 00 | v = v - 1, one pixel |
| 01 | v unchanged, one pixel |
| 10 | v = v + 1, one pixel |
| 110 | v = u, one pixel |
| 1110 then bits(4) | v = these 4 bits, one pixel |
| 1111 then bits(k) = t | v unchanged, t + 2 pixels |

v is kept modulo 256, which matters only for method 5: below 0, it is a rank beyond the list (color 0), and not the end of the list.

The block ends with the byte that holds the last bit of the last tile.

The example uses method 3 with k = 4: the row r of the tile has the plain color r + 1.

Example:

```
block:  01  16 3A 39 BB B8 BA B9 7B 38
result: FF 00 00 FF FF FF 00 00 FF 00 00 FF FF FF 00 00 00 00 00 00 00 00 FF 00 FF 00 FF 00 FF 00 00 FF
```
