/*
 * util.c - errors, memory and files of the solar tool. The only file that
 * depends on the operating system.
 */
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#ifdef _WIN32
#include <direct.h>
#endif

#include "util.h"

#define FILE_MAX 0x10000000L

void fail(const char *format, ...)
{
	va_list args;

	fflush(stdout);
	fputs("solar: ", stderr);
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
	fputc('\n', stderr);
	exit(1);
}

void *get_memory(size_t size)
{
	void *p = calloc(1, size ? size : 1);

	if (!p)
		fail("not enough memory");
	return p;
}

char *copy_text(const char *text, size_t size)
{
	char *copy = get_memory(size + 1);

	memcpy(copy, text, size);
	return copy;
}

void *add_item(void *array, u32 *count, size_t item_size)
{
	u32 n = *count;

	/* the room doubles each time the number is a power of two */
	if ((n & (n - 1)) == 0) {
		array = realloc(array, (n ? 2 * (size_t)n : 1) * item_size);
		if (!array)
			fail("not enough memory");
	}
	memset((char *)array + n * item_size, 0, item_size);
	*count = n + 1;
	return array;
}

char *make_text(const char *format, ...)
{
	va_list args;
	char *text;
	int size;

	va_start(args, format);
	size = vsnprintf(NULL, 0, format, args);
	va_end(args);
	if (size < 0)
		fail("cannot write a message");
	text = get_memory((size_t)size + 1);
	va_start(args, format);
	vsnprintf(text, (size_t)size + 1, format, args);
	va_end(args);
	return text;
}

/* ------------------------------- files ------------------------------- */

u8 *load_file(const char *name, u32 *size)
{
	FILE *f = fopen(name, "rb");
	u8 *data = NULL;
	long n;

	if (!f)
		return NULL;
	if (fseek(f, 0, SEEK_END) == 0 && (n = ftell(f)) >= 0 &&
	    n <= FILE_MAX && fseek(f, 0, SEEK_SET) == 0) {
		data = get_memory((size_t)n + 1);
		*size = (u32)n;
		if (fread(data, 1, (size_t)n, f) != (size_t)n) {
			free(data);
			data = NULL;
		}
	}
	fclose(f);
	return data;
}

int save_file(const char *name, const u8 *data, u32 size)
{
	FILE *f = fopen(name, "wb");
	int ok;

	if (!f)
		return 0;
	ok = fwrite(data, 1, size, f) == size;
	return fclose(f) == 0 && ok;
}

int file_exists(const char *name)
{
	FILE *f = fopen(name, "rb");

	if (f)
		fclose(f);
	return f != NULL;
}

#ifdef _WIN32
int same_file(const char *a, const char *b)
{
	char *x = _fullpath(NULL, a, 0), *y = _fullpath(NULL, b, 0);
	int same = x && y && _stricmp(x, y) == 0;

	free(x);
	free(y);
	return same;
}

int make_directory(const char *name)
{
	return _mkdir(name) == 0 || errno == EEXIST;
}
#else
int same_file(const char *a, const char *b)
{
	struct stat x, y;

	return stat(a, &x) == 0 && stat(b, &y) == 0 && x.st_dev == y.st_dev &&
	       x.st_ino == y.st_ino;
}

int make_directory(const char *name)
{
	return mkdir(name, 0777) == 0 || errno == EEXIST;
}
#endif

u32 crc32(const u8 *p, u32 size)
{
	u32 crc = 0xffffffffu;

	for (u32 i = 0; i < size; i++) {
		crc ^= p[i];
		for (u32 bit = 0; bit < 8; bit++)
			crc = crc >> 1 ^ (crc & 1 ? 0xedb88320u : 0);
	}
	return ~crc;
}
