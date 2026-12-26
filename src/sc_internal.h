/*
 * sc_internal.h - internal definitions of the library.
 *
 * Replacement of the "object" side:
 *   - codec class      -> struct sc_codec, table of function pointers;
 *   - decoder          -> struct sc_dec, passed as first parameter;
 *   - encoder          -> struct sc_enc, passed as first parameter;
 *   - open file        -> the only struct sc_stream (sc_stream.c).
 */
#ifndef SC_INTERNAL_H
#define SC_INTERNAL_H

#include <stddef.h>
#include <stdint.h>

#include "solar_compress.h"

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

/* Maximum size of a block, compressed or not, for all formats. */
#define SC_BLOCK_MAX 0x10000u
/* Number of possible byte pairs (size of sc_enc.head). */
#define SC_PAIR_COUNT 0x10000u

/*
 * 512-byte header that copiers added in front of ROMs. As a ROM is a multiple
 * of 32 KB, bit 9 of the file size is enough to detect it.
 */
#define SC_HEADER_SIZE 0x200u
static inline u32 sc_header_size(u32 file_size)
{
	return file_size & SC_HEADER_SIZE;
}

/*
 * GFXType values accepted in addition to the public SC_xBPP, as in the DLL.
 * The "pixel map" is then an image 16 tiles (SHEET) or 32 tiles (PACKED) wide.
 */
#define SC_GFX_4BPP_SHEET 0x24 /* one byte per pixel; used by LZ16 */
#define SC_GFX_4BPP_PACKED 0x34 /* two pixels per byte, 256 bytes/line */

static inline u32 sc_min(u32 a, u32 b)
{
	return a < b ? a : b;
}

static inline u32 sc_max(u32 a, u32 b)
{
	return a > b ? a : b;
}

/* ------------------------------------------------------------------ */
/* Current file (or array in memory) - sc_stream.c */
/* ------------------------------------------------------------------ */
int sc_is_open(void);
int sc_is_writable(void);
u32 sc_file_size(void);
void sc_seek(u32 offset);
u32 sc_tell(void);
u32 sc_read(void *dst, u32 size); /* bytes actually read */
/* Contents at this position if already in memory, otherwise NULL. */
const u8 *sc_ram(u32 offset);
/*
 * Loads the whole file into memory, to read it fast; sc_unhold releases it.
 * Between the two, do not write. sc_hold returns 0 if out of memory.
 */
int sc_hold(void);
void sc_unhold(void);
u32 sc_write(const void *src, u32 size); /* bytes actually written */
u32 sc_read16(u32 offset); /* little-endian, 0 on failure */
/*
 * Fills with the erase byte. 0 if nothing is open for writing or if size == 0;
 * as in the DLL, an incomplete write is NOT reported.
 */
int sc_fill(u32 offset, u32 size);
int sc_is_free_byte(u8 b);
u8 sc_erase_byte(void);
/*
 * Called before and after SolarExpandROM: 0 if the file cannot grow to `size`.
 */
int sc_begin_growth(u32 size);
void sc_end_growth(void);

/* ------------------------------------------------------------------ */
/* Decoder */
/* ------------------------------------------------------------------ */
struct sc_dec {
	u32 pos; /* position in the file */
	u8 *out; /* SC_BLOCK_MAX bytes (+ margin) */
	u32 start; /* start of the result in out */
	u32 size; /* size produced */
	u32 limit; /* size not to exceed */
	int run; /* 0 => stop requested */
	u32 max; /* MaxDataSize of the caller */
	u32 fmt2; /* Format2 of the caller */
	int big_endian; /* 16-bit big-endian addresses */
	u32 bits; /* bit buffer */
	u32 nbits;
	u32 eof; /* reads past the end (safeguard) */
};

/* Size of the output buffer: a block, and a margin for what exceeds it. */
#define SC_DECODE_SIZE (SC_BLOCK_MAX + 64u)
int sc_is_format(u32 format);
/*
 * Decompresses into `out` (SC_DECODE_SIZE bytes, cleared first). The result is
 * in d: d->size bytes from out + d->start, and end of the block d->pos. `limit`
 * is SC_BLOCK_MAX; if less, a block of `limit` bytes or more is abandoned as
 * early as possible and its size is 0. Returns 0 if the format is unknown or if
 * no file is open.
 */
int sc_decode(struct sc_dec *d, u8 *out, u32 address, u32 max, u32 format,
	      u32 format2, u32 limit);
/*
 * Without clearing `out`, which is what takes longest for a small block. A
 * block that copies what precedes its start finds garbage there: only to be
 * used for sorting out candidates.
 */
