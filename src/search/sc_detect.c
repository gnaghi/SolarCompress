/*
 * sc_detect.c - SolarDetect: which format may a block have?
 *
 * Almost all decoders get something out of any data. Two ideas help to sort:
 *   - properly decompressed data contains less information than the block read,
 *     whereas decoded noise contains as much (sc_model.h);
 *   - recompressed in the same format, it gives back about the size of the
 *     block read. A false block, on the other hand, is full of useless commands.
 * Weaker clues are added: round size, readable block right after, etc. The
 * weights come from a logistic regression on 585 known blocks of 37 games and
 * 160 addresses taken at random.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/sfc_core.h"
#include "search/sc_detect.h"

#define FORMATS 266u
#define SIZE_MIN 16u

/* Weights of the clues, in hundredths. */
#define W_BASE (-525.) /* it is rare to come across a block */
#define W_GAIN 388. /* information gained, from -1 to GAIN_MAX */
#define W_GAIN_LOG 70.1 /* ... per doubling of the size */
#define W_EXTRA (-623.) /* beyond GAIN_MAX: too good to be true */
#define W_LOG (-1.4) /* per doubling of the size */
#define W_WASTE (-3925.) /* block more than 5% larger than necessary */
#define W_BIGGER (-4078.) /* block smaller than what we can do */
#define W_LOOSE (-316.) /* block barely compressed */
#define W_GROWN (-162.) /* block larger than its content */
#define W_FLAT (-867.) /* almost empty content */
#define W_RAW 34. /* block itself compressible */
#define W_TILE 144. /* size multiple of 32... */
#define W_PAGE 180. /* ... and of 256 */
#define W_NEXT 252. /* another block is readable right after */
#define W_STRICT 0.795 /* the format rejects almost all; see strictness */
#define W_NEXT_STRICT 0.605 /* ... and it also reads the next block */
#define W_SAME 245. /* ... and of the same size */
#define GAIN_MAX 0.45

/*
 * Formats that cannot be recognized without other information: the size, a
 * dictionary or a mode are given by Format2, or the block is read backwards.
 */
static const u16 excluded[] = {
	SC_LZ15,
	SC_LZ16,
	SC_LZ21,
	SC_RLE2,
	SC_RLE3,
	SC_RLE4,
	SC_SECRET_OF_MANA_TILES,
	SC_SECRET_OF_MANA_MAP,
	SC_TRIALS_OF_MANA_LZSS,
	SC_SNES_BRR,
	SC_TACTICS_OGRE_3,
	SC_FF6_TEXT,
	SC_CHRONO_TRIGGER_TEXT,
	SC_SUPER_MARIO_RPG_TEXT,
	SC_SHADOWRUN_TEXT,
	SC_SDD1,
	SC_SPC7110,
	SC_MEGA_MAN_X2,
	SC_ZELDA_TEXT,
	SC_DRAGON_QUEST_TEXT,
	SC_OLIVIAS_MYSTERY,
	SC_SOTSUGYOU_BANGAI_HEN,
	SC_SUPER_BOMBERMAN_5,
	SC_SUPER_JINSEI_GAME,
	SC_SUPER_SOUKOBAN,
	SC_WIZARDRY_5_2,
	SC_SKY_BLAZER,
	SC_BUBSY_2,
	SC_TRIALS_OF_MANA_TEXT,
	SC_TRIALS_OF_MANA_SCRIPT,
	SC_BREATH_OF_FIRE,
	SC_BREATH_OF_FIRE_2,
	SC_BREATH_OF_FIRE_TEXT,
	SC_BREATH_OF_FIRE_2_TEXT,
	SC_DRAGON_QUEST_5_TEXT,
	SC_TRIALS_OF_MANA_XOR,
	SC_FF6_JAPAN_TEXT,
};

/*
 * By format number, -100 * ln(share of arbitrary addresses that it manages to
 * read), measured at 6000 places of 41 games. 0: it reads about everything, and
 * its success teaches nothing; 940: it read nothing.
 */
