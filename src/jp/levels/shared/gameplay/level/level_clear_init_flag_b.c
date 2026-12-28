#include "common.h"

extern int ref_JP_L00_003D1B18_00 __attribute__((sda));

/* Clears the level init flag b. */
void level_clear_init_flag_b_jp(void) {
    ref_JP_L00_003D1B18_00 = 0;
}
