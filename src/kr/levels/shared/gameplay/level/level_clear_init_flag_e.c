#include "common.h"

extern int g_level_init_flag_e_kr __attribute__((sda));

/* Clears the level init flag e. */
void level_clear_init_flag_e_kr(void) {
    g_level_init_flag_e_kr = 0;
}
