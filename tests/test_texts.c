/*
 * test_texts.c - formats of texts, with small made-up ROMs that hold their
 * trees and their words.
 */
#include <stdio.h>
#include <string.h>

#include "solar_compress.h"
#include "testing.h"

/*
 * ---- Trials of Mana: small ROM built here, with its trees and its words ----
 */

enum {
	TM_BANK = 0x8000,
	TM_SCRIPT = TM_BANK + 0x10000,
	TM_TEXT = 0x7000,
	TM_SIZE = 0x20000
};

/* Balanced tree of texts: the code of a leaf is its number. */
static unsigned int put_text_tree(u8 *bank, unsigned int at, unsigned int n,
				  int skip)
{
	bank[at] = 0;
	bank[at + 1] = (u8)(n - 1);
	for (unsigned int k = 1; k < n; k++) {
		bank[at + 2 * k] = (u8)(k - 1);
		bank[at + 2 * k + 1] = (u8)k;
	}
	for (unsigned int k = 0; k < n;
	     k++) /* 0 to 7, then characters 32 and up */
		bank[at + 2 * n + k] = (u8)(skip && k >= 8 ? k + 24 : k);
	return at + 3 * n;
}

static void put_text_symbol(struct bits *b, unsigned int v)
{
	if (v >= 32 && v < 0x100) {
		put_bits(b, v - 24, 7);
	} else {
		put_bits(b, v >> 8, 7); /* 0 = end, without a second code */
		if (v)
			put_bits(b, v, 8);
	}
}

static void make_trials_rom(u8 *rom)
{
	/* Words 4 to 7 of the texts; a symbol 0x40C + n calls word n. */
	static const char *const words[] = { "world", " my ", "Goodbye", "!" };
	u8 *bank = rom + TM_BANK;
	unsigned int at;
	struct bits b = { bank, 0 };

	memset(rom, 0xff, TM_SIZE);
	/* Texts: four trees, two of them identical, then the words. */
	set16(bank + 0x9800, 0x9900);
	set16(bank + 0x9804, 0x9900);
	at = put_text_tree(bank, 0x9900, 128, 1);
	set16(bank + 0x9802, at);
	set16(bank + 0x9806, at);
	at = put_text_tree(bank, at, 256, 0);
	for (unsigned int w = 0; w < 124; w++) {
		b.at = 8 * at;
		set16(bank + 0x9808 + 2 * w, at);
		if (w < 4)
			for (const char *c = words[w]; *c; c++)
				put_text_symbol(&b, (u8)*c);
		if (w == 3) /* "!" + word 4 */
			put_text_symbol(&b, 0x410);
		if (w >= 4) /* words that contain themselves */
			put_text_symbol(&b, 0x410 + w);
		put_text_symbol(&b, 0);
		at = (b.at + 7) / 8;
	}
	/*
	 * Scripts: a single tree of 512 leaves at depth 9, then
	 * word 2.
	 */
	set16(bank + 0x2000, 0x2100);
	set16(bank + 0x2002, 0x2100);
	b.at = 8 * 0x2100;
	put_bits(&b, 0, 4);
	put_bits(&b, 0, 4);
	put_bits(&b, 9, 4);
	put_bits(&b, 9, 4);
	put_bits(&b, 512, 16);
	for (unsigned int v = 0; v < 512; v++)
		put_bits(&b, v, 9);
	at = (b.at + 7) / 8;
	for (unsigned int w = 0; w < 126; w++)
		set16(bank + 0x2004 + 2 * w, at);
	b.at = 8 * at;
	put_bits(&b, 0x54, 9);
	put_bits(&b, 0x01, 9);
	put_bits(&b, 0xa0, 9);
	put_bits(&b, 0, 9);
}

/* 16-bit characters of a string; returns their size in bytes. */
static unsigned int wide(u8 *p, const char *s, int end)
{
	unsigned int n = 0;

	for (; *s; s++, n += 2)
		set16(p + n, (u8)*s);
	if (end) {
		set16(p + n, 0xffff);
		n += 2;
	}
	return n;
}

static int trials_reads(u8 *rom, unsigned int at, unsigned int format,
			const u8 *expected, unsigned int size,
			unsigned int packed_size)
{
	static u8 out[0x10000];
	unsigned int last = 0;

	return SolarDecompress(out, at, sizeof(out), format, TM_BANK, &last) ==
		       size &&
	       memcmp(out, expected, size) == 0 && last == at + packed_size &&
	       rom != NULL;
}

