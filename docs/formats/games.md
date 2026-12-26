# Formats studied in the games and chips

These formats were described from the code of the games, or from the behavior of the chips. The address of the routine is given with each one.
The formats that need data of the ROM (trees, words, dictionaries) say where it is; it is read from the open file, even when compressing.

They have little in common: Huffman codes, tiles, maps, dialogue, sound, and the data of two chips. The rules below hold for all of them.

## Common rules

**Bits.** All bits are read from the most significant one unless stated otherwise. The bit reservoir holds one byte, and is refilled when a
bit is asked for and none is left, unless stated otherwise. Bytes that come after bits start at the first byte not yet touched: the bits
left in the reservoir are kept for the next bit, or lost at the end of the block.

**Size.** When the size is known, from a header or from `Format2`, decoding ends as soon as the result has that size; what a last command
would write beyond it is ignored. When `Format2` is to give the size, 0 stands for `MaxDataSize`, 65536 at most. When the size is not known,
the end is given by a mark.

**Refused blocks.** The result is empty (size 0) when a block needs bytes after the end of the file, copies bytes that precede the result
(unless the format gives them a value), or would exceed 65536 bytes.

**End of the block.** It is the byte after the last one read, bytes of the reservoir included.

**Usual places** in the ROM are given for a file without a copier header. If the size of the file modulo 0x8000 is 0x200, the library adds
0x200 to them. A position given in `Format2` is used as it is.

**Compression** accepts 1 to 65536 bytes and refuses to write a block longer than 65536 bytes. Some formats have stricter limits:

| Format | Size to compress |
|---|---|
| `SC_DRAGON_SLAYER`, `SC_SECRET_OF_MANA_MAP`, `SC_DRAGON_QUEST_TEXT`, `SC_DRAGON_QUEST_5_TEXT`, `SC_DRAGON_QUEST_5_MAP`, `SC_TRIALS_OF_MANA_TEXT` | multiple of 2 |
| `SC_TALES_TILEMAP` | multiple of 8, 65528 at most |
| `SC_TRIALS_OF_MANA_SPRITES` | multiple of 32, 32736 at most (1023 tiles) |
| `SC_SECRET_OF_MANA_PIECE` | 2 + width x height; sides of 128 cells at most |
| `SC_TRIALS_OF_MANA_PIECE` | 2 + 2 x width x height; width 64 at most, height 255 at most |
| `SC_TRIALS_OF_MANA_BLOCKS` | 2048 exactly |
| `SC_SNES_BRR`, `SC_TRIALS_OF_MANA_XOR` | multiple of 32 |
| `SC_TACTICS_OGRE_3`, `SC_RIVERSE_KIDS` | 65535 at most |
| `SC_SPC7110` | multiple of 8, 16 or 32 (1, 2 or 4 planes) |
| `SC_BREATH_OF_FIRE`, `SC_BREATH_OF_FIRE_2` | multiple of 16 |

## Texts with a dictionary

`SC_FF6_TEXT`, `SC_CHRONO_TRIGGER_TEXT`, `SC_SUPER_MARIO_RPG_TEXT`, `SC_ZELDA_TEXT`, `SC_BREATH_OF_FIRE_TEXT`, `SC_BREATH_OF_FIRE_2_TEXT`
and `SC_FF6_JAPAN_TEXT` share one principle. A text is a sequence of one-byte characters and codes. Some values stand for several
characters, read from a table in the ROM, which must stay open. Decompression replaces them; everything else is kept, so the result still
holds the control codes and the character set of the game. `Format2` = file offset of the table, 0 = usual place.

Decoding repeats these steps:

1. Read a byte *c*. If it is one of the codes followed by a byte, read that byte *a*.
2. If *c* (or *c a*) stands for a word, append the bytes of the word as they are: codes inside it are not replaced, and do not end the text.
3. Otherwise append *c*, then *a* if there is one.
4. Stop if *c* is an end code. It is part of the result. A byte *a* never ends the text and never stands for a word by itself.

| Format | Words | Table | Codes followed by a byte | End |
|---|---|---|---|---|
| `SC_FF6_TEXT` | `80`-`FF`: words 0 to 127 | `$C0:DFA0` (`0x00DFA0`) | `11`, `14`, `16`-`18`, `1C`-`1F` | `00` |
| `SC_FF6_JAPAN_TEXT` | `D8`-`EF`: words 0 to 23 | `$C0:8BB0` (`0x008BB0`) | same | `00` |
| `SC_CHRONO_TRIGGER_TEXT` | `21`-`9F`: words 0 to 126; `12 nn`, *nn* from 08 to 67: word *nn* + 0x17 | `$DE:FA00` (`0x1EFA00`) | `01`-`03`, `12` | `00` |
| `SC_SUPER_MARIO_RPG_TEXT` | `0E`-`17`: words 0 to 9; `1C nn`, *nn* from 10 to 7F: word *nn* | `$E4:9000` (`0x249000`) | `0B`, `0D`, `1C`-`1F` | `00`, `06` |
| `SC_ZELDA_TEXT` | `88`-`E8`: words 0 to 96 | `$0E:C703` (`0x074703`) | `6B`-`6E`, `77`-`7A` | `7F` |
| `SC_BREATH_OF_FIRE_TEXT` | `03 nn`: word *nn* | `$8C:B400` (`0x063400`) | `03`, `07`-`0D` | `01` |
| `SC_BREATH_OF_FIRE_2_TEXT` | `03 nn`: word *nn* | `$E2:DE00` (`0x22DE00`) | `03`, `07`-`0B`, `10`, `11` | `01` |

Except for Final Fantasy VI (American version), whose words are pairs of bytes, the table is a list of `u16`, one per word. "Bank" below is
the block of 64 KB of the file (without its copier header) that holds the table, or 32 KB for `SC_ZELDA_TEXT`:

| Format | Where word *i* is, from entry *i* of the table | Its length |
|---|---|---|
| `SC_FF6_TEXT` | the word itself: bytes 2*i* and 2*i* + 1 of the table | 2 |
| `SC_FF6_JAPAN_TEXT` | offset in the bank | ends before a byte `00` |
| `SC_CHRONO_TRIGGER_TEXT` | offset in the bank | first byte = number of characters |
| `SC_SUPER_MARIO_RPG_TEXT` | distance from the start of the table + 0x100 | ends before a byte `00` |
| `SC_ZELDA_TEXT` | address in the bank, 0x8000 = its first byte | ends where word *i* + 1 starts (the table has 98 entries) |
| `SC_BREATH_OF_FIRE_TEXT` | distance from the start of the table | ends before a byte `03` |
| `SC_BREATH_OF_FIRE_2_TEXT` | offset in the bank, minus 0xD000 (the table is at offset 0xDE00) | first byte = number of characters |

In a word, a code followed by a byte counts as one character, and that byte is never taken for the end of the word. A block that uses an empty
word, a word located before the table (0xE00 bytes before it for Breath of Fire II), or a word that crosses the end of the bank, is refused.

Compression refuses a text without its end code, with something after this code, or one that already holds a word code.

## Formats

### SC_ARDY_HUFFMAN (104)

Routine `$80:F430`.

| Field | Size |
|---|---|
| decompressed size | `u32` |
| number of nodes *n* | `u8` |
| left children, then right children | *n* bytes each |
| left child kinds, then right child kinds: 1 = node, 0 = byte value; most significant bit first, node 0 first | ceil(*n* / 8) bytes each |
| codes, from node 0: 0 = left, 1 = right | up to the decompressed size |

Each byte of the result starts again from node 0: read a bit, take the child of that side; if its kind is "node", go on from the node of that
number, otherwise the child is the byte. Nodes may be in any order. The codes start on a new byte, after the kinds.

Example: `0B 00 00 00 04 41 02 42 44 01 03 43 52 40 C0 4E AC 9C` -> `41 42 52 41 43 41 44 41 42 52 41`

### SC_DRAGON_SLAYER (105)

Routine `$80:F1B5`. Produces 9-bit values, returned as `u16`. The game stores two streams per map: tiles, then attributes.

1. Header: two usual values, 2 bytes each. The first byte is bit 8 (zero or not), the second one the low byte.
2. For each value: `1` + 1 bit = one of the usual values (0 = the first); `0` + 9 bits = any value, `0x1FF` being the end.
3. After each value (not after the end): `0` writes it once more, `1` goes on to the next one.

`0x1FF` can be written as a value only if it is one of the two usual ones.

Example: `01 FF 00 05 CA 03 E8 0B 42 3B FE` -> `05 00 05 00 05 00 01 01 05 00 01 01 01 01 FF 01 23 00`

