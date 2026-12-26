/*
 * pointer.c - the pointers of a game file: SNES addresses, or distances from a
 * base, in consecutive bytes or in separate tables.
 */
#include "game.h"

static u32 pointer_bytes(const struct pointer *p, u32 at[3])
{
	at[0] = p->at.Low;
	at[1] = p->at.High;
	at[2] = p->at.Bank;
	return p->at.Bank == SC_NO_BANK_BYTE ? 2 : 3;
}

static u32 get_value(const struct game *g, const struct pointer *p)
{
	u32 at[3], n = pointer_bytes(p, at), value = 0;

	for (u32 i = 0; i < n; i++)
		value |= (u32)g->rom.data[at[i]] << 8 * i;
	return value;
}

/* Address that this value would give. */
static u32 resolve(const struct game *g, const struct pointer *p, u32 value)
{
	u32 address;

	if (p->base != NONE)
		address = p->base + value;
	else if (p->at.Bank == SC_NO_BANK_BYTE)
		address = SolarSNEStoPC(p->bank << 16 | value, g->rom.type,
					SC_NOHEADER);
	else
		address = SolarSNEStoPC(value, g->rom.type, SC_NOHEADER);
	return address < g->rom.size ? address : NONE;
}

u32 pointer_read(const struct game *g, const struct pointer *p)
{
	return resolve(g, p, get_value(g, p));
}

/* Value that leads to `address`, or NONE. */
static u32 find_value(const struct game *g, const struct pointer *p,
		      u32 address)
{
	u32 old = get_value(g, p), from = resolve(g, p, old), value, mirror;
	u32 limit = p->at.Bank == SC_NO_BANK_BYTE ? 0xffffu : 0xffffffu;

	if (p->base != NONE) {
		value = address - p->base;
		return address >= p->base && value <= limit ? value : NONE;
	}
	value = SolarPCtoSNES(address, g->rom.type, SC_NOHEADER);
	if (from != NONE) {
		/* the same mirror of the ROM as before, when it exists */
		mirror = value ^ old ^
			 SolarPCtoSNES(from, g->rom.type, SC_NOHEADER);
		if (mirror <= limit && resolve(g, p, mirror) == address)
			return mirror;
	}
	value &= limit;
	return resolve(g, p, value) == address ? value : NONE;
}

int pointer_reaches(const struct game *g, const struct pointer *p, u32 address)
{
	return find_value(g, p, address) != NONE;
}

int pointer_write(const struct game *g, const struct pointer *p, u32 address)
{
	u32 at[3], n = pointer_bytes(p, at), value = find_value(g, p, address);

	if (value == NONE)
		return 0;
	for (u32 i = 0; i < n; i++)
		g->rom.data[at[i]] = (u8)(value >> 8 * i);
	return 1;
}