static void test_trials_text(u8 *rom)
{
	static const char *const samples[] = {
		"Goodbye my world", "world my Goodbye !world", "a",
		"worlworldworld",   "!!! my  my my",
	};
	u8 text[200], packed[200];
	unsigned int size, n;

	for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); i++) {
		size = wide(text, samples[i], 0);
		n = SolarRecompress(text, packed, size, sizeof(packed),
				    SC_TRIALS_OF_MANA_TEXT, TM_BANK);
		check(n != 0, "compression of a text", SC_TRIALS_OF_MANA_TEXT,
		      size);
		memcpy(rom + TM_TEXT, packed, n);
		check(trials_reads(rom, TM_TEXT, SC_TRIALS_OF_MANA_TEXT, text,
				   size, n),
		      "round trip", SC_TRIALS_OF_MANA_TEXT, size);
		if (i == 0) /* three words of 15 bits and the end */
			check(n == (3 * 15 + 7 + 7) / 8, "use of the words",
			      SC_TRIALS_OF_MANA_TEXT, n);
	}
	/*
	 * Control codes: 0 to 15 and 0x100 to 0x3FF have a second code; 0x10
	 * has none here.
	 */
	set16(text, 5);
	set16(text + 2, 0x3a7);
	n = SolarRecompress(text, packed, 4, sizeof(packed),
			    SC_TRIALS_OF_MANA_TEXT, TM_BANK);
	memcpy(rom + TM_TEXT, packed, n);
	check(n == (15 + 15 + 7 + 7) / 8 &&
		      trials_reads(rom, TM_TEXT, SC_TRIALS_OF_MANA_TEXT, text,
				   4, n),
	      "control codes", SC_TRIALS_OF_MANA_TEXT, n);
	set16(text, 0x10);
	check(!SolarRecompress(text, NULL, 2, 0, SC_TRIALS_OF_MANA_TEXT,
			       TM_BANK),
	      "missing character", SC_TRIALS_OF_MANA_TEXT, 2);
	check(!SolarRecompress(text, NULL, 3, 0, SC_TRIALS_OF_MANA_TEXT,
			       TM_BANK),
	      "odd size", SC_TRIALS_OF_MANA_TEXT, 3);
}

/*
 * Commands without text, a list of actions, and the five commands followed by
 * texts.
 */
static unsigned int make_script(u8 *p)
{
	static const u8 start[] = { 0x55, 0x03, 0x54, 0x01, 0xa0, 0x00, 0x00,
				    0x54, 0x02, 0x74, 1,    0,	  2,	3,
				    0,	  0x6c, 4,    0,    0x58, 0 };
	unsigned int n = sizeof(start);

	memcpy(p, start, n);
	p[n++] = 0x58;
	n += wide(p + n, "Goodbye my world", 1);
	p[n++] = 0x5d;
	n += wide(p + n, "", 1);
	p[n++] = 0x5e;
	n += wide(p + n, "a!world", 1);
	p[n++] = 0x7b;
	p[n++] = 0xf0;
	for (unsigned int k = 0; k < 6; k++)
		n += wide(p + n, k & 1 ? "Yes." : "Not my world !!", 1);
	p[n++] = 0x7a;
	p[n++] = 0x39;
	for (unsigned int k = 0; k < 3; k++)
		n += wide(p + n, "End", 1);
	return n;
}

