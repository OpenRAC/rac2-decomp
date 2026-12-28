#include "common.h"

extern int ref_JP_L00_00407418_00 __attribute__((sda));

/* Clears the level init flag d. */
void level_clear_init_flag_d_jp(void) {
    ref_JP_L00_00407418_00 = 0;
}
