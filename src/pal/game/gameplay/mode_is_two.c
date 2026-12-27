#include "common.h"
/* mode_is_two_pal, the PAL copy of level_is_mode_twenty_five: the same C, where rename g_current_map_index becomes g_pal_mode_state. */


extern unsigned int g_pal_mode_state[] __attribute__((sda));


/* A13-eq-getter-20 freshly exact-verified under family reservation */
unsigned int mode_is_two_pal(void) { return g_pal_mode_state[0] == 0x2; }

/* Return one when the resident mode word is25,5,10 or15, otherwise zero */
/* calls the measured integer callee with zero */
/* calls the measured integer callee with three */