static void test_trials_script(u8 *rom)
{
	u8 script[600], packed[600];
	unsigned int size = make_script(script), n;

	n = SolarRecompress(script, packed, size, sizeof(packed),
			    SC_TRIALS_OF_MANA_SCRIPT, TM_BANK);
	check(n != 0 && n < size, "compression of a script",
	      SC_TRIALS_OF_MANA_SCRIPT, n);
	memcpy(rom + TM_SCRIPT + 7, packed, n);
	/*
	 * The table of addresses gives the end of the script; other data
	 * follow it.
	 */
	set16(rom + TM_BANK, 7);
	set16(rom + TM_BANK + 2, 7 + n);
	check(trials_reads(rom, TM_SCRIPT + 7, SC_TRIALS_OF_MANA_SCRIPT, script,
			   size, n),
	      "round trip", SC_TRIALS_OF_MANA_SCRIPT, size);
	/* Script shorter than its room, completed with zeros. */
	memset(rom + TM_SCRIPT + 7 + n, 0, 20);
	set16(rom + TM_BANK + 2, 7 + n + 20);
	check(trials_reads(rom, TM_SCRIPT + 7, SC_TRIALS_OF_MANA_SCRIPT, script,
			   size, n),
	      "padding zeros", SC_TRIALS_OF_MANA_SCRIPT, size);
	for (unsigned int cut = 1; cut < 4;
	     cut++) /* incomplete text or parameters */
		check(!SolarRecompress(script, NULL, size - cut, 0,
				       SC_TRIALS_OF_MANA_SCRIPT, TM_BANK),
		      "truncated script", SC_TRIALS_OF_MANA_SCRIPT, size - cut);
}

/* Damaged trees, words or data: no crash and no endless loop. */
static void test_trials_damage(u8 *rom)
{
	static u8 good[TM_SIZE], out[0x10000];
	static const unsigned int zones[][2] = {
		{ TM_BANK, 4 },
		{ TM_BANK + 0x2000, 0x500 },
		{ TM_BANK + 0x9800, 0x800 },
		{ TM_TEXT, 8 },
		{ TM_SCRIPT + 7, 60 },
	};
	u8 text[40], script[600];
	unsigned int text_size = wide(text, "Goodbye my world", 0),
		     script_size = make_script(script);

	memcpy(good, rom, TM_SIZE);
	for (unsigned int round = 0; round < 400; round++) {
		const unsigned int *zone = zones[round % 5];

		seed = 9000u + round;
		for (unsigned int k = 0; k <= round % 7; k++)
			rom[zone[0] + rnd(zone[1])] = (u8)rnd(256);
		SolarDecompress(out, TM_TEXT, sizeof(out),
				SC_TRIALS_OF_MANA_TEXT, TM_BANK, NULL);
		SolarDecompress(out, TM_SCRIPT + 7, sizeof(out),
				SC_TRIALS_OF_MANA_SCRIPT, TM_BANK, NULL);
		SolarRecompress(text, out, text_size, sizeof(out),
				SC_TRIALS_OF_MANA_TEXT, TM_BANK);
		SolarRecompress(script, out, script_size, sizeof(out),
				SC_TRIALS_OF_MANA_SCRIPT, TM_BANK);
		check(1, "damaged data", SC_TRIALS_OF_MANA_TEXT, round);
		memcpy(rom, good, TM_SIZE);
	}
}

static void test_trials(void)
{
	static u8 rom[TM_SIZE];
	u8 text[8];

	check(!SolarRecompress(text, NULL, wide(text, "End", 0), 0,
			       SC_TRIALS_OF_MANA_TEXT, 0),
	      "no open ROM", SC_TRIALS_OF_MANA_TEXT, 6);
	make_trials_rom(rom);
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	test_trials_text(rom);
	test_trials_script(rom);
	test_trials_damage(rom);
	SolarCloseFile();
}

