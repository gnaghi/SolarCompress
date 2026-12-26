/*
 * sc_scan.c - SolarScan: the compressed blocks of a ROM.
 *
 * Trying all formats at each byte would take days, and chance would give many
 * false blocks. So the way games are organized is put to use:
 *   1. the addresses to try are those designated by tables of 3-byte pointers,
 *      the starts of banks and the ends of padding, then the end of each block
 *      found, since blocks follow one another;
 *   2. a game has only a few formats: a sample of these addresses, tried with
 *      all of them, reveals them, especially when many blocks follow one
 *      another;
 *   3. only these formats are tried at all these addresses; and even at all the
 *      others, for those that reject almost all data.
 */
#include <stdlib.h>
#include <string.h>

#include "search/sc_detect.h"

#define FORMATS 266u
/* Bytes measured at the first trial: few when there are many formats. */
#define MEASURE_MANY 0x100u
#define MEASURE_FEW 0x200u
/* The first trial is imprecise: margin left to the second. */
#define DOUBT 350
#define TABLE_GAP 0x4000u /* between two addresses of a table */
#define TABLE_SHORT 3u /* pointers in a table, at least */
#define TABLE_LONG 8u /* ... and for it to be unlikely due to chance */
/* Addresses where all formats are tried, per reason to try them. */
#define SAMPLES 500u
#define NUM_SAMPLES 3u
#define SAMPLE_LIMIT 0x4010u /* size of the blocks of the sample */
#define CHAIN 3u /* blocks that must follow one another */
#define CHAIN_LONG 32u /* ... and how far to follow a promising chain */
#define PROMISING 12u /* chains to follow, per format */
#define SCORE_WEAK 5000u /* below this, it cannot be trusted */
#define SCORE_SHARE 6u /* share of the best score that a format must reach */
#define WINDOWS 8u /* windows tried byte by byte, and their size */
#define WINDOW 0x800u
#define WINDOW_LIMIT 0x1010u /* size of the blocks looked for there */
#define BANK 0x8000u
#define PADDING 16u /* equal bytes that make a padding */
#define CHAIN_DOUBT (-200)
#define ALIKE 30 /* gap that does not decide between two variants */
#define CHAIN_SURE 2000 /* ... to look for nothing else at this place */
#define CHAIN_LARGE 500 /* ... to look only for small blocks there */
#define CHAIN_MIN 300 /* cumulative odds to appear in the result */
/*
 * Once the formats are known, an address designated by a pointer or by the end
 * of a block has better odds than another: lower thresholds.
 */
#define ODDS_ANYWHERE 250
#define ODDS_POINTED (-50)
#define ODDS_CHAINED (-150)
#define ODDS_SURE (-400) /* ... and even more so after a long chain */
/* A very large block is rare, and slow to check. */
#define ODDS_LARGE 100
/* ... especially if it is not compressed: padding often reads this way. */
#define ODDS_STORED 500
/* Lead of a series of blocks over the large block that covers it. */
#define ODDS_INNER 500

/*
 * Reason to try an address. BOUNDARY: start of a bank or end of a padding;
 * IN_TABLE: pointed to by a long table.
 */
enum { ANYWHERE, BOUNDARY, POINTED, IN_TABLE, CHAINED };

/* A block retained, and the cumulative odds of the chain it belongs to. */
struct found {
	struct sc_trial t;
	int chain;
	u32 previous; /* block before it in the chain, or SC_NIL */
	int inner; /* cumulative odds inside a large block */
	int kept;
};

/* End of a chain of blocks, and their cumulative odds. */
struct chain {
	u32 end;
	int sum;
};

struct scan {
	struct sc_detector *d;
	u32 start, end;
	u8 *why; /* per address, from start */
	u32 formats[FORMATS], num_formats;
	struct found *found;
	/* Current chain of each format, and the one that a large block ends. */
	struct chain chain[FORMATS], large[FORMATS];
	u32 sure; /* end of the chains no longer in doubt */
	u32 count, room;
	int every_byte;
	SolarScanProgress *progress;
	void *user;
	int failed;
};

