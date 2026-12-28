#include "common.h"

extern int D_JP_L00_001B0C20 __attribute__((sda));

/* Clears the level init flag d. */
void level_clear_init_flag_d_jp(void) {
    D_JP_L00_001B0C20 = 0;
}
