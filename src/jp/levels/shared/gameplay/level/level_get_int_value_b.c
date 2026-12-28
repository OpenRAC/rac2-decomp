#include "common.h"

extern int ref_JP_L00_0030E670_00 __attribute__((sda));

/* Returns the level int value stored in ref_JP_L00_0030E670_00. */
int level_get_int_value_b_jp(void) {
    return ref_JP_L00_0030E670_00;
}
