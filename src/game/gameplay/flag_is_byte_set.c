#include "common.h"

extern u8 g_challenge_mode_count[] __attribute__((sda));

/* Returns 1 in the challenge mode (the game was finished and started again). */
int is_challenge_mode(void) { return g_challenge_mode_count[0] != 0; }

extern int g_flag_word __attribute__((sda));

/* Clears a flag word. */
void flag_clear_word(void) {
    g_flag_word = 0;
}
