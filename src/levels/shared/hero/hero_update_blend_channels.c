#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "enums/hero_state.h"
#include "structs/hero.h"


/* Sets the target values for the hero's three blend channels from what the hero is doing, then eases the channels toward those targets. */
void hero_l01_update_blend_channels(void) {
    int previous_state;
    int hero_state;
    float dist;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    previous_state = g_hero.state.control_mode;
    if (previous_state == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        hero_state = g_hero.state.current;
        if (hero_state == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (hero_state == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = PER_SEC(21);
        } else if (hero_state == HERO_STATE_FREEZE_IN_WATER) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE || g_hero.state.prev2_control_mode == 0x12) goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water != 0) goto slow;

    dist = vec_distance_xy((u8 *)&g_hero + 0x240, (u8 *)&g_hero + 0x80);
    if (dist > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = (u8 *)&g_hero + 0x250;
        u8 *hero_base = channels - 0x250;
        float step = 0.02f;
        ApproachValue((float *)channels, *(float *)(hero_base + 0x258), step);
        ApproachValue((float *)(channels + 4), *(float *)(hero_base + 0x25C), step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            *(float *)(hero_base + 0x260),
            step,
            0.3f,
            PER_SEC(4));
    }
}
