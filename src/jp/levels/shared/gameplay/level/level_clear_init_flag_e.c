#include "common.h"

extern int D_JP_L00_001B0D18 __attribute__((sda));

/* Clears the level init flag e. */
void level_clear_init_flag_e_jp(void) {
    D_JP_L00_001B0D18 = 0;
}
