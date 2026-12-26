/*
 * solar.h - tools shared by several formats of this directory.
 *
 *   solar_commands.c  the commands of LZ1, LZ2, LZ3, LZ5, LZ19 and LZ20;
 *   solar_groups.c    the groups of eight items of LZ8, LZ11, LZ14 and LZ21;
 *   solar_tools.c     the plan of minimum cost and the choice between several
 *                     trials.
 */
#ifndef SOLAR_H
#define SOLAR_H

#include "codec/sfc_core.h"

/* ------------------------------ commands ----------------------------- */

/*
 * Header of a command: 3 bits of type and 5 of length - 1, or 111, 3 bits of
 * type and 10 of length. Four types are common to all these formats.
 */
enum { SC_CMD_RAW, SC_CMD_RUN, SC_CMD_ALT, SC_CMD_INC };

#define SC_CMD_LONGEST 0x400u
#define SC_CMD_END 0xffu

/* Bytes of a command, kept from one read to the next at the end of the file. */
struct sc_operands {
	u8 cmd, a, b;
};

/* Returns the length; *type receives the type. */
u32 sc_dec_command(struct sc_dec *d, struct sc_operands *o, u32 *type);
/* Executes one of the four common types. */
void sc_dec_basic(struct sc_dec *d, struct sc_operands *o, u32 type, u32 len);

/* Past 0x400, length on 16 bits (LZ20). */
void sc_enc_command(struct sc_enc *e, u32 type, u32 len);
/* One of the four common types, from the bytes s to produce. */
void sc_enc_basic(struct sc_enc *e, u32 type, u32 len, const u8 *s);
/* Emits the pending literals up to `end`. */
void sc_enc_command_literals(struct sc_enc *e, u32 end, u32 longest);
/* The current byte remains a literal. */
void sc_enc_command_skip(struct sc_enc *e, u32 longest);
/* The command emitted has produced len bytes. */
void sc_enc_advance(struct sc_enc *e, u32 len);

/* Lengths of the fills possible at a position; 0: none. */
struct sc_fills {
	u32 run, alt, inc;
};

struct sc_fills sc_find_fills(const u8 *cur, u32 max);
/* Emits the run, else the alternation, else the ramp. */
u32 sc_enc_fill(struct sc_enc *e, const struct sc_fills *f, const u8 *cur);

/* Two struct sc_cmd: length on 5 bits, or on 10 with one more byte. */
#define SC_FORMS(name, source, base, ...)                              \
	{ .tag = name,                                                 \
	  .src = source,                                               \
	  .min = 1,                                                    \
	  .max = 0x20,                                                 \
	  .cost = base,                                                \
	  __VA_ARGS__ },                                               \
	{                                                              \
		.tag = name, .src = source, .min = 0x21, .max = 0x400, \
		.cost = base + 1, __VA_ARGS__                          \
	}

/* --------------------------- groups of eight ------------------------- */

/*
 * Eight items preceded by a flag byte, low bit first: 1 for a literal, 0 for a
 * copy of at least 3 bytes coded on 16 bits.
 */
struct sc_groups {
	u32 longest, window;
	u32 pad; /* zero bytes usable before the data */
	/* value of the copy made at `at`, written low byte first */
	u32 (*code)(u32 at, u32 dist, u32 len);
	/* looks for a copy at e->pos; returns its length, or 0 */
	u32 (*find)(struct sc_enc *e, const struct sc_groups *g, u32 *dist);
};

/* The longest copy. */
u32 sc_groups_find(struct sc_enc *e, const struct sc_groups *g, u32 *dist);
/* ... or nothing if the next position offers better. */
u32 sc_groups_find_lazy(struct sc_enc *e, const struct sc_groups *g, u32 *dist);
/* All the items, but not the end of the last group. */
void sc_groups_encode(struct sc_enc *e, const struct sc_groups *g);
void sc_groups_best(struct sc_job *j, struct sc_enc *e,
		    const struct sc_groups *g);
/*
 * Complete encoder: size on 16 bits, zeros up to `header` bytes, then the
 * groups. `best` is the minimum cost version.
 */
void sc_groups_encode16(struct sc_enc *e, const struct sc_groups *g, u32 header,
			sc_smallest_fn *best);

/* ---------------------------- miscellaneous -------------------------- */

/*
 * Plan made of single literals (cost 9) and of only one form of copy: tag 0 for
 * a literal, 1 for a copy.
 */
void sc_plan_lzss(struct sc_plan *p, struct sc_job *j, u32 pad, u32 min,
		  u32 max, u32 dist, u32 copy_cost);
/* Tries at i the n forms of one command, for at most len bytes. */
void sc_plan_forms(struct sc_plan *p, u32 i, const struct sc_cmd *c, u32 n,
		   u32 len, u32 src);
/* Alternating bytes from i on, based on the length found at i + 1. */
u32 sc_plan_alternate(const struct sc_plan *p, u32 i, u32 next);

/* The smallest of several trials written in turn to e->out. */
struct sc_trials {
	u8 *out;
	u32 size, mode;
};

int sc_trials_start(struct sc_trials *t);
void sc_trials_offer(struct sc_trials *t, const struct sc_enc *e, u32 mode);
/* Puts the best one back in e and frees the memory; 0 if none succeeded. */
int sc_trials_finish(struct sc_trials *t, struct sc_enc *e);
/* Puts the encoder back at the start, with `header` bytes reserved. */
void sc_enc_restart(struct sc_enc *e, u32 header);

#endif
