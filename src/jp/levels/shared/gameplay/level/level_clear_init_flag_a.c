#include "common.h"

extern int ref_JP_L00_003BCB88_00 __attribute__((sda));

/* Clears the level init flag a. */
void level_clear_init_flag_a_jp(void) {
    ref_JP_L00_003BCB88_00 = 0;
}