static void test_shadowrun_text(void)
{
	/*
	 * Tree: 0 -> 'a'; 10 -> "ab"; 110 -> end; 1110 -> 'b' then end;
	 * 1111 -> 'b'.
	 */
	static const u8 tree[] = {
		0x00, 0xe1, 0x04, 0x00, 0x62, 0xe1, 0x08, 0x00,
		0x00, 0x8a, 0x0c, 0x00, 0x0a, 0xe2, 0x00, 0xe2,
	};
	/* a b a a end = 10 0 0 110; b end = 1110 */
	static const struct {
		const char *clear;
		unsigned int size, packed;
	} texts[] = { { "abaa\n", 5, 0x8c }, { "b\n", 2, 0xe0 } };
	static const char *const refused[] = { "ab", "a\nb\n", "c\n",
					       "\xe1\n" };
	static u8 rom[0x10000];
	u8 out[256], packed[64];
	unsigned int f = SC_SHADOWRUN_TEXT, last, n;

	memset(rom, 0, sizeof(rom));
	memcpy(rom + 0x1000, tree, sizeof(tree));
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	for (unsigned int i = 0; i < 2; i++) {
		n = SolarRecompress(texts[i].clear, packed, texts[i].size,
				    sizeof(packed), f, 0x1000);
		check(n == 1 && packed[0] == texts[i].packed, "compressed text",
		      f, n);
	}
	for (unsigned int i = 0; i < 4; i++)
		check(SolarRecompress(refused[i], packed,
				      (unsigned int)strlen(refused[i]),
				      sizeof(packed), f, 0x1000) == 0,
		      "refused text", f, i);
	SolarCloseFile();
	for (unsigned int i = 0; i < 2; i++) {
		rom[0x8000] = (u8)texts[i].packed;
		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		last = 0;
		n = SolarDecompress(out, 0x8000, sizeof(out), f, 0x1000, &last);
		check(n == texts[i].size && !memcmp(out, texts[i].clear, n) &&
			      last == 0x8001,
		      "text read", f, n);
		SolarCloseFile();
	}
	/* Damaged trees and texts: no hang and no overflow. */
	for (unsigned int round = 0; round < 200; round++) {
		for (unsigned int i = 0; i < 0x40; i++)
			rom[0x1000 + i] =
				(u8)(rnd(256) & (i % 2 ? 0x81 : 0x7f));
		for (unsigned int i = 0; i < 64; i++)
			rom[0x8000 + i] = (u8)rnd(256);
		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		SolarDecompress(out, 0x8000, sizeof(out), f, 0x1000, NULL);
		SolarRecompress("abaab\n", packed, 6, sizeof(packed), f,
				0x1000);
		SolarCloseFile();
	}
	check(SolarRecompress("a\n", packed, 2, sizeof(packed), f, 0x1000) == 0,
	      "without a ROM", f, 0);
}

static void test_dictionary_texts(void)
{
	static u8 rom[0x30000], out[0x10000], packed[64];
	static const struct {
		unsigned int format;
		const char *clear, *packed; /* without the end code */
		unsigned int size, packed_size;
		const char *refused; /* contains a word code */
	} texts[] = {
		/* Byte 0x80 that follows 0x14 is an argument, not a word. */
		{ SC_FF6_TEXT,
		  "\x14\x80"
		  "abba.\x15"
		  "ab",
		  "\x14\x80\x80\x81.\x15\x80", 10, 7, "a\x80" },
		{ SC_CHRONO_TRIGGER_TEXT,
		  "\x03\x21"
		  "\xc0\xc1\xc2\xc0\x01\x05\xc0",
		  "\x03\x21\x21\x22\xc0", 9, 5, "\xc0\x12\x08" },
		{ SC_SUPER_MARIO_RPG_TEXT, "\x0d\x0e the Mario",
		  "\x0d\x0e\x0e\x1c\x10", 12, 5, "a\x1c\x10" },
	};

	/* FF6: pairs. */
	memcpy(rom, "abba", 4);
	/*
	 * Chrono Trigger: addresses in the bank, then number of characters;
	 * $01 takes one more.
	 */
	for (unsigned int i = 0; i < 128; i++)
		set16(rom + 0x1fa00 + 2 * i, 0xfb00);
	memcpy(rom + 0x1fb00, "\x03\xc0\xc1\xc2\x02\xc0\x01\x05", 8);
	set16(rom + 0x1fa02, 0xfb04);
	/*
	 * Super Mario RPG: distances, words ended by 0; word 0x10 is written
	 * on two bytes.
	 */
	memcpy(rom + 0x29100, " the \0Mario", 12);
	for (unsigned int i = 1; i < 128; i++)
		set16(rom + 0x29000 + 2 * i, i == 0x10 ? 6 : 0x40);

	for (unsigned int t = 0; t < 3; t++) {
		static const unsigned int at[] = { 0x10000, 0x1fa00, 0x29000 };
		unsigned int f = texts[t].format, last = 0, n, base = at[t];
		u8 clear[64];

		if (t == 0)
			memcpy(rom + base, "abba", 4);
		memset(clear, 0, sizeof(clear));
		memcpy(clear, texts[t].clear, texts[t].size);
		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		n = SolarRecompress(clear, packed, texts[t].size + 1,
				    sizeof(packed), f, base);
		check(n == texts[t].packed_size + 1 &&
			      !memcmp(packed, texts[t].packed, n),
		      "compressed text", f, n);
		check(SolarRecompress(clear, packed, texts[t].size,
				      sizeof(packed), f, base) == 0,
		      "text without an end", f, 0);
		memset(clear, 0, sizeof(clear));
		memcpy(clear, texts[t].refused, strlen(texts[t].refused));
		check(SolarRecompress(clear, packed,
				      (unsigned int)strlen(texts[t].refused) +
					      1,
				      sizeof(packed), f, base) == 0,
		      "word code refused", f, 0);
		SolarCloseFile();
		memset(rom + 0x8000, 0, 64);
		memcpy(rom + 0x8000, texts[t].packed, texts[t].packed_size);
		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		n = SolarDecompress(out, 0x8000, sizeof(out), f, base, &last);
		check(n == texts[t].size + 1 &&
			      !memcmp(out, texts[t].clear, n - 1) &&
			      out[n - 1] == 0 &&
			      last == 0x8000 + texts[t].packed_size + 1,
		      "text read", f, n);
		SolarCloseFile();
		for (unsigned int round = 0; round < 60; round++) {
			for (unsigned int i = 0; i < 64; i++)
				rom[0x8000 + i] = (u8)rnd(256);
			SolarOpenRAMFile(rom, SC_READONLY,
					 round % 2 ? sizeof(rom) :
						     0x8000 + rnd(80));
			check(SolarDecompress(out, 0x8000, sizeof(out), f, base,
					      NULL) <= 0x10000,
			      "damaged text", f, round);
			SolarCloseFile();
		}
	}
}

