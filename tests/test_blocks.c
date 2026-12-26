/*
 * test_blocks.c - known blocks, written by hand or taken from the way the games
 * work, for the formats of graphics, maps and sounds.
 */
#include <stdio.h>
#include <string.h>

#include "solar_compress.h"
#include "testing.h"

#define SIZE_MAX_TESTED 2048u

/*
 * Two streams of Ardy Lightfoot written by hand: size on 32 bits, then
 * commands.
 */
static void test_ardy_layout(void)
{
	static const u8 packed[] = {
		2, 0, 0, 0, 0x83, 7, 4, 0, 0, 0, 3, 1, 2, 3
	};
	static const u8 expected[] = { 7, 1, 7, 2, 7, 3 };
	unsigned int last;

	check(decodes_with(packed, sizeof(packed), SC_ARDY_LIGHTFOOT, 1,
			   expected, 6, &last) &&
		      last == sizeof(packed),
	      "two streams", SC_ARDY_LIGHTFOOT, 6);
}

/*
 * The blocks of NBA Jam are read backwards; a byte in them gives the number of
 * useful bits of the first byte read. Our encoder always writes 8, but the
 * blocks of the game go from 0 to 8.
 */
static void test_nba_jam_valid_bits(void)
{
	static u8 src[300], packed[0x1000];
	unsigned int n, end, last;

	make_sample(src, sizeof(src), 0);
	n = SolarRecompress(src, packed, sizeof(src), sizeof(packed) - 1,
			    SC_NBA_JAM, 0);
	/* position of the size */
	end = packed[0] | (unsigned int)packed[1] << 8;
	check(n == end + 2 && packed[end - 1] == 8, "en-tête", SC_NBA_JAM, n);

	/* inserts a byte without any useful bit */
	memmove(packed + end, packed + end - 1, 3);
	packed[end - 1] = 0xff;
	packed[end] = 0;
	end++;
	packed[0] = (u8)end;
	packed[1] = (u8)(end >> 8);
	check(decodes(packed, n + 1, SC_NBA_JAM, src, sizeof(src), &last),
	      "0 useful bit", SC_NBA_JAM, n);
	packed[end - 1] = 9;
	check(!decodes(packed, n + 1, SC_NBA_JAM, src, sizeof(src), &last),
	      "9 bits", SC_NBA_JAM, n);
}

/*
 * Super Mario RPG copies two bytes at a time: an LZ4 copy at distance 1 would
 * be wrong there.
 */
static void test_lz4_distances(void)
{
	static const u8 args[] = { 1, 2, 2, 3, 4, 2, 3, 4, 2, 2, 3, 4, 2, 2, 1 };
	static u8 src[SIZE_MAX_TESTED], packed[0x4000];

	for (unsigned int k = 0; k < 6; k++) {
		unsigned int n, at = 0;

		make_sample(src, sizeof(src), k);
		if (k >= 4) { /* a copy, then 0x105 times its last byte */
			memcpy(src, "\x11\x57\x23\x90\x39\x71\x11\x57\x23\x90",
			       10);
			memset(src + 10, 0x39, 0x102 + k);
		}
		n = SolarRecompress(src, packed, sizeof(src), sizeof(packed),
				    SC_LZ4, 0);
		while (at < n && packed[at] != 0xff) {
			const u8 *c = packed + at;
			unsigned int cmd = c[0] & 0xfu;

			if (c[0] < 0xf0) {
				at += c[0] + 2u;
				continue;
			}
			if (cmd == 0xc)
				check(c[1] != 0 || (c[2] & 0xf) != 0,
				      "copy at distance 1", SC_LZ4, at);
			if (cmd == 0xd)
				check(c[1] != 0, "copy at distance 1", SC_LZ4,
				      at);
			at += 1u + args[cmd];
			if (cmd >= 5 && cmd <= 7) /* one literal per period */
				at += c[1] + 9u - cmd;
		}
		check(at + 1 == n, "end of the block", SC_LZ4, k);
	}
}

