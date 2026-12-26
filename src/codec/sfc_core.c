/*
 * sfc_core.c - tools of the SC_SFC_* formats: job, reading, writing, prefix
 * codes, Huffman and tiles. See sfc_core.h.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/sfc_core.h"

/*
 * Most that is read from the file: a 64 KB block and what it can cost at worst.
 */
#define SC_SOURCE_MAX 0x20000u

/* ================================================================== */
/* Job */
/* ================================================================== */

struct block {
	struct block *next;
	/* Aligns the data that follows. */
	union {
		long long i;
		double d;
		void *p;
	} align;
};

void sc_fail(struct sc_job *j)
{
	longjmp(j->stop, 1);
}

void *sc_alloc(struct sc_job *j, size_t size)
{
	struct block *b = calloc(1, sizeof(*b) + size);

	if (!b)
		sc_fail(j);
	b->next = j->blocks;
	j->blocks = b;
	return b + 1;
}

static void free_blocks(struct sc_job *j)
{
	while (j->blocks) {
		struct block *b = j->blocks;

		j->blocks = b->next;
		free(b);
	}
}

void sc_sfc_decode(const struct sc_sfc *c, struct sc_dec *d)
{
	struct sc_job j;
	u32 total = sc_file_size();
	const u8 *ram;
	u8 *copy = NULL;

	if (d->pos >= total)
		return;
	total = sc_min(total - d->pos, SC_SOURCE_MAX);
	ram = sc_ram(d->pos);
	if (!ram) {
		copy = malloc(total);
		if (!copy)
			return;
		total = sc_read(copy, total);
	}
	memset(&j, 0, sizeof(j));
	j.n = total;
	j.src = ram ? ram : copy;
	j.at = d->pos;
	j.bank_at =
		d->pos - (sc_file_size() % SC_LOROM_BANK == 0x200 ? 0x200 : 0);
	j.param = c->param;
	j.fmt2 = d->fmt2;
	j.max = d->max;
	j.out = d->out;
	j.limit = j.most = d->limit;
	j.fill = -1;
	if (setjmp(j.stop) == 0) {
		c->decode(&j);
		d->size = j.size;
		d->pos += j.end;
	} else {
		d->size = 0;
	}
	free_blocks(&j);
	free(copy);
}

void sc_sfc_encode(const struct sc_sfc *c, struct sc_enc *e)
{
	struct sc_job j;

	if (e->n == 0 || e->n > c->max || e->n % c->multiple != 0) {
		e->ok = 0;
		return;
	}
	memset(&j, 0, sizeof(j));
	j.src = e->src;
	j.n = e->n;
	j.param = c->param;
	j.fmt2 = e->fmt2;
	if (setjmp(j.stop) == 0) {
		c->encode(&j);
		sc_enc_block(e, j.result, j.result_size);
	} else {
		e->ok = 0;
	}
	free_blocks(&j);
}

void sc_smallest(struct sc_enc *e, sc_smallest_fn *fn, u32 arg)
{
	struct sc_job j;

	memset(&j, 0, sizeof(j));
	j.src = e->src;
	j.n = e->n;
	j.fmt2 = e->fmt2;
	if (setjmp(j.stop) == 0)
		fn(&j, e, arg);
	else
		e->ok = 0;
	free_blocks(&j);
}

/* ================================================================== */
/* Decoder output */
/* ================================================================== */

void sc_expect(struct sc_job *j, u32 size)
{
	if (size > j->most)
		sc_fail(j);
	j->limit = size;
	j->clip = 1;
}

void sc_expect16(struct sc_job *j, u32 size)
{
	sc_expect(j, size ? size : 0x10000);
}

void sc_expect_format2(struct sc_job *j)
{
	sc_expect(j, j->fmt2 ? j->fmt2 : sc_min(j->max, SC_BLOCK_MAX));
}

void sc_put(struct sc_job *j, u32 b)
{
	if (j->size < j->limit)
		j->out[j->size++] = (u8)b;
	else if (!j->clip)
		sc_fail(j);
}

void sc_put_run(struct sc_job *j, u32 b, u32 n)
{
	while (n-- > 0)
		sc_put(j, b);
}

