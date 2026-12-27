#include "common.h"

extern u8 g_challenge_mode_count[] __attribute__((sda));

/* Returns 1 in the challenge mode (the game was finished and started again). */
int is_challenge_mode(void) { return g_challenge_mode_count[0] != 0; }

extern int g_autosave_failed __attribute__((sda));

/* Forgets the failed autosave once its message is closed. */
void autosave_failed_clear(void) {
    g_autosave_failed = 0;
}
