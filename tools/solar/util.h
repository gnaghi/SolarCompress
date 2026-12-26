/*
 * util.h - errors, memory and files of the solar tool.
 */
#ifndef SOLAR_UTIL_H
#define SOLAR_UTIL_H

#include <stddef.h>

typedef unsigned char u8;
typedef unsigned int u32;

#define NONE 0xffffffffu
#define BLOCK_MAX 0x10000u /* no format gives more than 64 KB */
#define MEGABYTE 0x100000u

/* Prints a message and leaves the program. Nothing has been written yet. */
void fail(const char *format, ...);

/* These leave the program if memory runs out. */
void *get_memory(size_t size); /* zeroed */
char *copy_text(const char *text, size_t size);
/* Array of `count` items: makes room for one more, and returns it zeroed. */
void *add_item(void *array, u32 *count, size_t item_size);

/* Text made as with printf; to be released with free. */
char *make_text(const char *format, ...);

/* Whole file followed by a zero byte, or NULL. Release with free. */
u8 *load_file(const char *name, u32 *size);
int save_file(const char *name, const u8 *data, u32 size);
int file_exists(const char *name);
/* Do both names lead to the same existing file? */
int same_file(const char *a, const char *b);
/* The directory may already exist. */
int make_directory(const char *name);

u32 crc32(const u8 *p, u32 size);

#endif
