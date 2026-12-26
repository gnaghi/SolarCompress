/*
 * codec_breath.c - graphics of Breath of Fire and Breath of Fire II.
 *
 * The block is split into groups of 16 bytes. A group: a common byte c, a
 * 16-bit mask, high byte first, then one byte per bit set to 1; bits set to 0
 * stand for c. A group can also be written as is.
 *   Breath of Fire     c = $15 announces 16 bytes as is
 *   Breath of Fire II  two variants, chosen by bit 22 of the pointer:
 *     PLAIN   a single c, written at the head of the block, for all groups;
 *     MARKED  at the head, two marks. c = the first one: 16 bytes as is;
 *             c = the second one: the block goes on at the start of the next
 *             bank.
 */
#include <string.h>

#include "codec/sfc_core.h"
#include "codec/sfc_formats.h"

#define GROUP 16u
#define BOF_RAW 0x15u
#define BANK_SIZE 0x10000u /* HiROM */

/* Size given by Format2; failing that, MaxDataSize. */
static void expect(struct sc_job *j, u32 size)
{
	sc_expect(j, size ? size : sc_min(j->max, SC_BLOCK_MAX));
}

static void get_group(struct sc_in *in, u32 common)
{
	u32 mask = sc_u8(in) << 8;

	mask |= sc_u8(in);
	for (u32 bit = 1u << (GROUP - 1); bit != 0; bit >>= 1)
		sc_put(in->j, mask & bit ? sc_u8(in) : common);
}

static void put_group(struct sc_out *o, const u8 *p, u32 common)
{
	u32 mask = 0;

	for (u32 i = 0; i < GROUP; i++)
		mask = mask << 1 | (p[i] != common);
	sc_w8(o, mask >> 8);
	sc_w8(o, mask & 0xff);
	for (u32 i = 0; i < GROUP; i++)
		if (p[i] != common)
			sc_w8(o, p[i]);
}

/*
 * Most frequent byte of the group, among those that `banned` allows;
 * *count = number of times.
 */
static u32 most_common(const u8 *p, const u8 *banned, u32 *count)
{
	u32 best = SC_NIL;

	*count = 0;
	for (u32 i = 0; i < GROUP; i++) {
		u32 n = 0;

		if (banned[p[i]])
			continue;
		for (u32 k = i; k < GROUP; k++)
			n += p[k] == p[i];
		if (n > *count) {
			*count = n;
			best = p[i];
		}
	}
	return best;
}

/* Cost of a group whose common byte appears `count` times. */
static u32 group_cost(u32 count)
{
	return count > 2 ? 3 + GROUP - count : 1 + GROUP;
}

static void put_marked(struct sc_out *o, const u8 *p, const u8 *banned, u32 raw)
{
	u32 count, common = most_common(p, banned, &count);

	if (group_cost(count) <= GROUP) {
		sc_w8(o, common);
		put_group(o, p, common);
	} else {
		sc_w8(o, raw);
		sc_wn(o, p, GROUP);
	}
}

void sc_breath_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	expect(j, j->fmt2);
	while (sc_more(j)) {
		u32 c = sc_u8(&in);

		if (c == BOF_RAW)
			sc_raw(&in, GROUP);
		else
			get_group(&in, c);
	}
	sc_done(&in);
}

void sc_breath_encode(struct sc_job *j)
{
	static const u8 banned[0x100] = { [BOF_RAW] = 1 };
	struct sc_out o = sc_new(j, 0, 0);

	for (u32 i = 0; i < j->n; i += GROUP)
		put_marked(&o, j->src + i, banned, BOF_RAW);
	sc_offer(j, &o);
}

void sc_breath_2_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 a = sc_u8(&in), b;

	expect(j, j->fmt2 & 0xffff);
	if (!(j->fmt2 & SC_BOF2_MARKED)) {
		while (sc_more(j))
			get_group(&in, a);
		sc_done(&in);
		return;
	}
	b = sc_u8(&in);
	while (sc_more(j)) {
		u32 c = sc_u8(&in);

		if (c == a) {
			sc_raw(&in, GROUP);
		} else if (c == b) {
			sc_next_bank(&in, BANK_SIZE);
		} else {
			get_group(&in, c);
		}
	}
	sc_done(&in);
}

/* PLAIN variant: the most frequent byte of the whole block. */
static void encode_plain(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	u32 count[0x100] = { 0 }, common = 0;

	for (u32 i = 0; i < j->n; i++)
		count[j->src[i]]++;
	for (u32 c = 1; c < 0x100; c++)
		if (count[c] > count[common])
			common = c;
	sc_w8(&o, common);
	for (u32 i = 0; i < j->n; i += GROUP)
		put_group(&o, j->src + i, common);
	sc_offer(j, &o);
}

/*
 * MARKED variant: the marks are the bytes that cost the least to ban. The bank
 * mark is never written: the place of the block is unknown.
 */
static void encode_marked(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	u8 banned[0x100] = { 0 };
	u32 loss[0x100] = { 0 }, mark[2];

	for (u32 i = 0; i < j->n; i += GROUP) {
		u32 count, next, c;

		c = most_common(j->src + i, banned, &count);
		banned[c] = 1;
		most_common(j->src + i, banned, &next);
		banned[c] = 0;
		loss[c] += group_cost(next) - group_cost(count);
	}
	for (u32 k = 0; k < 2; k++) {
		mark[k] = SC_NIL;
		for (u32 c = 0; c < 0x100; c++)
			if (!banned[c] &&
			    (mark[k] == SC_NIL || loss[c] < loss[mark[k]]))
				mark[k] = c;
		banned[mark[k]] = 1;
		sc_w8(&o, mark[k]);
	}
	for (u32 i = 0; i < j->n; i += GROUP)
		put_marked(&o, j->src + i, banned, mark[0]);
	sc_offer(j, &o);
}

void sc_breath_2_encode(struct sc_job *j)
{
	if (j->fmt2 & SC_BOF2_MARKED)
		encode_marked(j);
	else
		encode_plain(j);
}