int sc_decode_dirty(struct sc_dec *d, u8 *out, u32 address, u32 max, u32 format,
		    u32 format2, u32 limit);

void sc_dec_u8(struct sc_dec *d, u8 *b); /* *b unchanged at end of file */
u32 sc_dec_u16(struct sc_dec *d, int big_endian);
void sc_dec_goto(struct sc_dec *d, u32 pos);
void sc_dec_put(struct sc_dec *d, u8 b);
void sc_dec_literal(struct sc_dec *d, u32 n);
void sc_dec_fill(struct sc_dec *d, u8 b, u32 n);
void sc_dec_alternate(struct sc_dec *d, u8 a, u8 b, u32 n);
void sc_dec_ramp(struct sc_dec *d, u8 b, u8 step, u32 n);
/*
 * Copies from out[src]. A source outside the buffer stops decoding; it is
 * therefore enough to write "d->size - distance", even if the distance is too
 * large.
 */
void sc_dec_copy(struct sc_dec *d, u32 src, u32 n);
void sc_dec_copy_reversed_bits(struct sc_dec *d, u32 src, u32 n);
/* Reads out[src], out[src - 1], out[src - 2]... */
void sc_dec_copy_backward(struct sc_dec *d, u32 src, u32 n);
/*
 * Copy from a sliding window: "negative" src => fill byte.
 */
void sc_dec_copy_window(struct sc_dec *d, u32 src, u32 n, u8 fill);
u32 sc_dec_flag_lsb(struct sc_dec *d); /* next bit, low bit first */
u32 sc_dec_flag_msb(struct sc_dec *d); /* next bit, high bit first */
/* End of block when the decompressed size is known in advance. */
void sc_dec_check_total(struct sc_dec *d, u32 total);

/* ------------------------------------------------------------------ */
/* Encoder */
/* ------------------------------------------------------------------ */
#define SC_COUNT(t) ((u32)(sizeof(t) / sizeof((t)[0])))

/*
 * End of chain in head/next; also used as an "infinite" size by the encoders
 * that keep the smallest of several results.
 */
#define SC_NIL 0xffffffffu

struct sc_enc {
	const u8 *src;
	u32 n; /* size of the source */
	u32 fmt2;
	int smallest; /* SC_SMALLEST requested; fmt2 is without this bit */
	int big_endian;
	u8 *out; /* SC_BLOCK_MAX bytes (+ margin) */
	u32 start; /* start of the result in out */
	u32 size;
	int ok; /* 0 => failure (output too large, memory...) */
	u32 pos; /* current position in the source */
	u32 lit; /* first byte not yet emitted */
	u32 *head; /* index of byte pairs: first position */
	u32 *next; /* ... then next position, in increasing order */
	u8 *pend; /* data waiting behind a flag byte */
	u32 npend;
	u32 flag; /* flags (or bits) being assembled */
	u32 nbits; /* number of bits already placed in flag */
};

void sc_enc_put(struct sc_enc *e, u32 b);
void sc_enc_put16(struct sc_enc *e, u32 v, int big_endian);
void sc_enc_block(struct sc_enc *e, const u8 *p, u32 n);
void sc_enc_pend(struct sc_enc *e, u32 b);
void sc_enc_group_flush(struct sc_enc *e);
void sc_enc_flag_lsb(struct sc_enc *e, u32 bit);
/*
 * Completes the flag byte with 1s then flushes the group, if it has been
 * started.
 */
void sc_enc_group_finish(struct sc_enc *e);
/* Emits the bytes [lit, end), each preceded by the flag `bit`. */
void sc_enc_flagged_literals(struct sc_enc *e, u32 end, u32 bit);
/*
 * Emits the bytes [lit, end) in packets of `longest`: one byte length-1, then
 * the data. (The DLL emitted only one packet, unreadable if the end of the
 * block left one or two bytes too many.)
 */
void sc_enc_short_literals(struct sc_enc *e, u32 end, u32 longest);

/*
 * Index of byte pairs. sc_enc_index stores in it the positions from `first` on,
 * in increasing order; sc_enc_index_alloc creates it empty. Return 0 if out of
 * memory.
 */
int sc_enc_index_alloc(struct sc_enc *e);
int sc_enc_index(struct sc_enc *e, u32 first);
/*
 * First position >= min_pos holding the same pair as `pos`, or SC_NIL.
 * Beware: earlier positions are removed from the index. Calls must therefore be
 * made with increasing `pos`, and the index must be rebuilt before a new pass.
 */
