#include "common.h"
#include "structs/hero.h"
#include "pal_units.h"

extern s32 SetHeroMoveState_pal(unsigned long, unsigned long);

/* Puts the hero in the idle move state when slow and the run state when fast (PAL). */
void hero_set_move_state_by_speed_pal(void) {
    if (g_hero.motion.full_speed < PAL_SPEED(0.045f))
        SetHeroMoveState_pal(0, 1);
    else
        SetHeroMoveState_pal(3, 1);
}
