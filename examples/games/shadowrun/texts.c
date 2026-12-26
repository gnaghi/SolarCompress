/*
 * texts.c - all the texts of Shadowrun (Europe): to a file, and back.
 *
 *   texts rom.sfc texts.txt                            writes the texts
 *   texts rom.sfc texts.txt block.bin pointers.txt     compresses them
 *
 * One text per line; {0D} is the character of code $0D. The lines may change,
 * but not their number nor their order. The second command makes a new tree with
 * SolarPackShadowrunTexts. block.bin replaces what starts at $9D:8000 (0x0E8000
 * in the ROM); pointers.txt gives the former and the new pointer of each text.
 * The program does not change the ROM: its pointers are scattered among the
 * data of the conversations, the tables and the code.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "example.h"

#define TREE 0xe8000u
#define FIRST 0xe857cu /* text, after the tree */
#define BANK_END 0xf0000u /* no text crosses it */
#define LAST 0xf2d86u /* end of the texts */
#define END 0x0au
#define TEXTS 2000u
#define TEXT_SIZE 0x20000u

static unsigned int pointers[TEXTS], starts[TEXTS];
static u8 texts[TEXT_SIZE];

/* Text at `*address`, which moves to the next one. Returns its size. */
static unsigned int read_text(u8 *out, unsigned int *address)
{
	unsigned int size = 0, end = LAST;

	if (*address < BANK_END) {
		size = SolarDecompress(out, *address, BLOCK_MAX,
				       SC_SHADOWRUN_TEXT, 0, &end);
		if (end > BANK_END)
			size = 0;
	}
	if (size == 0) {
		if (*address < BANK_END)
			*address = BANK_END;
		size = SolarDecompress(out, *address, BLOCK_MAX,
				       SC_SHADOWRUN_TEXT, 0, &end);
	}
	if (size == 0)
		fail("no text at 0x%06X", *address);
	return end;
}

static void print_text(FILE *f, const u8 *text)
{
	for (; *text != END; text++) {
		if (*text >= 0x20 && *text < 0x7f && *text != '{')
			fputc(*text, f);
		else
			fprintf(f, "{%02X}", *text);
	}
	fputc('\n', f);
}

/* Finds the texts in the ROM; writes them if `f` is not NULL. */
static unsigned int list_texts(FILE *f)
{
	static u8 text[BLOCK_MAX];
	unsigned int count = 0, address = FIRST;

	while (address < LAST) {
		unsigned int next = read_text(text, &address);

		if (count == TEXTS)
			fail("too many texts");
		pointers[count++] = address - TREE;
		if (f)
			print_text(f, text);
		address = next;
	}
	return count;
}

static unsigned int load_texts(const char *name, unsigned int *count)
{
	FILE *f = fopen(name, "r");
	unsigned int size = 0, code;
	int c;

	if (!f)
		fail("cannot read %s", name);
	*count = 0;
	while ((c = fgetc(f)) != EOF) {
		if (c == '\r')
			continue;
		if (c == '{') {
			if (fscanf(f, "%2x}", &code) != 1 || code == END)
				fail("line %u: a code such as {0D} is expected",
				     *count + 1);
			c = (int)code;
		}
		if (c == 0 || c >= 0x80)
			fail("line %u: the game only has the characters 01 to 7F",
			     *count + 1);
		if (size == TEXT_SIZE)
			fail("the texts are too long");
		texts[size++] = (u8)c;
		*count += c == END;
	}
	fclose(f);
	if (size == 0 || texts[size - 1] != END)
		fail("the last line must be complete");
	return size;
}

static void save_block(const char *name, const u8 *block, unsigned int size)
{
	FILE *f = fopen(name, "wb");

	if (!f || fwrite(block, 1, size, f) != size || fclose(f) != 0)
		fail("cannot write %s", name);
}

static void pack_texts(char **names)
{
	static u8 block[BLOCK_MAX];
	unsigned int count, size = load_texts(names[0], &count),
			    expected = list_texts(NULL);
	FILE *f;

	if (count != expected)
		fail("%u texts instead of %u", count, expected);
	size = SolarPackShadowrunTexts(texts, size, block, sizeof(block),
				       starts);
	if (size == 0)
		fail("the texts do not fit in 64 KB");
	save_block(names[1], block, size);
	f = fopen(names[2], "w");
	if (!f)
		fail("cannot write %s", names[2]);
	for (unsigned int i = 0; i < count; i++)
		fprintf(f, "%04X %04X\n", pointers[i], starts[i]);
	fclose(f);
	printf("%u bytes instead of %u\n", size, LAST - TREE);
}

int main(int argc, char **argv)
{
	if (argc != 3 && argc != 5)
		fail("usage: %s rom.sfc texts.txt [block.bin pointers.txt]",
		     argv[0]);
	open_rom(argv[1], "Shadowrun (Europe)", 0x100000);
	if (argc == 3) {
		FILE *f = fopen(argv[2], "w");

		if (!f)
			fail("cannot write %s", argv[2]);
		printf("%u texts\n", list_texts(f));
		fclose(f);
	} else {
		pack_texts(argv + 2);
	}
	SolarCloseFile();
	return 0;
}
