/*
 * texts.c - texts of Trials of Mana (Collection of Mana, French version).
 *
 *   texts rom.sfc                                    prints menus and dialogue
 *   texts rom.sfc new.sfc "old" "new" ...            replaces pieces of text
 *
 * Texts are in UTF-8, and <xx> stands for a control code (color, pause...). The
 * scripts of a bank are packed together, then their table is rebuilt: a
 * dialogue may grow. A menu text must fit in its original place.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solar_compress.h"

/* one after the other, up to an area of 0xFF */
#define MENUS 0x420000u
#define MENUS_END 0x425BBCu
#define TABLE 0x380000u /* addresses of the scripts */
#define MAX 0x10000u

typedef unsigned char u8;

/* Banks of the scripts: first number, file offset. */
static const struct {
	unsigned int first, at;
} banks[] = { { 0, 0x390000 },
	      { 0x518, 0x3A0000 },
	      { 0x856, 0x3B0000 },
	      { 0xA19, 0x410000 },
	      { 0xD4E, 0 } };

static u8 *rom;
static unsigned int rom_size, replaced;

static unsigned int get16(const u8 *p)
{
	return p[0] | (unsigned int)p[1] << 8;
}

static void put16(u8 *p, unsigned int v)
{
	p[0] = (u8)v;
	p[1] = (u8)(v >> 8);
}

/* Text to 16-bit characters. Returns their size in bytes. */
static unsigned int from_utf8(const char *s, u8 *out, unsigned int max)
{
	unsigned int n = 0, code;
	int used;

	while (*s && n + 2 <= max) {
		const u8 *u = (const u8 *)s;

		used = 0;
		if (sscanf(s, "<%3x>%n", &code, &used) == 1 && used > 0) {
			s += used;
		} else if (u[0] >= 0xE0 && u[1] && u[2]) {
			code = (u[0] & 15u) << 12 | (u[1] & 63u) << 6 |
			       (u[2] & 63u);
			s += 3;
		} else if (u[0] >= 0xC0 && u[1]) {
			code = (u[0] & 31u) << 6 | (u[1] & 63u);
			s += 2;
		} else {
			code = *u;
			s++;
		}
		put16(out + n, code);
		n += 2;
	}
	return n;
}

static void show(const u8 *p, unsigned int n)
{
	for (; n >= 2; p += 2, n -= 2) {
		unsigned int c = get16(p);

		if (c < 32 || (c >= 127 && c < 160))
			printf("<%02x>", c);
		else if (c < 128)
			putchar((int)c);
		else
			printf("%c%c", (char)(0xC0 | c >> 6),
			       (char)(0x80 | (c & 63)));
	}
	putchar('\n');
}

/*
 * Replaces `from` everywhere in data[0, *n[. The commands of a script cannot be
 * taken for a text of a few letters, where a zero follows each character.
 */
static int replace(u8 *data, unsigned int *n, const char *from, const char *to)
{
	u8 a[2048], b[2048];
	unsigned int na = from_utf8(from, a, sizeof(a)),
		     nb = from_utf8(to, b, sizeof(b)), count = 0;

	for (unsigned int i = 0; na != 0 && i + na <= *n;) {
		if (memcmp(data + i, a, na) != 0) {
			i++;
			continue;
		}
		if (*n - na + nb > MAX)
			return -1;
		memmove(data + i + nb, data + i + na, *n - i - na);
		memcpy(data + i, b, nb);
		*n = *n - na + nb;
		i += nb;
		count++;
	}
	replaced += count;
	return count != 0;
}

static int replace_all(u8 *data, unsigned int *n, char **pairs, int count)
{
	int changed = 0;

	for (int i = 0; i + 1 < count; i += 2) {
		int r = replace(data, n, pairs[i], pairs[i + 1]);

		if (r < 0)
			return r;
		changed |= r;
	}
	return changed;
}

static int menus(char **pairs, int count)
{
	static u8 text[MAX], packed[MAX];
	unsigned int end;

	for (unsigned int at = MENUS; at < MENUS_END; at = end) {
		unsigned int n, size;
		int changed;

		n = SolarDecompress(text, at, MAX, SC_TRIALS_OF_MANA_TEXT, 0,
				    &end);
		if (end <= at)
			return 0;
		while (end < MENUS_END &&
		       rom[end] == 0) /* left by a text made shorter */
			end++;
		if (count == 0) {
			printf("%06X ", at);
			show(text, n);
			continue;
		}
		changed = replace_all(text, &n, pairs, count);
		if (changed == 0)
			continue;
		size = SolarRecompress(text, packed, n, MAX,
				       SC_TRIALS_OF_MANA_TEXT, 0);
		if (changed < 0 || size == 0 || size > end - at ||
		    packed[0] == 0) {
			fprintf(stderr,
				"menu %06X: too long, or character missing from the game\n",
				at);
			return 0;
		}
		/*
		 * No text of the game starts with a zero, so it can fill the
		 * free space.
		 */
		memset(rom + at, 0, end - at);
		memcpy(rom + at, packed, size);
	}
	return 1;
}

