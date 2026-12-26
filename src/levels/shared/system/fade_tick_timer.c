#include "common.h"
#include "game/math.h"

extern unsigned char g_fade_timer[];

/* Advances the resident fade timer by one step. */
void fade_tick_timer(void)
{
    fast_dec_word_timer(g_fade_timer);
}
