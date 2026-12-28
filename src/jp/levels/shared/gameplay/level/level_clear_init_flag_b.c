#include "common.h"

extern int D_JP_L00_001B00AC __attribute__((sda));

/* Clears the level init flag b. */
void level_clear_init_flag_b_jp(void) {
    D_JP_L00_001B00AC = 0;
}
