/*
 * sfc_core.h - tools of the SC_SFC_* formats (Super Famicom games described by
 * sfc-comp).
 *
 * These codecs work in memory, unlike those of codec/solar:
 *   sc_job    a job (compression or decompression): buffers and memory;
 *   sc_in     a read cursor; a format with several streams opens several of
 *             them;
 *   sc_out    a growable write buffer, with the same bit placement as sc_in;
 *   sc_range  a table of prefix codes, shared by the decoder and the encoder;
 *   sc_plan   the choice of the best sequence of commands (sfc_plan.c).
 *
 * Every error (inconsistent data, memory, refused size) goes through sc_fail,
 * which abandons the job at once: the codecs therefore have no error code to
 * propagate, and the memory obtained from sc_alloc is always freed.
 */
#ifndef SFC_CORE_H
#define SFC_CORE_H

#include <setjmp.h>

#include "sc_internal.h"

#define SC_LOROM_BANK 0x8000u

/* -------------------------------- job -------------------------------- */

struct sc_job {
	jmp_buf stop;
	void *blocks; /* memory of sc_alloc */
	const void *param; /* parameters of the format (sc_sfc.param) */
	u32 fmt2; /* Format2 of the caller */
	u32 max; /* MaxDataSize of the caller (decompression) */
	/* Source: compressed data, or data to compress. */
	const u8 *src;
	u32 n;
	u32 at; /* position of the source in the file */
	u32 bank_at; /* ... and in the ROM, without the copier header */
	/* Decompression. */
	u8 *out; /* SC_BLOCK_MAX bytes */
	u32 size;
	u32 limit; /* size not to exceed */
	u32 most; /* ... and the largest one that sc_expect accepts */
	int clip; /* overrun ignored (known size) and not forbidden */
	int fill; /* byte read before the start of the block; -1: forbidden */
	const u8 *before; /* or exact contents of the nbefore previous bytes */
	u32 nbefore;
	u32 end; /* end of the compressed data read */
	/* Compression. */
	u8 *result;
	u32 result_size;
};

/* A format. The functions receive the sc_job and have nothing to free. */
struct sc_sfc {
	u32 format;
	void (*decode)(struct sc_job *j);
	void (*encode)(struct sc_job *j);
	const void *param;
	u32 max; /* maximum size to compress */
	u32 multiple; /* the size must be a multiple of it */
};

/*
 * SC_SMALLEST mode of the formats of the DLL: runs fn in a job whose source is
 * that of e; fn writes to e. `arg` is up to the format.
 */
typedef void sc_smallest_fn(struct sc_job *j, struct sc_enc *e, u32 arg);
void sc_smallest(struct sc_enc *e, sc_smallest_fn *fn, u32 arg);

/*
 * Copy search alone, for transformed copies (reversed bits, complement,
 * backwards). Each position of s receives a key; sc_matcher_find returns the
 * longest common prefix between i and a position whose key is >= min_key.
 */
struct sc_matcher;
struct sc_matcher *sc_matcher_new(struct sc_job *j, const u8 *s, u32 n);
void sc_matcher_key(struct sc_matcher *x, u32 pos, int32_t key);
u32 sc_matcher_find(const struct sc_matcher *x, u32 i, int32_t min_key,
		    u32 *src);

const struct sc_sfc *sc_sfc_find(u32 format); /* sfc_table.c */
void sc_sfc_decode(const struct sc_sfc *c, struct sc_dec *d);
void sc_sfc_encode(const struct sc_sfc *c, struct sc_enc *e);

#if defined(__GNUC__)
__attribute__((noreturn))
#endif
void sc_fail(struct sc_job *j);
void *sc_alloc(struct sc_job *j, size_t size); /* zeroed */

/* ------------------------------ decoder ------------------------------ */

/* decompressed size; the excess is ignored */
void sc_expect(struct sc_job *j, u32 size);
/* same, coded on 16 bits: 0 = 65536 */
void sc_expect16(struct sc_job *j, u32 size);
void sc_expect_format2(struct sc_job *j); /* Format2, or else MaxDataSize */
static inline int sc_more(const struct sc_job *j)
{
	return j->size < j->limit;
}

void sc_put(struct sc_job *j, u32 b);
void sc_put_run(struct sc_job *j, u32 b, u32 n);
/* Copy of n bytes located `dist` bytes back. */
void sc_copy(struct sc_job *j, u32 dist, u32 n);
void sc_reverse(u8 *p, u32 n);
void sc_swap_pairs(u8 *p, u32 n); /* swaps the bytes of each pair */

/*
 * Bit placement: order within the unit, and when the next unit is read.
 */
