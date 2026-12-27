#include "common.h"

extern int g_level_int_value_a __attribute__((sda));

/* Returns a level-wide integer value. */
int level_get_int_value_a_us2(void) {
    return g_level_int_value_a;
}
