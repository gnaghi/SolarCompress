/*
 * toml.c - see toml.h.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "toml.h"

#define DEPTH_MAX 8u /* arrays inside arrays */

struct reader {
	struct toml *t;
	const char *p;
	u32 line;
};

char *toml_place(const struct toml *t, u32 line)
{
	u32 n = t->num_files - 1;

	while (n > 0 && t->files[n].first > line)
		n--;
	return make_text("%s:%u", t->files[n].name,
			 line - t->files[n].first + 1);
}

void toml_fail(const struct toml *t, u32 line, const char *format, ...)
{
	va_list args;

	fflush(stdout);
	fprintf(stderr, "%s: ", toml_place(t, line));
	va_start(args, format);
	vfprintf(stderr, format, args);
	va_end(args);
	fputc('\n', stderr);
	exit(1);
}

/* ------------------------------ characters ---------------------------- */

static int digit(char c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	return 16;
}

static int in_name(char c)
{
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
	       (c >= '0' && c <= '9') || c == '_' || c == '-';
}

static void skip_spaces(struct reader *r)
{
	while (*r->p == ' ' || *r->p == '\t')
		r->p++;
}

static void skip_comment(struct reader *r)
{
	skip_spaces(r);
	if (*r->p == '#')
		while (*r->p != '\n' && *r->p != '\0')
			r->p++;
	if (r->p[0] == '\r' && r->p[1] == '\n')
		r->p++;
}

/* Spaces, comments and ends of lines. */
static void skip_lines(struct reader *r)
{
	for (skip_comment(r); *r->p == '\n'; skip_comment(r)) {
		r->p++;
		r->line++;
	}
}

static void end_line(struct reader *r)
{
	skip_comment(r);
	if (*r->p != '\n' && *r->p != '\0')
		toml_fail(r->t, r->line, "unexpected text after the value");
}

static char *read_name(struct reader *r, int dots)
{
	const char *start = r->p;

	while (in_name(*r->p) || (dots && *r->p == '.' && r->p > start))
		r->p++;
	if (r->p == start)
		toml_fail(r->t, r->line, "a name is expected here");
	return copy_text(start, (size_t)(r->p - start));
}

/* -------------------------------- values ------------------------------ */

static struct toml_value read_integer(struct reader *r)
{
	struct toml_value v = { TOML_INTEGER, 0, NULL, NULL, 0 };
	u32 base = 10, digits = 0;

	if (r->p[0] == '0' && r->p[1] == 'x') {
		base = 16;
		r->p += 2;
	}
	for (;; r->p++) {
		u32 d = (u32)digit(*r->p);

		/* "_" separates digits */
		if (*r->p == '_' && digits && (u32)digit(r->p[1]) < base)
			continue;
		if (d >= base)
			break;
		if (v.number > (0xffffffffu - d) / base)
			toml_fail(r->t, r->line, "number too large");
		v.number = v.number * base + d;
		digits++;
	}
	if (digits == 0 || in_name(*r->p) || *r->p == '.' || *r->p == ':')
		toml_fail(
			r->t, r->line,
			"not a value that game files use: number, 0x number, \"text\", true, false or [array]");
	return v;
}

static struct toml_value read_string(struct reader *r)
{
	struct toml_value v = { TOML_STRING, 0, NULL, NULL, 0 };
	char quote = *r->p++, *out;

	out = v.text = get_memory(strcspn(r->p, "\n") + 1);
	while (*r->p != quote) {
		if ((u8)*r->p < 0x20 && *r->p != '\t')
			toml_fail(r->t, r->line, "text without a closing %c",
				  quote);
		if (quote == '"' && *r->p == '\\') {
			r->p++;
			if (*r->p != '\\' && *r->p != '"')
				toml_fail(
					r->t, r->line,
					"only \\\\ and \\\" can follow a backslash; '...' keeps them as they are");
		}
		*out++ = *r->p++;
	}
	r->p++;
	return v;
}

static struct toml_value read_value(struct reader *r, u32 depth)
{
	struct toml_value v = { TOML_ARRAY, 0, NULL, NULL, 0 };

	if (*r->p == '"' || *r->p == '\'')
		return read_string(r);
	if (strncmp(r->p, "true", 4) == 0 || strncmp(r->p, "false", 5) == 0) {
		v.kind = TOML_BOOLEAN;
		v.number = *r->p == 't';
		r->p += v.number ? 4 : 5;
		return v;
	}
	if (*r->p != '[')
		return read_integer(r);
	if (depth == DEPTH_MAX)
		toml_fail(r->t, r->line, "too many arrays inside each other");
	r->p++;
	for (skip_lines(r); *r->p != ']'; skip_lines(r)) {
		v.items = add_item(v.items, &v.count, sizeof(*v.items));
		v.items[v.count - 1] = read_value(r, depth + 1);
		skip_lines(r);
		if (*r->p == ',')
			r->p++;
		else if (*r->p != ']')
			toml_fail(r->t, r->line, ", or ] is expected here");
	}
	r->p++;
	return v;
}