enum {
	SC_MSB8 = 0, /* bytes, high bit first */
	SC_LSB = 1, /* low bit first */
	SC_WORD = 2, /* little-endian 16-bit units */
	SC_PRE = 4, /* unit read as soon as the previous one is used up */
	SC_AHEAD = 8, /* always one unit ahead (Koei) */
	SC_FLIP = 16, /* prefixes of the sc_range inverted */
	SC_CUT = 32, /* the last unit may have only one byte */
	SC_LSB8 = SC_LSB,
	SC_MSB16 = SC_WORD,
	SC_LSB16 = SC_WORD | SC_LSB
};

struct sc_in {
	struct sc_job *j;
	const u8 *p;
	u32 pos, end;
	u32 word, next; /* current unit, and next one for SC_AHEAD */
	u32 word_end, next_end; /* positions just after these units */
	u32 left; /* bits left in word */
	int kind;
	int missing; /* missing unit: harmless as long as it is not used */
	int next_missing;
};

struct sc_in sc_open(struct sc_job *j, u32 pos, int kind);
/* Reads [pos, end) backwards. */
struct sc_in sc_open_reversed(struct sc_job *j, u32 pos, u32 end, int kind);
/*
 * Skips to the start of the bank following that of the byte just read, the end
 * of bank mark.
 */
void sc_next_bank(struct sc_in *in, u32 size);
void sc_done(struct sc_in *in); /* records the end of the data read */
u32 sc_u8(struct sc_in *in);
u32 sc_u16(struct sc_in *in);
u32 sc_u16b(struct sc_in *in);
u32 sc_u24(struct sc_in *in);
u32 sc_u32(struct sc_in *in);
u32 sc_u32b(struct sc_in *in);
void sc_raw(struct sc_in *in, u32 n); /* copies n bytes to the output */
u32 sc_bit(struct sc_in *in);
u32 sc_bits(struct sc_in *in, u32 n); /* first bit read = high bit */
u32 sc_bits_low(struct sc_in *in, u32 n); /* first bit read = low bit */
void sc_in_ready(struct sc_in *in); /* reads a unit if nothing is left of it */
void sc_in_trim(struct sc_in *in); /* returns the unit read ahead, if intact */

/* ------------------------------ encoder ------------------------------ */

struct sc_out {
	struct sc_job *j;
	u8 *p;
	u32 n, cap;
	int kind;
	u32 left; /* free bits in the current unit */
	u32 unit; /* position of this unit */
	u32 next; /* unit reserved ahead (SC_AHEAD) */
};

/* `header` bytes to fill in */
struct sc_out sc_new(struct sc_job *j, u32 header, int kind);
void sc_w8(struct sc_out *o, u32 v);
void sc_w16(struct sc_out *o, u32 v);
void sc_w16b(struct sc_out *o, u32 v);
void sc_w24b(struct sc_out *o, u32 v);
void sc_wn(struct sc_out *o, const u8 *p, u32 n);
void sc_wbit(struct sc_out *o, u32 b);
void sc_wbits(struct sc_out *o, u32 v, u32 n);
void sc_wbits_low(struct sc_out *o, u32 v, u32 n);
void sc_append(struct sc_out *o, const struct sc_out *tail);
void sc_out_ready(struct sc_out *o);
void sc_out_trim(struct sc_out *o);
void sc_set16(u8 *p, u32 v);
void sc_set16b(u8 *p, u32 v);
/* Size on 16 bits; gives up if it does not fit. */
void sc_set_size16(struct sc_job *j, u8 *p, u32 size);
void sc_set32(u8 *p, u32 v);
void sc_set32b(u8 *p, u32 v);
/* Offers a result; the smallest is kept (the first one if equal). */
void sc_offer(struct sc_job *j, const struct sc_out *o);

/* ------------------------------- codes ------------------------------- */

/*
 * Values [min, max] coded on `bits` bits: code + (value - min), high bit first.
 * If mask != 0, the difference is spread over the bits of mask. The last bits
 * can be written differently: `raw` = 8 as a byte, separately; `low` bits low
 * bit first.
 */
struct sc_range {
	u32 min, max;
	u32 bits;
	u32 code, mask;
	u32 raw, low;
};

/*
 * Reads a value: `raw` gives the stream of the separate bytes. Returns 0 if the
 * code read is not in the table (end mark); *v then receives this code.
 */
int sc_range(struct sc_in *in, struct sc_in *raw, const struct sc_range *t,
	     u32 n, u32 *v);
/* same, with no end mark possible */
u32 sc_need(struct sc_in *in, const struct sc_range *t, u32 n);
void sc_wrange(struct sc_out *o, struct sc_out *raw, const struct sc_range *t,
	       u32 n, u32 v);