/* Byte located `ahead` bytes (at least 1) before the start of the block. */
static u32 byte_before(struct sc_job *j, u32 ahead)
{
	if (j->before && ahead <= j->nbefore)
		return j->before[j->nbefore - ahead];
	if (j->fill < 0)
		sc_fail(j);
	return (u32)j->fill;
}

void sc_copy(struct sc_job *j, u32 dist, u32 n)
{
	if (dist == 0)
		sc_fail(j);
	while (n-- > 0) {
		if (j->clip && !sc_more(j))
			return;
		sc_put(j, dist > j->size ? byte_before(j, dist - j->size) :
					   j->out[j->size - dist]);
	}
}

void sc_reverse(u8 *p, u32 n)
{
	for (u32 i = 0; i < n / 2; i++) {
		u8 t = p[i];

		p[i] = p[n - 1 - i];
		p[n - 1 - i] = t;
	}
}

/* ================================================================== */
/* Reading */
/* ================================================================== */

static u32 unit_size(int kind)
{
	return kind & SC_WORD ? 2 : 1;
}

/*
 * Reads a unit; if it is missing, the error waits until its bits are needed.
 */
static u32 fetch(struct sc_in *in, int *missing)
{
	u32 size = unit_size(in->kind), v;

	if (in->kind & SC_CUT && in->end - in->pos == 1) {
		*missing = 0;
		return in->p[in->pos++];
	}
	*missing = in->end - in->pos < size;
	if (*missing)
		return 0;
	v = in->p[in->pos];
	if (size == 2)
		v |= (u32)in->p[in->pos + 1] << 8;
	in->pos += size;
	return v;
}

static struct sc_in open_buffer(struct sc_job *j, const u8 *p, u32 pos, u32 end,
				int kind)
{
	struct sc_in in;

	if (pos > end)
		sc_fail(j);
	memset(&in, 0, sizeof(in));
	in.j = j;
	in.p = p;
	in.pos = pos;
	in.end = end;
	in.kind = kind;
	if (kind & SC_AHEAD) {
		in.next = fetch(&in, &in.next_missing);
		in.next_end = in.pos;
	}
	return in;
}

struct sc_in sc_open(struct sc_job *j, u32 pos, int kind)
{
	return open_buffer(j, j->src, pos, j->n, kind);
}

struct sc_in sc_open_reversed(struct sc_job *j, u32 pos, u32 end, int kind)
{
	u8 *p;

	if (pos > end || end > j->n)
		sc_fail(j);
	p = sc_alloc(j, end - pos);
	memcpy(p, j->src + pos, end - pos);
	sc_reverse(p, end - pos);
	return open_buffer(j, p, 0, end - pos, kind);
}

void sc_next_bank(struct sc_in *in, u32 size)
{
	u32 mark = in->j->bank_at + in->pos - 1;

	in->pos += size - 1 - mark % size;
}

void sc_done(struct sc_in *in)
{
	sc_in_trim(in);
	if (in->kind & SC_AHEAD && !in->next_missing && in->pos == in->next_end)
		in->pos -= unit_size(in->kind);
	if (in->pos > in->j->end)
		in->j->end = in->pos;
}

u32 sc_u8(struct sc_in *in)
{
	if (in->pos >= in->end)
		sc_fail(in->j);
	return in->p[in->pos++];
}

u32 sc_u16(struct sc_in *in)
{
	u32 a = sc_u8(in);

	return a | sc_u8(in) << 8;
}

u32 sc_u16b(struct sc_in *in)
{
	u32 a = sc_u8(in);

	return a << 8 | sc_u8(in);
}

u32 sc_u24(struct sc_in *in)
{
	u32 a = sc_u16(in);

	return a | sc_u8(in) << 16;
}

u32 sc_u32(struct sc_in *in)
{
	u32 a = sc_u16(in);

	return a | sc_u16(in) << 16;
}

u32 sc_u32b(struct sc_in *in)
{
	u32 a = sc_u16b(in);

	return a << 16 | sc_u16b(in);
}

void sc_raw(struct sc_in *in, u32 n)
{
	while (n-- > 0)
		sc_put(in->j, sc_u8(in));
}