/* Blocks written by hand from the routines of the games (codec_games.c). */
static void test_games_vectors(void)
{
	static const struct {
		unsigned int format, n, size;
		u8 packed[20], expected[16];
	} cases[] = {
		{ SC_ARDY_HUFFMAN,
		  10,
		  3,
		  { 3, 0, 0, 0, 1, 'a', 'b', 0, 0, 0x40 },
		  "aba" },
		{ SC_ARDY_ZERO,
		  9,
		  6,
		  { 9, 0, 0, 0, 5, 0, 3, 7, 8 },
		  { 5, 0, 0, 0, 7, 8 } },
		{ SC_RIVERSE_KIDS,
		  19,
		  16,
		  { 'L', 'Z', 0x10, 0, 13, 0, 0xcd, 'a', 'b', 0xfe, 0x50, 0xff,
		    0x3f, 0xff, 0x1f, 0x04, 0, 0, 0 },
		  "abababaaaaaaaaaa" },
		{ SC_DRAGON_SLAYER,
		  8,
		  8,
		  { 1, 0x23, 0, 5, 0x9e, 0x55, 0x5f, 0xf0 },
		  { 0x23, 1, 0x23, 1, 5, 0, 0xaa, 0 } },
		{ SC_SECRET_OF_MANA_TILES,
		  3,
		  4,
		  { 0xc0, 5, 6 },
		  { 5, 6, 5, 6 } },
		{ SC_SECRET_OF_MANA_MAP,
		  4,
		  8,
		  { 0xf1, 0x23, 0x46, 0 },
		  { 0x34, 0x12, 0x35, 0x12, 0x34, 0x12, 0x34, 0x12 } },
		{ SC_TALES_TILEMAP,
		  10,
		  16,
		  { 16, 0, 0x30, 0x10, 1, 2, 9, 4, 0x20, 8 },
		  { 0x10, 0x20, 0x11, 0x20, 0x20, 0x20, 0x21, 0x20, 1, 0x20, 2,
		    0x20, 9, 0x20, 4, 0x20 } },
		{ SC_SECRET_OF_MANA_PIECE,
		  6,
		  10,
		  { 6, 2, 5, 0xf1, 0xc0, 0xe3 },
		  { 4, 2, 5, 6, 7, 7, 5, 6, 7, 7 } },
		{ SC_SECRET_OF_MANA_PIECE,
		  11,
		  10,
		  { 7, 2, 0x10, 9, 8, 0xff, 5, 0xf8, 5, 5, 0xe3 },
		  { 4, 2, 5, 9, 5, 5, 5, 8, 5, 5 } },
		{ SC_TRIALS_OF_MANA_LZSS,
		  5,
		  4,
		  { 1, 'a', 0xee, 0x70, 0 },
		  "aaaa" },
		{ SC_TRIALS_OF_MANA_PIECE,
		  7,
		  10,
		  { 2, 2, 5, 0xf8, 6, 0xfd, 1 },
		  { 2, 2, 5, 0, 6, 0x40, 5, 0, 6, 0x40 } },
		{ SC_DRAGON_QUEST_5,
		  8,
		  9,
		  { 1, 5, 6, 0x85, 7, 0, 8, 0x80 },
		  { 5, 6, 7, 7, 7, 7, 7, 7, 8 } },
		/* 0: literal; 1: length, then distance */
		{ SC_MEGA_MAN_X2, 5, 6, { 0x20, 'a', 'b', 0x10, 2 }, "ababab" },
	};

	for (size_t c = 0; c < sizeof(cases) / sizeof(cases[0]); c++) {
		unsigned int f = cases[c].format, last = 0;

		check(decodes(cases[c].packed, cases[c].n, f, cases[c].expected,
			      cases[c].size, &last) &&
			      last == cases[c].n,
		      "handwritten block", f, cases[c].size);
	}
}

/* Blocks of Trials of Mana: pattern 4 gives the offsets 0, 1, 12, 13. */
static void test_trials_blocks(void)
{
	static u8 packed[640], expected[2048];
	static const unsigned int motif[] = { 0, 1, 12, 13 };
	unsigned int last = 0;

	for (unsigned int i = 0; i < 256; i++) {
		packed[2 * i] = 0x49;
		packed[2 * i + 1] = (u8)i;
		for (unsigned int k = 0; k < 4; k++) {
			unsigned int v = (0x100 + i + motif[k]) | 0x2400;

			expected[8 * i + 2 * k] = (u8)v;
			expected[8 * i + 2 * k + 1] = (u8)(v >> 8);
		}
	}
	memset(packed + 512, 0x27, 128);
	check(decodes(packed, sizeof(packed), SC_TRIALS_OF_MANA_BLOCKS,
		      expected, sizeof(expected), &last) &&
		      last == sizeof(packed),
	      "patterns", SC_TRIALS_OF_MANA_BLOCKS, last);
	check(SolarRecompress(expected, packed, sizeof(expected),
			      sizeof(packed), SC_TRIALS_OF_MANA_BLOCKS,
			      0) == sizeof(packed),
	      "size of the patterns", SC_TRIALS_OF_MANA_BLOCKS, 0);
}

/* Sprites of Trials of Mana: missing planes, with the four fillings. */
static void test_trials_sprites(void)
{
	static u8 src[320], packed[700];

	for (unsigned int planes = 2; planes <= 3; planes++)
		for (unsigned int f2 = 0; f2 < 4; f2++) {
			unsigned int f = SC_TRIALS_OF_MANA_SPRITES, n, last = 0;

			make_sample(src, sizeof(src), 2);
			for (unsigned int i = 0; i < sizeof(src); i++)
				if ((i & 16) && (planes == 2 || (i & 1)))
					src[i] = f2 >> (i & 1) & 1 ? 0xff : 0;
			n = SolarRecompress(src, packed, sizeof(src),
					    sizeof(packed), f, f2);
			check(n > 0 && n <= 2 + sizeof(src) * planes / 4,
			      "size of the sprites", f, n);
			check(decodes_with(packed, n, f, f2, src, sizeof(src),
					   &last) &&
				      last == n,
			      "missing planes", f, f2);
		}
}

/*
 * Tactics Ogre, command 00: what follows is at the start of the next LoROM
 * bank.
 */