const struct sc_range *sc_range_of(const struct sc_range *t, u32 n, u32 v);
u32 sc_scatter(u32 v, u32 mask);
u32 sc_gather(u32 v, u32 mask);
/*
 * Rob Northen: margin to leave after the end of the result to decompress a
 * block of `packed` bytes in place. `ahead` is the largest lead of writing over
 * reading.
 */
u8 sc_rnc_margin(int ahead, u32 n, u32 packed);
u32 sc_log2(u32 v); /* 0 for 0 and 1 */
u32 sc_width(u32 v); /* bits needed to write v */

/*
 * Canonical Huffman codes: increasing lengths, then increasing symbols.
 */
#define SC_HUFF_MAX 512u
#define SC_HUFF_BITS 24u
struct sc_huff {
	u32 n; /* symbols used */
	u16 word[SC_HUFF_MAX]; /* ... by increasing code */
	u8 bits[SC_HUFF_MAX]; /* length per symbol, 0 = absent */
	u32 code[SC_HUFF_MAX];
	u32 longest;
	u32 count[SC_HUFF_BITS + 1];
};

void sc_huff_build(struct sc_job *j, struct sc_huff *h, const u32 *freq, u32 n,
		   u32 limit);
/* completes h from h->bits */
void sc_huff_codes(struct sc_job *j, struct sc_huff *h, u32 n);
u32 sc_huff_read(struct sc_in *in, const struct sc_huff *h);
void sc_huff_write(struct sc_out *o, const struct sc_huff *h, u32 symbol);
/* Tree sent in the form "1 = go down left, 0 = leaf". */
void sc_huff_put_tree_code(struct sc_out *o, const struct sc_huff *h,
			   u32 index);

/* --------------------------- miscellaneous --------------------------- */

u32 sc_crc16(const u8 *p, u32 n);
/* 4bpp tiles <-> pixels, by tiles of 32 bytes. */
/* pixels by rows or by pairs of columns */
enum { SC_TILE_ROWS, SC_TILE_COLUMNS };
/* bitplanes -> 2 pixels/byte */
void sc_tiles_pack(const u8 *src, u8 *dst, u32 n, int order);
void sc_tiles_unpack(u8 *data, u32 n, int order); /* inverse, in place */
/* n bytes -> 2n pixels */
void sc_tiles_to_pixels(const u8 *src, u8 *dst, u32 n);
void sc_tiles_from_pixels(const u8 *src, u8 *dst, u32 n);

/* ------------------------- choice of commands ------------------------ */

/* Origin of the possible lengths of a command. */
enum {
	SC_LITERAL,
	SC_COPY, /* copy from at most `dist` bytes back */
	SC_COPY2, /* same, from at least 2 bytes back */
	SC_RUN, /* repeated byte */
	SC_INC,
	SC_DEC, /* byte increased / decreased by 1 */
	SC_EVEN, /* bytes 0, 2, 4... equal; even length */
	SC_ODD, /* bytes 1, 3, 5... equal; even length */
	SC_LOW,
	SC_HIGH, /* constant low / high nibble */
	SC_PAIRS, /* bytes equal in pairs; even length */
	SC_NOTHING, /* length 0: mere change of state */
	SC_BY_HOOK /* tried by sc_plan.hook only */
};

/* Condition on the first byte (after masking for SC_LOW and SC_HIGH). */
enum { SC_ANY, SC_ZERO, SC_NOT_ZERO, SC_FF, SC_NOT_ZERO_FF };

/*
 * A command. Lengths: min, min + step, ... max. Cost: cost + per * (length /
 * step), in a unit chosen by the format (bits or bytes).
 */
struct sc_cmd {
	u8 tag;
	u8 src;
	u8 when;
	u8 step; /* 0 = 1 */
	u8 per;
	u8 from, to; /* states, for formats where commands alternate */
	u32 min, max;
	u32 cost;
	u32 dist;
};

/* The most common cases; `per`: cost of each literal byte. */
#define SC_CMD_OF(name, from_what, lo, hi, base, ...) \
	{ .tag = name,                                \
	  .src = from_what,                           \
	  .min = lo,                                  \
	  .max = hi,                                  \
	  .cost = base,                               \
	  __VA_ARGS__ }
#define SC_BYTES(name, lo, hi, base, by) \
	SC_CMD_OF(name, SC_LITERAL, lo, hi, base, .per = by)
#define SC_COPIES(name, lo, hi, base, far) \
	SC_CMD_OF(name, SC_COPY, lo, hi, base, .dist = far)
