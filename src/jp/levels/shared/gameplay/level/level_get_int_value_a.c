#include "common.h"

extern int g_previous_game_mode_l00 __attribute__((sda));

/* Returns a level-wide integer value. */
int level_get_int_value_a_jp(void) {
    return g_previous_game_mode_l00;
}
