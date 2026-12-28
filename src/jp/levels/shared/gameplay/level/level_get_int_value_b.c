#include "common.h"

extern int D_JP_L00_001B1CFC __attribute__((sda));

/* Returns the level int value stored in D_JP_L00_001B1CFC. */
int level_get_int_value_b_jp(void) {
    return D_JP_L00_001B1CFC;
}
