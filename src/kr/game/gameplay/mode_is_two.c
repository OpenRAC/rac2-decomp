#include "common.h"

extern unsigned int g_game_mode_words_kr[] __attribute__((sda));

/* A13-eq-getter-20 freshly exact-verified under family reservation */
unsigned int mode_is_two_kr(void) { return g_game_mode_words_kr[0] == 0x2; }
