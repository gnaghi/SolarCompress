/*
 * codec_sparse.c - LZ6 and LZ18: "sparse" tiles.
 *
 * Each tile is stored as zero, as is, or as a bit mask followed by the nonzero
 * bytes only, optionally after a XOR between neighboring rows that brings out
 * more zeros.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/solar/solar.h"

/* ================================================================== */
/* LZ6: blocks of 16 bytes, 16-bit mask, grouped 2-bit codes */
/* ================================================================== */

static void lz6_read_sparse(struct sc_dec *d)
{
	u32 mask = sc_dec_u16(d, 0);

	for (u32 bit = 0x8000; bit != 0; bit >>= 1) {
		u8 b = 0;

		if (mask & bit)
			sc_dec_u8(d, &b);
		sc_dec_put(d, b);
	}
}

void sc_lz6_decode(struct sc_dec *d)
{
	u8 last = 0, codes[64] = { 0 };

	sc_dec_u8(d, &last);
	for (u32 i = 0; i <= last / 4u; i++)
		sc_dec_u8(d, &codes[i]);

	for (u32 i = 0; i <= last; i++) {
		u32 code = codes[i / 4] >> (6 - i % 4 * 2) & 3;

		if (code == 0) {
			sc_dec_fill(d, 0, 16);
		} else if (code == 1) {
			sc_dec_literal(d, 16);
		} else {
			lz6_read_sparse(d);
			if (code == 3)
				for (u32 k = d->size - 14; k < d->size; k++)
					d->out[k] ^= d->out[k - 2];
		}
	}
}

static u32 count_zeros(const u8 *p, u32 n)
{
	u32 zeros = 0;

	while (n-- > 0)
		zeros += p[n] == 0;
	return zeros;
}

/*
 * The number of blocks fits in one byte: like the DLL, what exceeds 256 blocks
 * is ignored without error.
 */
#define LZ6_SOURCE_MAX 0x1000u

/* A block of 16 bytes; returns its code. */
static u32 lz6_put_block(struct sc_enc *e, const u8 *raw)
{
	const u8 *best = raw;
	u8 xored[16];
	u32 zeros = count_zeros(raw, 16), xor_zeros, mask = 0, at = e->size;

	if (zeros == 16)
		return 0;
	memcpy(xored, raw, 16);
	for (u32 k = 15; k >= 2; k--)
		xored[k] ^= xored[k - 2];
	xor_zeros = count_zeros(xored, 16);
	if (zeros < 3 && xor_zeros < 3) {
		sc_enc_block(e, raw, 16);
		return 1;
	}
	if (xor_zeros > zeros)
		best = xored;
	e->size += 2;
	for (u32 k = 0; k < 16; k++) {
		if (best[k] != 0) {
			sc_enc_put(e, best[k]);
			mask |= 0x8000u >> k;
		}
	}
	e->out[at] = (u8)mask;
	e->out[at + 1] = (u8)(mask >> 8);
	return best == raw ? 2 : 3;
}

void sc_lz6_encode(struct sc_enc *e)
{
	u32 blocks = (sc_min(e->n, LZ6_SOURCE_MAX) + 15) / 16;
	u8 *src = sc_enc_padded_source(e, blocks * 16);

	if (!src || blocks == 0) {
		free(src);
		e->ok = 0;
		return;
	}

	e->out[0] = (u8)(blocks - 1);
	e->size = (blocks - 1) / 4 + 2;
	for (u32 i = 0; i < blocks; i++) {
		u32 code = lz6_put_block(e, src + i * 16);

		e->out[1 + i / 4] |= (u8)(code << (6 - i % 4 * 2));
	}
	free(src);
}

/* ================================================================== */
/* LZ18: tiles of 16, 32 or 64 bytes */
/* ================================================================== */

/*
 * Header: mode (1 byte), number of tiles and position of the tag table
 * (little-endian 16 bits, position relative to the header). The table follows
 * the data.
 *   mode, bits 0-3: size of the tiles, 16 << n (n = 0 to 2)
 *   mode, bit 4   : tag 3 means a chained XOR instead of a raw tile
 * Tags: 0 zero tile, 1 sparse, 2 sparse after XOR of the rows, 3 depending on
 * the mode. Tiles of 16 bytes have only one tag bit: 1 sparse, 0 sparse after
 * XOR.
 */

/*
 * XOR between rows of a bitplane: in one direction or the other. With 64 bytes,
 * only bitplanes 0-1 and 6-7 are processed, as in the DLL.
 */
static void xor_rows(u8 *p, u32 tile, int encode)
{
	for (u32 k = 0; k < 14; k++) {
		u32 i = encode ? 13 - k : k;

		p[i + 2] ^= p[i];
		if (tile == 0x20)
			p[i + 0x12] ^= p[i + 0x10];
		if (tile == 0x40)
			p[i + 0x32] ^= p[i + 0x30];
	}
}

static void lz18_read_sparse(struct sc_dec *d, u32 tile)
{
	u8 mask[8] = { 0 };

	for (u32 i = 0; i < tile / 8; i++)
		sc_dec_u8(d, &mask[i]);
	for (u32 i = 0; i < tile; i++) {
		u8 b = 0;

		if (mask[i / 8] >> (i % 8) & 1)
			sc_dec_u8(d, &b);
		sc_dec_put(d, b);
	}
}

/* Size of the table of `count` tags, and tag number i. */
static u32 lz18_tags_size(u32 mode, u32 count)
{
	return (mode & 0xf) == 0 ? (count + 7) / 8 : (count + 3) / 4;
}

