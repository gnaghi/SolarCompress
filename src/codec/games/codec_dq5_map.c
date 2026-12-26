/*
 * codec_dq5_map.c - maps of Dragon Quest V.
 *
 * A map is a sequence of commands packed to the bit, high bit first:
 *   7 bytes        header; the 2nd and the 3rd are the width and the height,
 *                  the last one gives the size of a position
 *   16 bits        bit 15 set to 1: stamp (11 bits) that first fills the map
 *   drawing        0 pos          puts the current stamp
 *                  10 stamp       chooses the current stamp (11 bits)
 *                  110 pos pos    fills a rectangle with it
 *                  111            end, then back to a whole byte
 *   three lists    8 bits; bit 7 set to 1: the cells follow each other
 *                  downwards, and not to the right. Then, x, y on 7 bits and v
 *                  on 4 bits:
 *                  00 x y v       one cell
 *                  11 x y n v     n + 2 cells, n on 4 bits
 *                  10 x y n v     n + 2 cells, n on 8 bits
 *                  01             end, on 4 bits, then back to a whole byte
 * A position is y * width + x.
 *
 * Decompressed, the same sequence in 16-bit little-endian words: the bytes of
 * the header, one per word; the fill word; the drawing, 0 pos, 1 stamp,
 * 2 pos pos or 3; then each list: its first byte, then x + 256 * y, number of
 * cells and v, and $FFFF to finish.
 */
#include "codec/sfc_core.h"
#include "codec/sfc_formats.h"

#define HEADER 7u
#define STAMP_BITS 11u
#define LISTS 3u
#define LIST_END 0xffffu

enum { PUT_STAMP, SET_STAMP, FILL_AREA, DRAW_END };
enum { ONE = 0, STOP = 1, LONG = 2, SHORT = 3 };

/* The game has readers for 10 to 14 bits. */
static u32 position_bits(struct sc_job *j, u32 header)
{
	if (header > 14)
		sc_fail(j);
	return sc_max(header, 10);
}

static void put_word(struct sc_job *j, u32 w)
{
	sc_put(j, w & 0xff);
	sc_put(j, w >> 8);
}

static void read_drawing(struct sc_in *in, u32 size)
{
	for (;;) {
		u32 op = PUT_STAMP;

		while (op < DRAW_END && sc_bit(in))
			op++;
		put_word(in->j, op);
		if (op == DRAW_END)
			return;
		put_word(in->j,
			 sc_bits(in, op == SET_STAMP ? STAMP_BITS : size));
		if (op == FILL_AREA)
			put_word(in->j, sc_bits(in, size));
	}
}

static void read_list(struct sc_in *in)
{
	put_word(in->j, sc_bits(in, 8));
	for (;;) {
		u32 op = sc_bits(in, 2), x, n = 1;

		if (op == STOP)
			break;
		x = sc_bits(in, 7);
		put_word(in->j, x | sc_bits(in, 7) << 8);
		if (op != ONE)
			n = sc_bits(in, op == LONG ? 8 : 4) + 2;
		put_word(in->j, n);
		put_word(in->j, sc_bits(in, 4));
	}
	put_word(in->j, LIST_END);
	sc_bits(in, 2);
}

void sc_dq5_map_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 last = 0;

	for (u32 i = 0; i < HEADER; i++) {
		last = sc_bits(&in, 8);
		put_word(j, last);
	}
	put_word(j, sc_bits(&in, 16));
	read_drawing(&in, position_bits(j, last));
	for (u32 i = 0; i < LISTS; i++) {
		in.left = 0; /* back to a whole byte */
		read_list(&in);
	}
	sc_done(&in);
}

/* Words to compress, and number of bits written. */
struct words_in {
	struct sc_out *o;
	u32 at, bits;
};

/* Next word, lower than limit. */
static u32 next_word(struct words_in *w, u32 limit)
{
	const struct sc_job *j = w->o->j;
	u32 v;

	if (w->at + 2 > j->n)
		sc_fail(w->o->j);
	v = sc_pair(j->src + w->at);
	if (v >= limit)
		sc_fail(w->o->j);
	w->at += 2;
	return v;
}

static void write(struct words_in *w, u32 v, u32 n)
{
	sc_wbits(w->o, v, n);
	w->bits += n;
}

static void align(struct words_in *w)
{
	write(w, 0, (0u - w->bits) % 8);
}

static void write_drawing(struct words_in *w, u32 size)
{
	u32 op;

	do {
		op = next_word(w, DRAW_END + 1);
		/* 0, 10, 110, 111 */
		write(w, op == DRAW_END ? 7 : (1u << (op + 1)) - 2,
		      sc_min(op + 1, 3));
		if (op == SET_STAMP)
			write(w, next_word(w, 1u << STAMP_BITS), STAMP_BITS);
		else if (op != DRAW_END)
			write(w, next_word(w, 1u << size), size);
		if (op == FILL_AREA)
			write(w, next_word(w, 1u << size), size);
	} while (op != DRAW_END);
}

static void write_list(struct words_in *w)
{
	write(w, next_word(w, 0x100), 8);
	for (;;) {
		u32 xy = next_word(w, LIST_END + 1), n;

		if (xy == LIST_END)
			break;
		n = next_word(w, 0x102);
		if (n == 0 || (xy & 0x8080))
			sc_fail(w->o->j);
		write(w, n == 1 ? ONE : n <= 17 ? SHORT : LONG, 2);
		write(w, xy & 0xff, 7);
		write(w, xy >> 8, 7);
		if (n > 1)
			write(w, n - 2, n <= 17 ? 4 : 8);
		write(w, next_word(w, 0x10), 4);
	}
	write(w, STOP << 2, 4);
}

void sc_dq5_map_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, SC_MSB8);
	struct words_in w = { &o, 0, 0 };
	u32 last = 0;

	for (u32 i = 0; i < HEADER; i++) {
		last = next_word(&w, 0x100);
		write(&w, last, 8);
	}
	write(&w, next_word(&w, 0x10000), 16);
	write_drawing(&w, position_bits(j, last));
	for (u32 i = 0; i < LISTS; i++) {
		align(&w);
		write_list(&w);
	}
	if (w.at != j->n)
		sc_fail(j);
	sc_offer(j, &o);
}