static void test_tactics_ogre_bank(void)
{
	static unsigned char file[0x200 + 0x10000], src[600], packed[1200],
		out[700];
	unsigned int n, end;

	for (unsigned int i = 0; i < sizeof(src); i++)
		src[i] = (unsigned char)(i * i >> 3);
	n = SolarRecompress(src, packed, sizeof(src), sizeof(packed),
			    SC_TACTICS_OGRE_1, 0);
	check(n > 40, "Tactics Ogre compression", SC_TACTICS_OGRE_1, n);
	for (unsigned int header = 0; header <= 0x200; header += 0x200) {
		unsigned int bank = header + 0x8000, start, cut = 0;

		/*
		 * Cut after the first command: it starts after the
		 * size.
		 */
		for (cut = 3; cut < n; cut++) {
			memset(file, 0xee, sizeof(file));
			start = bank - 0x10 - cut;
			memcpy(file + start, packed, cut);
			file[start + cut] = 0;
			memcpy(file + bank, packed + cut, n - cut);
			SolarOpenRAMFile(file, SC_READONLY, header + 0x10000);
			end = 0;
			if (SolarDecompress(out, start, sizeof(out),
					    SC_TACTICS_OGRE_1, 0,
					    &end) == sizeof(src) &&
			    memcmp(out, src, sizeof(src)) == 0 &&
			    end == bank + n - cut)
				break;
			SolarCloseFile();
		}
		check(cut < n, "block over two banks", SC_TACTICS_OGRE_1,
		      header);
		SolarCloseFile();
	}
}

/*
 * When the mark is the last byte of its bank, what follows is indeed in the
 * next bank, not in the one after.
 */
static void test_mark_at_end_of_bank(void)
{
	static const u8 dq5[] = { 0, 0x41, 0x7f },
			dq5_end[] = { 0, 0x42, 0x80 };
	static const u8 ogre[] = { 5, 0, 0x40, 0x41, 0 }, ogre_end[] = { 0x22 };
	static const u8 dq5_out[] = { 0x41, 0x42 };
	static const u8 ogre_out[] = { 0x41, 0, 0, 0, 0 };
	static u8 file[0x18000], out[64];
	unsigned int end, n;

	memcpy(file + 0x8000 - sizeof(dq5), dq5, sizeof(dq5));
	memcpy(file + 0x8000, dq5_end, sizeof(dq5_end));
	memcpy(file + 0x10000 - sizeof(ogre), ogre, sizeof(ogre));
	memcpy(file + 0x10000, ogre_end, sizeof(ogre_end));
	SolarOpenRAMFile(file, SC_READONLY, sizeof(file));
	n = SolarDecompress(out, 0x8000 - sizeof(dq5), sizeof(out),
			    SC_DRAGON_QUEST_5, 1, &end);
	check(n == 2 && !memcmp(out, dq5_out, 2) && end == 0x8003,
	      "mark at the end of a bank", SC_DRAGON_QUEST_5, n);
	n = SolarDecompress(out, 0x10000 - sizeof(ogre), sizeof(out),
			    SC_TACTICS_OGRE_1, 0, &end);
	check(n == 5 && !memcmp(out, ogre_out, 5) && end == 0x10001,
	      "mark at the end of a bank", SC_TACTICS_OGRE_1, n);
	SolarCloseFile();
}

/*
 * Rob Northen, method 2: after 1111, only byte 0 marks the end; f8 to ff are
 * lengths of 256 to 263. The header gives the margin and the chunks.
 */
static void test_rnc_2_long(void)
{
	/* 00, 0, 1111 0 | "A", ff, distance 1 | 1111 0, 0 | final byte */
	static const u8 block[] = { 'R', 'N', 'C',  2,	  0, 0, 1,    8,
				    0,	 0,   0,    7,	  0, 0, 0,    0,
				    0,	 1,   0x1e, 0x41, 0, 0, 0xf0, 0 };
	static u8 file[sizeof(block)], out[300], src[600], packed[900];
	unsigned int end, n;

	for (unsigned int b = 0xf7; b <= 0xff; b++) {
		int same = 1;

		memcpy(file, block, sizeof(block));
		file[20] = (u8)b;
		SolarOpenRAMFile(file, SC_READONLY, sizeof(file));
		n = SolarDecompress(out, 0, sizeof(out), SC_ROB_NORTHEN_2, 0,
				    &end);
		SolarCloseFile();
		for (unsigned int i = 0; i < b + 9; i++)
			same &= out[i] == 0x41;
		check(n == b + 9 && same && end == sizeof(block),
		      "Rob Northen 2, length", b, n);
	}
	memset(src, 7, sizeof(src));
	n = SolarRecompress(src, packed, sizeof(src), sizeof(packed),
			    SC_ROB_NORTHEN_2, 0);
	check(n > 18 && packed[16] >= 2 && packed[17] == 1,
	      "Rob Northen 2, header", packed[16], packed[17]);
	n = SolarRecompress(src, packed, sizeof(src), sizeof(packed),
			    SC_ROB_NORTHEN_1, 0);
	check(n > 18 && packed[16] >= 2 && packed[17] == 1,
	      "Rob Northen 1, header", packed[16], packed[17]);
}

/*
 * Rob Northen, method 1: the original compressor writes only one byte of the
 * last word of bits when it is enough, whether the file stops there or not.
 */
