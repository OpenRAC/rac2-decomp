#include "common.h"

extern int g_level_init_flag_a_kr __attribute__((sda));

/* Clears the level init flag a. */
void level_clear_init_flag_a_kr(void) {
    g_level_init_flag_a_kr = 0;
}
