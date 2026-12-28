#include "common.h"

extern int D_JP_L00_001AFB30 __attribute__((sda));

/* Clears the level init flag a. */
void level_clear_init_flag_a_jp(void) {
    D_JP_L00_001AFB30 = 0;
}