static void test_rnc_1_cut(void)
{
	static u8 file[64], src[32], packed[64], out[64];
	unsigned int cuts = 0;

	for (unsigned int size = 1; size <= 32; size++) {
		unsigned int end = 0, n, got;

		for (unsigned int i = 0; i < size; i++)
			src[i] = (u8)(i / 9);
		n = SolarRecompress(src, packed, size, sizeof(packed),
				    SC_ROB_NORTHEN_1, 0);
		/* zero last byte: the second half of a word of bits */
		if (n == 0 || packed[n - 1] != 0 || src[size - 1] == 0)
			continue;
		cuts++;
		packed[11]--;
		for (unsigned int more = 0; more <= 8; more += 8) {
			memset(file, 0xff, sizeof(file));
			memcpy(file, packed, n - 1);
			SolarOpenRAMFile(file, SC_READONLY, n - 1 + more);
			got = SolarDecompress(out, 0, sizeof(out),
					      SC_ROB_NORTHEN_1, 0, &end);
			SolarCloseFile();
			check(got == size && !memcmp(out, src, size) &&
				      end == n - 1,
			      "Rob Northen 1, cut word", size, end);
		}
	}
	check(cuts > 0, "Rob Northen 1, no cut word", cuts, 0);
}

/* Dragon Quest V, Format2 = 1: $7F moves to the next bank. */
static void test_dragon_quest_5_bank(void)
{
	static const u8 head[] = { 1, 5, 6, 0x7f, 9, 9 };
	static const u8 tail[] = { 0x82, 7, 0x80 };
	static const u8 expected[] = { 5, 6, 7, 7, 7 };
	static u8 file[0x10000], src[1000], packed[1200], out[1000];
	unsigned int end = 0, n;

	memcpy(file + 0x7ffa, head, sizeof(head));
	memcpy(file + 0x8000, tail, sizeof(tail));
	SolarOpenRAMFile(file, SC_READONLY, sizeof(file));
	n = SolarDecompress(out, 0x7ffa, sizeof(out), SC_DRAGON_QUEST_5, 1,
			    &end);
	SolarCloseFile();
	check(n == sizeof(expected) && !memcmp(out, expected, n) &&
		      end == 0x8000 + sizeof(tail),
	      "block over two banks", SC_DRAGON_QUEST_5, n);

	/* No repetition: code $7F would be the shortest for Format2 = 0 */
	for (unsigned int i = 0; i < sizeof(src); i++)
		src[i] = (u8)(i * 7);
	for (unsigned int f2 = 0; f2 < 2; f2++) {
		n = SolarRecompress(src, packed, sizeof(src), sizeof(packed),
				    SC_DRAGON_QUEST_5, f2);
		check(n == sizeof(src) + 9, "size", SC_DRAGON_QUEST_5, n);
		SolarOpenRAMFile(packed, SC_READONLY, n);
		check(SolarDecompress(out, 0, sizeof(out), SC_DRAGON_QUEST_5,
				      f2, &end) == sizeof(src) &&
			      !memcmp(out, src, sizeof(src)) && end == n,
		      "round trip", SC_DRAGON_QUEST_5, f2);
		SolarCloseFile();
	}
}

/* ----------------------- sounds and dictionaries --------------------- */

static void test_brr(void)
{
	/*
	 * Filters 0 to 3, computed by hand; saturation; then a forbidden
	 * shift (13).
	 */
	static const u8 packed[] = {
		0x80, 0x10, 0, 0, 0, 0, 0, 0, 0x40, /* 256, 0 ... 1024, 0 */
		0x44, 0x40, 0, 0, 0, 0, 0, 0, 0x40,
		0xd1, 0x8f, 0, 0, 0, 0, 0, 0, 0x70,
	};
	static u8 out[0x10000], src[0x10000], again[0x10000], brr[0x8000];
	unsigned int last = 0, n;
	int v[48];

	SolarOpenRAMFile((void *)packed, SC_READONLY, sizeof(packed));
	n = SolarDecompress(out, 0, sizeof(out), SC_SNES_BRR, 0, &last);
	check(n == 96 && last == sizeof(packed), "size of a sound", SC_SNES_BRR,
	      n);
	for (unsigned int i = 0; i < 48; i++)
		v[i] = (short)(out[2 * i] | out[2 * i + 1] << 8);
	check(v[0] == 256 && v[1] == 0 && v[14] == 1024 && v[15] == 0,
	      "filter 0", SC_SNES_BRR, 0);
	/*
	 * First sample: 0 + 4 * 16; the second one comes from the previous one:
	 * (64 / 2 - 2) * 2.
	 */
	check(v[16] == 64 && v[17] == 60 && v[18] == 56, "filter 1",
	      SC_SNES_BRR, 1);
	check(v[32] == -4096 && v[33] == -4096 && v[34] == 0 && v[46] == 0,
	      "shift 13", SC_SNES_BRR, 13);
	check(SolarDecompress(again, 0, sizeof(again), SC_SNES_BRR, 1, NULL) ==
			      64 &&
		      !memcmp(again, out + 32, 64),
	      "skipped blocks", SC_SNES_BRR, 1);
	SolarCloseFile();

	/*
	 * Any decoded sound is compressed again without loss, if its first
	 * block has no filter.
	 */
	seed = 77;
	for (unsigned int round = 0; round < 40; round++) {
		unsigned int blocks = 1 + rnd(24);

		for (unsigned int i = 0; i < blocks * 9; i++)
			brr[i] = (u8)rnd(256);
		for (unsigned int b = 0; b < blocks; b++)
			brr[9 * b] = (u8)(rnd(13) << 4 | (b ? rnd(4) << 2 : 0) |
					  (b == blocks - 1));
		SolarOpenRAMFile(brr, SC_READONLY, blocks * 9);
		n = SolarDecompress(src, 0, sizeof(src), SC_SNES_BRR, 0, NULL);
		SolarCloseFile();
		check(n == blocks * 32, "random sound", SC_SNES_BRR, n);
		n = SolarRecompress(src, brr, n, sizeof(brr), SC_SNES_BRR, 0);
		check(n == blocks * 9 &&
			      decodes(brr, n, SC_SNES_BRR, src, blocks * 32,
				      &last) &&
			      last == n,
		      "lossless sound", SC_SNES_BRR, round);
	}
	/* Some ramp: small loss, loop at block 2. */
	for (unsigned int i = 0; i < 128; i++) {
		int t = (int)(i % 50) * 300 - 7000;

		src[2 * i] = (u8)t;
		src[2 * i + 1] = (u8)((unsigned int)t >> 8);
	}
	n = SolarRecompress(src, brr, 256, sizeof(brr), SC_SNES_BRR, 3);
	check(n == 72 && (brr[63] & 3) == 3 && !(brr[54] & 1) &&
		      !(brr[18] & 12),
	      "loop", SC_SNES_BRR, n);
	SolarOpenRAMFile(brr, SC_READONLY, n);
	check(SolarDecompress(out, 0, sizeof(out), SC_SNES_BRR, 0, NULL) == 256,
	      "size", SC_SNES_BRR, n);
	SolarCloseFile();
	for (unsigned int i = 0; i < 128; i++) {
		int gap = (short)(out[2 * i] | out[2 * i + 1] << 8) -
			  (short)(src[2 * i] | src[2 * i + 1] << 8);
		check(gap > -1500 && gap < 1500, "loss", SC_SNES_BRR, i);
	}
	check(SolarRecompress(src, brr, 256, sizeof(brr), SC_SNES_BRR, 9) == 0,
	      "loop outside the sound", SC_SNES_BRR, 9);
	check(SolarRecompress(src, brr, 40, sizeof(brr), SC_SNES_BRR, 0) == 0,
	      "refused size", SC_SNES_BRR, 40);
}

