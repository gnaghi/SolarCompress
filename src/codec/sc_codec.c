/*
 * sc_codec.c - tools shared by the codecs, format table,
 *              SolarDecompress and SolarRecompress.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/sfc_core.h"

/* Past this number of reads outside the file, decoding is abandoned. */
#define SC_EOF_LIMIT 0x40000u

/* ================================================================== */
/* Decoder */
/* ================================================================== */

void sc_dec_u8(struct sc_dec *d, u8 *b)
{
	if (sc_read(b, 1) != 1 && ++d->eof > SC_EOF_LIMIT)
		d->run = 0;
	d->pos++;
}

u32 sc_dec_u16(struct sc_dec *d, int big_endian)
{
	u8 a = 0, b = 0;

	sc_dec_u8(d, &a);
	sc_dec_u8(d, &b);
	return big_endian ? (u32)a << 8 | b : (u32)b << 8 | a;
}

void sc_dec_goto(struct sc_dec *d, u32 pos)
{
	d->pos = pos;
	sc_seek(pos);
}

void sc_dec_put(struct sc_dec *d, u8 b)
{
	if (d->size < d->limit)
		d->out[d->size++] = b;
	else
		d->run = 0;
}

void sc_dec_literal(struct sc_dec *d, u32 n)
{
	if (d->size + n > d->limit) {
		d->run = 0;
		return;
	}
	if (sc_read(d->out + d->size, n) < n)
		d->eof++;
	d->size += n;
	d->pos += n;
}

void sc_dec_fill(struct sc_dec *d, u8 b, u32 n)
{
	if (d->size + n > d->limit) {
		d->run = 0;
		return;
	}
	memset(d->out + d->size, b, n);
	d->size += n;
}

void sc_dec_alternate(struct sc_dec *d, u8 a, u8 b, u32 n)
{
	for (u32 i = 0; i < n; i++)
		sc_dec_put(d, (i & 1) ? b : a);
}

void sc_dec_ramp(struct sc_dec *d, u8 b, u8 step, u32 n)
{
	for (u32 i = 0; i < n; i++, b = (u8)(b + step))
		sc_dec_put(d, b);
}

void sc_dec_copy(struct sc_dec *d, u32 src, u32 n)
{
	if (src >= SC_BLOCK_MAX || src + n > SC_BLOCK_MAX) {
		d->run = 0;
		return;
	}
	for (u32 i = 0; i < n; i++)
		sc_dec_put(d, d->out[src + i]);
}

void sc_dec_copy_reversed_bits(struct sc_dec *d, u32 src, u32 n)
{
	if (src >= SC_BLOCK_MAX || src + n > SC_BLOCK_MAX) {
		d->run = 0;
		return;
	}
	for (u32 i = 0; i < n; i++)
		sc_dec_put(d, sc_reverse_bits(d->out[src + i]));
}

void sc_dec_copy_backward(struct sc_dec *d, u32 src, u32 n)
{
	if (src >= SC_BLOCK_MAX || src + 1 < n) {
		d->run = 0;
		return;
	}
	for (u32 i = 0; i < n; i++)
		sc_dec_put(d, d->out[src - i]);
}

void sc_dec_copy_window(struct sc_dec *d, u32 src, u32 n, u8 fill)
{
	while (src >= SC_BLOCK_MAX && n != 0 && d->run) {
		sc_dec_put(d, fill);
		n--;
		src++;
	}
	if (n != 0)
		sc_dec_copy(d, src, n);
}

/* Reads eight more flags if none is left. */
static void need_flags(struct sc_dec *d)
{
	u8 b = (u8)d->bits;

	if (d->nbits != 0)
		return;
	sc_dec_u8(d, &b);
	d->bits = b;
	d->nbits = 8;
}

u32 sc_dec_flag_lsb(struct sc_dec *d)
{
	need_flags(d);
	u32 r = d->bits & 1;

	d->bits >>= 1;
	d->nbits--;
	return r;
}

u32 sc_dec_flag_msb(struct sc_dec *d)
{
	need_flags(d);
	u32 r = d->bits >> 7 & 1;

	d->bits <<= 1;
	d->nbits--;
	return r;
}

