/*
 * sc_report.c - SolarSaveBlocks: the list of blocks as text, JSON, C or CSV.
 */
#include <stdio.h>

#include "sc_internal.h"

struct report {
	FILE *f;
	u32 count;
	u32 rom_type; /* SC_NOBANK: unknown SNES addresses */
	u32 header;
};

/* Write a block; `snes` is "" if the address is unknown. */
typedef void put_block(const struct report *r, const SolarBlock *b,
		       const char *name, const char *snes, int last);

struct style {
	void (*begin)(const struct report *r);
	put_block *put;
	void (*end)(const struct report *r);
};

static const char *rom_type_name(u32 type)
{
	switch (type) {
	case SC_LOROM:
		return "LoROM";
	case SC_HIROM:
		return "HiROM";
	case SC_EXHIROM:
		return "ExHiROM";
	case SC_EXLOROM:
		return "ExLoROM";
	case SC_SUPERFXROM:
		return "SuperFX";
	default:
		return NULL;
	}
}

static void nothing(const struct report *r)
{
	(void)r;
}

/* -------------------------------- text -------------------------------- */

static void text_begin(const struct report *r)
{
	fputs("address   end       snes     packed  size   chance  format\n",
	      r->f);
}

static void text_put(const struct report *r, const SolarBlock *b,
		     const char *name, const char *snes, int last)
{
	(void)last;
	fprintf(r->f, "0x%06X  0x%06X  %-7s  %6u  %5u  %5u%%  %3u %s\n",
		b->Address, b->End, *snes ? snes : "-", b->End - b->Address,
		b->Size, b->Score, b->Format, name);
}

/* --------------------------------- JSON ------------------------------- */

static void json_begin(const struct report *r)
{
	const char *type = rom_type_name(r->rom_type);

	fprintf(r->f, "{\n  \"count\": %u,\n", (unsigned int)r->count);
	if (type)
		fprintf(r->f, "  \"rom_type\": \"%s\",\n", type);
	else
		fputs("  \"rom_type\": null,\n", r->f);
	fputs("  \"blocks\": [\n", r->f);
}

static void json_put(const struct report *r, const SolarBlock *b,
		     const char *name, const char *snes, int last)
{
	const char *quote = *snes ? "\"" : "", *mark = *name ? "\"" : "";

	fprintf(r->f,
		"    {\"address\": %u, \"end\": %u, \"hex\": \"0x%06X\", \"snes\": %s%s%s, \"packed\": %u, \"size\": %u, \"score\": %u, \"format\": %u, \"name\": %s%s%s}%s\n",
		b->Address, b->End, b->Address, quote, *snes ? snes : "null",
		quote, b->End - b->Address, b->Size, b->Score, b->Format, mark,
		*name ? name : "null", mark, last ? "" : ",");
}

static void json_end(const struct report *r)
{
	fputs("  ]\n}\n", r->f);
}

/* ---------------------------------- C --------------------------------- */

static void c_begin(const struct report *r)
{
	fprintf(r->f,
		"#ifndef SOLAR_BLOCKS_H\n"
		"#define SOLAR_BLOCKS_H\n\n"
		"#include <solar_compress.h>\n\n"
		"#define SOLAR_BLOCKS_COUNT %u\n\n"
		"/* Address, End, Format, Size, Score */\n"
		"static const SolarBlock solar_blocks[] = {\n",
		(unsigned int)r->count);
	if (r->count == 0) /* an empty array is not allowed in C */
		fputs("\t{ 0, 0, 0, 0, 0 },\n", r->f);
}

static void c_put(const struct report *r, const SolarBlock *b, const char *name,
		  const char *snes, int last)
{
	(void)last;
	fprintf(r->f, "\t{ 0x%06X, 0x%06X, ", b->Address, b->End);
	if (*name)
		fputs(name, r->f);
	else
		fprintf(r->f, "%u", b->Format);
	fprintf(r->f, ", %u, %u },", b->Size, b->Score);
	if (*snes)
		fprintf(r->f, " /* $%s */", snes);
	fputc('\n', r->f);
}

static void c_end(const struct report *r)
{
	fputs("};\n\n#endif\n", r->f);
}

/* --------------------------------- CSV -------------------------------- */

static void csv_begin(const struct report *r)
{
	fputs("address,end,snes,packed,size,score,format,name\n", r->f);
}

static void csv_put(const struct report *r, const SolarBlock *b,
		    const char *name, const char *snes, int last)
{
	(void)last;
	fprintf(r->f, "0x%06X,0x%06X,%s,%u,%u,%u,%u,%s\n", b->Address, b->End,
		snes, b->End - b->Address, b->Size, b->Score, b->Format, name);
}

/* ---------------------------------------------------------------------- */

static const struct style styles[] = {
	[SC_BLOCKS_TEXT] = { text_begin, text_put, nothing },
	[SC_BLOCKS_JSON] = { json_begin, json_put, json_end },
	[SC_BLOCKS_C] = { c_begin, c_put, c_end },
	[SC_BLOCKS_CSV] = { csv_begin, csv_put, nothing },
};

/* Bank and address, like "C0:1234", or "". */
static void snes_address(const struct report *r, u32 address, char out[16])
{
	u32 snes;

	out[0] = 0;
	if (!rom_type_name(r->rom_type) || address < r->header)
		return;
	snes = SolarPCtoSNES(address, r->rom_type, r->header);
	snprintf(out, 16, "%02X:%04X", (unsigned int)(snes >> 16 & 0xff),
		 (unsigned int)(snes & 0xffff));
}

int SolarSaveBlocks(const SolarBlock *Blocks, unsigned int NumBlocks,
		    const char *FileName, unsigned int Type)
{
	struct report r = { stdout, NumBlocks, SC_NOBANK, 0 };
	const struct style *s;
	int ok;

	if ((!Blocks && NumBlocks) || Type >= SC_COUNT(styles))
		return 0;
	if (FileName)
		r.f = fopen(FileName, "w");
	if (!r.f)
		return 0;
	if (sc_is_open()) {
		r.rom_type = SolarGetROMType();
		r.header = sc_header_size(sc_file_size());
	}
	s = &styles[Type];
	s->begin(&r);
	for (u32 i = 0; i < NumBlocks; i++) {
		const char *name = SolarGetFormatName(Blocks[i].Format);
		char snes[16];

		snes_address(&r, Blocks[i].Address, snes);
		s->put(&r, &Blocks[i], name ? name : "", snes,
		       i + 1 == NumBlocks);
	}
	s->end(&r);
	ok = !ferror(r.f);
	return (FileName ? fclose(r.f) : fflush(r.f)) == 0 && ok;
}