#define DICT_AT 0x100u
#define DICT_SIZE 0x1000u

/*
 * The same block written by hand in the three notations, then round
 * trips.
 */
static void test_tactics_ogre_3(void)
{
	static const u8 blocks[][16] = {
		/* 2 bytes, copy of 4 at 2, 1 byte */
		{ 0x81, 'x', 'y', 0x10, 0x02, 0x80, 'z' },
		{ 0xd0, 'x', 'y', 0x10, 0x02, 'z' },
		{ 0x11, 'x', 'y', 0x10, 0x02, 0x08, 'z', 0 },
	};
	static const u8 ends[] = { 7, 6, 8 };
	static u8 rom[0x8000], src[2048], out[0x10000];
	unsigned int last;

	seed = 9;
	for (unsigned int method = 0; method < 6; method++) {
		unsigned int kind = method % 3,
			     sized = method == 3 || method == 4, at = 0x4000;
		u8 *dict = rom + DICT_AT, *text = dict + (method < 3 ? 4 : 2);

		memset(rom, 0, sizeof(rom));
		for (unsigned int i = 0; i < DICT_SIZE; i++)
			text[i] = (u8)(rnd(4) ? 'a' + rnd(6) : rnd(256));
		dict[0] = (u8)method;
		dict[1] = kind == 0 ? 3 : 4; /* copies: 12 bits of position */
		if (method < 3)
			dict[2] = 7;
		if (sized)
			rom[at++] = 7, rom[at++] = 0;
		memcpy(rom + at, blocks[kind], ends[kind]);
		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		check(SolarDecompress(out, 0x4000, sizeof(out),
				      SC_TACTICS_OGRE_3, DICT_AT, &last) == 7 &&
			      !memcmp(out, "xy", 2) &&
			      !memcmp(out + 2, text + 2, 4) && out[6] == 'z',
		      "block with a dictionary", SC_TACTICS_OGRE_3, method);
		check(last == at + ends[kind] - (method == 2 ? 1 : 0),
		      "end of the block", SC_TACTICS_OGRE_3, method);
		check(SolarDecompress(out, 0x4000, sizeof(out),
				      SC_TACTICS_OGRE_3, 0, NULL) == 0,
		      "missing dictionary", SC_TACTICS_OGRE_3, method);
		SolarCloseFile();

		for (unsigned int round = 0; round < 40; round++) {
			unsigned int size = round < 4 ? round + 1 :
							1 + rnd(sizeof(src)),
				     n;

			for (unsigned int i = 0; i < size;) {
				unsigned int from = rnd(DICT_SIZE - 40),
					     len = 1 + rnd(30);
				for (; len != 0 && i < size; len--)
					src[i++] = round % 4 == 3 ?
							   (u8)rnd(256) :
							   text[from++];
			}
			if (method < 3)
				dict[2] = (u8)size, dict[3] = (u8)(size >> 8);
			SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
			n = SolarRecompress(src, rom + 0x4000, size, 0x4000,
					    SC_TACTICS_OGRE_3, DICT_AT);
			SolarCloseFile();
			SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
			check(n != 0 &&
				      SolarDecompress(out, 0x4000, sizeof(out),
						      SC_TACTICS_OGRE_3,
						      DICT_AT, &last) == size &&
				      !memcmp(out, src, size) &&
				      last == 0x4000 + n,
			      "round trip", SC_TACTICS_OGRE_3, size);
			if (method < 3)
				check(SolarRecompress(src, out, size + 1,
						      0x4000, SC_TACTICS_OGRE_3,
						      DICT_AT) == 0,
				      "imposed size", SC_TACTICS_OGRE_3, size);
			for (unsigned int k = 0; k < 4; k++)
				rom[0x4000 + rnd(n)] = (u8)rnd(256);
			check(SolarDecompress(out, 0x4000, sizeof(out),
					      SC_TACTICS_OGRE_3, DICT_AT,
					      NULL) <= 0x10000,
			      "damaged data", SC_TACTICS_OGRE_3, size);
			SolarCloseFile();
		}
	}
	check(SolarRecompress(src, out, 16, 0x4000, SC_TACTICS_OGRE_3,
			      DICT_AT) == 0,
	      "without a ROM", SC_TACTICS_OGRE_3, 0);
}