### SC_SECRET_OF_MANA_TILES (106)

Routines `$C2:24F1`, `$C2:255E`; Trials of Mana `$C2:3B87`.

Groups of one flag byte for eight output bytes. `1` = read a new byte, `0` = repeat the byte written two positions earlier
(0 at the start). That suits tiles, whose planes are interleaved. There is no size and no end mark: give the decompressed
size in `Format2`. The last group may be incomplete.

Example: (`Format2` = 10) `32 11 80 12 40 81` -> `00 00 11 80 11 80 12 80 12 81`

### SC_SECRET_OF_MANA_MAP (107)

Routine `$C2:A069`.

16-bit cells, each one deduced from the previous one (0 at the start), and written as `u16`. The game expects 0xC00 bytes, the default when
`Format2` is 0: two tables of 192 blocks, one per layer. A block is made of 2 x 2 tiles, so it takes four cells.

| Code | Next cell |
|---|---|
| `00` | same |
| `01`, `10` | low byte + 1, low byte - 1, without carry into the high byte |
| `11 00` + 6 bits | + 0 to 63 |
| `11 01` + 6 bits | - 64 to - 1 (the 6 bits minus 64) |
| `11 10` + 4 bits + 6 bits | new attributes *a*, then - 32 to + 31 (the 6 bits are a signed number) |
| `11 11` + 16 bits | new cell, most significant bit first |

Attributes *a*: from 0 to 7, bits 10 to 12 of the cell (palette) become *a*; from 8 to 15, bits 13 to 15 (priority and flips) become *a* -
8. The additions are made on the whole cell, modulo 65536, after the change of attributes.

Example: (`Format2` = 16) `C4 1B 20 E3 03 B3 FF 12 34 00` -> `10 00 11 00 10 00 30 00 30 0C 2F 8C 34 12 34 12`

### SC_TALES_TILEMAP (108)

Routine `$C9:D974`.

The game puts these blocks **inside** `SC_TALES_OF_PHANTASIA` blocks. Decompress the outer block first, then open the
result with `SolarOpenRAMFile` and decompress it again.

1. `u16` *size* in bytes, multiple of 8, not 0.
2. One 2-bit code per group of four cells, padded to a byte: ceil(*size* / 32) bytes.
3. Low bytes of the cells, group after group: code 0 = one byte *a*: `a, a+1, a+16, a+17`; 1 = one byte: `a, a, a, a`; 2 = two bytes:
   `a, a+1, b, b+1`; 3 = four bytes. Sums are modulo 256.
4. High bytes of all cells, as pairs "value, count", until every cell has one. A count of 0, or one that goes past the last cell, is refused.

The result is made of `u16` cells.

Example: `20 00 1B 10 00 30 34 01 07 03 02 04 08 08 08` ->
`10 04 11 04 20 04 21 04 00 04 00 04 00 04 00 04 30 08 31 08 34 08 35 08 01 08 07 08 03 08 02 08`

### SC_TRIALS_OF_MANA_SPRITES (109)

Routine `$C2:397E`. A 16-bit header (`u16`), then the tiles, 4bpp in the result:

| Bits | Meaning |
|---|---|
| 0-9 | number of 4bpp tiles |
| 10-12 | ignored |
| 13-14 | planes present: 0 or 1 = four, 2 = two, 3 = three |
| 15 | the present bytes are packed as in `SC_SECRET_OF_MANA_TILES` |

Only the present bytes of each tile of 32 are in the block: all of them; bytes 0 to 15 (two planes); or 0 to 15 and the even ones from 16 to
30 (three planes). When bit 15 is set, there is one flag per present byte, and `0` repeats the *present* byte two places earlier: absent
bytes do not count.

Missing planes are filled with 0, or with 0xFF when `Format2` has bit 0 (plane 2, even bytes) or bit 1 (plane 3, odd bytes) set; this is how
the game selects another part of the palette.

Example: (`Format2` = 2; three planes, packed) `01 80 88 10 38 88 7C FE C8 00 FF 01 88 03 07` ->
`10 00 10 00 38 00 38 00 7C 00 7C 00 FE 00 FE 00 00 FF 00 FF 01 FF 01 FF 03 FF 03 FF 07 FF 07 FF`

### SC_SECRET_OF_MANA_PIECE (110)

Routine `$C0:CC9D`.

A map is a list of rectangular pieces placed on two layers. Each piece is one block. Decompressed form: width, height,
then one byte per cell, row by row (the number of a 16x16 block, always below 0xC0).

The block starts with two bytes: (width - 1) x 2 and (height - 1) x 2. If bit 0 of either is set, small pictures called
stamps follow: one byte (height - 1, width - 1: 4 bits each), then commands, up to a byte >= 0xF8; 0xFF ends the last
stamp. The commands of the piece come next. "Above" means in the row above.

| Byte | Meaning |
|---|---|
| `00`-`BF` | this cell |
| `C0`-`DF` | the cell found 1 to 4 cells back (bits 3-4), written 1 to 8 times (bits 0-2) |
| `E0 n` | copy 1 to 128 cells (bits 0-6 of *n*) from one row above, or two (bit 7) |
| `E1`-`E7` | copy 2 to 8 cells from the row above |
| `E8`-`EF n` | copy 1 to 128 cells from 1 to 16 cells back; bits 0-2 of the command, then bit 7 of *n*, give the distance minus 1 |
| `F0 n` | 1 to 128 cells, each one more than the previous one, or one less (bit 7) |
| `F1`-`F7` | 2 to 8 cells, each one more than the previous one |
| `F8`-`FF` | leave this cell; stamp 0 to 7 will be laid here once the piece is complete |

Counts and distances are stored minus 1. Rows follow one another without a gap, so a command may run over several rows. A copy works cell by
cell and may overlap what it writes. Cells before the first one read as 0, sums are modulo 256, and a command that goes past the last cell
stops there.

Stamps:

- They are numbered from 0 in the order of the block, 8 at most. To find where they end, read the byte of dimensions, then every byte,
  parameters included, up to the first one >= 0xF8. If it is not 0xFF, the next stamp starts right after it.
- A stamp is unpacked with the same commands, its own width, and its own cells only, until its width x height cells are done.
- Once the piece is complete, the stamps are laid in the order in which their commands were met: the cell of the command is the top left
  corner of the stamp, and what goes beyond the piece is cut. Every cell of the stamp replaces the one of the piece.
- A stamp may hold `F8`-`FF` too: they are added at the end of the list. A piece may lay 64 stamps at most.
- A cell left by `F8`-`FF` holds 0 for the commands that copy it. Inside a stamp, it holds what the previous stamp put at the same index
  (0 for the first one), because the same buffer is used again.

Compression never uses stamps: only 14 of the 877 entries of the table lead to a piece that has some. The routine steps back one row at most
when it copies, so compression only uses distances that stay on the current row and the one above. One piece of the game, at `0x0D5465`,
breaks this rule in a stamp two cells wide: the game shows two other cells there, the library follows the data.

Example: `08 04 01 F3 E3 06 09 C1 01 02` -> `05 03 01 02 03 04 05 01 02 03 04 06 09 09 09 01 02`

With a stamp: `05 02 11 01 F1 04 FF F8 10 C1 20 C1` -> `03 02 01 02 10 03 04 20`

### SC_TRIALS_OF_MANA_LZSS (111)

Routine `$FD:8825`.

A flag byte (least significant bit first) for eight items: `1` = one byte; `0` = two bytes `aaaaaaaa xbbbllll`, a copy of
*l* + 3 bytes from address `bbb aaaaaaaa` of a 2 KB ring buffer; bit *x* is ignored. The buffer is full of zeros and is written from 0x7EE on.

In other words, the distance is (position - 18 - address) modulo 2048, or 2048 if this is 0, and bytes before the result are 0.

The block ends with its last byte, and its size is only stored in the table of the game: give the **compressed** size in
`Format2`. A copy whose second byte is the last of the block is not executed, so a final copy is followed by one more byte. Decoding thus
stops:

- before an item, when all the bytes of the block have been read, even if flags are left;
- after a flag `0`, when two bytes or less are left. The end of the block is then the given size.

With `Format2` = 0, decoding goes on up to `MaxDataSize`, without this rule about the last copy.

Example: (`Format2` = 10) `17 41 42 43 EE 73 58 EE 73 00` -> `41 42 43 41 42 43 41 42 43 58 41 42 43 41 42 43`

### SC_TRIALS_OF_MANA_PIECE (112)

