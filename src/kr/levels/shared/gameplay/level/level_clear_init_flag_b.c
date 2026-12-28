#include "common.h"

extern int g_level_init_flag_b_kr __attribute__((sda));

/* Clears the level init flag b. */
void level_clear_init_flag_b_kr(void) {
    g_level_init_flag_b_kr = 0;
}