static void test_breath_of_fire(void)
{
	/* 16 bytes of which the 1st and 10th are not 7; 16 different bytes */
	static const u8 clear[32] = { 1,  7,  7,  7,  7,  7,  7,  7,
				      7,  9,  7,  7,  7,  7,  7,  7,
				      10, 11, 12, 13, 14, 15, 16, 17,
				      18, 19, 20, 21, 22, 23, 24, 25 };
	static const u8 first[] = { 7,	0x80, 0x40, 1,	9,  0x15, 10, 11,
				    12, 13,   14,   15, 16, 17,	  18, 19,
				    20, 21,   22,   23, 24, 25 };
	static const u8 plain[] = { 7,	0x80, 0x40, 1,	9,  0xff, 0xff, 10,
				    11, 12,   13,   14, 15, 16,	  17,	18,
				    19, 20,   21,   22, 23, 24,	  25 };
	static const u8 marked[] = { 0,	 1,  7,	 0x80, 0x40, 1,	 9,  0,
				     10, 11, 12, 13,   14,   15, 16, 17,
				     18, 19, 20, 21,   22,   23, 24, 25 };
	/* 1 as first byte of a group: what follows is in the other bank */
	static u8 file[0x10100], out[64], packed[0x4000], src[2048];
	unsigned int last = 0, n;

	check_layout("Breath of Fire", SC_BREATH_OF_FIRE, 32, first,
		     sizeof(first), clear, 32);
	check_layout("Breath of Fire II", SC_BREATH_OF_FIRE_2, 32, plain,
		     sizeof(plain), clear, 32);
	check_layout("Breath of Fire II, marks", SC_BREATH_OF_FIRE_2,
		     32 | SC_BOF2_MARKED, marked, sizeof(marked), clear, 32);
	memcpy(file + 0xfff0, marked, 7);
	file[0xfff7] = marked[1];
	memcpy(file + 0x10000, marked + 7, sizeof(marked) - 7);
	SolarOpenRAMFile(file, SC_READONLY, sizeof(file));
	n = SolarDecompress(out, 0xfff0, sizeof(out), SC_BREATH_OF_FIRE_2,
			    32 | SC_BOF2_MARKED, &last);
	check(n == 32 && !memcmp(out, clear, 32) &&
		      last == 0x10000 + sizeof(marked) - 7,
	      "change of bank", SC_BREATH_OF_FIRE_2, last);
	SolarCloseFile();
	for (unsigned int k = 0; k < 4; k++) {
		make_sample(src, sizeof(src), k);
		n = SolarRecompress(src, packed, sizeof(src), sizeof(packed),
				    SC_BREATH_OF_FIRE_2, SC_BOF2_MARKED);
		check(n &&
			      decodes_with(packed, n, SC_BREATH_OF_FIRE_2,
					   sizeof(src) | SC_BOF2_MARKED, src,
					   sizeof(src), &last) &&
			      last == n,
		      "round trip, marks", SC_BREATH_OF_FIRE_2, k);
	}
}

static void test_trials_xor(void)
{
	/* 2nd row = 1st; 2nd tile = last row of the 1st one, in planes 0-1 */
	static const u8 packed[] = { 0xc0, 0x12, 0x34, 0, 0x01, 0x56,
				     0,	   0,	 0,    0, 0 };
	u8 clear[64] = { 0 };

	for (unsigned int i = 0; i < 48; i += 2) {
		if (i >= 16 && i < 32)
			continue;
		clear[i] = 0x12;
		clear[i + 1] = 0x34;
	}
	/* byte 23: 8th of the 3rd group */
	for (unsigned int i = 23; i < 32; i += 2)
		clear[i] = 0x56;
	for (unsigned int i = 49; i < 64; i += 2)
		clear[i] = 0x56;
	check_layout("Trials of Mana, XOR", SC_TRIALS_OF_MANA_XOR, 64, packed,
		     sizeof(packed), clear, 64);
}

static void test_trials_chain(void)
{
	/* a single join, at 2: four elements, one of them a copy of 9 bytes */
	static const u8 packed[] = { 2, 0, 4, 11, 0, 0xf8, 1, 2, 3, 2, 0x30, 0 };
	static const u8 clear[] = { 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3 };
	/* a zero flag byte: eight literals */
	static const u8 plain[] = { 11, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 0 };

	check_layout("Trials of Mana, join", SC_TRIALS_OF_MANA_CHAIN, 0, packed,
		     sizeof(packed), clear, sizeof(clear));
	check_layout("Trials of Mana, literals", SC_TRIALS_OF_MANA_CHAIN, 0,
		     plain, sizeof(plain), plain + 3, 8);
}