Routine `$C2:4527`.

Width (1 to 64) and height, one byte each, then the commands. Decompressed form: width, height, then 16-bit cells (`u16`): the number of a
16x16 block, bit 14 = horizontal flip, bit 15 = vertical flip. In `qn`, *q* (high half) and *n* are 1 to 16, stored minus 1.

| Byte | Meaning |
|---|---|
| `00`-`F7` | this cell, not flipped |
| `F8 b`, `F9 b`, `FA b` | cell *b*, flipped horizontally, vertically, or both |
| `FB qn` | the cell found *q* cells back, written *n* times |
| `FC` | nothing |
| `FD qn` | copy *n* cells from *q* rows above |
| `FE qn` | copy *n* cells from *q* cells back |
| `FF n` | 1 to 128 cells (bits 0-6, stored minus 1), each one more than the previous one, or one less (bit 7) |

As in `SC_SECRET_OF_MANA_PIECE`, commands run from one row to the next, copies may overlap what they write, cells before the first one read
as 0, and a command stops at the last cell. `FF` adds to the whole 16-bit cell, flips included. The block ends when width x height cells are
done.

Example: `04 02 20 21 22 F8 22 FD 02 F9 05` -> `04 02 20 00 21 00 22 00 22 40 20 00 21 00 22 00 05 80`

### SC_TRIALS_OF_MANA_BLOCKS (113)

Routine `$C2:418D`.

256 blocks of 2 x 2 tiles, in the tilemap format of the console: 1024 `u16`, 2048 bytes. First the tile numbers, block after block, four
numbers *t0* to *t3* each. Bits 2 and 3 of the first byte *h* give their form:

| Form | Bytes after *h* | Tile numbers |
|---:|---|---|
| 0 | *v*, *a0*, *a1*, *a2*, *a3* | the two high bits of *t0* to *t3* are in *v*, those of *t0* in bits 6-7; the low bytes are *a0* to *a3*. The other bits of *h* are ignored |
| 1 | *a*, *d1*, *d2*, *d3* | *t0* = *a* + 256 x (bits 0-1 of *h*); *tk* = *t0* + *dk*, signed bytes. Bits 4-7 of *h* are ignored |
| 2, 3 | *a* | *t0* as in form 1; *tk* = *t0* + the differences of pattern *p* = bits 4-7 of *h* |

The three differences of each pattern:

| *p* | Form 2 | Form 3 | *p* | Form 2 | Form 3 |
|---:|---|---|---:|---|---|
| 0 | 33, 16, 49 | 1, 16, 17 | 8 | 1, 1, 2 | 0, 1, 1 |
| 1 | -31, 16, -15 | 0, 0, 0 | 9 | 145, 160, 161 | 1, 18, 19 |
| 2 | 1, -14, -13 | 1, 2, 3 | 10 | -1, 2, 1 | 5, 16, 21 |
| 3 | 1, 32, 33 | 1, 4, 5 | 11 | 1, 6, 7 | -5, 16, 11 |
| 4 | 1, 12, 13 | -1, 16, 15 | 12 | -146, 16, 17 | 1, 8, 9 |
| 5 | -3, 16, 13 | 0, 16, 16 | 13 | 1, 1, 0 | 1, -16, -15 |
| 6 | 16, 0, 16 | 1, 0, 1 | 14 | 1, 7, 8 | 1, -4, -3 |
| 7 | 1, 14, 15 | 1, -38, -37 | 15 | 3, 16, 19 | 1, -18, -17 |

Then the attributes of the 1024 cells: bits 2 to 7 of a byte are those of the high byte of a cell, for 1, 2, 4 or 8 cells
(bits 0 and 1: 0 to 3). They are combined with the tile numbers by OR. Runs go on from one block to the next, and stop at the last cell.

Tile numbers are kept on 16 bits: a difference that leaves the 10 bits of a tile number would spill over the attributes. The library
never writes such a block.

Example: `0C 40` 256 times, then `1F` 128 times -> `40 1C 41 1C 50 1C 51 1C` 256 times (pattern 0 of form 3, attributes `1C`)

### SC_SNES_BRR (114)

Decoded by the sound chip.

Each block of 9 bytes gives 16 samples. Header `ssssffle`: *s* = shift, *f* = filter, *l* = the sound loops, *e* = last block.
Then 16 signed 4-bit values, high half first. Decompressed form: signed 16-bit samples, little-endian, always even.

A sample is the 4-bit value shifted by *s*, plus a prediction from the two previous samples:

| Filter | Prediction |
|---:|---|
| 0 | none |
| 1 | 15/16 of the previous sample |
| 2 | 61/32 of the previous one, minus 15/16 of the one before |
| 3 | 115/64 of the previous one, minus 13/16 of the one before |

These fractions are only approximations. The exact computation uses integers and arithmetic shifts (`>>` rounds down, also for negative
numbers). *p* is the previous sample of the result, *o* the one before; both are 0 at the start, and they go on from block to block.

1. Value, with *q* from -8 to 7: *v* = (*q* << *s*) >> 1 if *s* <= 12; for *s* = 13 to 15, *v* = -2048 if *q* < 0, 0 otherwise.
2. Prediction, with *r* = *o* >> 1:

   | Filter | Added to *v* |
   |---:|---|
   | 0 | 0 |
   | 1 | (*p* >> 1) + ((-*p*) >> 5) |
   | 2 | *p* - *r* + (*r* >> 4) + ((-3 x *p*) >> 6) |
   | 3 | *p* - *r* + ((-13 x *p*) >> 7) + ((3 x *r*) >> 4) |

3. The sum is limited to -32768..32767, then doubled, keeping 16 bits: the doubling may overflow and change the sign.

Decoding ends after the block whose bit *e* is set, or at 65536 bytes. Bit *l* has no effect on the result.

- **Compression loses information**, as it does on any tool for this console. It gives back samples that come from this
  format without loss, unless the sound starts with a filter; the nearest result is kept otherwise.
- `Format2` when compressing: 0 = no loop; *n* + 1 = the sound loops to block *n*. That block then uses filter 0. The game
  stores the loop address elsewhere.
- `Format2` when decompressing: number of blocks to skip, to read a sound longer than 64 KB in several calls. They are decoded, since the next
  ones depend on them, but not written.

Example: `87 17 F0 23 5E 80 00 12 34` -> `00 01 F0 07 70 06 08 06 A6 07 2A 0A 86 0E 9C 0B E2 02 B2 02 86 02 5C 02 36 03 02 05 B0 07 34 0B`

### SC_TACTICS_OGRE_3 (115)

Routine `$81:F7CC`.

The blocks are small, so they do not look for repetitions in themselves: copies come from a dictionary, common to all the
blocks of a table. Its file offset must be given in `Format2`, and the ROM must be open even for `SolarRecompress`. The
dictionary of each table is in the [list of the game](../games/tactics_ogre_dictionary_blocks.md).

Dictionary: method (`u8`), number of length bits *s* (`u8`, 1 to 7), then for methods 0 to 2 the decompressed size of every block (`u16`,
not 0), then the data. With methods 3 and 4, each block starts with its own size (`u16`, not 0). From 5 on, the block ends with a zero byte.

A copy takes two bytes, high byte first: length - 3 on *s* bits, then the position in the data of the dictionary, on the bits that are left:
15 - *s* with methods 0 and 3, whose bit 15 is always 0, and 16 - *s* with the others.

| Method | Block |
|---|---|
| 0, 3 | `1nnnnnnn`: *n* + 1 bytes follow; `0`: a copy, on the other 15 bits |
| 1, 4 | one flag byte for eight items, most significant bit first: `1` = one byte, `0` = a copy |
| 2, 5 and up | `lllllccc`: *l* bytes, then *c* copies (two bytes each) |

Decoding ends when the size is reached. A command that would go past it makes the block refused, as does a copy that reads past the end of
the file. With method 2, a zero byte is refused.

With methods 0 to 2, only data of the size written in the dictionary can be compressed. Methods 2, 5 and up are in the code of the
game, but no known table uses them.

Example: with the dictionary `04 04 41 42 43 44 45 46 47 48 49 4A` (method 4, *s* = 4): `0B 00 50 10 01 2D 20 05 21` ->
`42 43 44 45 2D 46 47 48 49 4A 21`

### SC_FF6_TEXT (116)

