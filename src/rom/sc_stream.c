/*
 * sc_stream.c - the current file (or array in memory).
 *
 * The public interface carries no descriptor: there is therefore, as in the
 * DLL, only one open stream, kept here in `st`.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sc_internal.h"

struct sc_stream {
	FILE *file;
	u8 *ram;
	u32 ram_size, ram_pos;
	u32 capacity; /* of the array, if it belongs to us */
	int own; /* array allocated by the library */
	int held; /* ... only until sc_unhold */
	int writable;
	int locked; /* fixed size */
	int expandable; /* ... except for SolarExpandROM */
	int save_on_close;
	enum { IDLE, READING, WRITING } last;
};

static struct sc_stream st;
static u8 free_byte1, free_byte2, erase_byte;

/* ------------------------------- internal ----------------------------- */

int sc_is_open(void)
{
	return st.file != NULL || st.ram != NULL;
}

int sc_is_writable(void)
{
	return sc_is_open() && st.writable;
}

int sc_is_free_byte(u8 b)
{
	return b == free_byte1 || b == free_byte2;
}

u8 sc_erase_byte(void)
{
	return erase_byte;
}

/* A seek is mandatory between a read and a write. */
static void switch_to(int what)
{
	if (st.last != IDLE && (int)st.last != what)
		fseek(st.file, 0, SEEK_CUR);
	st.last = what;
}

static u32 size_of_file(FILE *f)
{
	long here = ftell(f), size;

	if (here < 0 || fseek(f, 0, SEEK_END) != 0)
		return 0;
	size = ftell(f);
	fseek(f, here, SEEK_SET);
	return size > 0 ? (u32)size : 0;
}

u32 sc_file_size(void)
{
	if (st.ram)
		return st.ram_size;
	if (!st.file)
		return 0;
	st.last = IDLE;
	return size_of_file(st.file);
}

void sc_seek(u32 offset)
{
	if (st.ram) {
		st.ram_pos = offset;
	} else if (st.file) {
		fseek(st.file, (long)offset, SEEK_SET);
		st.last = IDLE;
	}
}

u32 sc_tell(void)
{
	long here;

	if (st.ram)
		return st.ram_pos;
	here = st.file ? ftell(st.file) : 0;
	return here > 0 ? (u32)here : 0;
}

const u8 *sc_ram(u32 offset)
{
	return st.ram && offset < st.ram_size ? st.ram + offset : NULL;
}

int sc_hold(void)
{
	u32 size;
	u8 *ram;

	if (st.ram)
		return 1;
	size = sc_file_size();
	ram = size ? malloc(size) : NULL;
	if (!ram)
		return 0;
	sc_seek(0);
	st.ram_size = sc_read(ram, size);
	st.ram_pos = 0;
	st.ram = ram;
	st.held = 1;
	return 1;
}

void sc_unhold(void)
{
	if (!st.held)
		return;
	free(st.ram);
	st.ram = NULL;
	st.ram_size = 0;
	st.held = 0;
}

u32 sc_read(void *dst, u32 size)
{
	if (st.ram) {
		if (st.ram_pos >= st.ram_size)
			return 0;
		size = sc_min(size, st.ram_size - st.ram_pos);
		memcpy(dst, st.ram + st.ram_pos, size);
		st.ram_pos += size;
		return size;
	}
	if (!st.file || size == 0)
		return 0;
	switch_to(READING);
	return (u32)fread(dst, 1, size, st.file);
}

u32 sc_write(const void *src, u32 size)
{
	if (!sc_is_writable() || size == 0)
		return 0;
	if (!st.ram) {
		switch_to(WRITING);
		return (u32)fwrite(src, 1, size, st.file);
	}

	if (st.ram_pos + size > st.ram_size || st.ram_pos + size < size) {
		/*
		 * An internal array cannot exceed what was allocated.
		 */
		u32 limit = st.locked ? st.ram_size :
			    st.own    ? st.capacity :
					0xffffffffu;

		if (st.ram_pos >= limit)
			return 0;
		size = sc_min(size, limit - st.ram_pos);
		if (st.ram_pos > st.ram_size)
			memset(st.ram + st.ram_size, 0,
			       st.ram_pos - st.ram_size);
		if (st.ram_pos + size > st.ram_size)
			st.ram_size = st.ram_pos + size;
	}
	memcpy(st.ram + st.ram_pos, src, size);
	st.ram_pos += size;
	return size;
}

u32 sc_read16(u32 offset)
{
	u8 b[2] = { 0, 0 };

	sc_seek(offset);
	sc_read(b, 2);
	return sc_pair(b);
}

int sc_fill(u32 offset, u32 size)
{
	u8 buf[4096];

	if (!sc_is_writable() || size == 0)
		return 0;
	memset(buf, erase_byte, sizeof(buf));
	sc_seek(offset);
	while (size != 0) {
		u32 n = sc_min(size, sizeof(buf));

		if (sc_write(buf, n) != n)
			break; /* not reported, as in the DLL */
		size -= n;
	}
	return 1;
}

