#include "common.h"
/* mode_is_two_us2, the USA v2.00 copy of level_is_mode_twenty_five: the same C, where rename D_001A79F0_1 becomes g_game_mode_words. */


extern unsigned int g_game_mode_words[] __attribute__((sda));


/* A13-eq-getter-20 freshly exact-verified under family reservation */
unsigned int mode_is_two_us2(void) { return g_game_mode_words[0] == 0x2; }

/* Return one when the resident mode word is25,5,10 or15, otherwise zero */
/* calls the measured integer callee with zero */
/* calls the measured integer callee with three */