/*
 * Prints the texts of a script, recognized by their content: the format makes
 * sure of the final 0xFFFF.
 */
static void show_script(unsigned int id, const u8 *p, unsigned int n)
{
	for (unsigned int i = 0; i + 1 < n; i++) {
		unsigned int k = i;

		while (k + 1 < n && get16(p + k) >= 16 && get16(p + k) < 0x400)
			k += 2;
		while (k > i && k + 1 < n && get16(p + k) != 0xFFFF &&
		       get16(p + k) < 0x400)
			k += 2;
		if (k >= i + 6 && k + 1 < n && get16(p + k) == 0xFFFF) {
			printf("%03X ", id);
			show(p + i, k - i);
			i = k + 1;
		}
	}
}

static int scripts(char **pairs, int count)
{
	static u8 data[MAX], packed[MAX], bank[MAX], table[0x2000];

	memcpy(table, rom + TABLE, sizeof(table));
	for (unsigned int b = 0; banks[b].at != 0; b++) {
		unsigned int used = 0, size, limit = MAX;

		if (banks[b + 1].at ==
		    0) /* something else follows the last bank */
			limit = get16(rom + TABLE + 2 * banks[b + 1].first);
		memset(bank, 0, sizeof(bank));
		for (unsigned int i = banks[b].first; i < banks[b + 1].first;
		     i++) {
			unsigned int from = get16(rom + TABLE + 2 * i),
				     to = limit, n, end;

			if (i + 1 < banks[b + 1].first)
				to = get16(rom + TABLE + 2 * i + 2);
			put16(table + 2 * i, used);
			if (from >= to) /* empty script */
				continue;
			n = SolarDecompress(data, banks[b].at + from, MAX,
					    SC_TRIALS_OF_MANA_SCRIPT, 0, &end);
			size = end - banks[b].at - from;
			memcpy(packed, rom + banks[b].at + from, size);
			if (n == 0) { /* mark of the end of a bank */
				size = 0;
			} else if (count == 0) {
				show_script(i, data, n);
			} else {
				int changed =
					replace_all(data, &n, pairs, count);

				/*
				 * Unchanged scripts also get smaller.
				 */
				size = changed < 0 ?
					       0 :
					       SolarRecompress(
						       data, packed, n, MAX,
						       SC_TRIALS_OF_MANA_SCRIPT,
						       0);
				if (size == 0) {
					fprintf(stderr,
						"script %03X: too long, or character missing from the game\n",
						i);
					return 0;
				}
			}
			if (used + size > limit) {
				fprintf(stderr, "bank %06X is full\n",
					banks[b].at);
				return 0;
			}
			memcpy(bank + used, packed, size);
			used += size;
		}
		if (count != 0) {
			printf("bank %06X: %u bytes out of %u\n", banks[b].at,
			       used, limit);
			/*
			 * The game only reads what the table points to.
			 */
			memcpy(data, bank, limit);
			memcpy(rom + banks[b].at, data, limit);
		}
	}
	if (count != 0)
		memcpy(rom + TABLE, table, sizeof(table));
	return 1;
}

int main(int argc, char **argv)
{
	FILE *f;
	int count = argc > 3 ? argc - 3 : 0, ok;

	if (argc < 2 || argc == 3 || count % 2 != 0) {
		fprintf(stderr, "usage: texts rom.sfc [new.sfc old new ...]\n");
		return 2;
	}
	f = fopen(argv[1], "rb");
	rom = malloc(0x600000);
	if (f && rom)
		rom_size = (unsigned int)fread(rom, 1, 0x600000, f);
	if (rom_size != 0x600000) {
		fprintf(stderr,
			"%s: expected a ROM of 6 MB without a copier header\n",
			argv[1]);
		return 1;
	}
	fclose(f);
	if (!SolarOpenRAMFile(rom, SC_READONLY, rom_size))
		return 1;
	ok = menus(argv + 3, count) && scripts(argv + 3, count);
	SolarCloseFile();
	if (!ok)
		return 1;
	if (count != 0) {
		printf("%u replacement(s)\n", replaced);
		f = fopen(argv[2], "wb");
		ok = f && fwrite(rom, 1, rom_size, f) == rom_size;
		ok = f && fclose(f) == 0 && ok;
		if (ok && SolarOpenFile(argv[2], SC_READWRITE)) {
			SolarFixChecksum();
			SolarCloseFile();
		} else {
			fprintf(stderr, "%s: cannot write\n", argv[2]);
			return 1;
		}
	}
	free(rom);
	return 0;
}
