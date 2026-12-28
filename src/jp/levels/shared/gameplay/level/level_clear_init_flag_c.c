#include "common.h"

extern int D_JP_L00_001B03AC __attribute__((sda));

/* Clears the level init flag c. */
void level_clear_init_flag_c_jp(void) {
    D_JP_L00_001B03AC = 0;
}