void sc_in_ready(struct sc_in *in)
{
	if (in->left != 0)
		return;
	if (in->kind & SC_AHEAD) {
		in->word = in->next;
		in->word_end = in->next_end;
		in->missing = in->next_missing;
		in->next = fetch(in, &in->next_missing);
		in->next_end = in->pos;
	} else {
		in->word = fetch(in, &in->missing);
		in->word_end = in->pos;
	}
	in->left = 8 * unit_size(in->kind);
}

void sc_in_trim(struct sc_in *in)
{
	if (in->kind & SC_PRE && in->left == 8 * unit_size(in->kind) &&
	    in->pos == in->word_end) {
		if (!in->missing)
			in->pos -= unit_size(in->kind);
		in->left = 0;
	}
}

u32 sc_bit(struct sc_in *in)
{
	u32 b;

	sc_in_ready(in);
	if (in->missing)
		sc_fail(in->j);
	in->left--;
	if (in->kind & SC_LSB) {
		b = in->word & 1;
		in->word >>= 1;
	} else {
		b = in->word >> in->left & 1;
	}
	if (in->kind & SC_PRE)
		sc_in_ready(in);
	return b;
}

u32 sc_bits(struct sc_in *in, u32 n)
{
	u32 v = 0;

	while (n-- > 0)
		v = v << 1 | sc_bit(in);
	return v;
}

u32 sc_bits_low(struct sc_in *in, u32 n)
{
	u32 v = 0;

	for (u32 i = 0; i < n; i++)
		v |= sc_bit(in) << i;
	return v;
}

/* ================================================================== */
/* Writing */
/* ================================================================== */

static void grow(struct sc_out *o, u32 more)
{
	u8 *p;

	if (o->cap - o->n >= more)
		return;
	o->cap = (o->n + more) * 2;
	p = sc_alloc(o->j, o->cap);
	memcpy(p, o->p, o->n);
	o->p = p; /* the old buffer will be freed with the job */
}

struct sc_out sc_new(struct sc_job *j, u32 header, int kind)
{
	struct sc_out o;

	memset(&o, 0, sizeof(o));
	o.j = j;
	o.kind = kind;
	o.cap = header + 0x400;
	o.p = sc_alloc(j, o.cap);
	if (kind & SC_AHEAD) {
		o.next = header;
		header += unit_size(kind);
	}
	o.n = header;
	return o;
}

void sc_w8(struct sc_out *o, u32 v)
{
	grow(o, 1);
	o->p[o->n++] = (u8)v;
}

void sc_w16(struct sc_out *o, u32 v)
{
	sc_w8(o, v);
	sc_w8(o, v >> 8);
}

void sc_w16b(struct sc_out *o, u32 v)
{
	sc_w8(o, v >> 8);
	sc_w8(o, v);
}

void sc_w24b(struct sc_out *o, u32 v)
{
	sc_w8(o, v >> 16);
	sc_w16b(o, v);
}

void sc_wn(struct sc_out *o, const u8 *p, u32 n)
{
	grow(o, n);
	memcpy(o->p + o->n, p, n);
	o->n += n;
}

void sc_out_ready(struct sc_out *o)
{
	u32 size = unit_size(o->kind), here = o->n;

	if (o->left != 0)
		return;
	sc_w8(o, 0);
	if (size == 2)
		sc_w8(o, 0);
	if (o->kind & SC_AHEAD) {
		o->unit = o->next;
		o->next = here;
	} else {
		o->unit = here;
	}
	o->left = 8 * size;
}

void sc_out_trim(struct sc_out *o)
{
	u32 size = unit_size(o->kind);

	if (o->kind & SC_AHEAD) {
		if (o->next + size == o->n)
			o->n -= size;
	} else if (o->left == 8 * size && o->unit + size == o->n) {
		o->n -= size;
		o->left = 0;
	}
}

void sc_wbit(struct sc_out *o, u32 b)
{
	u32 at;

	sc_out_ready(o);
	o->left--;
	at = o->kind & SC_LSB ? 8 * unit_size(o->kind) - 1 - o->left : o->left;
	if (b & 1)
		o->p[o->unit + at / 8] |= (u8)(1u << at % 8);
	if (o->kind & SC_PRE)
		sc_out_ready(o);
}

void sc_wbits(struct sc_out *o, u32 v, u32 n)
{
	while (n-- > 0)
		sc_wbit(o, v >> n);
}

