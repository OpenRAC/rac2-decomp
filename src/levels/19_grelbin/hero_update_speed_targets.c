#include "include_asm.h"
#include "common.h"
#include "structs/hero.h"

/* func_L19_002B0148 is defined in L19_002B0148-flags.c. */



extern float vec_distance_xy(void *, void *);
extern float ApproachValue(float *, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);

/* Sets the hero's target speeds for walking and turning each frame and eases the speed values toward them. */
void hero_l19_update_speed_targets(void) {
    int phase;
    int movement;
    float distance;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET || g_hero.vehicle_mode == 4) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    phase = g_hero.state.control_mode;
    if (phase == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        movement = g_hero.state.current;
        if (movement == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (movement == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = 0.35000002384185791f;
        } else if ((u32)(phase - 0x11) < 2) {
            g_hero.capsule_top_target = 0;
            g_hero.capsule_bottom_target = 0;
        } else if (movement == HERO_STATE_FREEZE_IN_WATER) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0)
        goto slow;
    if (g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE)
        goto slow;
    if (g_hero.state.prev2_control_mode == HERO_MODE_WATER_SURFACE)
        goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM)
        goto slow;
    if (g_hero.in_water != 0)
        goto slow;

    distance = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (distance > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *p = &g_hero.capsule_top;
        float step = 0.02f;
        ApproachValue((float *)p, g_hero.capsule_top_target, step);
        ApproachValue((float *)(p + 4), g_hero.capsule_bottom_target, step);
        math_spring_float_to_goal(
            (float *)(p + 0x14),
            (float *)(p + 0x18),
            g_hero.capsule_radius_target,
            step,
            0.3f,
            0.06666667f);
    }
}


/* func_L19_002B7820 is defined in L19_002A88C8-ground-g8.c. */