/* Two pieces; the second one uses the tiles of the first again, flipped. */
static const u8 frame_clear[26] = { 0x02, 0x22, 0xf0, 0xe0, 0x00, 0x90,
				    0x00, 0x10, 0x20, 0x10, 0x40, 0x10,
				    0x60, 0x10, 0x00, 0xe0, 0x41, 0x90 };
static const u8 frame_packed[] = { 0x02, 0x22, 0x3f, 0x00, 0x40,
				   0xf0, 0xe0, 0x03, 0x10 };

/* Frames whose tiles, or pieces, are elsewhere in the bank. */
static void test_trials_shared_frames(void)
{
	static const u8 tiles_apart[] = { 0x82, 0x22, 0x00, 0x03, 0x3f,
					  0x00, 0x40, 0xf0, 0xe0 };
	static const u8 pieces_apart[] = { 0x00, 0x22, 0x00, 0x01, 0x03, 0x20 };
	static u8 rom[0x20000];
	const unsigned int f = SC_TRIALS_OF_MANA_FRAME, bank = 0x10000;
	u8 out[64];
	unsigned int n, last = 0;

	memcpy(rom + bank + 0x100, frame_packed, sizeof(frame_packed));
	memcpy(rom + bank + 0x200, tiles_apart, sizeof(tiles_apart));
	memcpy(rom + bank + 0x300, frame_packed + 7, 2);
	memcpy(rom + bank + 0x400, pieces_apart, sizeof(pieces_apart));
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	n = SolarDecompress(out, bank + 0x200, sizeof(out), f, 0, &last);
	check(n == sizeof(frame_clear) && !memcmp(out, frame_clear, n) &&
		      last == bank + 0x209,
	      "separate tiles", f, last);
	n = SolarDecompress(out, bank + 0x400, sizeof(out), f, 0, &last);
	/* same pieces, tiles from 0x2000 */
	for (unsigned int i = 7; n && i < 14; i += 2)
		out[i] = (u8)(out[i] - 0x10);
	check(n == sizeof(frame_clear) && !memcmp(out, frame_clear, n) &&
		      last == bank + 0x406,
	      "separate pieces", f, last);
	SolarCloseFile();
}

static void test_trials_frame(void)
{
	/* byte to change, and value that the encoder refuses */
	static const u8 wrong[][2] = {
		{ 0, 0x00 }, /* no piece */
		{ 0, 0x03 }, /* one too many */
		{ 0, 0x82 }, /* flag that does not leave the block */
		{ 5, 0x10 }, /* condition without its bit 7 */
		{ 6, 0x01 }, /* address that is not the one of a tile */
		{ 16, 0x49 }, /* move back by more than 8 */
		{ 18, 0x20 }, /* tile both given and reused */
	};
	const unsigned int f = SC_TRIALS_OF_MANA_FRAME;
	u8 packed[64], src[sizeof(frame_clear)];
	static u8 out[0x10000];

	check_layout("Trials of Mana, frame", f, 0, frame_packed,
		     sizeof(frame_packed), frame_clear, sizeof(frame_clear));
	for (size_t i = 0; i < sizeof(wrong) / sizeof(wrong[0]); i++) {
		memcpy(src, frame_clear, sizeof(src));
		src[wrong[i][0]] = wrong[i][1];
		check(SolarRecompress(src, packed, sizeof(src), sizeof(packed),
				      f, 0) == 0,
		      "refused frame", f, (unsigned int)i);
	}
	check(SolarRecompress(frame_clear, packed, sizeof(src) - 1,
			      sizeof(packed), f, 0) == 0,
	      "refused size", f, 0);
	test_trials_shared_frames();
	for (unsigned int round = 0; round < 500; round++) {
		seed = 9000u + round;
		for (unsigned int i = 0; i < sizeof(packed); i++)
			packed[i] = (u8)rnd(256);
		if (round % 2)
			packed[0] &= 0x7f;
		SolarOpenRAMFile(packed, SC_READONLY, 1 + rnd(sizeof(packed)));
		check(SolarDecompress(out, 0, sizeof(out), f, 0, NULL) <=
			      2 + 12 * 15,
		      "damaged frame", f, round);
		SolarCloseFile();
	}
}

