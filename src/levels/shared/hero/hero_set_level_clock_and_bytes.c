#include "common.h"
#include "structs/hero.h"
/* The resident block the level state lives in. */

/* Writes the level state's clock pair and its packed byte pair: the two floats at
 * +0x1430 and +0x1434, the short argument at +0x1438, the byte at +0x143C, and the
 * third and fourth byte arguments spliced into the halfword at +0x143E as
 * (old & ~arg3) | arg2. */
void hero_set_level_clock_and_bytes(short count, unsigned char byteValue, unsigned char setBits, unsigned char clearBits,
                       float clockA, float clockB)
{
    unsigned short old = (unsigned short)g_hero.dust_flags;

    g_hero.dust_size_range = clockB;
    g_hero.dust_frames = count;
    g_hero.dust_count = byteValue;
    g_hero.dust_flags = (short)((old & ~clearBits) | setBits);
    g_hero.dust_size = clockA;
}
