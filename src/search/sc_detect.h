/*
 * sc_detect.h - format recognition, common to SolarDetect and SolarScan.
 */
#ifndef SC_DETECT_H
#define SC_DETECT_H

#include "search/sc_model.h"

/* A trial: one format at one address. */
struct sc_trial {
	u32 address, end, format, size;
	/*
	 * Natural logarithm, in hundredths, of the ratio between the odds that
	 * the block is real and those that there is nothing at this address.
	 */
	int odds;
	/*
	 * Part of odds due to the selectivity of the format. To be subtracted
	 * to compare two formats that read the same block.
	 */
	int strict;
	int refined; /* odds is final */
};

struct sc_detector;

/* True if the format can be recognized without other information. */
int sc_detectable(u32 format);
/* True if it quickly rejects almost all arbitrary data. */
int sc_format_is_strict(u32 format);
struct sc_detector *sc_detector_new(void); /* NULL if memory runs out */
void sc_detector_free(struct sc_detector *d);
/*
 * Ignore blocks of `limit` bytes or more: this is much faster, since arbitrary
 * data often gives huge blocks.
 */
void sc_detector_set_limit(struct sc_detector *d, u32 limit);
/*
 * Read a block and estimate its odds from at most `max` bytes of its content.
 * The estimate is a little too optimistic: see sc_detector_refine. Return 0 if
 * the block is unreadable or larger than its content.
 */
int sc_detector_try(struct sc_detector *d, struct sc_trial *t, u32 address,
		    u32 format, u32 max);
/*
 * First sorting, without estimating anything: the end of the block if it is
 * readable and has a common size and compression, otherwise 0.
 */
u32 sc_detector_glance(struct sc_detector *d, u32 address, u32 format);
/* Recompress the block: odds can only go down. */
void sc_detector_refine(struct sc_detector *d, struct sc_trial *t);
/*
 * Redo the estimate with more content, then recompress. Stop as soon as the
 * odds no longer reach `least`, and then return 0.
 * `trusted`: do not recompress, the slowest part, as there is other evidence.
 */
int sc_detector_confirm(struct sc_detector *d, struct sc_trial *t, int least,
			int trusted);
/* exp(odds / 100) in 1/1024; bounded so that a few hundred can be added up. */
u64 sc_odds_ratio(int odds);

#define SC_MEASURE_ALL 0x4000u /* bytes useful to the estimate */

#endif
