#include "common.h"
#include "pal_units.h"

#include "pvars/flying_creature.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

extern s8 g_impact_effect_data[];
extern void enemy_attach_turn_child_parts_pal(s8 *, s8 *, s32, s8 *, f32);

/* Ticks the creature's part timers and turn angle (PAL), and counts up the 16-bit frame counter at +0x96 until it saturates. */
void creature_tick_timers_pal(Moby *moby) {
    FlyingCreatureVars *vars;
    f32 angle;
    u16 age;

    vars = moby->pvars;
    FastDecTimer(&vars->idle_delay);
    FastDecTimer(&vars->timer_222);
    group_sync_counter(moby, &vars->timer_278);
    if (moby->behavior == FLYING_CREATURE_FIGHTS) {
        angle = FastAddRotations(vars->angle, PAL_SPEED(PER_SEC(DEG(720))));
        vars->angle = angle;
        enemy_attach_turn_child_parts_pal(moby, vars->wobble_270, 1, g_impact_effect_data, angle);
    } else {
        angle = FastAddRotations(vars->angle, 0.013962637f);
        vars->angle = angle;
        enemy_attach_turn_child_parts_pal(moby, vars->wobble_270, 0, g_impact_effect_data, angle);
    }
    age = moby->state_time;
    if (age <= 0xFFFE) {
        moby->state_time = age + 1;
    }
}
