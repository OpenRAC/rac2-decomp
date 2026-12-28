#include "common.h"

extern int g_level_int_value_b_kr __attribute__((sda));

/* Returns the level int value stored in g_level_int_value_b_kr. */
int level_get_int_value_b_kr(void) {
    return g_level_int_value_b_kr;
}