#define SC_COPIES2(name, lo, hi, base, far) \
	SC_CMD_OF(name, SC_COPY2, lo, hi, base, .dist = far)
#define SC_RUNS_OF(what, name, lo, hi, base) \
	SC_CMD_OF(name, SC_RUN, lo, hi, base, .when = what)
#define SC_RUNS(name, lo, hi, base) SC_RUNS_OF(SC_ANY, name, lo, hi, base)
#define SC_HOOKED(name, lo, hi, base) \
	SC_CMD_OF(name, SC_BY_HOOK, lo, hi, base, .when = SC_ANY)

struct sc_step { /* chosen command */
	u8 tag;
	u8 from, to;
	u32 at, len;
	u32 src; /* origin of a copy; at and src include the padding */
	u32 dist;
};

struct sc_plan;
struct sc_plan {
	struct sc_job *j;
	u8 *s; /* padding, then source */
	u32 n, start;
	u32 states, first; /* number of states, and initial state (0) */
	u32 ends; /* only states < ends can end the block; 0: all */
	/*
	 * Called for each position, going down: may call sc_plan_try with a
	 * command already declared by sc_plan_add (source SC_BY_HOOK, or any
	 * other).
	 */
	void (*hook)(struct sc_plan *p, u32 i, void *user);
	/* at equal cost, prefer the other commands to those of hook */
	int hook_last;
	void *user;
	int same_parity; /* copies at an even distance only */
	/*
	 * Cost added to the copies made at i (addresses whose size depends on
	 * the position).
	 */
	u32 (*copy_cost)(u32 i);
	/*
	 * Called when the costs of the commands at i are known: may call
	 * sc_plan_relax.
	 */
	void (*settle)(struct sc_plan *p, u32 i, void *user);
	struct sc_plan_data *x; /* internal to sfc_plan.c */
};

/*
 * pad bytes of value `fill` precede the source; copies may draw from them.
 */
void sc_plan_init(struct sc_plan *p, struct sc_job *j, const u8 *src, u32 n,
		  u32 pad, u32 fill);
void sc_plan_add(struct sc_plan *p, const struct sc_cmd *c, u32 n);
void sc_plan_clear(struct sc_plan *p); /* forgets the commands */
/*
 * Copies whose distance and length each have their own table; cost is added to
 * both codes.
 */
void sc_plan_ranges(struct sc_plan *p, struct sc_cmd base,
		    const struct sc_range *dist, u32 ndist,
		    const struct sc_range *len, u32 nlen);
/* Runs of literal bytes: cost + code of the length + 8 bits per byte. */
void sc_plan_literals(struct sc_plan *p, u32 tag, u32 cost,
		      const struct sc_range *len, u32 n);
void sc_plan_solve(struct sc_plan *p);
/* Prepares and solves a plan with nothing special; pad zero bytes ahead. */
void sc_plan_simple(struct sc_plan *p, struct sc_job *j, u32 pad,
		    const struct sc_cmd *cmds, u32 n);
/* Writes each chosen command. */
typedef void sc_write_fn(struct sc_out *o, const struct sc_plan *p,
			 const struct sc_step *c);
void sc_plan_write(struct sc_plan *p, struct sc_out *o, sc_write_fn *write);
u32 sc_plan_cost(const struct sc_plan *p);
int sc_plan_next(struct sc_plan *p, struct sc_step *s); /* 0 at the end */
void sc_plan_rewind(struct sc_plan *p);
void sc_plan_try(struct sc_plan *p, u32 i, const struct sc_cmd *c, u32 lo,
		 u32 hi, u32 src);
/*
 * Offers a single length (possibly 0), at the cost `cost` + cost of the state
 * reached.
 */
void sc_plan_relax(struct sc_plan *p, u32 i, const struct sc_cmd *c, u32 len,
		   u32 cost, u32 src);
/* Cost from position i in a state; *len receives the chosen length. */
u32 sc_plan_cost_at(const struct sc_plan *p, u32 state, u32 i, u32 *len);
/*
 * Length common to two positions, and longest copy already complete at i.
 */
u32 sc_plan_common(const struct sc_plan *p, u32 a, u32 b);
u32 sc_plan_longest(struct sc_plan *p, u32 i, u32 dist, u32 *src);
/*
 * Candidates sharing 3 bytes with i, from nearest to farthest; SC_NIL = end.
 */
u32 sc_plan_previous(struct sc_plan *p, u32 i);
/*
 * For each position, the previous one where the same pair of bytes starts;
 * SC_NIL = none.
 */
u32 *sc_plan_pairs(const struct sc_plan *p);

#endif
