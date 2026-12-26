/*
 * testing.h - tools shared by the tests of the formats.
 */
#ifndef TESTING_H
#define TESTING_H

typedef unsigned char u8;

/* Counts a check; prints its name if it fails. */
void check(int ok, const char *what, unsigned int format, unsigned int size);
/* Prints the summary; value that main must return. */
int report(void);

/* Pseudo-random sequence, always the same for a value of `seed`. */
extern unsigned int seed;
unsigned int rnd(unsigned int n);
/* Repeated bytes, copies, increasing runs, tiles and noise, as per `kind`. */
void make_sample(u8 *p, unsigned int n, unsigned int kind);

/* Writing bit by bit, high bits first. */
struct bits {
	u8 *p;
	unsigned int at;
};
void put_bits(struct bits *b, unsigned int v, unsigned int n);
/* 16-bit integer, low byte first. */
void set16(u8 *p, unsigned int v);

/* True if `packed` gives `expected`; *last receives the end of the block. */
int decodes_with(const u8 *packed, unsigned int n, unsigned int format,
		 unsigned int format2, const u8 *expected, unsigned int size,
		 unsigned int *last);
/* The decompressed size, for the formats that do not store it; otherwise 0. */
unsigned int format2_for(unsigned int format, unsigned int size);
/* Like decodes_with, with the usual Format2 of the format. */
int decodes(const u8 *packed, unsigned int n, unsigned int format,
	    const u8 *expected, unsigned int size, unsigned int *last);
/* Checks a known block both ways, to the byte. */
void check_layout(const char *what, unsigned int format, unsigned int format2,
		  const u8 *packed, unsigned int n, const u8 *clear,
		  unsigned int size);

#endif
