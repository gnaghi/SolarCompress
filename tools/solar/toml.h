/*
 * toml.h - reading of the part of TOML that game files use: [section] and
 * [[section]] headers, strings on one line, integers, booleans, and arrays.
 * Dates, decimal numbers, inline tables and dotted keys are refused.
 */
#ifndef SOLAR_TOML_H
#define SOLAR_TOML_H

#include "util.h"

enum toml_kind { TOML_INTEGER, TOML_STRING, TOML_BOOLEAN, TOML_ARRAY };

struct toml_value {
	enum toml_kind kind;
	u32 number; /* integer or boolean */
	char *text;
	struct toml_value *items;
	u32 count;
};

struct toml_key {
	char *name;
	struct toml_value value;
	u32 line;
	int used;
};

struct toml_section {
	char *name; /* "table.entry" for [[table.entry]] */
	int repeated; /* [[name]] */
	u32 line;
	struct toml_key *keys;
	u32 count;
};

struct toml_file {
	char *name;
	u32 first; /* number of its first line, counted over all the files */
};

struct toml {
	struct toml_file *files;
	u32 num_files;
	u32 lines;
	struct toml_section *sections;
	u32 count;
};

/*
 * Adds the sections of a file to those already read; `t` starts at zero. Leaves
 * the program, with the number of the line, if the file is wrong.
 */
void toml_load(struct toml *t, const char *file);
void toml_free(struct toml *t);

/* "file:line"; to be released with free. */
char *toml_place(const struct toml *t, u32 line);
/* Prints "file:line: message" and leaves the program. */
void toml_fail(const struct toml *t, u32 line, const char *format, ...);

/* NULL if the key is missing. A key that nobody asked for is a mistake. */
const struct toml_key *toml_find(struct toml_section *s, const char *name);
void toml_check_used(const struct toml *t);

/* `otherwise` if the key is missing; leave the program if the kind differs. */
u32 toml_integer(const struct toml *t, struct toml_section *s, const char *name,
		 u32 otherwise);
const char *toml_string(const struct toml *t, struct toml_section *s,
			const char *name, const char *otherwise);

#endif