void sc_wbits_low(struct sc_out *o, u32 v, u32 n)
{
	for (u32 i = 0; i < n; i++)
		sc_wbit(o, v >> i);
}

void sc_append(struct sc_out *o, const struct sc_out *tail)
{
	sc_wn(o, tail->p, tail->n);
}

void sc_swap_pairs(u8 *p, u32 n)
{
	for (u32 i = 0; i + 1 < n; i += 2) {
		u8 t = p[i];

		p[i] = p[i + 1];
		p[i + 1] = t;
	}
}

void sc_set16(u8 *p, u32 v)
{
	p[0] = (u8)v;
	p[1] = (u8)(v >> 8);
}

void sc_set16b(u8 *p, u32 v)
{
	p[0] = (u8)(v >> 8);
	p[1] = (u8)v;
}

void sc_set_size16(struct sc_job *j, u8 *p, u32 size)
{
	if (size >= 0x10000)
		sc_fail(j);
	sc_set16(p, size);
}

void sc_set32(u8 *p, u32 v)
{
	sc_set16(p, v);
	sc_set16(p + 2, v >> 16);
}

void sc_set32b(u8 *p, u32 v)
{
	sc_set16b(p, v >> 16);
	sc_set16b(p + 2, v);
}

void sc_offer(struct sc_job *j, const struct sc_out *o)
{
	if (j->result && j->result_size <= o->n)
		return;
	j->result = sc_alloc(j, o->n);
	memcpy(j->result, o->p, o->n);
	j->result_size = o->n;
}

/* ================================================================== */
/* Prefix codes */
/* ================================================================== */

u32 sc_scatter(u32 v, u32 mask)
{
	u32 r = 0;

	for (; mask != 0; mask &= mask - 1, v >>= 1)
		if (v & 1)
			r |= mask & (~mask + 1);
	return r;
}

u32 sc_gather(u32 v, u32 mask)
{
	u32 r = 0;

	for (u32 bit = 1; mask != 0; mask &= mask - 1, bit <<= 1)
		if (v & mask & (~mask + 1))
			r |= bit;
	return r;
}

u32 sc_log2(u32 v)
{
	u32 n = 0;

	while (v >>= 1)
		n++;
	return n;
}

u32 sc_width(u32 v)
{
	return v ? sc_log2(v) + 1 : 0;
}

/*
 * Is the code, or only its leading bits (skip = number of missing bits), in r?
 */
static int in_range(const struct sc_range *r, u32 code, u32 skip)
{
	if (r->mask)
		return (code & ~(r->mask >> skip)) == r->code >> skip;
	return code >= r->code >> skip &&
	       code <= (r->code + (r->max - r->min)) >> skip;
}

int sc_range(struct sc_in *in, struct sc_in *raw, const struct sc_range *t,
	     u32 n, u32 *v)
{
	u32 code = 0, longest = 0, flip = in->kind & SC_FLIP ? 1 : 0;

	for (u32 k = 0; k < n; k++)
		if (t[k].bits - t[k].raw - t[k].low > longest)
			longest = t[k].bits - t[k].raw - t[k].low;
	for (u32 bits = 0;; bits++) {
		for (u32 k = 0; k < n; k++) {
			const struct sc_range *r = &t[k];

			if (r->bits - r->raw - r->low != bits ||
			    !in_range(r, code, r->raw + r->low))
				continue;
			if (r->raw)
				code = code << 8 | sc_u8(raw);
			if (r->low)
				code = code << r->low | sc_bits_low(in, r->low);
			*v = r->mask ? r->min + sc_gather(code, r->mask) :
				       r->min + (code - r->code);
			if (in_range(r, code, 0) && *v <= r->max)
				return 1;
			*v = code;
			return 0;
		}
		if (bits == longest)
			break;
		code = code << 1 | (sc_bit(in) ^ flip);
	}
	*v = code;
	return 0;
}

u32 sc_need(struct sc_in *in, const struct sc_range *t, u32 n)
{
	u32 v;

	if (!sc_range(in, in, t, n, &v))
		sc_fail(in->j);
	return v;
}

u8 sc_rnc_margin(int ahead, u32 n, u32 packed)
{
	int margin = ahead - (int)(n - packed);

	margin = (margin > 0 ? margin : 0) + 2;
	return (u8)(margin < 0xff ? margin : 0xff);
}