/* Words: characters of one or two bytes, the second of which may be zero. */
static void test_ff6_japan_text(void)
{
	static const u8 clear[] = { 0x1c, 0x00, 0x1e, 0x05, 0x40, 0x41,
				    0x40, 0x1f, 0xd8, 0x42, 0 };
	static const u8 expected[] = { 0xd9, 0xd8, 0x40, 0x1f, 0xd8, 0x42, 0 };
	static const u8 refused[] = { 0x40, 0xd8, 0 };
	static u8 rom[0x20000];
	const unsigned int f = SC_FF6_JAPAN_TEXT, at = 0x12000;
	u8 packed[64], out[64];
	unsigned int n, last = 0;

	/* 24 addresses in the bank: word 0, except for word 1 */
	for (unsigned int i = 0; i < 24; i++)
		set16(rom + 0x8bb0 + 2 * i, 0x9000);
	set16(rom + 0x8bb2, 0x9003);
	memcpy(rom + 0x9000, "\x40\x41", 3);
	memcpy(rom + 0x9003, "\x1c\0\x1e\x05", 5);
	memcpy(rom + at, expected, sizeof(expected));
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	n = SolarDecompress(out, at, sizeof(out), f, 0, &last);
	check(n == sizeof(clear) && !memcmp(out, clear, n) &&
		      last == at + sizeof(expected),
	      "text read", f, n);
	n = SolarRecompress(clear, packed, sizeof(clear), sizeof(packed), f, 0);
	check(n == sizeof(expected) && !memcmp(packed, expected, n),
	      "compressed text", f, n);
	check(SolarRecompress(refused, packed, sizeof(refused), sizeof(packed),
			      f, 0) == 0,
	      "word code refused", f, 0);
	SolarCloseFile();
}