u32 sc_enc_first_candidate(struct sc_enc *e, u32 pos, u32 min_pos);
/* Copy of the source padded with zeros up to `size` bytes. */
u8 *sc_enc_padded_source(const struct sc_enc *e, u32 size);

static inline u32 sc_pair(const u8 *p)
{
	return p[0] | (u32)p[1] << 8;
}

/*
 * Number of bytes common to a and b, at most max, the first `from` being
 * assumed equal.
 */
u32 sc_match(const u8 *a, const u8 *b, u32 from, u32 max);
u32 sc_run_length(const u8 *p, u32 max); /* p[0]==p[1] assumed */
u32 sc_alternate_length(const u8 *p, u32 max);
u32 sc_ramp_length(const u8 *p, u32 max, u8 step);
/*
 * Longest match (the oldest in case of a tie) from min_pos on; 0 if it does not
 * reach min_len. Consumes the index like sc_enc_first_candidate.
 */
u32 sc_enc_find(struct sc_enc *e, u32 pos, u32 max, u32 min_pos, u32 min_len,
		u32 *src);
u8 sc_reverse_bits(u8 b);

/* ------------------------------------------------------------------ */
/* 3-byte pointers - sc_pointer.c */
/* ------------------------------------------------------------------ */
u32 sc_header_flag(void); /* SC_HEADER or SC_NOHEADER, depending on the file */
#define SC_NO_TARGET 0xffffffffu
/*
 * Position designated by the SNES address p; SC_NO_TARGET if it is not ROM. Can
 * be past the end of the file.
 */
u32 sc_pointer_target(u32 p, u32 type, u32 header);

/* ------------------------------------------------------------------ */
/* Table of codecs */
/* ------------------------------------------------------------------ */
struct sc_codec {
	u32 format;
	int big_endian;
	void (*decode)(struct sc_dec *d);
	void (*encode)(struct sc_enc *e);
};

/* LZ1 and LZ2 */
void sc_lz2_decode(struct sc_dec *d);
void sc_lz2_encode(struct sc_enc *e);
void sc_lz3_decode(struct sc_dec *d);
void sc_lz3_encode(struct sc_enc *e);
void sc_lz4_decode(struct sc_dec *d);
void sc_lz4_encode(struct sc_enc *e);
void sc_lz5_decode(struct sc_dec *d);
void sc_lz5_encode(struct sc_enc *e);
void sc_lz6_decode(struct sc_dec *d);
void sc_lz6_encode(struct sc_enc *e);
void sc_lz7_decode(struct sc_dec *d);
void sc_lz7_encode(struct sc_enc *e);
void sc_lz8_decode(struct sc_dec *d);
void sc_lz8_encode(struct sc_enc *e);
void sc_lz9_decode(struct sc_dec *d);
void sc_lz9_encode(struct sc_enc *e);
void sc_lz10_decode(struct sc_dec *d);
void sc_lz10_encode(struct sc_enc *e);
void sc_lz11_decode(struct sc_dec *d);
void sc_lz11_encode(struct sc_enc *e);
void sc_lz12_decode(struct sc_dec *d);
void sc_lz12_encode(struct sc_enc *e);
void sc_lz13_decode(struct sc_dec *d);
void sc_lz13_encode(struct sc_enc *e);
void sc_lz14_decode(struct sc_dec *d);
void sc_lz14_encode(struct sc_enc *e);
void sc_lz15_decode(struct sc_dec *d);
void sc_lz15_encode(struct sc_enc *e);
void sc_lz16_decode(struct sc_dec *d);
void sc_lz16_encode(struct sc_enc *e);
void sc_lz17_decode(struct sc_dec *d);
void sc_lz17_encode(struct sc_enc *e);
void sc_lz18_decode(struct sc_dec *d);
void sc_lz18_encode(struct sc_enc *e);
void sc_lz19_decode(struct sc_dec *d);
void sc_lz19_encode(struct sc_enc *e);
void sc_lz20_decode(struct sc_dec *d);
void sc_lz20_encode(struct sc_enc *e);
void sc_lz21_decode(struct sc_dec *d);
void sc_lz21_encode(struct sc_enc *e);
void sc_rle1_decode(struct sc_dec *d);
void sc_rle1_encode(struct sc_enc *e);
void sc_rle2_decode(struct sc_dec *d);
void sc_rle2_encode(struct sc_enc *e);
void sc_rle3_decode(struct sc_dec *d);
void sc_rle3_encode(struct sc_enc *e);
void sc_rle4_decode(struct sc_dec *d);
void sc_rle4_encode(struct sc_enc *e);

#endif
