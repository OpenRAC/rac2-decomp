#include "common.h"

extern int g_global_int_value_a_kr __attribute__((sda));

/* Returns the global integer value read by the pause menu code. */
int mode_get_global_value_a_kr(void) {
    return g_global_int_value_a_kr;
}