/* -------------------------- addresses to try -------------------------- */

static u32 target_at(const struct scan *s, const u8 *rom, u32 i, u32 type,
		     u32 header)
{
	u32 a = sc_pointer_target(sc_pair(rom + i) | (u32)rom[i + 2] << 16,
				  type, header);

	return a >= s->start && a < s->end ? a : SC_NO_TARGET;
}

/*
 * A table: increasing pointers, close to one another, at regular intervals.
 * Mark the addresses designated by the one that starts at i, and return the
 * position that follows its last pointer.
 */
static u32 mark_table(struct scan *s, const u32 *target, u32 count, u32 i,
		      u32 step)
{
	u32 end = i + step, length = 1, why;

	while (end < count && target[end] != SC_NO_TARGET &&
	       target[end] > target[end - step] &&
	       target[end] - target[end - step] < TABLE_GAP) {
		end += step;
		length++;
	}
	why = length >= TABLE_LONG ? IN_TABLE : POINTED;
	for (u32 k = i; length >= TABLE_SHORT && k < end; k += step) {
		u8 *w = &s->why[target[k] - s->start];

		*w = (u8)sc_max(*w, why);
	}
	return end;
}

static int mark_pointers(struct scan *s)
{
	static const u8 strides[] = { 2, 3, 4, 5, 6, 7, 8, 10, 12, 16 };
	u32 size = sc_file_size(), type = SolarGetROMType(),
	    header = sc_header_flag();
	const u8 *rom = sc_ram(0);
	u32 *target;

	if (type == SC_NOBANK || size < 32)
		return 1;
	target = malloc(size * sizeof(*target));
	if (!target)
		return 0;
	for (u32 i = 0; i + 2 < size; i++)
		target[i] = target_at(s, rom, i, type, header);
	for (u32 k = 0; k < sizeof(strides); k++)
		for (u32 first = 0; first < strides[k]; first++)
			for (u32 i = first; i < size - 2;)
				i = target[i] == SC_NO_TARGET ?
					    i + strides[k] :
					    mark_table(s, target, size - 2, i,
						       strides[k]);
	free(target);
	return 1;
}

/* Where a game often starts a series of blocks. */
static void mark_boundaries(struct scan *s)
{
	const u8 *rom = sc_ram(0);
	u32 header = sc_header_size(sc_file_size()), same = 0;

	for (u32 i = 0; i < s->end; i++) {
		int first = (i - header) % BANK == 0 ||
			    (same >= PADDING && rom[i] != rom[i - 1]);

		same = i != 0 && rom[i] == rom[i - 1] ? same + 1 : 1;
		if (first && i >= s->start && s->why[i - s->start] == ANYWHERE)
			s->why[i - s->start] = BOUNDARY;
	}
}

static int report(struct scan *s, u32 done, u32 total)
{
	u32 percent = (u32)((u64)done * 100 / (total ? total : 1));

	if (!s->progress || s->progress(percent, s->count, s->user))
		return 1;
	s->failed = 1; /* stop requested */
	return 0;
}

/* ------------------------------- trials ------------------------------- */

static int add(struct scan *s, const struct sc_trial *t)
{
	if (s->count == s->room) {
		u32 room = s->room ? s->room * 2 : 256;
		struct found *p = realloc(s->found, room * sizeof(*p));

		if (!p) {
			s->failed = 1;
			return 0;
		}
		s->found = p;
		s->room = room;
	}
	s->found[s->count].t = *t;
	s->found[s->count].chain = 0;
	s->found[s->count].kept = 0;
	s->found[s->count++].previous = SC_NIL;
	return 1;
}

/* Bytes all equal: nothing to read here. */
static int is_blank(u32 address)
{
	const u8 *p = sc_ram(address);
	u32 n = sc_min(sc_file_size() - address, 16);

	return n < 4 || memcmp(p, p + 1, n - 1) == 0;
}

/*
 * Read blocks that follow one another, with at most one byte of padding between
 * them. Return their number, `max` at most.
 */
