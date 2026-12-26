# Compression formats: exact descriptions

One document per family. Each format is described precisely enough to write a decompressor from the text alone.

| Document | Formats | Source |
|---|---|---|
| [solar.md](solar.md) | the 25 base formats: `SC_LZ1` to `SC_LZ21`, `SC_RLE1` to `SC_RLE4` | `src/codec/solar/` |
| [games.md](games.md) | 36 formats studied in the games and chips themselves (104 to 127, 253, 254, 256 to 265) | `src/codec/games/` |
| [lzss.md](lzss.md) | LZSS: one flag per item, 16-bit copies | `src/codec/sfc/codec_sfc_lzss.c` |
| [flags.md](flags.md) | flag bits, then commands of various sizes | `src/codec/sfc/codec_sfc_flags.c` |
| [bytes.md](bytes.md) | byte-aligned commands | `src/codec/sfc/codec_sfc_bytes.c` |
| [codes.md](codes.md) | fixed variable-length codes | `src/codec/sfc/codec_sfc_codes.c` |
| [pack.md](pack.md) | compressors that come from the PC: DIET, Rob Northen (method 2) and relatives | `src/codec/sfc/codec_sfc_pack.c` |
| [huffman.md](huffman.md) | Huffman and Shannon-Fano codes | `src/codec/sfc/codec_sfc_huff.c` |
| [backwards.md](backwards.md) | formats read from the end | `src/codec/sfc/codec_sfc_back.c` |
| [tiles.md](tiles.md) | several methods, chosen for tiles; `SC_FRONT_MISSION_TILES` (252) is here | `src/codec/sfc/codec_sfc_tiles.c` |
| [simple.md](simple.md) | RLE and other simple formats | `src/codec/sfc/codec_sfc_more.c` |

[FORMATS.md](../FORMATS.md) tells which game uses which format; [GUIDE.md](../GUIDE.md) explains how to call the library.

## Conventions

These hold everywhere unless a format says otherwise.

| Term | Meaning |
|---|---|
| `u8`, `u16`, `u24`, `u32` | unsigned number of 8, 16, 24 or 32 bits, least significant byte first |
| `u16be` | most significant byte first |
| `%aaabbbbb` | the bits of one byte, most significant first; each letter is a field |
| MSB first / LSB first | the first bit read from a byte is bit 7 / bit 0 |
| `bits(n)` | number of *n* bits read one after the other, the first one being the most significant |
| literal | byte copied as it is from the compressed data to the result |
| copy(*d*, *n*) | appends *n* bytes, one at a time, each read *d* bytes before the end of the result; *d* = 1 repeats the last byte, and a copy may overlap what it writes |
| position | offset in the result, 0 = its first byte |
| size | number of decompressed bytes |

Offsets inside a block count from its first byte. Numbers written `0x..` are hexadecimal, and so are the bytes of the examples.

A **bit reservoir** is refilled by whole bytes (or 16-bit words): when it is empty, the next byte *at the current position* of the block is
taken. Bytes read directly therefore sit between the bytes of the reservoir; each format tells when the refill happens if it matters.

Every example shows a complete block and its result, and was checked with the library.