static void test_zelda_text(void)
{
	/* words 0x88: "the ", 0x89: "and"; 0x6b takes an argument */
	static const u8 clear[] = { 'o', 'f', ' ', 't',	 'h',  'e', ' ',
				    'a', 'n', 'd', 0x6b, 0x88, 0x7f };
	static const u8 expected[] = { 'o',  'f',  ' ',	 0x88,
				       0x89, 0x6b, 0x88, 0x7f };
	static u8 rom[0x20000];
	u8 packed[64], out[256];
	unsigned int f = SC_ZELDA_TEXT, base = 0x10100, last = 0, n;

	memcpy(rom + 0x10200, "the and", 7);
	set16(rom + base, 0x8200);
	set16(rom + base + 2, 0x8204);
	for (unsigned int i = 2; i <= 97; i++)
		set16(rom + base + 2 * i, 0x8207);
	memcpy(rom + 0x8000, expected, sizeof(expected));
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	n = SolarRecompress(clear, packed, sizeof(clear), sizeof(packed), f,
			    base);
	check(n == sizeof(expected) && !memcmp(packed, expected, n),
	      "compressed text", f, n);
	check(SolarRecompress(clear, packed, 5, sizeof(packed), f, base) == 0,
	      "text without an end", f, 0);
	check(SolarRecompress("\x88\x7f", packed, 2, sizeof(packed), f, base) ==
		      0,
	      "word code refused", f, 0);
	n = SolarDecompress(out, 0x8000, sizeof(out), f, base, &last);
	check(n == sizeof(clear) && !memcmp(out, clear, n) &&
		      last == 0x8000 + sizeof(expected),
	      "text read", f, n);
	SolarCloseFile();
	for (unsigned int round = 0; round < 100; round++) {
		for (unsigned int i = 0; i < 64; i++)
			rom[0x8000 + i] = (u8)rnd(256);
		set16(rom + base + 2 * rnd(97), rnd(0x10000));
		SolarOpenRAMFile(rom, SC_READONLY,
				 round % 2 ? sizeof(rom) : 0x10100 + rnd(300));
		SolarDecompress(out, 0x8000, sizeof(out), f, base, NULL);
		SolarRecompress(clear, packed, sizeof(clear), sizeof(packed), f,
				base);
		SolarCloseFile();
	}
}

/* Tree of Dragon Quest III or VI: 0 -> 0x123; 10 -> 0xac; 11 -> 0xae. */
static void dragon_quest_tree(u8 *rom, unsigned int at, unsigned int root)
{
	set16(rom + at + root, 0x123);
	set16(rom + at + 2 * root + 2, 0x8000);
	set16(rom + at, 0xac);
	set16(rom + at + root + 2, 0xae);
}

static void test_dragon_quest_text(void)
{
	/* two messages: 0x123 0x123 0xac; 0x123 0xae = 0 0 10 0 11 */
	static const u8 clear[] = {
		0x23, 1, 0x23, 1, 0xac, 0, 0x23, 1, 0xae, 0
	};
	static const u8 letter[] = { 0x24, 1, 0xac, 0 };
	static u8 rom[0x20000];
	u8 packed[64], out[256];
	unsigned int f = SC_DRAGON_QUEST_TEXT, last, n;

	dragon_quest_tree(rom, 0x159d3, 0x7d2);
	for (unsigned int skip = 0; skip < 8; skip++) {
		unsigned int f2 = skip + 16 * 2, bits = 0x1300 >> skip;

		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		n = SolarRecompress(clear, packed, sizeof(clear),
				    sizeof(packed), f, f2);
		check(n == (skip + 7 + 7) / 8 && packed[0] == bits >> 7 &&
			      (n < 2 || packed[1] == (bits << 1 & 0xff)),
		      "compressed text", f, skip);
		check(SolarRecompress(clear, packed, sizeof(clear),
				      sizeof(packed), f, skip + 16) == 0,
		      "one message too many", f, skip);
		check(SolarRecompress(clear, packed, 4, sizeof(packed), f,
				      skip) == 0,
		      "message without an end", f, skip);
		check(SolarRecompress(letter, packed, 4, sizeof(packed), f,
				      skip) == 0,
		      "refused character", f, skip);
		SolarCloseFile();
		/* the bits before belong to the previous message */
		rom[0x8000] = (u8)(bits >> 7 | 0xff00u >> skip);
		rom[0x8001] = (u8)(bits << 1);
		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		last = 0;
		n = SolarDecompress(out, 0x8000, sizeof(out), f, f2, &last);
		check(n == sizeof(clear) && !memcmp(out, clear, n) &&
			      last == 0x8000 + (skip + 7 + 7) / 8,
		      "text read", f, skip);
		SolarCloseFile();
	}
	/* Dragon Quest VI: same tree, in another place; a single message */
	dragon_quest_tree(rom, 0x167be, 0x84e);
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	n = SolarRecompress(clear, packed, 6, sizeof(packed), f, 8);
	check(n == 1 && packed[0] == 0x20, "compressed text", f, n);
	SolarCloseFile();
	for (unsigned int round = 0; round < 100; round++) {
		for (unsigned int i = 0; i < 64; i++)
			rom[0x8000 + i] = (u8)rnd(256);
		for (unsigned int i = 0; i < 16; i++)
			set16(rom + 0x159d3 + 2 * rnd(0x7d4),
			      rnd(2) ? 0x8000 | rnd(0x900) : rnd(0x8000));
		SolarOpenRAMFile(rom, SC_READONLY,
				 round % 2 ? sizeof(rom) : 0x15900 + rnd(4096));
		SolarDecompress(out, 0x8000, sizeof(out), f, 16 * 3, NULL);
		SolarRecompress(clear, packed, 6, sizeof(packed), f, 0);
		SolarCloseFile();
	}
	check(SolarRecompress(clear, packed, 6, sizeof(packed), f, 0) == 0,
	      "without a ROM", f, 0);
}

