#include "common.h"

extern int g_level_init_flag_c_kr __attribute__((sda));

/* Clears the level init flag c. */
void level_clear_init_flag_c_kr(void) {
    g_level_init_flag_c_kr = 0;
}