void sc_dec_check_total(struct sc_dec *d, u32 total)
{
	if (d->size > total) { /* inconsistent data */
		d->size = 0;
		d->run = 0;
	}
	if (d->size >= total)
		d->run = 0;
}

/* ================================================================== */
/* Encoder */
/* ================================================================== */

void sc_enc_put(struct sc_enc *e, u32 b)
{
	if (e->size < SC_BLOCK_MAX)
		e->out[e->size++] = (u8)b;
	else
		e->ok = 0;
}

void sc_enc_put16(struct sc_enc *e, u32 v, int big_endian)
{
	sc_enc_put(e, big_endian ? v >> 8 : v);
	sc_enc_put(e, big_endian ? v : v >> 8);
}

void sc_enc_block(struct sc_enc *e, const u8 *p, u32 n)
{
	if (n > SC_BLOCK_MAX || e->size + n > SC_BLOCK_MAX) {
		e->ok = 0;
		return;
	}
	memcpy(e->out + e->size, p, n);
	e->size += n;
}

void sc_enc_pend(struct sc_enc *e, u32 b)
{
	if (e->npend < SC_BLOCK_MAX)
		e->pend[e->npend++] = (u8)b;
	else
		e->ok = 0;
}

void sc_enc_group_flush(struct sc_enc *e)
{
	sc_enc_put(e, e->flag);
	sc_enc_block(e, e->pend, e->npend);
	e->flag = 0;
	e->nbits = 0;
	e->npend = 0;
}

void sc_enc_flag_lsb(struct sc_enc *e, u32 bit)
{
	if (e->nbits == 8)
		sc_enc_group_flush(e);
	e->flag |= (bit & 1) << e->nbits;
	e->nbits++;
}

void sc_enc_group_finish(struct sc_enc *e)
{
	if (e->nbits == 0)
		return;
	while (e->nbits != 8)
		sc_enc_flag_lsb(e, 1);
	sc_enc_group_flush(e);
}

void sc_enc_flagged_literals(struct sc_enc *e, u32 end, u32 bit)
{
	for (; e->lit < end; e->lit++) {
		sc_enc_flag_lsb(e, bit);
		sc_enc_pend(e, e->src[e->lit]);
	}
}

void sc_enc_short_literals(struct sc_enc *e, u32 end, u32 longest)
{
	while (e->lit < end) {
		u32 n = sc_min(end - e->lit, longest);

		sc_enc_put(e, n - 1);
		sc_enc_block(e, e->src + e->lit, n);
		e->lit += n;
	}
}

/* Number of pairs of consecutive bytes in the source. */
static u32 pair_count(const struct sc_enc *e)
{
	return e->n ? e->n - 1 : 0;
}

int sc_enc_index_alloc(struct sc_enc *e)
{
	free(e->head);
	free(e->next);
	e->head = malloc(SC_PAIR_COUNT * sizeof(*e->head));
	e->next = malloc((pair_count(e) + 1) * sizeof(*e->next));
	if (!e->head || !e->next) {
		e->ok = 0;
		return 0;
	}
	/* SC_NIL everywhere */
	memset(e->head, 0xff, SC_PAIR_COUNT * sizeof(*e->head));
	return 1;
}

int sc_enc_index(struct sc_enc *e, u32 first)
{
	if (!sc_enc_index_alloc(e))
		return 0;
	for (u32 i = pair_count(e); i-- > first;) {
		u32 k = sc_pair(e->src + i);

		e->next[i] = e->head[k];
		e->head[k] = i;
	}
	return 1;
}

u8 *sc_enc_padded_source(const struct sc_enc *e, u32 size)
{
	u8 *p = calloc(1, (size_t)size + 1);

	if (p)
		memcpy(p, e->src, sc_min(size, e->n));
	return p;
}

u32 sc_match(const u8 *a, const u8 *b, u32 from, u32 max)
{
	while (from < max && a[from] == b[from])
		from++;
	return from;
}

u32 sc_run_length(const u8 *p, u32 max)
{
	u32 n = 2;

	while (n < max && p[n] == p[0])
		n++;
	return n;
}

u32 sc_alternate_length(const u8 *p, u32 max)
{
	u32 n = 2;

	while (n < max && p[n] == p[n & 1])
		n++;
	return n;
}

