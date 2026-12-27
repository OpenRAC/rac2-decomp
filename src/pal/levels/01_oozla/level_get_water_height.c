#include "common.h"
/* level_get_water_height_pal, the PAL copy of level_get_water_height: the same C. */
#include "structs/hero.h"

extern float g_water_height_l01 __attribute__((sda));

/* Returns the height of the water surface in this level (PAL version). */
float level_get_water_height_pal(void) {
    return g_water_height_l01;
}

