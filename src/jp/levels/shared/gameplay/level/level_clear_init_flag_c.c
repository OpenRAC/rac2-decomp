#include "common.h"

extern int ref_JP_L00_003E4100_00 __attribute__((sda));

/* Clears the level init flag c. */
void level_clear_init_flag_c_jp(void) {
    ref_JP_L00_003E4100_00 = 0;
}
