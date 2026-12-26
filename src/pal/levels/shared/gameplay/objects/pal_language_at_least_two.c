#include "common.h"

extern unsigned char g_pal_region_mode MACRO_ADDR;

/* pal_language_at_least_two, PAL's own: is the language index (the byte g_pal_region_mode) 2 or above? */
int pal_language_at_least_two(void) {
    return g_pal_region_mode >= 2;
}
