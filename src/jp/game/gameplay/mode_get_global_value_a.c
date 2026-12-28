#include "common.h"

extern int g_previous_game_mode __attribute__((sda));

/* Returns the global integer value read by the pause menu code. */
int mode_get_global_value_a_jp(void) {
    return g_previous_game_mode;
}