static u32 follow(struct scan *s, u32 address, u32 format, struct sc_trial *t,
		  u32 max)
{
	u32 n = 0;

	while (n < max) {
		u32 last = address + (n != 0);

		while (address <= last &&
		       (address >= s->end || is_blank(address) ||
			!sc_detector_try(s->d, &t[n], address, format,
					 MEASURE_MANY) ||
			t[n].odds < CHAIN_DOUBT))
			address++;
		if (address > last)
			break;
		address = t[n++].end;
	}
	return n;
}

/* Retain the start of a chain of likely blocks. */
static void sample_at(struct scan *s, u32 address, u32 format)
{
	struct sc_trial t[CHAIN];
	int sum = 0;

	if (follow(s, address, format, t, CHAIN) < CHAIN)
		return;
	for (u32 i = 0; i < CHAIN; i++) {
		if (!sc_detector_confirm(s->d, &t[i], 0, 0))
			return;
		sum += t[i].odds;
	}
	t[0].odds = sum;
	add(s, &t[0]);
}

/*
 * Try all formats at SAMPLES addresses at most, evenly spread among those
 * marked `why`. `step`: rank of this sample.
 */
static void sample(struct scan *s, int why, u32 step)
{
	u32 size = s->end - s->start, candidates = 0, seen = 0, tried = 0;

	for (u32 i = 0; i < size; i++)
		candidates += s->why[i] == why;
	for (u32 i = 0; i < size; i++) {
		if (s->why[i] != why ||
		    (u64)seen++ * SAMPLES < (u64)tried * candidates)
			continue;
		tried++;
		/* half of the work for the NUM_SAMPLES samples */
		if (!report(s, tried + step * sc_min(SAMPLES, candidates),
			    sc_min(SAMPLES, candidates) * NUM_SAMPLES * 2))
			return;
		for (u32 k = 0; k < s->num_formats; k++)
			sample_at(s, s->start + i, s->formats[k]);
	}
}

/* Do blocks of this format follow one another here? Very rough, but fast. */
static int looks_chained(struct scan *s, u32 address, u32 format)
{
	for (u32 n = 0; n < CHAIN; n++) {
		u32 next = sc_detector_glance(s->d, address, format);

		if (next == 0 && n != 0)
			next = sc_detector_glance(s->d, address + 1, format);
		if (next == 0)
			return 0;
		address = next;
	}
	return 1;
}

static int by_promise(const void *a, const void *b)
{
	const struct sc_trial *x = &((const struct found *)a)->t,
			      *y = &((const struct found *)b)->t;

	if (x->format != y->format)
		return x->format < y->format ? -1 : 1;
	if (x->odds != y->odds)
		return x->odds > y->odds ? -1 : 1;
	return x->address < y->address ? -1 : x->address > y->address;
}

/* Follow a chain as far as possible; return its cumulative odds. */
static u32 long_chain(struct scan *s, u32 address, u32 format, u32 *end)
{
	struct sc_trial t[CHAIN_LONG];
	u32 n = follow(s, address, format, t, CHAIN_LONG), sum = 0;

	*end = address;
	for (u32 i = 0; i < n; i++) {
		if (!sc_detector_confirm(s->d, &t[i], 0, 1))
			break;
		sum += (u32)t[i].odds;
		*end = t[i].end;
	}
	return sum;
}

/*
 * Follow the starts of chains found, and forget them. score[format] adds up the
 * odds of their blocks. Return the best score.
 */
static u32 follow_samples(struct scan *s, u32 *score)
{
	u32 top = 0, followed = 0, end = 0;

	qsort(s->found, s->count, sizeof(*s->found), by_promise);
	for (u32 i = 0; i < s->count && !s->failed; i++) {
		const struct sc_trial *t = &s->found[i].t,
				      *last = &s->found[i ? i - 1 : 0].t;

		if (i == 0 || t->format != last->format)
			followed = end = 0;
		/* not the same chain twice, in general */
		if (followed++ >= PROMISING ||
		    (t->address < end && t->address >= last->address))
			continue;
		score[t->format] += long_chain(s, t->address, t->format, &end);
		top = sc_max(top, score[t->format]);
	}
	s->count = 0;
	return top;
}