static const u16 strictness[FORMATS] = {
	/*   0 */ 0,   0,   33,	 10,  28,  0,	415, 381, 151, 144,
	/*  10 */ 220, 42,  329, 169, 0,   0,	462, 445, 0,   0,
	/*  20 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/*  30 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/*  40 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/*  50 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/*  60 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/*  70 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/*  80 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/*  90 */ 0,   0,   0,	 0,   0,   0,	0,   0,	  0,   0,
	/* 100 */ 0,   0,   0,	 0,   527, 0,	0,   0,	  781, 0,
	/* 110 */ 248, 0,   119, 0,   0,   0,	0,   0,	  0,   500,
	/* 120 */ 0,   942, 0,	 0,   0,   0,	0,   12,  0,   566,
	/* 130 */ 239, 239, 168, 942, 942, 942, 685, 527, 942, 168,
	/* 140 */ 581, 942, 407, 0,   0,   647, 575, 942, 0,   942,
	/* 150 */ 942, 942, 0,	 0,   102, 102, 287, 0,	  79,  467,
	/* 160 */ 0,   942, 537, 149, 942, 168, 341, 832, 333, 545,
	/* 170 */ 605, 0,   0,	 209, 132, 781, 62,  62,  781, 59,
	/* 180 */ 942, 0,   126, 942, 59,  0,	722, 942, 0,   0,
	/* 190 */ 781, 942, 493, 0,   236, 942, 376, 467, 534, 942,
	/* 200 */ 942, 443, 832, 942, 0,   658, 382, 500, 331, 534,
	/* 210 */ 570, 832, 486, 942, 942, 0,	832, 942, 527, 781,
	/* 220 */ 0,   316, 0,	 0,   942, 781, 0,   832, 671, 781,
	/* 230 */ 722, 722, 942, 832, 781, 209, 493, 0,	  658, 781,
	/* 240 */ 832, 0,   781, 337, 832, 59,	466, 0,	  121, 0,
	/* 250 */ 137, 136, 403, 0,   0,   0,	0,   0,	  0,   0,
	/* 260 */ 0,   137, 0,	 17,  942, 0,
};

#define STRICT 500 /* fewer than 7 addresses in 1000 */

struct sc_detector {
	struct sc_model *model;
	u8 *source, *out, *again;
	u32 limit; /* size that a block must not reach */
	u32 at, have; /* `source`: bytes present, from address at */
	u32 bits[SC_MEASURE_ALL * 5 / 4 + 1]; /* information of its start */
	u32 measured; /* bytes taken into account in bits */
};

int sc_detectable(u32 format)
{
	/* 50, 51, 60: other names of LZ17, LZ18 and LZ13 */
	if (!sc_is_format(format) || (format > SC_LZ21 && format < SC_RLE1))
		return 0;
	for (u32 i = 0; i < SC_COUNT(excluded); i++)
		if (excluded[i] == format)
			return 0;
	return 1;
}

int sc_format_is_strict(u32 format)
{
	return strictness[format] >= STRICT;
}

struct sc_detector *sc_detector_new(void)
{
	struct sc_detector *d = calloc(1, sizeof(*d));

	if (!d)
		return NULL;
	d->limit = SC_BLOCK_MAX;
	d->model = sc_model_new();
	d->source = malloc(SC_BLOCK_MAX * 2);
	d->out = malloc(SC_DECODE_SIZE);
	d->again = calloc(1, SC_DECODE_SIZE);
	if (d->model && d->source && d->out && d->again)
		return d;
	sc_detector_free(d);
	return NULL;
}

void sc_detector_set_limit(struct sc_detector *d, u32 limit)
{
	d->limit = limit;
}

void sc_detector_free(struct sc_detector *d)
{
	if (!d)
		return;
	sc_model_free(d->model);
	free(d->source);
	free(d->out);
	free(d->again);
	free(d);
}

static void load(struct sc_detector *d, u32 address)
{
	sc_seek(address);
	d->at = address;
	d->measured = 0;
	d->have = sc_read(d->source, SC_BLOCK_MAX * 2);
}

static double clamp(double v, double low, double high)
{
	return v < low ? low : v > high ? high : v;
}

#define SC_ODDS_MIN (-400) /* less than 2 chances in 100 */

/* Readable block, that does not make the data larger? */
static int plausible(u32 size, u32 packed)
{
	return size >= SIZE_MIN && size <= SC_BLOCK_MAX && packed > 0 &&
	       packed <= size + size / 8 + 8;
}