Final Fantasy VI, American version; routine `$C0:8088`. See [Texts with a dictionary](#texts-with-a-dictionary): bytes `80` to `FF` are 128
pairs of characters.

Example: if the table starts with `41 42 43 43`: `81 80 14 80 42 00` -> `43 43 41 42 14 80 42 00`

### SC_CHRONO_TRIGGER_TEXT (117)

American version; routine `$C2:58DD`. See [Texts with a dictionary](#texts-with-a-dictionary). `12 nn` stands for the same word as the byte
*nn* + 0x38; it is kept as it is when *nn* is below 8, and refused above 0x67.

Example: if words 0 and 1 are stored as `02 C0 C1` and `02 C2 01 05`: `21 22 03 21 C5 00` -> `C0 C1 C2 01 05 03 21 C5 00`

### SC_SUPER_MARIO_RPG_TEXT (118)

American version; routine `$C0:60FF`. See [Texts with a dictionary](#texts-with-a-dictionary). `1C nn` is kept as it is when *nn* is below
0x10, and refused above 0x7F.

Example: if word 0 is `61 62 63` and word 0x10 is `64 65 66 67`, each followed by `00`: `0E 20 1C 10 0D 0E 06` ->
`61 62 63 20 64 65 66 67 0D 0E 06`

### SC_ARDY_ZERO (119)

Routines `$80:FA6D`, `$80:FAC0`.

The size of the whole block, header included, as a `u32`. Then a byte other than zero is copied, and a zero byte is
followed by the number of zeros to write (0 = 256). The block ends when the given size has been read. A block of 4 bytes or less is refused.

`$80:FAC0`, used once for the 47968 bytes of tiles at `$86:8000`, leaves out the very last byte when it is not a zero;
the library writes it.

Example: `0E 00 00 00 01 02 00 04 03 00 01 04 00 02` -> `01 02 00 00 00 00 03 00 04 00 00`

### SC_SHADOWRUN_TEXT (120)

Routine `$80:FE69`.

A text is a sequence of Huffman codes, ended by character `0A`. The tree, shared by all texts, is read from the ROM, which must stay
open. `Format2` = file offset of the tree, 0 = usual place (`$9D:8000`, `0x0E8000`).

A node is two `u16`, for bit 0 and bit 1. The root is at the start of the tree. Bit 15 clear: distance in bytes of the next node from the
start of the tree. Bit 15 set: leaf; the high byte (7 bits) is a character, and the low byte (7 bits) a second one unless it is 0. Texts
start on a byte.

The text ends as soon as one of the characters written is `0A`; if it is the first one of a leaf, the second one is not written. `0A` is
part of the result.

Compression uses the tree of the ROM and picks the best mix of one-character and two-character leaves. It refuses a text without its
final `0A`, or with a character missing from the tree. A text must not cross the end of a bank: the game does not follow it.

To compress all the texts again, `SolarPackShadowrunTexts` is better: it makes a new tree for them, so any character from `01` to `7F` can be
used. A character always follows the shortest mix of leaves, the pairs that deserve a leaf are searched for a few seconds, and a text can start
in the last bytes of another one when their bits are the same: the game only knows the address of the first byte. Its result starts with the
tree, and goes to the start of a 32 KB bank.

Example: with the tree `00 E1 04 00 62 E1 08 00 00 8A 00 E2` (`0` = `61`, `10` = `61 62`, `110` = `0A`, `111` = `62`): `96` ->
`61 62 61 61 62 0A`

### SC_RIVERSE_KIDS (121)

Source file `LZEXT.ASM`.

| Field | Size |
|---|---|
| `4C 5A` ("LZ") | 2 |
| decompressed size | `u16` |
| compressed size, without this header; the game skips it | `u16` |
| data | |

Bits are read from bytes placed among the data; the first one is right after the header, and the next one is read as soon as the previous
one is used up, thus before the bytes that belong to the code just read.

| Bits | Meaning |
|---|---|
| `1` | one byte as it is |
| `00` *ll* | copy *ll* + 2 bytes; one byte = 256 - distance |
| `01` | `u16`: top 3 bits = length - 2, low 13 bits = 0x2000 - distance; if the top 3 bits are 0, one more byte = length - 2, or 0 = end |

Decoding goes on up to the end code, but nothing is written beyond the decompressed size.

Example: `4C 5A 18 00 0E 00 D8 41 42 FE DF 2D B4 F5 F3 FF 21 00 00 00` ->
`41 42 41 42 41 42 41 42 41 42 2D 41 42 41 42 41 42 41 42 41 42 41 42 21`

### SC_SDD1 (122)

S-DD1 chip.

The chip unpacks while the console copies, so the game never sees the compressed bytes. Nothing tells the size: give it in `Format2` (0 =
`MaxDataSize`). The pixels are coded bit by bit, each bit being predicted from its neighbours; the mistakes are coded by run lengths (Golomb
codes).

**Header.** The first 4 bits of the block: `ppnn`. *p* chooses how the bits are shared between planes, *n* which neighbours predict them.
The codes follow at once, in the same bit reservoir.

**Order of the bits.** Let *i* be the number of bits decoded so far.

| *p* | Data | Plane of bit *i* | Where the bit goes |
|---:|---|---|---|
| 0 | 2bpp tiles | *i* mod 2 | bytes in pairs, see below |
| 1 | 8bpp tiles | *i* mod 2 + 2 x (floor(*i* / 128) mod 4) | same |
| 2 | 4bpp tiles | *i* mod 2 + 2 x (floor(*i* / 128) mod 2) | same |
| 3 | one byte per pixel | *i* mod 8 | one byte at a time, bit 0 first |

For *p* = 0 to 2, two bytes are decoded together: bit 7 of the first, bit 7 of the second, bit 6 of the first, and so on down to bit 0 of
the second. If the size is odd, the last pair is decoded in full and its second byte is dropped.

**Context.** For each of the 8 planes, keep its previous bits in a number *H*, all 0 at the start: after each bit, *H* = 2 x *H* + bit. Bit
0 of *H* is thus the pixel on the left, bit 7 the one above, bit 6 the one above and to the right, bit 8 the one above and to the left. The
number of the context, 0 to 31, is made of these bits:

| *n* | Bit 4 | Bit 3 | Bit 2 | Bit 1 | Bit 0 |
|---:|---|---|---|---|---|
| 0 | bit 0 of the plane number | *H* bit 8 | *H* bit 7 | *H* bit 6 | *H* bit 0 |
| 1 | same | *H* bit 8 | *H* bit 7 | 0 | *H* bit 0 |
| 2 | same | 0 | *H* bit 7 | *H* bit 6 | *H* bit 0 |
| 3 | same | *H* bit 8 | *H* bit 7 | *H* bit 1 | *H* bit 0 |

**State of a context.** Each context has a likely value (0 at the start) and a state (0 at the start). The state gives the code *k* used to
read the bit, and the next states:

| State | *k* | likely | unlikely | State | *k* | likely | unlikely | State | *k* | likely | unlikely |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 0 | 25 | 25 | 11 | 2 | 12 | 10 | 22 | 6 | 23 | 21 |
| 1 | 0 | 2 | 1 | 12 | 2 | 13 | 11 | 23 | 7 | 24 | 22 |
| 2 | 0 | 3 | 1 | 13 | 3 | 14 | 12 | 24 | 7 | 24 | 23 |
| 3 | 0 | 4 | 2 | 14 | 3 | 15 | 13 | 25 | 0 | 26 | 1 |
| 4 | 0 | 5 | 3 | 15 | 3 | 16 | 14 | 26 | 1 | 27 | 2 |
| 5 | 1 | 6 | 4 | 16 | 3 | 17 | 15 | 27 | 2 | 28 | 4 |
| 6 | 1 | 7 | 5 | 17 | 4 | 18 | 16 | 28 | 3 | 29 | 8 |
| 7 | 1 | 8 | 6 | 18 | 4 | 19 | 17 | 29 | 4 | 30 | 12 |
| 8 | 1 | 9 | 7 | 19 | 5 | 20 | 18 | 30 | 5 | 31 | 16 |
| 9 | 2 | 10 | 8 | 20 | 5 | 21 | 19 | 31 | 6 | 32 | 18 |
| 10 | 2 | 11 | 9 | 21 | 6 | 22 | 20 | 32 | 7 | 24 | 22 |

**Codes.** There are 8 codes, *k* = 0 to 7. A word of code *k* describes a run of bits:

| Word | Meaning |
|---|---|
| `0` | 2^*k* likely bits |
| `1` + *k* bits, the **least** significant one first, giving *v* | 2^*k* - 1 - *v* likely bits, then an unlikely one |

All the contexts whose state uses code *k* share the same current word. To decode a bit:

1. Take *k* from the state of the context. If the current word of code *k* is used up (it is at the start), read a new one.
2. Take the next bit described by this word: likely or unlikely. The result is the likely value of the context, or its opposite.
3. If that was the last bit of the word, change the state of **this** context (and of no other one that used the word): the column "likely" if
   the bit was likely, "unlikely" otherwise. In the second case, if the state was 0 or 1 before the change, the likely value of the
   context is inverted too.

When a word ends with an unlikely bit, that bit is its last one; its last likely bit does not change any state.

Compression tries the 16 headers and keeps the smallest block. When a word is not finished at the end of the data, it writes `0`.

Example: (`Format2` = 16) `00 6C 1F 08 0B 26 34 20` -> `18 00 3C 00 7E 00 FF 00 FF 00 7E 00 3C 00 18 00`

### SC_SPC7110 (123)

SPC7110 chip.

`Format2` = mode + 4 x decompressed size. Modes 0, 1 and 2 give 1, 2 and 4 planes, mode 3 is refused; size 0 = `MaxDataSize`. The mode is
not in the block: it is in the directory read by the chip. The block has no header.

An adaptive arithmetic coder with 53 states. A pixel is predicted from the one before it and two of the row above, and the colours used
recently are tried first. Everything below goes on from one tile to the next: nothing is reset before the end of the block.

**Arithmetic decoder.** It holds a width *W*, 256 at the start, and a value *V*, at the start the first two bytes of the block, the first
one being the high one. It also counts the doublings. Bytes missing after the end of the file read as 0, two at most.

Each context has a state (0 at the start) and a likely value (0 at the start). The state gives a width *U* and two next states:

| State | *U* | likely | unlikely | State | *U* | likely | unlikely | State | *U* | likely | unlikely |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 0x5A | 1 | 1 | 18 | 0x02 | 5 | 35 | 36 | 0x03 | 37 | 34 |
| 1 | 0x25 | 2 | 6 | 19 | 0x5A | 20 | 20 | 37 | 0x02 | 38 | 35 |
| 2 | 0x11 | 3 | 8 | 20 | 0x48 | 21 | 39 | 38 | 0x02 | 5 | 36 |
| 3 | 0x08 | 4 | 10 | 21 | 0x3A | 22 | 40 | 39 | 0x58 | 40 | 39 |
| 4 | 0x03 | 5 | 12 | 22 | 0x2E | 23 | 42 | 40 | 0x4D | 41 | 47 |
| 5 | 0x01 | 5 | 15 | 23 | 0x26 | 24 | 44 | 41 | 0x43 | 42 | 48 |
| 6 | 0x5A | 7 | 7 | 24 | 0x1F | 25 | 45 | 42 | 0x3B | 43 | 49 |
| 7 | 0x3F | 8 | 19 | 25 | 0x19 | 26 | 46 | 43 | 0x34 | 44 | 50 |
| 8 | 0x2C | 9 | 21 | 26 | 0x15 | 27 | 25 | 44 | 0x2E | 45 | 51 |
| 9 | 0x20 | 10 | 22 | 27 | 0x11 | 28 | 26 | 45 | 0x29 | 46 | 44 |
| 10 | 0x17 | 11 | 23 | 28 | 0x0E | 29 | 26 | 46 | 0x25 | 24 | 45 |
| 11 | 0x11 | 12 | 25 | 29 | 0x0B | 30 | 27 | 47 | 0x56 | 48 | 47 |
| 12 | 0x0C | 13 | 26 | 30 | 0x09 | 31 | 28 | 48 | 0x4F | 49 | 47 |
| 13 | 0x09 | 14 | 28 | 31 | 0x08 | 32 | 29 | 49 | 0x47 | 50 | 48 |
| 14 | 0x07 | 15 | 29 | 32 | 0x07 | 33 | 30 | 50 | 0x41 | 51 | 49 |
| 15 | 0x05 | 16 | 31 | 33 | 0x05 | 34 | 31 | 51 | 0x3C | 52 | 50 |
| 16 | 0x04 | 17 | 32 | 34 | 0x04 | 35 | 33 | 52 | 0x37 | 43 | 51 |
| 17 | 0x03 | 18 | 34 | 35 | 0x04 | 36 | 33 |  |  |  |  |

To decode a bit with a context:

1. *S* = *W* - *U*.
2. If *V* < 256 x *S*, the bit is the likely value, and *W* = *S*. Otherwise it is the opposite, *V* = *V* - 256 x *S*, and *W* = *U*.
3. If *W* < 128, the context goes to its next state: column "likely" or "unlikely", according to step 2. If *W* >= 128, the state does not
   change.
4. While *W* < 128: *W* = 2 x *W* and *V* = 2 x *V*; after every eighth doubling since the start of the block, add the next byte of the
   block to *V*.
5. If the bit was unlikely and *U* is above 0x55 (*U* of the old state, thus 0x5A, 0x58 or 0x56), invert the likely value of the context.

**Contexts.** There are 5 sets of 15 contexts, all in state 0 at the start. Below, `ctx(set, index)`.

**Pixels.** Tiles of 8 x 8 pixels are decoded row by row, from left to right. In the result a tile takes 8 bytes (one plane), 16 (two) or 32
(four), planes being interleaved in pairs as usual: byte 2*y* + (*p* mod 2) + 16 x floor(*p* / 2) for row *y* of plane *p*, byte *y* with
one plane; bit 7 is the pixel on the left. **The high bit of a pixel goes to plane 0**, its low bit to the last plane.

*One plane.* The pixel at column *x* is compared with the one decoded 16 pixels earlier, thus two rows above (in the previous tile for rows
0 and 1; 0 if there is none). Decode a bit *e* that tells whether they differ: the pixel is *e* XOR the earlier one. The context depends on
*x* and on the bits *e* of the same half row: let *b* = 2^(*x* mod 4), and *r* the last *x* mod 4 bits *e*, the most recent one in bit 0 (0
when *x* mod 4 = 0). It is ctx(0 if *x* < 4, 1 otherwise; *b* + *r* - 1).

*Two or four planes.* Let *P*(1) be the last pixel decoded, *P*(2) the one before, and so on (0 before the first one).

1. Neighbours: *A* = *P*(1) with four planes, but *P*(2) with two planes; *B* = *P*(8); *C* = *P*(9).
2. *D* = 0 if *A* = *B* = *C*; 1 if only *B* = *C*; 2 if only *A* = *C*; 3 if only *A* = *B*; 4 if they are all different.
3. The list of recent colours has 16 entries, 0 to 15 in this order at the start of the block. Move *A* to its front (the entries before it
   go down one place).
4. Make a copy of this list, for this pixel only. In the copy, move *C* to the front, then *B*, then *A*.
5. Decode the rank *R* of the pixel in the copy, high bit first, on 2 or 4 bits. For bit number *j* (0 for the first one), *R* being the
   number made of the bits already decoded (0 at first), use ctx(*set*, 2^*j* + *R* - 1). With two planes, *set* = *D*. With four planes,
   *set* = *D* if *j* >= 2 and *R* <= 1, 0 otherwise.
6. The pixel is entry *R* of the copy.

**End.** Decoding stops at the given size; the last tile is always decoded in full. The decoder is then up to two bytes ahead. The library
gives back the last byte read, *L*, if the block would give the same pixels whatever its value: with *n* = number of doublings modulo 8,
when *V* >= *L* x 2^*n* and *V* - *L* x 2^*n* + 256 x 2^*n* <= 256 x *W*. This position may be useful to find the next block, but the chip
does not need it.

Example: (`Format2` = 65: two planes, 16 bytes) `0D C6 0F EA E9 22 F3 69 CB 7A 7F DF D2 84 C8` ->
`18 00 3C 18 7E 3C FF 7E FF 7E 7E 3C 3C 18 18 00`

### SC_MEGA_MAN_X2 (124)

Routine `$80:B25E`.

Groups of one flag byte, most significant bit first, for eight items. `0` = a byte; `1` = two bytes `llllllhh dddddddd`: copy(*hd*, *l*),
where the distance *hd* has 10 bits (*h* = the two high ones) and the length *l* is 0 to 63, both stored without any bias. A distance of 0
is refused. There is no end mark: give the decompressed size in `Format2`.

Example: (`Format2` = 20) `05 41 42 43 44 45 28 05 2D 10 09` -> `41 42 43 44 45 41 42 43 44 45 41 42 43 44 45 2D 43 44 45 41`

### SC_ZELDA_TEXT (125)

A Link to the Past, American version; routine `$0E:C4E2`. See [Texts with a dictionary](#texts-with-a-dictionary): bytes `88` to `E8` stand
for 97 words, and a word ends where the next one starts, so the table has one more address. Bytes `E9` to `FF` are kept as they are. `7F`
ends a message.

Example: if words 0 and 1 are `10 11 12` and `13 14`: `88 05 89 6B 88 7F` -> `10 11 12 05 13 14 6B 88 7F`

### SC_DRAGON_QUEST_TEXT (126)

Routines: Dragon Quest III `$C1:B024`, Dragon Quest VI `$C0:2BD4`.

All messages form one stream of bits, and the game keeps the position of one message in eight. A message may therefore start in the
middle of a byte. `Format2` = first bit (0 to 7, 0 = most significant) + 8 for Dragon Quest VI + 16 x number of messages (0 = 1).
When putting a text back, keep the bits before the first one and those after the last one.

The tree is in the ROM, which must stay open, even for `SolarRecompress`: one table of `u16` for bit 0, another one for bit 1.

| | Bit 0 | Bit 1 | Root |
|---|---|---|---|
| Dragon Quest III | `$C1:59D3` (`0x0159D3`) | `$C1:61A7` (`0x0161A7`) | `7D2` |
| Dragon Quest VI | `$C1:67BE` (`0x0167BE`) | `$C1:700E` (`0x01700E`) | `84E` |

A node is a distance in bytes, the same in both tables: read a bit, then the `u16` at this distance in the table of that bit. Bit 15 of the
word set: its other bits are the next node, which cannot be beyond the root; clear: it is a character, returned as a `u16`, and the next one
starts again from the root. `00AC` and `00AE` end a message; they are part of the result. The next message follows at the next bit.

Example: (`Format2` = 34: Dragon Quest III, from bit 2, two messages) if, at the root, the table of bit 0 holds `0123` and that of bit 1
`8010`, and at distance `10` they hold `00AC` and `0124`, the codes are `0` = `0123`, `10` = `00AC`, `11` = `0124`: `1A E0` ->
`23 01 24 01 23 01 AC 00 24 01 AC 00`

### SC_DRAGON_QUEST_5 (127)

Routines `$01:C51B`, `$1F:D33C`.

`00`-`7F` = 1 to 128 bytes copied as they are; `81`-`FF` = the next byte, 2 to 128 times (low 7 bits + 1); `80` = end. The routine of the
monsters gives another meaning to `7F`: the rest is at the start of the next bank. Use `Format2` = 1 for those blocks. When compressing with
1, the library never writes `7F`, so the block must fit in one bank.

Banks have 32 KB (0x8000 bytes of the file, without its copier header). The next bank is the one after the bank that holds `7F`.

Example: `01 01 02 84 03 01 04 05 82 06 80` -> `01 02 03 03 03 03 03 04 05 06 06 06`

### SC_TRIALS_OF_MANA_TEXT (253)

Routines `$C0:0884` to `$C0:2D49`. A text is a sequence of Huffman codes, most significant bit first; each symbol is a character, a word of
a dictionary, or the end. The result is made of `u16` characters, 0 to 0x3FF, without the end mark. The trees and the words are in one bank
of 64 KB of the ROM, which must stay open. `Format2` = file offset of this bank, 0 = usual place (`$F8:0000`, `0x380000`); all addresses
below are offsets in it.

**Table**, at `0x9800`: `u16` addresses.

| Entry | Address of |
|---|---|
| 0, 1 | parts L and H of the tree of the texts |
| 2, 3 | parts L and H of the tree of the words |
| *i* >= 4 | word *i* |

The table ends where the data of entry 0 starts: it has (entry 0 - 0x9800) / 2 entries, 4 at least and 4096 at most.

**Part of a tree**, with *n* leaves (1 to 256):

| Offset | Content |
|---|---|
| 0 | ignored |
| 1 | *n* - 1 |
| 2*k*, for each node *k* = 1 to *n* - 1 | two bytes: *s0* for bit 0, *s1* for bit 1 |
| 2*n* + *m*, for each leaf *m* = 0 to *n* - 1 | one byte: its value |

Start from node 1. At node *k*, read a bit, and go to *k* + 1 + *s0* or *k* + 1 + *s1*. If this number is below *n*, it is another node;
otherwise it is leaf *m* = number - *n*. If *n* is 1, there is no node: leaf 0 is reached at once, without reading a bit.

**Symbol.** Read a leaf of part L, of value *v*:

| *v* | Meaning |
|---|---|
| 0 | end |
| 16 to 255 | character *v* |
| 1 to 15 | the code goes on: read a leaf of part H, of value *w*, and take the number *z* = 256 x *v* + *w* |

| *z* | Meaning |
|---|---|
| 0x100 to 0x3FF | character *z* |
| 0x400 to 0x40F | character *z* - 0x400 (0 to 15) |
| 0x410 to 0xFFF | word *z* - 0x40C |

**Words.** A word starts on a byte at its address, and is coded like a text, up to the end symbol, but with the second tree (entries 2 and
3). It may contain other words, which are expanded in the same way. A block that uses a word which contains itself, or whose number is not
in the table, is refused.

The text ends with the end symbol, and the next text starts on the next byte.

Example: if the bytes at `0x9800` are `0A 98 16 98 0A 98 16 98 19 98` (table: part L at `0x980A`, part H at `0x9816`, twice; word 4 at
`0x9819`), `00 03 00 01 01 02 02 03 61 62 04 00` (part L: four codes of 2 bits, for `61`, `62`, `04` and the end), `00 00 10` (part H: only
leaf, `10`) and `1C` (word 4: `61 62`), then `1B`, which reads `61`, `62`, word 4, end -> `61 00 62 00 61 00 62 00`

### SC_TRIALS_OF_MANA_SCRIPT (254)

Routines `$C4:3105` to `$C4:4270`. A script is a sequence of bytes, compressed with the same principle as the texts, in which the dialogues
are texts already compressed as in `SC_TRIALS_OF_MANA_TEXT`. The library undoes both. `Format2` is the same as for format 253: offset of the
bank of the trees.

**First layer: bytes.** Its table is at `0x2000` in the same bank: `u16` addresses of the tree of the scripts (entry 0), of the tree of the
words (entry 1), then of the words (*i* >= 2). It has (entry 0 - 0x2000) / 2 entries, 4 at least and 4096 at most.

A tree is a sequence of bits, most significant first, that starts on a byte:

| Bits | Content |
|---:|---|
| 4 | ignored |
| 4 | *a* = size of a depth, in bits |
| 4 | *b* = smallest depth |
| 4 | *c* = size of a symbol, in bits |
| 16 | number of leaves; not needed |
| *a* | depth of the first leaf, minus *b* |
| *c* | its symbol |
| *a*, *c* | the same for each other leaf, from left to right |

One more depth follows the last leaf; it has no use, but it must be there.

The shape of the tree follows from the depths. Let `build(d)` make the part of the tree whose root is at depth *d*: if *d* is the depth of
the next leaf, it is this leaf (take its symbol, then the depth of the following one); otherwise it is a node, whose branch for bit 0 is
`build(d + 1)`, made first, and whose branch for bit 1 is the next `build(d + 1)`. The tree is `build(0)`. It is wrong if *d* exceeds the
depth of the next leaf. For instance depths 1, 2, 2 give codes `0`, `10`, `11`.

| Symbol | Meaning |
|---|---|
| 0 | end |
| 1 to 0xFF | this byte |
| 0x100 | byte 0 |
| 0x101 and up | word: symbol - 0xFF (thus from 2 on) |

A word starts on a byte at its address, and is coded with the second tree up to the symbol "end". It may contain other words.

**End of the first layer.** The script stops at the end symbol, if its tree has one: that of the game does not. Otherwise it stops where the
next script starts: the smallest address greater than its own among the scripts of the same bank, or the end of the bank. The addresses are
the `u16` at the start of the bank of the trees, and the bank of a script depends on its number:

| Scripts (hexadecimal) | Their bank, from that of the trees |
|---|---|
| 0 to 517 | + `0x10000` |
| 518 to 855 | + `0x20000` |
| 856 to A18 | + `0x30000` |
| A19 to FFF | + `0x90000` |

A block located elsewhere goes on up to the end of the file, 128 KB at most. An incomplete code at the end is ignored. The zero bits that
end this space are padding: decoding ends before a command or a text whose first byte comes from a code that starts after the last bit set.

**Second layer: commands.** The bytes are a sequence of commands, copied to the result with their parameters:

| Bytes of parameters | Commands |
|---:|---|
| 0 | `00`-`0F`, `58`, `5C`-`5E`, `76`, `7C`-`7F` |
| 1 | `10`-`31`, `40`-`53`, `55`-`57`, `5F`, `64`-`67`, `6D`-`6F`, `77`-`7B`, `80`-`FF` |
| 2 | `59`-`5B`, `61`, `68`-`6B`, `74`, `75` |
| 3 | `32`-`3F`, `60`, `62`, `63`, `70`-`73` |
| 4 | `6C` |
| list | `54`: one byte, then actions, up to a byte `00` |

An action of command `54` is a byte followed by its own parameters:

| Bytes of parameters | Actions |
|---:|---|
| 0 | `01`-`0F`, `76` |
| 2 | `32`-`3B`, `58`-`5E`, `61`, `75` |
| 3 | `60`, `62`, `63`, `65` |
| 4 | `68`-`6C`, `6E`, `6F`, `74` |
| 5 | `70`-`73`, `77` |
| 12 | `7B` |
| 1 | all the others |

Texts follow some commands: one after `58`, `5D` and `5E`; six after `7B nn`; and after `7A nn`, texts up to the end of the script. Each one
starts on a byte and is coded as in `SC_TRIALS_OF_MANA_TEXT`, with its end symbol. In the result it is replaced by its `u16` characters,
then `FFFF`. The commands resume at the next byte.

A command cut by the end of the script makes the block refused. The end of the block is the byte that holds the last bit of the last byte
used, or of the end symbol if there is one right after it.

Example: with the texts of the previous example and, at `0x2000`, `08 20 08 20 00 00 00 00` (both trees at `0x2008`, two unused words),
`02 19 00 04 0B 08 6E 2A D0 00` (sizes 2, 1 and 9; depths 1, 2, 3, 3 for the bytes `58`, `1B`, `55`, `00`), a script of two bytes `DD 00`:
its bytes are `55 00 58 1B`, and `1B` is the text of the previous example -> `55 00 58 61 00 62 00 61 00 62 00 FF FF`

### SC_BREATH_OF_FIRE (256)

Routine `$80:9075`.

Tiles are cut into groups of 16 bytes. A group is a common byte *c*, a mask of 16 bits (`u16be`), most significant bit first, then one byte
for each bit set; the others are the common byte. There is no end mark: give the decompressed size in `Format2`.

A common byte is written before each mask. `15` means that 16 plain bytes follow instead of the mask and its bytes.

The table of the game gives a pointer and the size; bit 7 of the bank of the pointer means that the block is not compressed.

Example: (`Format2` = 32) `00 04 18 11 22 33 15 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10` ->
`00 00 00 00 00 11 00 00 00 00 00 22 33 00 00 00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10`

### SC_BREATH_OF_FIRE_2 (257)

Routine `$C0:4D2F`. Same groups as `SC_BREATH_OF_FIRE`, but byte `15` has no special meaning. The low 16 bits of `Format2` are the
decompressed size (0 = `MaxDataSize`); bit 22 of the pointer chooses between two forms:

- clear: one common byte for the whole block, at its start. Each group is then a mask and its bytes.
- set (add `SC_BOF2_MARKED`, 0x10000, to `Format2`): the block starts with two marks, *m1* and *m2*. A common byte is written before each
  mask. If it is equal to *m1*, 16 plain bytes follow instead; otherwise, if it is equal to *m2*, the block goes on at the start of the next
  bank, with a new common byte.

Banks have 64 KB (0x10000 bytes of the file, without its copier header). The next bank is the one after the bank that holds *m2*. The library reads this second mark but never writes it, so a recompressed block must fit in one bank.

As in the first game, bit 7 of the bank in a pointer means that the block is not compressed.

Example: (`Format2` = 32) `00 04 18 11 22 33 00 03 44 44` ->
`00 00 00 00 00 11 00 00 00 00 00 22 33 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 44 44`

With marks: (`Format2` = 0x10020) `00 01 07 00 07 01 02 03 00 10 11 12 13 14 15 16 17 18 19 1A 1B 1C 1D 1E 1F` ->
`07 07 07 07 07 07 07 07 07 07 07 07 07 01 02 03 10 11 12 13 14 15 16 17 18 19 1A 1B 1C 1D 1E 1F`

### SC_BREATH_OF_FIRE_TEXT (258)

Routine `$80:B976`. See [Texts with a dictionary](#texts-with-a-dictionary): `03 nn` stands for word *nn* of a dictionary of 256 words. `01`
ends a text.

Example: if words 0 and 1 are `61 62 63` and `64 07 03 65`, each followed by `03`: `03 00 20 03 01 0A 03 01` ->
`61 62 63 20 64 07 03 65 0A 03 01`

### SC_BREATH_OF_FIRE_2_TEXT (259)

Routine `$C0:765A`. See [Texts with a dictionary](#texts-with-a-dictionary). Same codes as in the first game, but words start with their
length.

Example: if words 0 and 1 are stored as `03 61 62 63` and `03 64 07 03 65`: `03 00 20 03 01 0A 03 01` -> `61 62 63 20 64 07 03 65 0A 03 01`

### SC_DRAGON_QUEST_5_TEXT (260)

Routines `$24:9E02`, `$24:9E47`.

Same principle as `SC_DRAGON_QUEST_TEXT`, but bits are read from the least significant one, and there are two trees. `Format2` = first bit
(0 = least significant) + 8 for the names + 16 x number of messages (0 = 1). Results are `u16`.

| | Bit 0 | Bit 1 | Root | End of a message | Bits used in a word of the tree |
|---|---|---|---|---|---|
| Dialogue | `$24:9472` (`0x121472`) | `$24:8CB6` (`0x120CB6`) | `7BA` | `1001`, `1010`, `1018` | 0-12 |
| Names | `$24:9D18` (`0x121D18`) | `$24:9C2E` (`0x121C2E`) | `E8` | `E7`, `EF`, `FE` | 0-7 |

Bit 15 of a word of the tree clear: next node; its low bits (last column) are its **number**, so its distance in the tables is twice that.
Bit 15 set: a character, made of the same low bits. The root is given as a distance.

Example: (`Format2` = 34: dialogue, from bit 2, two messages) if, at the root, the table of bit 0 holds `8123` and that of bit 1 `0008`, and
at distance `10` they hold `9001` and `8124`, the codes are `0` = `0123`, `10` = `1001`, `11` = `0124`: `58 07` ->
`23 01 24 01 23 01 01 10 24 01 01 10`

### SC_DRAGON_QUEST_5_MAP (261)

Routines: header `$01:97D0`, drawing `$01:A799`, lists `$01:B7AC`, `$01:B8FE`, `$01:B9EA`.

A map is not a table of cells but a list of drawing commands, packed to the bit, most significant bit first. The library gives these
commands as 16-bit words (`u16`), and packs them again. It does not draw the map.

| Part | In the ROM | In the result |
|---|---|---|
| Header | 7 bytes; the second and third are the width and height, the last one gives the size of a position (10 to 14 bits) | 7 words |
| Filling | 16 bits; bit 15 set: the low 11 bits are the pattern that fills the map first | 1 word |
| Drawing | `0` position: puts the current pattern | `0`, position |
| | `10` pattern (11 bits): changes the current pattern | `1`, pattern |
| | `110` position position: fills a rectangle | `2`, position, position |
| | `111`: end, then back to a whole byte | `3` |
| Three lists | 8 bits; bit 7 set: cells follow one another downwards, otherwise to the right | 1 word |
| | `00` x y v: one cell; x and y have 7 bits, v has 4 | x + 256 y, `1`, v |
| | `11` x y n v: n + 2 cells, n on 4 bits | x + 256 y, n + 2, v |
| | `10` x y n v: n + 2 cells, n on 8 bits | x + 256 y, n + 2, v |
| | `01`: end, on 4 bits, then back to a whole byte | `FFFF` |

A position is y x width + x. Its size is the last byte of the header, but at least 10 bits; above 14, the block is refused. Drawing commands
are repeated up to `111`. Each list has its own first byte of 8 bits and its own end, whose last two bits are ignored. The block ends after
the third list.

Example: `01 10 0C 00 00 00 0A 80 05 89 18 25 C0 80 67 C0 00 02 83 7C 50 12 24 80 80 82 12 14 00 40` ->
`01 00 10 00 0C 00 00 00 00 00 00 00 0A 00 05 80 01 00 23 01 00 00 25 00 02 00 10 00 33 00 03 00 00 00 05 03 01 00 07 00 0A 01 04 00 02 00 FF FF 80 00 01 02 14 00 01 00 FF FF 00 00 FF FF`

### SC_TRIALS_OF_MANA_XOR (262)

Routines `$E8:C48B`, `$E8:C4D1`.

4bpp tiles. Every line of a pair of planes is replaced by its XOR with the line above, inside a tile and from one tile to the next. The
result is written by groups of 8 bytes: a mask, most significant bit first, then the bytes that are not zero. The game knows the number of
tiles; give 32 times that number in `Format2`. When the game unpacks a picture in several calls, the XOR goes on from one call to the next:
unpack such a picture in one go.

To decode, before each group of 8 bytes read a mask (`u8`). For each bit, take *x* = the next byte if it is set, 0 otherwise; the byte of
the result is *x* XOR the byte above. For the byte at position *i* of the result, the byte above is:

| *i* mod 16 | Byte above |
|---|---|
| 2 to 15 | position *i* - 2 |
| 0, 1 | position *i* - 18: last line of the same pair of planes in the previous tile; 0 in the first tile (*i* < 32) |

Example: (`Format2` = 32) `88 18 24 88 42 81 00 00` ->
`18 00 18 00 3C 00 3C 00 7E 00 7E 00 FF 00 FF 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00`

### SC_TRIALS_OF_MANA_FRAME (263)

Routine `$FD:780F`.

One frame of a sprite (character, monster or object): 1 to 15 pieces of 16 x 16 pixels, four tiles each. The block has a header, then three
streams, one after the other:

| Part | Content |
|---|---|
| Header | flags + number of pieces (low 4 bits), then one byte of dimensions, kept as it is |
| Pieces | one byte `ffppTTTT`: `TTTT` = tiles present, bit 0 first; `pp` = how the position is given; `ff` = flips |
| | `1ccc0000`: condition of display of the following pieces; no piece. It is `90` at the start |
| | `0nnn0000`, then a piece byte: this piece shows the tiles of the piece *nnn* + 1 places before |
| Positions | 0, 1 or 2 bytes per piece |
| Tiles | `u16`: bits 5-15 = address of a tile in the bank of the graphics, bits 0-4 = number of tiles that follow it |

| `pp` | Position of the piece |
|---:|---|
| 0 | 16 pixels right of the previous one |
| 1 | same, plus the gaps of one byte: 8 - high nibble for x, 8 - low nibble for y |
| 2 | 16 pixels below the piece that started the current line; with header flag `20`, plus the gaps of one byte. Starts a line |
| 3 | absolute: x, y. Starts a line |

Header flag `80`: the address of the tile words, 16 bits in the same bank, follows the header. Number of pieces 0: the address of another
frame follows; pieces and positions are those of that frame. Flag `40`: the frame completes the previous one. Flag `10` is kept.

Details:

- *Condition*: the byte as it is, bit 7 included. In a piece byte that comes after `0nnn0000`, only `ff` and `pp` count; `TTTT` is ignored,
  and the piece takes nothing from the tiles. A condition may come before `0nnn0000`, but not between it and its piece byte.
- *Positions*: x and y are modulo 256. The previous position and the start of the line are both (0, 0) before the first piece. In mode 2, x
  = x of the start of the line, y = its y + 16, then the gaps are added.
- *Tiles*: for each piece, then for each of its bits `TTTT` set, from bit 0, take one tile. If the current word still has tiles left, it is
  the previous address + 32, modulo 65536; otherwise read a new word. A run may go on from one piece to the next.
- *Flag `80`*: the tile words are read from the given address, and not after the positions. Both addresses, if any, come in this order: tile
  words, then other frame. An address 0000 is taken by the library as no address: the tile words then follow the positions, but the end of
  the block is still that of flag `80`.
- *Other frame* (number 0): `u16` address in the same bank. In that frame, skip the byte of flags, the byte of dimensions, and the address
  that follows if its own flag `80` is set; its pieces and positions come next. Its number of pieces is used, and cannot be 0 again; its
  other flags, its dimensions and its tiles are not. The tile words are those of flag `80`; without it, they are right after the address of
  the other frame.
- *Bank*: 64 KB of the file, without its copier header. Addresses are offsets in the bank that holds the block.
- *End of the block*: after the last byte that follows the header without a jump, thus after the tile words, or, with flag `80`, after the
  positions or after the address of the other frame.

Decompressed: the header (flags `50` and the number of pieces, then the dimensions), then 12 bytes per piece: x, y, flips + distance of the
piece whose tiles are shown (0 = none), condition, four `u16` tile addresses (`FFE0` = no tile; 0 when the tiles are those of another
piece).

Compression never shares data between frames, so a frame that did comes out self-contained.

Example: `02 35 77 00 80 F0 E0 02 10` -> `02 35 F0 E0 40 90 00 10 20 10 40 10 E0 FF 00 E0 81 90 00 00 00 00 00 00 00 00`

### SC_TRIALS_OF_MANA_CHAIN (264)

Routine `$C3:1832`.

| Field | Size |
|---|---|
| Position of the first joint, from the start of the block | `u16` |
| Groups: a byte of 8 flags, least significant bit first, then 8 items | |

Flag 0: a byte. Flag 1: a 16-bit copy (`u16`), bits 0-10 = distance - 1, bits 11-15 = length - 3. A byte of flags equal to 0 always stands
for 8 plain bytes.

At a joint, where a group would start: one byte, the number of items of the next group (0 = end of the block), then the position of the next
joint on 16 bits (`u16`, from the start of the block), then the byte of flags. Beyond 8 items, the missing flags are 0: plain bytes at no
cost.

"Always" includes the group that follows a joint: if its flags are 0, it has 8 items, whatever number was given. A group that starts beyond
the position of the next joint is an error. The end of the block is after the byte 0.

`SC_BAHAMUT_LAGOON` differs by its copies (12-bit distance, 4-bit length) and by its first position, which counts from the third byte.

Example: `0B 00 00 41 42 43 44 45 46 47 48 0A 1A 00 01 07 28 49 4A 4B 4C 4D 4E 4F 50 51 00` ->
`41 42 43 44 45 46 47 48 41 42 43 44 45 46 47 48 49 4A 4B 4C 4D 4E 4F 50 51`

### SC_FF6_JAPAN_TEXT (265)

The Japanese version of Final Fantasy VI. See [Texts with a dictionary](#texts-with-a-dictionary). Codes `D8`-`EF` are 24 words; their
16-bit addresses are at `$C0:8BB0`, in the same bank, and each word ends with 0. Codes `11`, `14`, `16`-`18` and `1C`-`1F` are followed by a
byte: `17`, `18` and `1C`-`1F` start a two-byte character, whose second byte may be 0, even inside a word. The text ends with 0.

Example: if words 0 and 1 are `41 42` and `1C 00 43`, each followed by `00`: `D8 44 D9 11 D8 00` -> `41 42 44 1C 00 43 11 D8 00`

## Texts of Trials of Mana

File positions in the French version (Collection of Mana, 6 MB, no header). Other languages were not tried; `Format2` can
give another position for the tree bank.

| Position | Content |
|---|---|
| `0x380000` | script addresses, 16 bits each |
| `0x382000` | scripts: addresses of the 2 trees, then of 146 words |
| `0x389800` | texts: addresses of the 4 tree parts, then of the 3027 words |
| `0x390000`, `0x3A0000`, `0x3B0000`, `0x410000` | scripts 0 to 517, 518 to 855, 856 to A18, A19 and up (hexadecimal) |
| `0x420000` to `0x425BBB` | texts of menus, items, spells, names and places, one after the other |

**Characters**: 16 bits, Latin-1 codes. Main control codes, from their effect on screen: `10` opens the text, `11` ends
it, `12` changes page, `13` precedes a choice, `17` is a new line, `18 nn` waits, `19 nn` inserts a name (`80` for the
hero), `1E` is a new line in menus. The `nn` byte is a 16-bit character too. "œ" is stored as "ø" (`F8`). A character that
is not in the tree makes compression fail: 253 and 254 then return 0.

**Scripts**: a one-byte command, then its parameters. In the result of format 254, a clear text ending with `FFFF` follows
commands `58`, `5D` and `5E`; six texts follow `7B nn`; `7A nn` is followed by texts up to the end of the script. In the
ROM these texts are compressed like the menu ones, then the whole script is compressed a second time. No command holds a
distance in bytes: a dialogue may change length.

**Putting back**: a script has no end mark, so the decompressor stops at the next address of the table. If the script
shrinks, pad it with zeros; if it grows, move the following ones and correct the table, as `examples/games/trials_of_mana/texts.c` does.