/*
 * Last resort, when the designated addresses gave nothing: try all the bytes of
 * a few windows spread over the ROM, until sure. A format that finds blocks
 * everywhere teaches nothing there: it is dropped. Return the new best score.
 */
static u32 sample_windows(struct scan *s, u32 *score, u32 top)
{
	/* from the middle to the edges, so as not to start with the program */
	static const u8 order[] = { 4, 6, 2, 5, 3, 7, 1, 0 };
	u32 step = (s->end - s->start) / WINDOWS, hits[FORMATS] = { 0 };

	if (step < WINDOW)
		return top;
	for (u32 i = 0; i < WINDOWS * WINDOW && top < SCORE_WEAK; i++) {
		u32 at = s->start + order[i / WINDOW] * step + step / 2 +
			 i % WINDOW;

		if (i % 0x40 == 0 && !report(s, 50, 100))
			break;
		for (u32 k = 0; k < s->num_formats && !is_blank(at); k++) {
			u32 before;
			int chained;

			if (hits[k] > 32 + i / 16)
				continue;
			sc_detector_set_limit(s->d, WINDOW_LIMIT);
			chained = looks_chained(s, at, s->formats[k]);
			sc_detector_set_limit(s->d, SAMPLE_LIMIT);
			if (!chained)
				continue;
			hits[k]++;
			before = s->count;
			sample_at(s, at, s->formats[k]);
			/* nothing else will lead to the start of this chain */
			if (s->count != before)
				s->why[at - s->start] = CHAINED;
		}
		if (i % WINDOW == WINDOW - 1)
			top = sc_max(top, follow_samples(s, score));
	}
	return top;
}

/*
 * Keep the formats that give, in the sample, long chains of likely blocks.
 * Chance gives only short ones.
 */
static void find_formats(struct scan *s)
{
	u32 score[FORMATS] = { 0 }, top, n = 0;

	sc_detector_set_limit(s->d, SAMPLE_LIMIT);
	sample(s, IN_TABLE, 0);
	if (!s->failed)
		sample(s, POINTED, 1);
	if (!s->failed)
		sample(s, BOUNDARY, 2);
	top = follow_samples(s, score);
	if (top < SCORE_WEAK && !s->failed)
		top = sample_windows(s, score, top);
	sc_detector_set_limit(s->d, SC_BLOCK_MAX);
	for (u32 f = 0; f < FORMATS; f++)
		if (score[f] != 0 && score[f] >= top / SCORE_SHARE)
			s->formats[n++] = f;
	s->num_formats = n;
}

/* True if a block located at this address extends the chain. */
static int touches(const struct chain *c, u32 address)
{
	return address == c->end || address == c->end + 1;
}

/* Extend the current chain of the format, or start one. */
static void extend_chain(struct scan *s, const struct sc_trial *t)
{
	struct chain *c = &s->chain[t->format], *large = &s->large[t->format];
	int sum = touches(c, t->address) && c->sum > 0 ? c->sum : 0;

	if (touches(large, t->address))
		sum = large->sum > sum ? large->sum : sum;
	if (t->size >= SAMPLE_LIMIT) {
		if (t->address < large->end)
			return;
		/* It may hide others: look inside too. */
		large->end = t->end;
		large->sum = sum + t->odds;
		return;
	}
	if (t->address < c->end)
		return;
	c->end = t->end;
	c->sum = sum + t->odds;
	if (c->sum >= CHAIN_SURE)
		s->sure = sc_max(s->sure, c->end);
}

/* True if this address follows a sure chain of the same format. */
static int in_sure_chain(const struct scan *s, u32 address, u32 format)
{
	const struct chain *c = &s->chain[format], *large = &s->large[format];

	return (c->sum >= CHAIN_SURE && touches(c, address)) ||
	       (large->sum >= CHAIN_SURE && touches(large, address));
}