/* Dictionaries of both Breath of Fire: words 0 "the " and 1 "and". */
static void test_breath_of_fire_text(void)
{
	/* $07 takes an argument, here 3 */
	static const u8 clear[] = { 'o', 'f', ' ', 't', 'h', 'e', ' ',
				    'a', 'n', 'd', 7,	3,   1 };
	static const u8 expected[] = { 'o', 'f', ' ', 3, 0, 3, 1, 7, 3, 1 };
	static u8 rom[0x20000];

	for (unsigned int game = 0; game < 2; game++) {
		unsigned int f = game ? SC_BREATH_OF_FIRE_2_TEXT :
					SC_BREATH_OF_FIRE_TEXT;
		unsigned int base = game ? 0x1de00 : 0x10000, last = 0, n;
		unsigned int origin = game ? 0x1d000 : base;
		u8 packed[64], out[256];

		memset(rom, 0, sizeof(rom));
		for (unsigned int i = 0; i < 256; i++)
			set16(rom + base + 2 * i, i == 0 ? 0x300 :
						  i == 1 ? 0x305 :
							   0x309);
		memcpy(rom + origin + 0x300,
		       game ? "\4the \3and" : "the \3and\3\3", 9);
		memcpy(rom + 0x8000, expected, sizeof(expected));
		SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
		n = SolarRecompress(clear, packed, sizeof(clear),
				    sizeof(packed), f, base);
		check(n == sizeof(expected) && !memcmp(packed, expected, n),
		      "compressed text", f, n);
		check(SolarRecompress("\3\1\1", packed, 3, sizeof(packed), f,
				      base) == 0,
		      "word code refused", f, 0);
		n = SolarDecompress(out, 0x8000, sizeof(out), f, base, &last);
		check(n == sizeof(clear) && !memcmp(out, clear, n) &&
			      last == 0x8000 + sizeof(expected),
		      "text read", f, n);
		check(SolarDecompress(out, 0x8000, sizeof(out), f, 0x1ff00,
				      NULL) == 0,
		      "cut table", f, 0);
		SolarCloseFile();
		for (unsigned int round = 0; round < 100; round++) {
			for (unsigned int i = 0; i < 64; i++)
				rom[0x8000 + i] = (u8)rnd(32);
			set16(rom + base + 2 * rnd(256), rnd(0x10000));
			SolarOpenRAMFile(rom, SC_READONLY,
					 round % 2 ? sizeof(rom) :
						     base + rnd(0x400));
			SolarDecompress(out, 0x8000, sizeof(out), f, base,
					NULL);
			SolarRecompress(clear, packed, sizeof(clear),
					sizeof(packed), f, base);
			SolarCloseFile();
		}
	}
}