/* ------------------------------- sections ----------------------------- */

static void read_header(struct reader *r)
{
	struct toml *t = r->t;
	struct toml_section *s;
	int repeated = r->p[1] == '[';

	r->p += 1 + repeated;
	skip_spaces(r);
	t->sections = add_item(t->sections, &t->count, sizeof(*t->sections));
	s = &t->sections[t->count - 1];
	s->line = r->line;
	s->repeated = repeated;
	s->name = read_name(r, 1);
	skip_spaces(r);
	if (r->p[0] != ']' || (repeated && r->p[1] != ']'))
		toml_fail(t, r->line, "] is missing");
	r->p += 1 + repeated;
	for (u32 i = 0; i + 1 < t->count; i++)
		if (strcmp(t->sections[i].name, s->name) == 0 &&
		    !(repeated && t->sections[i].repeated))
			toml_fail(t, r->line, "[%s] was already given at %s",
				  s->name, toml_place(t, t->sections[i].line));
}

static void read_key(struct reader *r)
{
	struct toml *t = r->t;
	struct toml_section *s;
	struct toml_key *k;
	char *name;

	if (t->count == 0)
		toml_fail(t, r->line, "a [section] is expected first");
	s = &t->sections[t->count - 1];
	name = read_name(r, 0);
	for (u32 i = 0; i < s->count; i++)
		if (strcmp(s->keys[i].name, name) == 0)
			toml_fail(t, r->line, "\"%s\" is given twice", name);
	s->keys = add_item(s->keys, &s->count, sizeof(*s->keys));
	k = &s->keys[s->count - 1];
	k->name = name;
	k->line = r->line;
	skip_spaces(r);
	if (*r->p != '=')
		toml_fail(t, r->line, "= is expected after \"%s\"", name);
	r->p++;
	skip_spaces(r);
	k->value = read_value(r, 0);
}

void toml_load(struct toml *t, const char *file)
{
	struct reader r = { t, NULL, t->lines + 1 };
	u32 size = 0;
	char *text = (char *)load_file(file, &size);

	if (!text)
		fail("cannot read %s", file);
	t->files = add_item(t->files, &t->num_files, sizeof(*t->files));
	t->files[t->num_files - 1].name = copy_text(file, strlen(file));
	t->files[t->num_files - 1].first = r.line;
	if (strlen(text) != size)
		toml_fail(t, r.line, "this is not a text file");
	r.p = text;
	if (strncmp(r.p, "\xef\xbb\xbf", 3) == 0)
		r.p += 3; /* mark that some editors add */
	for (skip_lines(&r); *r.p != '\0'; skip_lines(&r)) {
		if (*r.p == '[')
			read_header(&r);
		else
			read_key(&r);
		end_line(&r);
	}
	t->lines = r.line;
	free(text);
}

static void free_value(struct toml_value *v)
{
	for (u32 i = 0; i < v->count; i++)
		free_value(&v->items[i]);
	free(v->items);
	free(v->text);
}

void toml_free(struct toml *t)
{
	for (u32 i = 0; i < t->count; i++) {
		struct toml_section *s = &t->sections[i];

		for (u32 k = 0; k < s->count; k++) {
			free_value(&s->keys[k].value);
			free(s->keys[k].name);
		}
		free(s->keys);
		free(s->name);
	}
	free(t->sections);
	for (u32 i = 0; i < t->num_files; i++)
		free(t->files[i].name);
	free(t->files);
}

/* --------------------------------- keys ------------------------------- */

const struct toml_key *toml_find(struct toml_section *s, const char *name)
{
	for (u32 i = 0; i < s->count; i++) {
		if (strcmp(s->keys[i].name, name) == 0) {
			s->keys[i].used = 1;
			return &s->keys[i];
		}
	}
	return NULL;
}

void toml_check_used(const struct toml *t)
{
	for (u32 i = 0; i < t->count; i++) {
		const struct toml_section *s = &t->sections[i];

		for (u32 k = 0; k < s->count; k++)
			if (!s->keys[k].used)
				toml_fail(t, s->keys[k].line,
					  "\"%s\" has no meaning in [%s] here",
					  s->keys[k].name, s->name);
	}
}

u32 toml_integer(const struct toml *t, struct toml_section *s, const char *name,
		 u32 otherwise)
{
	const struct toml_key *k = toml_find(s, name);

	if (!k)
		return otherwise;
	if (k->value.kind != TOML_INTEGER)
		toml_fail(t, k->line, "\"%s\" must be a number", name);
	return k->value.number;
}

const char *toml_string(const struct toml *t, struct toml_section *s,
			const char *name, const char *otherwise)
{
	const struct toml_key *k = toml_find(s, name);

	if (!k)
		return otherwise;
	if (k->value.kind != TOML_STRING)
		toml_fail(t, k->line, "\"%s\" must be a text", name);
	return k->value.text;
}