static void test_dragon_quest_5_map(void)
{
	/*
	 * 0 pos5; 10 pattern 3; 110 pos 1, pos 2; 111; then three lists:
	 * one cell (3, 4) = 9; 2 cells, then 18; nothing
	 */
	static const unsigned int words[] = {
		1, 32, 30, 0,	   0,  0,  10,	   0x8007, 0,	  5,	  1,
		3, 2,  1,  2,	   3,  0,  0x0403, 1,	   9,	  0xffff, 0x80,
		0, 2,  1,  0x7f7f, 18, 15, 0xffff, 0,	   0xffff
	};
	u8 clear[2 * sizeof(words) / sizeof(words[0])];
	u8 packed[128], expected[128] = { 1, 32, 30, 0, 0, 0, 10, 0x80, 7 };
	struct bits b = { expected, 72 };
	unsigned int n;

	for (unsigned int i = 0; i < sizeof(clear) / 2; i++)
		set16(clear + 2 * i, words[i]);
	put_bits(&b, 0, 1);
	put_bits(&b, 5, 10);
	put_bits(&b, 2, 2);
	put_bits(&b, 3, 11);
	put_bits(&b, 6, 3);
	put_bits(&b, 1, 10);
	put_bits(&b, 2, 10);
	put_bits(&b, 7, 3);
	b.at = (b.at + 7) & ~7u;
	put_bits(&b, 0, 8 + 2);
	put_bits(&b, 3, 7);
	put_bits(&b, 4, 7);
	put_bits(&b, 9, 4);
	put_bits(&b, 4, 4);
	b.at = (b.at + 7) & ~7u;
	put_bits(&b, 0x80, 8);
	put_bits(&b, 3, 2);
	put_bits(&b, 0, 14 + 4);
	put_bits(&b, 1, 4);
	put_bits(&b, 2, 2);
	put_bits(&b, 0x3fff, 14);
	put_bits(&b, 16, 8);
	put_bits(&b, 15, 4);
	put_bits(&b, 4, 4);
	b.at = (b.at + 7) & ~7u;
	put_bits(&b, 0, 8);
	put_bits(&b, 4, 4);
	n = (b.at + 7) / 8;
	check_layout("map", SC_DRAGON_QUEST_5_MAP, 0, expected, n, clear,
		     sizeof(clear));
	check(SolarRecompress(clear, packed, sizeof(clear) - 2, sizeof(packed),
			      SC_DRAGON_QUEST_5_MAP, 0) == 0,
	      "map without an end", SC_DRAGON_QUEST_5_MAP, 0);
	clear[2 * 9 + 1] = 4; /* position too large for 10 bits */
	check(SolarRecompress(clear, packed, sizeof(clear), sizeof(packed),
			      SC_DRAGON_QUEST_5_MAP, 0) == 0,
	      "refused position", SC_DRAGON_QUEST_5_MAP, 0);
	for (unsigned int round = 0; round < 200; round++) {
		static u8 out[0x10000];
		u8 damaged[128];

		memcpy(damaged, expected, sizeof(damaged));
		for (unsigned int k = 0; k <= round % 4; k++)
			damaged[rnd(n)] = (u8)rnd(256);
		SolarOpenRAMFile(damaged, SC_READONLY,
				 round % 2 ? n : 1 + rnd(n));
		check(SolarDecompress(out, 0, sizeof(out),
				      SC_DRAGON_QUEST_5_MAP, 0,
				      NULL) <= sizeof(out),
		      "damaged map", SC_DRAGON_QUEST_5_MAP, round);
		SolarCloseFile();
	}
}

/*
 * A compressed size on 16 bits: a larger block must be refused, and any
 * accepted block must be readable.
 */
static void test_packed_size(void)
{
	static const unsigned int formats[] = { SC_LZ12, SC_FF6 };
	static u8 src[0x10000], packed[0x10100];
	unsigned int last;

	for (unsigned int i = 0; i < sizeof(src); i++)
		src[i] = (u8)rnd(256);
	for (unsigned int i = 0; i < 2; i++) {
		unsigned int format = formats[i], n, size = 0;
		/* size for which the block of noise is close to 65536 bytes */
		unsigned int near = format == SC_FF6 ? 58252 : 63402;

		for (n = near - 40; n < near + 40; n++) {
			size = SolarRecompress(src, packed, n, sizeof(packed),
					       format, 0);
			if (size == 0)
				break;
			if (size > 0xfff0)
				check(decodes(packed, size, format, src, n,
					      &last),
				      "limit of 64 KB", format, n);
		}
		check(size == 0, "too large block refused", format, n);
	}
}

/* The second stream of a block of a single byte is empty. */
static void test_ardy_one_byte(void)
{
	static const u8 src[] = { 0x41 };
	u8 packed[32];
	unsigned int last, n = SolarRecompress(src, packed, 1, sizeof(packed),
					       SC_ARDY_LIGHTFOOT, 1);

	check(n > 0 && decodes_with(packed, n, SC_ARDY_LIGHTFOOT, 1, src, 1,
				    &last),
	      "one byte", SC_ARDY_LIGHTFOOT, 1);
}

/* Invalid maximum width in the header. */
static void test_syndicate_header(void)
{
	static const u8 packed[] = { 2, 4, 0, 0, 0x83, 0xc4, 2, 0 };
	u8 out[64];

	SolarOpenRAMFile((void *)packed, SC_READONLY, sizeof(packed));
	check(SolarDecompress(out, 0, sizeof(out), SC_SYNDICATE, 0, NULL) == 0,
	      "en-tête", SC_SYNDICATE, sizeof(packed));
	SolarCloseFile();
}

int main(void)
{
	test_packed_size();
	test_ardy_one_byte();
	test_syndicate_header();
	test_ardy_layout();
	test_nba_jam_valid_bits();
	test_lz4_distances();
	test_games_vectors();
	test_trials_blocks();
	test_trials_sprites();
	test_tactics_ogre_bank();
	test_dragon_quest_5_bank();
	test_mark_at_end_of_bank();
	test_rnc_2_long();
	test_rnc_1_cut();
	test_brr();
	test_tactics_ogre_3();
	test_breath_of_fire();
	test_trials_xor();
	test_trials_chain();
	test_trials_frame();
	test_dragon_quest_5_map();
	return report();
}
