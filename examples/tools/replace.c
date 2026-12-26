/*
 * replace.c - puts modified data back in a copy of a ROM.
 *
 *   replace rom.sfc new.sfc address format data.bin [pointer...]
 *
 * The data is compressed. If it is not larger than the old block, it takes its
 * place. Otherwise it goes to free space, the ROM grows if needed, and the
 * pointers given (file offsets of 3-byte pointers) are changed.
 *
 * Without pointers, a block that is too large is refused, and the program shows
 * the places that look like pointers to it. Check them before giving them: some
 * may be other data, that would be damaged.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "example.h"

#define POINTERS 64u

static unsigned int read_data(const char *name, u8 *data)
{
	FILE *f = fopen(name, "rb");
	unsigned int size;

	if (!f)
		fail("cannot read %s", name);
	size = (unsigned int)fread(data, 1, BLOCK_MAX, f);
	if (size == 0 || fgetc(f) != EOF)
		fail("%s must hold 1 to %u bytes", name, BLOCK_MAX);
	fclose(f);
	return size;
}

static void show_pointers(unsigned int address)
{
	SolarPointer p[POINTERS];
	unsigned int n = SolarFindPointers(address, 0, p, POINTERS);

	printf("%u possible pointers to this block\n", n);
	for (unsigned int i = 0; i < n && i < POINTERS; i++)
		printf("  0x%06X\n", p[i].Low);
}

int main(int argc, char **argv)
{
	static u8 data[BLOCK_MAX];
	SolarPointer pointers[POINTERS];
	SolarReplacement r;
	unsigned int address;

	if (argc < 6)
		fail("usage: %s rom.sfc new.sfc address format data.bin "
		     "[pointer...]",
		     argv[0]);
	if (!strcmp(argv[1], argv[2]))
		fail("the new ROM must have another name");
	memset(&r, 0, sizeof(r));
	r.Source = data;
	r.DataSize = read_data(argv[5], data);
	r.Address = (unsigned int)strtoul(argv[3], NULL, 0);
	r.Format = (unsigned int)strtoul(argv[4], NULL, 0);
	r.Flags = RATF_EXPANDROM;

	/* All the changes are made in the copy. */
	if (!SolarOpenRAMFile(argv[1], SC_READONLY | SC_CREATEARRAY, 0) ||
	    !SolarSaveRAMFile(argv[2]))
		fail("cannot copy %s", argv[1]);
	SolarCloseFile();
	if (!SolarOpenFile(argv[2], SC_READWRITE))
		fail("cannot open %s", argv[2]);

	r.Pointers = pointers;
	for (int i = 6; i < argc && r.NumPointers < POINTERS; i++) {
		SolarPointer *p = &pointers[r.NumPointers++];

		p->Low = (unsigned int)strtoul(argv[i], NULL, 0);
		p->High = p->Low + 1;
		p->Bank = p->Low + 2;
	}
	address = SolarReplaceBlock(&r);
	if (address == 0 && r.PackedSize != 0 && r.NumPointers == 0)
		show_pointers(r.Address);
	SolarCloseFile();
	if (address == 0 && r.PackedSize == 0)
		fail("wrong address, format or pointer, or data that this "
		     "format cannot hold");
	if (address == 0)
		fail("no room for %u bytes", r.PackedSize);
	printf("%u bytes, %u once compressed, %s 0x%06X\n", r.DataSize,
	       r.PackedSize, address == r.Address ? "in place at" : "moved to",
	       address);
	return 0;
}