/* Dragon Quest V: 0 -> 0x123; 10 and 11 -> two ends; low bits first. */
static void test_dragon_quest_5_text(void)
{
	static const u8 clear[] = { 0x23, 1, 0x01, 0x10, 0x23, 1, 0x18, 0x10 };
	static const u8 names[] = { 0x23, 0, 0xe7, 0 };
	static u8 rom[0x130000];
	u8 packed[64], out[256];
	unsigned int f = SC_DRAGON_QUEST_5_TEXT, last = 0, n;

	set16(rom + 0x121472 + 0x7ba, 0x8123);
	set16(rom + 0x120cb6 + 0x7ba, 0x0002);
	set16(rom + 0x121472 + 4, 0x9001);
	set16(rom + 0x120cb6 + 4, 0x9018);
	set16(rom + 0x121d18 + 0xe8, 0x8023);
	set16(rom + 0x121c2e + 0xe8, 0x80e7);
	/* 0 1 0 0 1 1, from bit 2: 1100 1000 -> 0xc8 */
	rom[0x8000] = 0xcb;
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	n = SolarDecompress(out, 0x8000, sizeof(out), f, 2 + 16 * 2, &last);
	check(n == sizeof(clear) && !memcmp(out, clear, n) && last == 0x8001,
	      "text read", f, n);
	n = SolarRecompress(clear, packed, sizeof(clear), sizeof(packed), f,
			    2 + 16 * 2);
	check(n == 1 && packed[0] == 0xc8, "compressed text", f, n);
	n = SolarRecompress(names, packed, sizeof(names), sizeof(packed), f, 8);
	check(n == 1 && packed[0] == 2, "compressed name", f, n);
	check(SolarRecompress(names, packed, sizeof(names), sizeof(packed), f,
			      0) == 0,
	      "refused character", f, 0);
	SolarCloseFile();
}

/* Every text must be found where Starts says, with the decoder. */
static void check_packed(const u8 *texts, unsigned int size, unsigned int count)
{
	static u8 rom[0x18000], out[0x10000];
	static unsigned int starts[600];
	unsigned int at = 0, total, last, n;

	memset(rom, 0, sizeof(rom));
	total = SolarPackShadowrunTexts(texts, size, rom + 0x8000, 0x10000,
					starts);
	check(total > 0 && total < size + 0x800, "packed texts", count, total);
	SolarOpenRAMFile(rom, SC_READONLY, sizeof(rom));
	for (unsigned int i = 0; i < count && total; i++) {
		n = SolarDecompress(out, 0x8000 + starts[i], sizeof(out),
				    SC_SHADOWRUN_TEXT, 0x8000, &last);
		check(n > 0 && at + n <= size && !memcmp(out, texts + at, n) &&
			      last <= 0x8000 + total &&
			      (starts[i] >= 0x8000 || last <= 0x10000),
		      "text of the block", count, i);
		at += n;
	}
	check(total == 0 || at == size, "all the texts", count, at);
	SolarCloseFile();
}

static void test_shadowrun_block(void)
{
	static const char *const words[] = { "the ",   "run",	  "ner ",
					     "shadow", "a",	  "Jake ",
					     "decker", "? ",	  "\x0d",
					     "of ",    "matrix ", "." };
	static u8 texts[0x30000];
	static const u8 wrong[] = { 'a', 0x80, 0x0a, 'a', 0, 0x0a };
	unsigned int size = 0;

	for (unsigned int i = 0; i < 600; i++) {
		for (unsigned int k = rnd(9) + (i == 0); k > 0; k--) {
			const char *w = words[rnd(12)];

			memcpy(texts + size, w, strlen(w));
			size += (unsigned int)strlen(w);
		}
		texts[size++] = 0x0a;
	}
	check_packed(texts, size, 600);
	check_packed((const u8 *)"a\n", 2, 1);
	check_packed((const u8 *)"\na\n\n", 4, 3);
	/* random characters: more than 32 KB, so the second bank is used */
	for (size = 0; size < 45000; size++)
		texts[size] = (u8)(size % 100 == 99 ? 0x0a : 0x20 + rnd(64));
	check_packed(texts, size, 450);

	check(!SolarPackShadowrunTexts(wrong, 3, NULL, 0x10000, NULL) &&
		      !SolarPackShadowrunTexts(wrong + 3, 3, NULL, 0x10000,
					       NULL),
	      "refused character", 0, 0);
	check(!SolarPackShadowrunTexts("abc", 3, NULL, 0x10000, NULL) &&
		      !SolarPackShadowrunTexts("", 0, NULL, 0x10000, NULL),
	      "text without an end", 0, 0);
	check(!SolarPackShadowrunTexts("abcd\n", 5, NULL, 10, NULL), "no room",
	      0, 0);
}

int main(void)
{
	test_trials();
	test_shadowrun_text();
	test_shadowrun_block();
	test_dictionary_texts();
	test_ff6_japan_text();
	test_zelda_text();
	test_dragon_quest_text();
	test_breath_of_fire_text();
	test_dragon_quest_5_text();
	return report();
}
