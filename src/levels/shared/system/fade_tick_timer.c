#include "include_asm.h"
#include "names.h"

extern unsigned char g_fade_timer[];
extern int fast_dec_word_timer(void *p);

/* Advances the resident fade timer by one step. */
void fade_tick_timer(void)
{
    fast_dec_word_timer(g_fade_timer);
}