int sc_begin_growth(u32 size)
{
	if (!sc_is_writable())
		return 0;
	if (st.ram) {
		if ((st.locked && !st.expandable) ||
		    (st.own && size > st.capacity))
			return 0;
		st.locked = 0;
	}
	return 1;
}

void sc_end_growth(void)
{
	if (st.ram && st.expandable)
		st.locked = 1;
}

/* ------------------------------- public ------------------------------- */

unsigned int SolarVersion(void)
{
	return 110;
}

unsigned int SolarSilverStarStory(void)
{
	puts("Lunar Silver Star Story...\n"
	     "...is a much better game than Lunar 2 Eternal Blue.  ^^");
	return 1;
}

unsigned int SolarGetFileSize(void)
{
	return sc_file_size();
}

static FILE *open_mode(const char *name, unsigned int mode)
{
	static const char *const modes[] = { "rb", "r+b", "w+b" };

	mode &= 3;
	return mode < 3 ? fopen(name, modes[mode]) : NULL;
}

int SolarOpenFile(const char *FileName, unsigned int FileMode)
{
	SolarCloseFile();
	if (!FileName)
		return 0;
	st.file = open_mode(FileName, FileMode);
	st.writable = (FileMode & 3) != 0;
	return st.file != NULL;
}

unsigned char *SolarOpenRAMFile(void *data, unsigned int FileMode,
				unsigned int size)
{
	SolarCloseFile();
	if (!data)
		return NULL;

	if (FileMode & SC_CREATEARRAY) {
		FILE *f = open_mode(data, FileMode);
		u32 file_size;

		if (!f)
			return NULL;
		file_size = (FileMode & SC_CREATEREADWRITE) ? 0 :
							      size_of_file(f);
		if (size < file_size)
			size = file_size;
		st.ram = calloc(1, size ? size : 1);
		if (!st.ram || fread(st.ram, 1, file_size, f) != file_size) {
			free(st.ram);
			st.ram = NULL;
			fclose(f);
			return NULL;
		}
		st.file = f;
		st.own = 1;
		st.capacity = size;
	} else {
		st.ram = data;
	}
	st.ram_size = size;
	st.writable = (FileMode & 3) != 0;
	st.expandable = (FileMode & SC_LOCKARRAYSIZE_2) != 0;
	st.locked = st.expandable || (FileMode & SC_LOCKARRAYSIZE) != 0;
	st.save_on_close = (FileMode & SC_SAVEONCLOSE) != 0;
	return st.ram;
}

static int save_array(FILE *f)
{
	if (fseek(f, 0, SEEK_SET) != 0)
		return 0;
	return fwrite(st.ram, 1, st.ram_size, f) == st.ram_size &&
	       fflush(f) == 0;
}

unsigned int SolarSaveRAMFileEx(const char *FileName, unsigned int Flags)
{
	FILE *f = st.file;
	int ok;

	(void)Flags;
	if (!st.ram || (!FileName && (!st.own || !st.writable)))
		return 0;
	if (FileName) {
		f = fopen(FileName, "w+b");
		if (!f)
			return 0;
	}
	ok = save_array(f);
	if (FileName) {
		if (st.own) {
			/* the new file replaces the old one */
			fclose(st.file);
			st.file = f;
		} else if (fclose(f) != 0) {
			ok = 0;
		}
	}
	return (unsigned int)ok;
}

unsigned int SolarSaveRAMFile(const char *FileName)
{
	return SolarSaveRAMFileEx(FileName, 0);
}

int SolarCloseFile(void)
{
	int ok = 1;

	if (!sc_is_open())
		return 0;
	sc_unhold();
	if (st.own) {
		if (st.writable && st.save_on_close)
			ok = save_array(st.file);
		free(st.ram);
	}
	if (st.file && fclose(st.file) != 0)
		ok = 0;
	memset(&st, 0, sizeof(st));
	return ok;
}

unsigned int SolarReadFile(void *Destination, unsigned int Size,
			   unsigned int Address, unsigned int Seek)
{
	if (!sc_is_open() || !Destination)
		return 0;
	if (Seek)
		sc_seek(Address);
	return Size != 0 && sc_read(Destination, Size) == Size;
}

unsigned int SolarWriteFile(const void *Source, unsigned int Size,
			    unsigned int Address, unsigned int Seek)
{
	if (!sc_is_writable() || !Source)
		return 0;
	if (Seek)
		sc_seek(Address);
	return Size != 0 && sc_write(Source, Size) == Size;
}

unsigned int SolarSetFreeBytes(unsigned int value)
{
	free_byte1 = (u8)value;
	free_byte2 = (u8)(value >> 8);
	erase_byte = (u8)(value >> 16);
	return 1;
}

int SolarEraseArea(unsigned int Address, unsigned int Size)
{
	return sc_fill(Address, Size);
}