/* A large block, too unlikely for its size? */
static int too_large(const struct scan *s, const struct sc_trial *t, int sure)
{
	const struct chain *large = &s->large[t->format];

	if (t->size < SAMPLE_LIMIT)
		return 0;
	/* In a large block already well placed, look only for small ones. */
	if (large->sum >= CHAIN_LARGE && t->address < large->end)
		return 1;
	if (t->end - t->address >= t->size && !sc_format_is_strict(t->format))
		return t->odds < ODDS_STORED;
	return !sure && t->odds < ODDS_LARGE;
}

/*
 * Try the retained formats at an address. When nothing designates it (`why` =
 * ANYWHERE), only those that quickly reject almost everything, unless the
 * caller asked to try all the bytes.
 */
static void try_at(struct scan *s, u32 address, int why, int least)
{
	for (u32 i = 0; i < s->num_formats; i++) {
		u32 format = s->formats[i];
		int sure = in_sure_chain(s, address, format),
		    need = sure ? ODDS_SURE : least;
		struct sc_trial t;

		if (why == ANYWHERE && !s->every_byte &&
		    !sc_format_is_strict(format))
			continue;
		if (!sc_detector_try(s->d, &t, address, format, MEASURE_FEW) ||
		    t.odds < need - DOUBT || too_large(s, &t, sure) ||
		    !sc_detector_confirm(s->d, &t, need, sure))
			continue;
		if (!add(s, &t))
			return;
		extend_chain(s, &t);
		/* The next block, after a possible byte of padding. */
		for (u32 next = t.end; next <= t.end + 1 && next < s->end;
		     next++)
			s->why[next - s->start] = CHAINED;
	}
}

static void try_all(struct scan *s)
{
	static const int least[] = { ODDS_ANYWHERE, ODDS_ANYWHERE, ODDS_POINTED,
				     ODDS_POINTED, ODDS_CHAINED };
	u32 size = s->end - s->start;

	for (u32 i = 0; i < size && !s->failed; i++) {
		int why = s->why[i];

		if (i % 0x1000 == 0 && !report(s, size + i, size * 2))
			return;
		if (s->start + i >= s->sure && !is_blank(s->start + i))
			try_at(s, s->start + i, why, least[why]);
	}
}

/* ------------------------------- result ------------------------------- */

static int by_address(const void *a, const void *b)
{
	const struct sc_trial *x = &((const struct found *)a)->t,
			      *y = &((const struct found *)b)->t;

	if (x->address != y->address)
		return x->address < y->address ? -1 : 1;
	return x->format < y->format ? -1 : x->format > y->format;
}

static u32 chain_rank(const struct found *f)
{
	return f->chain > 0 ? sc_model_log2((u32)f->chain) >> 4 : 0;
}

/*
 * The best chains first. When about equal, the smallest number: several formats
 * are variants that often read the same blocks.
 */
static int by_chain(const void *a, const void *b)
{
	const struct found *x = a, *y = b;
	u32 cx = chain_rank(x), cy = chain_rank(y);

	if (cx != cy)
		return cx < cy ? 1 : -1;
	if (x->t.format != y->t.format)
		return x->t.format < y->t.format ? -1 : 1;
	return by_address(a, b);
}

/* Block of the same format that starts at `address`, s->found being sorted. */
static u32 find_block(const struct scan *s, u32 address, u32 format)
{
	u32 low = 0, high = s->count;

	while (low < high) {
		u32 mid = (low + high) / 2;

		if (s->found[mid].t.address < address)
			low = mid + 1;
		else
			high = mid;
	}
	for (; low < s->count && s->found[low].t.address == address; low++)
		if (s->found[low].t.format == format)
			return low;
	return SC_NIL;
}

