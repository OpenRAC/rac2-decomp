#include "common.h"
#include "structs/level_memory.h"
#include "units.h"
#include "structs/draw.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "structs/disc_table.h"
#include "globals/fog_color.h"

/* Empty stub that returns zero. */
unsigned int level_hook_hero_button_hold_timers_jp(void)
{
    return 0;
}

#ifndef MACRO_ADDR
#define MACRO_ADDR __attribute__((section(".sdata")))
#endif
