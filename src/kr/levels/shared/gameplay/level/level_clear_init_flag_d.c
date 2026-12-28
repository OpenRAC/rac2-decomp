#include "common.h"

extern int g_level_init_flag_d_kr __attribute__((sda));

/* Clears the level init flag d. */
void level_clear_init_flag_d_kr(void) {
    g_level_init_flag_d_kr = 0;
}