/* Link the blocks of the same format that touch, and add up their odds. */
static void link_blocks(struct scan *s)
{
	for (u32 i = 0; i < s->count; i++) {
		s->found[i].chain = 0;
		s->found[i].previous = SC_NIL;
	}
	for (u32 i = 0; i < s->count; i++) {
		struct found *f = &s->found[i];
		u32 next = find_block(s, f->t.end, f->t.format);

		if (next == SC_NIL)
			next = find_block(s, f->t.end + 1, f->t.format);
		f->chain = (f->chain > 0 ? f->chain : 0) + f->t.odds;
		if (next == SC_NIL || s->found[next].chain > f->chain)
			continue;
		s->found[next].chain = f->chain;
		s->found[next].previous = i;
	}
	/* The whole chain receives the total, known at its end. */
	for (u32 i = s->count; i-- > 0;) {
		const struct found *f = &s->found[i];

		if (f->previous != SC_NIL &&
		    s->found[f->previous].chain < f->chain)
			s->found[f->previous].chain = f->chain;
	}
}

/* The best series of blocks inside s->found[i]. */
static int best_inside(struct scan *s, u32 i)
{
	const struct sc_trial *large = &s->found[i].t;
	int best = 0;

	for (u32 k = i + 1; k < s->count; k++) {
		struct found *f = &s->found[k];

		if (f->t.address >= large->end)
			break;
		f->inner = 0;
		if (f->t.address == large->address || f->t.end > large->end)
			continue;
		f->inner = f->t.odds;
		if (f->previous != SC_NIL && f->previous > i &&
		    s->found[f->previous].inner > 0)
			f->inner += s->found[f->previous].inner;
		best = f->inner > best ? f->inner : best;
	}
	return best;
}

/*
 * Forget the large blocks that cover a more likely series: the end of a bank,
 * for example, often reads as a block of 64 KiB.
 */
static void drop_large(struct scan *s)
{
	u32 count = 0;

	for (u32 i = 0; i < s->count; i++) {
		const struct sc_trial *t = &s->found[i].t;
		int odds = t->odds > 0 ? t->odds : 0;

		s->found[i].kept = t->size < SAMPLE_LIMIT ||
				   best_inside(s, i) < odds + ODDS_INNER;
	}
	for (u32 i = 0; i < s->count; i++)
		if (s->found[i].kept)
			s->found[count++] = s->found[i];
	s->count = count;
	for (u32 i = 0; i < count; i++)
		s->found[i].kept = 0;
}

/*
 * Among overlapping blocks, keep those of the best chains, and discard isolated
 * blocks that are too doubtful. s->why is used to mark the bytes taken.
 */
static void choose_blocks(struct scan *s)
{
	memset(s->why, 0, s->end - s->start);
	qsort(s->found, s->count, sizeof(*s->found), by_address);
	link_blocks(s);
	drop_large(s);
	link_blocks(s);
	qsort(s->found, s->count, sizeof(*s->found), by_chain);
	for (u32 i = 0; i < s->count; i++) {
		struct found *f = &s->found[i];
		u32 from = f->t.address - s->start,
		    to = sc_min(f->t.end, s->end) - s->start;

		if (f->chain < CHAIN_MIN || memchr(s->why + from, 1, to - from))
			continue;
		memset(s->why + from, 1, to - from);
		f->kept = 1;
	}
}

static int same_block(const struct sc_trial *a, const struct sc_trial *b)
{
	return a->address == b->address && a->end == b->end &&
	       a->size == b->size;
}

/* Place after the last trial made at the same address as s->found[i]. */
static u32 end_of_group(const struct scan *s, u32 i)
{
	u32 address = s->found[i].t.address;

	while (i < s->count && s->found[i].t.address == address)
		i++;
	return i;
}

static struct found *kept_in(struct scan *s, u32 i, u32 end)
{
	for (; i < end; i++)
		if (s->found[i].kept)
			return &s->found[i];
	return NULL;
}

/* To compare formats that read the same block. */
static int fair_odds(const struct sc_trial *t)
{
	return t->odds - t->strict;
}

/*
 * Variants of a format often read the same blocks. Recompress them, since this
 * is what tells the variants apart, and add up their odds in total.
 */