u32 sc_ramp_length(const u8 *p, u32 max, u8 step)
{
	u32 n = 2;

	while (n < max && p[n] == (u8)(p[n - 1] + step))
		n++;
	return n;
}

u32 sc_enc_first_candidate(struct sc_enc *e, u32 pos, u32 min_pos)
{
	u32 *head = &e->head[sc_pair(e->src + pos)];

	while (*head != SC_NIL && *head < min_pos)
		*head = e->next[*head];
	return *head;
}

u32 sc_enc_find(struct sc_enc *e, u32 pos, u32 max, u32 min_pos, u32 min_len,
		u32 *src)
{
	const u8 *cur = e->src + pos;
	u32 best = 0;

	for (u32 p = sc_enc_first_candidate(e, pos, min_pos);
	     p != SC_NIL && p < pos; p = e->next[p]) {
		u32 len = sc_match(e->src + p, cur, 2, max);

		if (len >= min_len && len > best) {
			best = len;
			*src = p;
			if (len == max)
				break;
		}
	}
	return best;
}

u8 sc_reverse_bits(u8 b)
{
	b = (u8)((b & 0xf0) >> 4 | (b & 0x0f) << 4);
	b = (u8)((b & 0xcc) >> 2 | (b & 0x33) << 2);
	return (u8)((b & 0xaa) >> 1 | (b & 0x55) << 1);
}

/* ================================================================== */
/* Format table and entry points */
/* ================================================================== */

static const struct sc_codec codecs[] = {
	{ SC_LZ1, 0, sc_lz2_decode, sc_lz2_encode },
	{ SC_LZ2, 1, sc_lz2_decode, sc_lz2_encode },
	{ SC_LZ3, 0, sc_lz3_decode, sc_lz3_encode },
	{ SC_LZ4, 0, sc_lz4_decode, sc_lz4_encode },
	{ SC_LZ5, 0, sc_lz5_decode, sc_lz5_encode },
	{ SC_LZ6, 0, sc_lz6_decode, sc_lz6_encode },
	{ SC_LZ7, 0, sc_lz7_decode, sc_lz7_encode },
	{ SC_LZ8, 0, sc_lz8_decode, sc_lz8_encode },
	{ SC_LZ9, 0, sc_lz9_decode, sc_lz9_encode },
	{ SC_LZ10, 0, sc_lz10_decode, sc_lz10_encode },
	{ SC_LZ11, 0, sc_lz11_decode, sc_lz11_encode },
	{ SC_LZ12, 0, sc_lz12_decode, sc_lz12_encode },
	{ SC_LZ13, 0, sc_lz13_decode, sc_lz13_encode },
	{ SC_LZ14, 0, sc_lz14_decode, sc_lz14_encode },
	{ SC_LZ15, 0, sc_lz15_decode, sc_lz15_encode },
	{ SC_LZ16, 0, sc_lz16_decode, sc_lz16_encode },
	{ SC_LZ17, 0, sc_lz17_decode, sc_lz17_encode },
	{ SC_LZ18, 0, sc_lz18_decode, sc_lz18_encode },
	{ SC_LZ19, 0, sc_lz19_decode, sc_lz19_encode },
	{ SC_LZ20, 1, sc_lz20_decode, sc_lz20_encode },
	{ SC_LZ21, 0, sc_lz21_decode, sc_lz21_encode },
	/* Old numbers, still accepted by the DLL. */
	{ 50, 0, sc_lz17_decode, sc_lz17_encode },
	{ 51, 0, sc_lz18_decode, sc_lz18_encode },
	{ 60, 0, sc_lz13_decode, sc_lz13_encode },
	{ SC_RLE1, 0, sc_rle1_decode, sc_rle1_encode },
	{ SC_RLE2, 0, sc_rle2_decode, sc_rle2_encode },
	{ SC_RLE3, 0, sc_rle3_decode, sc_rle3_encode },
	{ SC_RLE4, 0, sc_rle4_decode, sc_rle4_encode },
};