/* Information of the first n bytes of the block. Measured once per address. */
static u32 source_bits(struct sc_detector *d, u32 n)
{
	u32 most = SC_COUNT(d->bits) - 1;

	if (n > d->measured) {
		d->measured = sc_min(sc_max(n * 2, 256), sc_min(most, d->have));
		sc_model_bits(d->model, d->source, d->measured, d->bits);
	}
	return d->bits[n];
}

static int only_whole_tiles(u32 format)
{
	return format == SC_TRIALS_OF_MANA_SPRITES ||
	       format == SC_TRIALS_OF_MANA_BLOCKS ||
	       format == SC_FRONT_MISSION_TILES;
}

static int odds(struct sc_detector *d, const struct sc_trial *t, const u8 *out,
		u32 max)
{
	u32 packed = t->end - t->address, n = sc_min(t->size, max);
	/* part of the block that matches, roughly, the first n bytes */
	u32 part = sc_max((u32)((u64)packed * n / t->size), 1), before, after;
	double bits = 8.0 * part, gain, log = sc_model_log2(packed) / 256.0, w;

	before = sc_min(source_bits(d, part), 8 * part);
	after = sc_model_bits(d->model, out, n, NULL);
	gain = ((double)before - after) / bits;

	w = W_BASE + W_LOG * log + W_GAIN * clamp(gain, -1, GAIN_MAX) +
	    W_GAIN_LOG * clamp(gain, 0, GAIN_MAX) * log +
	    W_EXTRA * clamp(gain - GAIN_MAX, 0, 1) +
	    W_LOOSE * clamp((double)packed / t->size - 0.75, 0, 1) +
	    W_FLAT * clamp(0.15 - after / bits, 0, 1);
	if (packed > t->size)
		w += W_GROWN;
	if (before < 0.8 * bits)
		w += W_RAW;
	/* Some formats give only round sizes: this teaches nothing. */
	if (t->size % 32 == 0 && !only_whole_tiles(t->format))
		w += W_TILE;
	if (t->size % 256 == 0 && t->format != SC_TRIALS_OF_MANA_BLOCKS)
		w += W_PAGE;
	return (int)w;
}

/* Clues drawn from what follows the block; uses d->again. */
static int odds_of_next(struct sc_detector *d, struct sc_trial *t)
{
	struct sc_dec next;
	double w = 0;

	sc_decode(&next, d->again, t->end, SC_BLOCK_MAX, t->format, 0,
		  d->limit);
	if (next.size != 0 && next.pos > t->end + 4 &&
	    next.pos - t->end <= next.size + next.size / 8 + 8) {
		w += W_NEXT;
		t->strict += (int)(W_NEXT_STRICT * strictness[t->format]);
	}
	if (next.size == t->size && t->format != SC_TRIALS_OF_MANA_BLOCKS &&
	    t->format != SC_FRONT_MISSION_TILES)
		w += W_SAME;
	return (int)w;
}

int sc_detector_try(struct sc_detector *d, struct sc_trial *t, u32 address,
		    u32 format, u32 max)
{
	struct sc_dec r;

	if (sc_format_is_strict(format) &&
	    (!sc_decode_dirty(&r, d->again, address, SC_BLOCK_MAX, format, 0,
			      d->limit) ||
	     r.pos <= address || !plausible(r.size, r.pos - address)))
		return 0;
	if (!sc_decode(&r, d->out, address, SC_BLOCK_MAX, format, 0,
		       d->limit) ||
	    r.pos <= address || !plausible(r.size, r.pos - address))
		return 0;
	/* The block itself is needed only if it looks good, which is rare. */
	if (d->have == 0 || d->at != address)
		load(d, address);
	if (r.pos - address > d->have)
		return 0;
	t->address = address;
	t->end = r.pos;
	t->format = format;
	t->size = r.size;
	t->refined = 0;
	t->strict = (int)(W_STRICT * strictness[format]);
	t->odds = odds(d, t, d->out + r.start, max);
	/* No need to look further if it is already lost. */
	if (t->odds + t->strict > -1000)
		t->odds += odds_of_next(d, t);
	t->odds += t->strict;
	return 1;
}