static void compare_twins(struct scan *s, u64 *total)
{
	u32 end;

	for (u32 i = 0; i < s->count; i = end) {
		const struct found *k;
		u32 same = 0;

		end = end_of_group(s, i);
		k = kept_in(s, i, end);
		for (u32 n = i; k && n < end; n++)
			same += same_block(&s->found[n].t, &k->t);
		for (u32 n = i; same > 1 && n < end; n++) {
			struct sc_trial *t = &s->found[n].t;

			if (!same_block(t, &k->t))
				continue;
			if (!t->refined)
				sc_detector_refine(s->d, t);
			/* 1000: to add up only positive numbers */
			total[t->format] += (u32)(fair_odds(t) > -1000 ?
							  fair_odds(t) + 1000 :
							  0);
		}
	}
}

/*
 * Take for each block kept the most likely variant or, if they are equally good,
 * the one that best suits the whole game. Forget the other trials.
 */
static void settle_formats(struct scan *s)
{
	u64 total[FORMATS] = { 0 };
	u32 kept = 0, end;

	qsort(s->found, s->count, sizeof(*s->found), by_address);
	compare_twins(s, total);
	for (u32 i = 0; i < s->count; i = end) {
		const struct found *k;
		struct found best;
		int most;

		end = end_of_group(s, i);
		k = kept_in(s, i, end);
		if (!k)
			continue;
		most = fair_odds(&k->t);
		for (u32 n = i; n < end; n++)
			if (same_block(&s->found[n].t, &k->t) &&
			    fair_odds(&s->found[n].t) > most)
				most = fair_odds(&s->found[n].t);
		best = *k;
		for (u32 n = i; n < end; n++) {
			const struct found *f = &s->found[n];
			u64 a = total[f->t.format], b = total[best.t.format];

			if (!same_block(&f->t, &k->t) ||
			    fair_odds(&f->t) < most - ALIKE)
				continue;
			/* when equal, the smallest number */
			if (fair_odds(&best.t) < most - ALIKE || a > b ||
			    (a == b && f->t.format < best.t.format))
				best = *f;
		}
		best.chain = k->chain;
		s->found[kept++] = best;
	}
	s->count = kept;
}

/* Formats requested, or all those that can be recognized. */
static void set_formats(struct scan *s, const unsigned int *formats, u32 n)
{
	u32 count = formats ? n : FORMATS;

	for (u32 i = 0; i < count && s->num_formats < FORMATS; i++) {
		u32 f = formats ? formats[i] : i;

		if (sc_detectable(f))
			s->formats[s->num_formats++] = f;
	}
}

unsigned int SolarScan(unsigned int Start, unsigned int End,
		       const unsigned int *Formats, unsigned int NumFormats,
		       unsigned int Flags, SolarBlock *Results,
		       unsigned int MaxResults, SolarScanProgress *Progress,
		       void *User)
{
	struct scan s;
	u32 count = 0;

	memset(&s, 0, sizeof(s));
	s.start = Start;
	s.end = End ? sc_min(End, sc_file_size()) : sc_file_size();
	s.every_byte = (Flags & SC_SCAN_EVERY_BYTE) != 0;
	s.progress = Progress;
	s.user = User;
	set_formats(&s, Formats, NumFormats);
	if (!sc_is_open() || s.start >= s.end || s.num_formats == 0 ||
	    !sc_hold())
		return 0;
	s.d = sc_detector_new();
	s.why = calloc(1, s.end - s.start);
	if (s.d && s.why && mark_pointers(&s)) {
		mark_boundaries(&s);
		if (!Formats)
			find_formats(&s);
		try_all(&s);
		if (s.count != 0) {
			choose_blocks(&s);
			settle_formats(&s);
		}
		count = s.count;
	}
	for (u32 i = 0; i < count && i < MaxResults && Results; i++) {
		const struct sc_trial *t = &s.found[i].t;
		u64 r = sc_odds_ratio(s.found[i].chain);

		Results[i].Address = t->address;
		Results[i].End = t->end;
		Results[i].Format = t->format;
		Results[i].Size = t->size;
		Results[i].Score = (unsigned int)(100 * r / (r + 1024));
	}
	sc_detector_free(s.d);
	free(s.why);
	free(s.found);
	sc_unhold();
	return count;
}
