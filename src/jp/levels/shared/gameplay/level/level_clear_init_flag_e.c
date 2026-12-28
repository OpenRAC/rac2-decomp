#include "common.h"

extern int ref_JP_L00_00407888_00 __attribute__((sda));

/* Clears the level init flag e. */
void level_clear_init_flag_e_jp(void) {
    ref_JP_L00_00407888_00 = 0;
}