static u32 lz18_tag(const u8 *tags, u32 mode, u32 i)
{
	if ((mode & 0xf) == 0)
		return (tags[i / 8] >> (i % 8) & 1) ? 1 : 2;
	return tags[i / 4] >> (i % 4 * 2) & 3;
}

static void lz18_read_tile(struct sc_dec *d, u32 mode, u32 tag)
{
	u32 tile = 0x10u << (mode & 0xf), base = d->size;

	if (tag == 0) {
		sc_dec_fill(d, 0, tile);
		return;
	}
	if (tag == 3 && mode < 0x10) {
		sc_dec_literal(d, tile);
		return;
	}
	lz18_read_sparse(d, tile);
	if (tag == 2 && d->run)
		xor_rows(d->out + base, tile, 0);
	if (tag == 3 && d->run)
		for (u32 k = 1; k < tile; k++)
			d->out[base + k] ^= d->out[base + k - 1];
}

void sc_lz18_decode(struct sc_dec *d)
{
	u32 start = d->pos, count, tags_pos, tags_size, after;
	u8 mode = 0, *tags;

	sc_dec_u8(d, &mode);
	count = sc_dec_u16(d, 0);
	tags_pos = sc_dec_u16(d, 0);
	if ((mode & 0xe0) != 0 || (mode & 0xf) > 2)
		return;
	tags_size = lz18_tags_size(mode, count);
	/*
	 * The position only holds 16 bits: it is completed with the current
	 * bank.
	 */
	tags_pos = ((start + tags_pos) & 0xffff) | (d->pos & 0xff0000);

	tags = calloc(1, 0x4000);
	if (!tags)
		return;
	after = d->pos;
	sc_seek(tags_pos);
	sc_read(tags, tags_size);
	sc_seek(after);
	for (u32 i = 0; i < count && d->run; i++)
		lz18_read_tile(d, mode, lz18_tag(tags, mode, i));
	free(tags);

	if (tags_pos < d->pos)
		d->size = 0; /* the table overlaps the data */
	else
		d->pos = tags_pos + tags_size;
}

/* Writes the mask then the nonzero bytes to dst; returns the size. */
static u32 make_sparse(u8 *dst, const u8 *p, u32 tile)
{
	u32 n = tile / 8;

	memset(dst, 0, n);
	for (u32 i = 0; i < tile; i++) {
		if (p[i] != 0) {
			dst[i / 8] |= (u8)(1u << (i % 8));
			dst[n++] = p[i];
		}
	}
	return n;
}

/* Writes a tile in its shortest form; returns the tag. */
static u32 lz18_put_tile(struct sc_enc *e, const u8 *p, u32 mode, u32 tile)
{
	u8 buf[3][72], tmp[64];
	u32 plain, rows, chain = SC_NIL, raw = SC_NIL;

	if ((mode & 0xf) != 0 && count_zeros(p, tile) == tile)
		return 0;

	plain = make_sparse(buf[0], p, tile);
	memcpy(tmp, p, tile);
	xor_rows(tmp, tile, 1);
	rows = make_sparse(buf[1], tmp, tile);
	if (mode == 1 || mode == 2) {
		raw = tile;
	} else if (mode == 0x11) {
		memcpy(tmp, p, tile);
		for (u32 k = tile - 1; k >= 1; k--)
			tmp[k] ^= tmp[k - 1];
		chain = make_sparse(buf[2], tmp, tile);
	}

	if (plain <= rows && plain <= chain && plain < raw) {
		sc_enc_block(e, buf[0], plain);
		return 1;
	}
	if (rows <= chain && rows < raw) {
		sc_enc_block(e, buf[1], rows);
		return 2;
	}
	if (chain < raw)
		sc_enc_block(e, buf[2], chain);
	else
		sc_enc_block(e, p, tile);
	return 3;
}

static int lz18_encode_mode(struct sc_enc *e, u32 mode)
{
	u32 tile = 0x10u << (mode & 0xf), count = 0;
	u8 tags[0x400] = { 0 };

	e->size = 5;
	e->ok = 1;
	if (e->n % tile != 0)
		return 0;

	for (e->pos = 0; e->pos < e->n && e->ok; e->pos += tile, count++) {
		u32 tag = lz18_put_tile(e, e->src + e->pos, mode, tile);

		if ((mode & 0xf) == 0)
			tags[count / 8] |= (u8)((tag & 1) << (count % 8));
		else
			tags[count / 4] |= (u8)(tag << (count % 4 * 2));
	}

	e->out[0] = (u8)mode;
	e->out[1] = (u8)count;
	e->out[2] = (u8)(count >> 8);
	e->out[3] = (u8)e->size;
	e->out[4] = (u8)(e->size >> 8);
	sc_enc_block(e, tags, lz18_tags_size(mode, count));
	return e->ok;
}

void sc_lz18_encode(struct sc_enc *e)
{
	struct sc_trials t;

	if (e->n == 0 || e->n > SC_BLOCK_MAX || !sc_trials_start(&t)) {
		e->ok = 0;
		return;
	}
	/*
	 * Modes 0, 0x10, 1, 0x11, 2, 0x12. Modes 0x10 and 0x12 never do better
	 * than 0 and 2; they are tried as in the DLL.
	 */
	for (u32 i = 0; i < 6; i++) {
		u32 mode = i / 2 | (i & 1) << 4;

		if (lz18_encode_mode(e, mode))
			sc_trials_offer(&t, e, mode);
	}
	sc_trials_finish(&t, e);
}
