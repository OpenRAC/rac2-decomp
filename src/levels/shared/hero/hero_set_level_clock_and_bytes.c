#include "common.h"
#include "structs/hero.h"
/* Sets the dust under the hero's feet: how long, how much, how big, and which of its flags. */
void hero_set_dust(short count, unsigned char byteValue, unsigned char setBits, unsigned char clearBits,
                       float clockA, float clockB)
{
    unsigned short old = (unsigned short)g_hero.dust_flags;

    g_hero.dust_size_range = clockB;
    g_hero.dust_frames = count;
    g_hero.dust_count = byteValue;
    g_hero.dust_flags = (short)((old & ~clearBits) | setBits);
    g_hero.dust_size = clockA;
}