u32 sc_detector_glance(struct sc_detector *d, u32 address, u32 format)
{
	struct sc_dec r;

	if (address >= sc_file_size() ||
	    !sc_decode_dirty(&r, d->again, address, SC_BLOCK_MAX, format, 0,
			     d->limit) ||
	    r.pos <= address || r.size < SIZE_MIN * 8 ||
	    r.pos - address > r.size / 5 * 4 || r.pos - address < r.size / 10)
		return 0;
	return r.pos;
}

void sc_detector_refine(struct sc_detector *d, struct sc_trial *t)
{
	struct sc_dec r;
	u32 size;
	double ratio;

	sc_decode(&r, d->out, t->address, SC_BLOCK_MAX, t->format, 0,
		  SC_BLOCK_MAX);
	size = SolarRecompress(d->out + r.start, d->again, t->size,
			       SC_BLOCK_MAX, t->format, SC_SMALLEST);
	ratio = (double)size / (t->end - t->address);
	t->odds += (int)(W_WASTE * clamp(0.95 - ratio, 0, 0.25) +
			 W_BIGGER * clamp(ratio - 1, 0, 0.125));
	t->refined = 1;
}

int sc_detector_confirm(struct sc_detector *d, struct sc_trial *t, int least,
			int trusted)
{
	/* Measures more and more reliable and slow, and margin left to each. */
	static const struct {
		u32 max;
		int doubt;
	} steps[] = { { 0x200, 350 }, { 0x800, 0 } };

	for (u32 i = 0; i < SC_COUNT(steps); i++) {
		sc_detector_try(d, t, t->address, t->format, steps[i].max);
		if (t->odds < least - steps[i].doubt)
			return 0;
	}
	if (!trusted)
		sc_detector_refine(d, t);
	return t->odds >= least;
}

u64 sc_odds_ratio(int odds)
{
	/* (1 + x / 1024) to the power 1024 */
	double x = 1 + clamp(odds, -1000, 1500) / 100 / 1024;

	for (int i = 0; i < 10; i++)
		x *= x;
	return (u64)(x * 1024);
}

/*
 * The trial with the best odds among those of `t`, NULL if n = 0. When equal,
 * the smallest format number.
 */
static struct sc_trial *best_of(struct sc_trial *t, u32 n)
{
	struct sc_trial *best = NULL;

	for (u32 i = 0; i < n; i++)
		if (!best || t[i].odds > best->odds ||
		    (t[i].odds == best->odds && t[i].format < best->format))
			best = &t[i];
	return best;
}

unsigned int SolarDetect(unsigned int Address, SolarBlock *Results,
			 unsigned int MaxResults)
{
	struct sc_trial *trials, *t;
	struct sc_detector *d;
	u32 count = 0, done = 0;
	u64 total = sc_odds_ratio(0); /* "there is nothing" */

	if (!sc_is_open() || !Results || Address >= sc_file_size())
		return 0;
	trials = malloc(FORMATS * sizeof(*trials));
	d = trials ? sc_detector_new() : NULL;
	if (!d) {
		free(trials);
		return 0;
	}
	for (u32 f = 0; f < FORMATS; f++)
		if (sc_detectable(f) &&
		    sc_detector_try(d, &trials[count], Address, f,
				    SC_MEASURE_ALL))
			count++;
	/*
	 * As recompression, rather slow, can only lower the odds, a final trial
	 * that comes first will stay there.
	 */
	while (done < MaxResults && (t = best_of(trials, count)) != NULL &&
	       t->odds > SC_ODDS_MIN) {
		SolarBlock *b = &Results[done];

		if (!t->refined) {
			sc_detector_refine(d, t);
			continue;
		}
		b->Address = t->address;
		b->End = t->end;
		b->Format = t->format;
		b->Size = t->size;
		b->Score = (unsigned int)t->odds; /* temporary */
		total += sc_odds_ratio(t->odds);
		done++;
		*t = trials[--count];
	}
	for (u32 i = 0; i < count; i++)
		total += sc_odds_ratio(trials[i].odds);
	for (u32 i = 0; i < done; i++)
		Results[i].Score =
			(unsigned int)(100 *
				       sc_odds_ratio((int)Results[i].Score) /
				       total);
	sc_detector_free(d);
	free(trials);
	return done;
}
