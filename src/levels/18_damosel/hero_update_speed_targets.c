#include "common.h"
#include "structs/hero.h"

extern float vec_distance_xy(void *, void *);
extern float ApproachValue(float *, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);

/* Sets the hero's movement speed targets for the current state and eases the current speeds toward them. */
void hero_l18_update_speed_targets(void) {
    int mode;
    int anim_state;
    float dist;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET || g_hero.vehicle_mode == 4) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    mode = g_hero.state.control_mode;
    if (mode == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        anim_state = g_hero.state.current;
        if (anim_state == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (anim_state == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = 0.35000002384185791f;
        } else if ((u32)(mode - 0x11) < 2) {
            g_hero.capsule_top_target = 0;
            g_hero.capsule_bottom_target = 0;
        } else if (g_hero.on_ice_ground != 0 && g_hero.grounded_frames != 0) {
            g_hero.capsule_top_target = 0.8f;
            g_hero.capsule_bottom_target = 0.9f;
        } else if (g_hero.state.current == HERO_STATE_FREEZE_IN_WATER) {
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

    dist = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (dist > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = &g_hero.capsule_top;
        float step = 0.02f;
        ApproachValue((float *)channels, g_hero.capsule_top_target, step);
        ApproachValue((float *)(channels + 4), g_hero.capsule_bottom_target, step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            g_hero.capsule_radius_target,
            step,
            0.3f,
            0.06666667f);
    }
}