const struct sc_range *sc_range_of(const struct sc_range *t, u32 n, u32 v)
{
	for (u32 k = 0; k < n; k++)
		if (v >= t[k].min && v <= t[k].max)
			return &t[k];
	return NULL;
}

void sc_wrange(struct sc_out *o, struct sc_out *raw, const struct sc_range *t,
	       u32 n, u32 v)
{
	const struct sc_range *r = sc_range_of(t, n, v);
	u32 code;

	if (!r)
		sc_fail(o->j);
	code = r->code +
	       (r->mask ? sc_scatter(v - r->min, r->mask) : v - r->min);
	sc_wbits(o, (o->kind & SC_FLIP ? ~code : code) >> (r->raw + r->low),
		 r->bits - r->raw - r->low);
	if (r->raw)
		sc_w8(raw, code);
	sc_wbits_low(o, code, r->low);
}

/* ================================================================== */
/* Huffman */
/* ================================================================== */

struct weight {
	u32 freq;
	u32 symbol;
};

static int by_weight(const void *a, const void *b)
{
	const struct weight *x = a, *y = b;

	if (x->freq != y->freq)
		return x->freq < y->freq ? -1 : 1;
	return x->symbol < y->symbol ? -1 : x->symbol > y->symbol;
}

/*
 * Optimal lengths, at most `limit` bits (package-merge algorithm). At each
 * level, the list merges the leaves and the pairs of the previous level, by
 * increasing weight; leaf[] records which ones are leaves.
 */
static void package_merge(struct sc_job *j, struct sc_huff *h,
			  const struct weight *w, u32 used, u32 limit)
{
	u32 size = 0, take, *list, *pairs;
	u8 *leaf;

	list = sc_alloc(j, 2 * used * sizeof(*list));
	pairs = sc_alloc(j, used * sizeof(*pairs));
	leaf = sc_alloc(j, (size_t)limit * 2 * used);
	for (u32 level = 0; level < limit; level++) {
		u32 npairs = size / 2, a = 0, b = 0;

		for (u32 i = 0; i < npairs; i++)
			pairs[i] = list[2 * i] + list[2 * i + 1];
		for (size = 0; a < used || b < npairs; size++) {
			int is_leaf = b == npairs ||
				      (a < used && w[a].freq <= pairs[b]);
			leaf[level * 2 * used + size] = (u8)is_leaf;
			list[size] = is_leaf ? w[a++].freq : pairs[b++];
		}
	}
	/*
	 * The first 2(n-1) items of the last level give the solution.
	 */
	take = 2 * used - 2;
	for (u32 level = limit; level-- > 0 && take > 0;) {
		u32 leaves = 0;

		for (u32 i = 0; i < take; i++)
			leaves += leaf[level * 2 * used + i];
		for (u32 i = 0; i < leaves; i++)
			h->bits[w[i].symbol]++;
		take = 2 * (take - leaves);
	}
}

void sc_huff_build(struct sc_job *j, struct sc_huff *h, const u32 *freq, u32 n,
		   u32 limit)
{
	struct weight *w = sc_alloc(j, (n + 1) * sizeof(*w));
	u32 used = 0;

	memset(h, 0, sizeof(*h));
	for (u32 i = 0; i < n; i++)
		if (freq[i])
			w[used++] = (struct weight){ freq[i], i };
	limit = sc_min(limit, SC_HUFF_BITS);
	if (used == 1) {
		h->bits[w[0].symbol] = 1;
	} else if (used > 1) {
		if ((used - 1) >> limit)
			sc_fail(j);
		qsort(w, used, sizeof(*w), by_weight);
		package_merge(j, h, w, used, limit);
	}
	sc_huff_codes(j, h, n);
}

void sc_huff_codes(struct sc_job *j, struct sc_huff *h, u32 n)
{
	u32 code = 0;

	h->n = 0;
	h->longest = 0;
	memset(h->count, 0, sizeof(h->count));
	for (u32 bits = 1; bits <= SC_HUFF_BITS; bits++) {
		code <<= 1;
		for (u32 i = 0; i < n; i++) {
			if (h->bits[i] != bits)
				continue;
			if (code >> bits)
				sc_fail(j); /* impossible lengths */
			h->word[h->n++] = (u16)i;
			h->code[i] = code++;
			h->count[bits]++;
			h->longest = bits;
		}
	}
}

