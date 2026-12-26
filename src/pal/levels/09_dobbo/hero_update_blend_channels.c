#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"



/* hero_l09_update_blend_channels_pal, the PAL copy of hero_l09_update_blend_channels: the same C, where the
   ramp step 0.02f becomes 0.024f and the last call's 0.02f, 0.3f and 0.06666667f become
   0.028800001f, 0.43200004f and 0.080000006f. */

/* The level's runtime block: the three channel floats are set from the mode
   word, the two state words and the mode byte, then the aim check decides
   whether the channels are ramped towards their targets or the distance to
   the target is measured. */
void hero_l09_update_blend_channels_pal(void) {
    int mode;
    int hero_state_id;
    float distance;

    if (g_hero.vehicle_mode == 0) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.7f;
        g_hero.capsule_radius_target = 0.45f;
    }

    mode = g_hero.state.control_mode;
    if (mode == 4) {
        if (g_hero.takeoff_frame < g_hero.state_timer) {
            if (g_hero.past_jump_apex == 0) {
                g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
            }
        }
    } else {
        hero_state_id = g_hero.state.current;
        if (hero_state_id == 6) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (hero_state_id == 4) {
            g_hero.capsule_top_target = 0.35000002384185791f;
        } else if ((u32)(mode - 0x11) < 2) {
            *(int *)&g_hero.capsule_top_target = 0;
            *(int *)&g_hero.capsule_bottom_target = 0;
        } else if (hero_state_id == 0x7C) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == 0x12 || g_hero.state.prev2_control_mode == 0x12) goto slow;
    if (g_hero.vehicle_mode == 0) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == 0x11 || g_hero.in_water != 0) goto slow;

    distance = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (distance > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = &g_hero.capsule_top;
        u8 *runtime = channels - 0x250;
        float step = 0.024f;
        ApproachValue((float *)channels, *(float *)(runtime + 0x258), step);
        ApproachValue((float *)(channels + 4), *(float *)(runtime + 0x25C), step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            *(float *)(runtime + 0x260),
            0.028800001f,
            0.43200004f,
            0.080000006f);
    }
}