static const struct sc_codec *find_codec(u32 format)
{
	for (size_t i = 0; i < sizeof(codecs) / sizeof(codecs[0]); i++)
		if (codecs[i].format == format)
			return &codecs[i];
	return NULL;
}

int sc_is_format(u32 format)
{
	return find_codec(format) != NULL || sc_sfc_find(format) != NULL;
}

int sc_decode_dirty(struct sc_dec *d, u8 *out, u32 address, u32 max, u32 format,
		    u32 format2, u32 limit)
{
	const struct sc_codec *codec = find_codec(format);
	const struct sc_sfc *sfc = codec ? NULL : sc_sfc_find(format);

	if ((!codec && !sfc) || !sc_is_open())
		return 0;
	memset(d, 0, sizeof(*d));
	d->out = out;
	d->run = 1;
	d->max = max;
	d->limit = limit;
	d->fmt2 = format2 & ~SC_SMALLEST;
	d->big_endian = codec && codec->big_endian;
	sc_dec_goto(d, address);
	if (codec)
		codec->decode(d);
	else
		sc_sfc_decode(sfc, d);
	if (limit < SC_BLOCK_MAX && d->size >= limit)
		d->size = 0;
	return 1;
}

int sc_decode(struct sc_dec *d, u8 *out, u32 address, u32 max, u32 format,
	      u32 format2, u32 limit)
{
	memset(out, 0, SC_DECODE_SIZE);
	return sc_decode_dirty(d, out, address, max, format, format2, limit);
}

unsigned int SolarDecompress(void *Destination, unsigned int AddressToStart,
			     unsigned int MaxDataSize, unsigned int Format,
			     unsigned int Format2,
			     unsigned int *LastROMPosition)
{
	u8 *out = malloc(SC_DECODE_SIZE);
	struct sc_dec d;

	if (!out)
		return 0;
	if (!sc_decode(&d, out, AddressToStart, MaxDataSize, Format, Format2,
		       SC_BLOCK_MAX)) {
		free(out);
		return 0;
	}
	if (Destination)
		memcpy(Destination, out + d.start, sc_min(d.size, d.max));
	if (LastROMPosition)
		*LastROMPosition = d.pos;
	free(out);
	return d.size;
}

/*
 * One compression. The result is copied if its size is below `limit`.
 */
static u32 compress(const struct sc_codec *codec, const struct sc_sfc *sfc,
		    const void *source, void *destination, u32 size, u32 max,
		    u32 fmt2, int smallest, u32 limit)
{
	struct sc_enc e;

	memset(&e, 0, sizeof(e));
	e.src = source;
	e.n = size;
	e.fmt2 = fmt2;
	e.smallest = smallest;
	e.big_endian = codec && codec->big_endian;
	e.ok = 1;
	e.out = calloc(1, SC_DECODE_SIZE);
	e.pend = malloc(SC_BLOCK_MAX);
	if (!e.out || !e.pend)
		e.ok = 0;
	else if (codec)
		codec->encode(&e);
	else
		sc_sfc_encode(sfc, &e);

	if (!e.ok || e.size >= limit)
		e.size = 0;
	else if (destination)
		memcpy(destination, e.out + e.start, sc_min(e.size, max));
	free(e.out);
	free(e.pend);
	free(e.head);
	free(e.next);
	return e.size;
}

unsigned int SolarRecompress(const void *Source, void *Destination,
			     unsigned int DataSize, unsigned int MaxDataSize,
			     unsigned int Format, unsigned int Format2)
{
	const struct sc_codec *codec = find_codec(Format);
	const struct sc_sfc *sfc = codec ? NULL : sc_sfc_find(Format);
	u32 fmt2 = Format2 & ~SC_SMALLEST, size, smaller = 0;

	if ((!codec && !sfc) || !Source)
		return 0;
	size = compress(codec, sfc, Source, Destination, DataSize, MaxDataSize,
			fmt2, 0, SC_NIL);
	/*
	 * The plan of a few formats neglects a byte: the choices of the DLL
	 * remain candidates.
	 */
	if (codec && (Format2 & SC_SMALLEST))
		smaller = compress(codec, sfc, Source, Destination, DataSize,
				   MaxDataSize, fmt2, 1, size ? size : SC_NIL);
	return smaller ? smaller : size;
}