u32 sc_huff_read(struct sc_in *in, const struct sc_huff *h)
{
	u32 code = 0, first = 0, index = 0;

	for (u32 bits = 1; bits <= h->longest; bits++) {
		code = code << 1 | sc_bit(in);
		first <<= 1;
		if (code - first < h->count[bits])
			return h->word[index + (code - first)];
		index += h->count[bits];
		first += h->count[bits];
	}
	sc_fail(in->j);
	return 0;
}

void sc_huff_write(struct sc_out *o, const struct sc_huff *h, u32 symbol)
{
	sc_wbits(o, h->code[symbol], h->bits[symbol]);
}

void sc_huff_put_tree_code(struct sc_out *o, const struct sc_huff *h, u32 index)
{
	u32 w = h->word[index], bits = h->bits[w];

	/* As many descents as there are zeros at the end of the code. */
	for (u32 k = 0; k < bits && !(h->code[w] >> k & 1); k++)
		sc_wbit(o, 1);
	sc_wbit(o, 0);
}

/* ================================================================== */
/* Miscellaneous */
/* ================================================================== */

u32 sc_crc16(const u8 *p, u32 n)
{
	u32 c = 0;

	while (n-- > 0) {
		c ^= *p++;
		for (u32 k = 0; k < 8; k++)
			c = c >> 1 ^ (c & 1 ? 0xa001 : 0);
	}
	return c;
}

void sc_tiles_to_pixels(const u8 *src, u8 *dst, u32 n)
{
	for (u32 t = 0; t + 32 <= n; t += 32, src += 32)
		for (u32 row = 0; row < 8; row++)
			for (u32 x = 0; x < 8; x++) {
				const u8 *p = src + 2 * row;
				u32 bit = 7 - x;
				*dst++ = (u8)((p[0] >> bit & 1) |
					      (p[1] >> bit & 1) << 1 |
					      (p[16] >> bit & 1) << 2 |
					      (p[17] >> bit & 1) << 3);
			}
}

void sc_tiles_from_pixels(const u8 *src, u8 *dst, u32 n)
{
	memset(dst, 0, n);
	for (u32 t = 0; t + 32 <= n; t += 32, dst += 32)
		for (u32 row = 0; row < 8; row++)
			for (u32 x = 0; x < 8; x++) {
				u8 *p = dst + 2 * row;
				u32 bit = 7 - x, v = *src++;

				p[0] |= (u8)((v & 1) << bit);
				p[1] |= (u8)((v >> 1 & 1) << bit);
				p[16] |= (u8)((v >> 2 & 1) << bit);
				p[17] |= (u8)((v >> 3 & 1) << bit);
			}
}

/*
 * Place in the tile of the byte that holds pixels 2k and 2k + 1 of a row.
 */
static u32 pair_place(u32 row, u32 k, int order)
{
	return order == SC_TILE_ROWS ? 4 * row + k : 8 * k + row;
}

void sc_tiles_pack(const u8 *src, u8 *dst, u32 n, int order)
{
	u8 pixels[64];

	for (u32 t = 0; t + 32 <= n; t += 32) {
		sc_tiles_to_pixels(src + t, pixels, 32);
		for (u32 row = 0; row < 8; row++)
			for (u32 k = 0; k < 4; k++) {
				const u8 *p = pixels + 8 * row + 2 * k;

				dst[t + pair_place(row, k, order)] =
					(u8)(p[0] << 4 | p[1]);
			}
	}
}

void sc_tiles_unpack(u8 *data, u32 n, int order)
{
	u8 pixels[64];

	for (u32 t = 0; t + 32 <= n; t += 32) {
		for (u32 row = 0; row < 8; row++)
			for (u32 k = 0; k < 4; k++) {
				u8 b = data[t + pair_place(row, k, order)];

				pixels[8 * row + 2 * k] = b >> 4;
				pixels[8 * row + 2 * k + 1] = b & 15;
			}
		sc_tiles_from_pixels(pixels, data + t, 32);
	}
}
