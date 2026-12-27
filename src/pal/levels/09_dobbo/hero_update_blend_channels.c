#include "common.h"
#include "pal_units.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"



/* hero_update_blend_channels_l09_pal, the PAL copy of hero_update_blend_channels_l09: the same C, where the
   ramp step 0.02f becomes 0.024f and the last call's 0.02f, 0.3f and 0.06666667f become
   0.028800001f, 0.43200004f and 0.080000006f. */

typedef struct {
    /* 0x000 */ u8 pad_000[0x258];
    /* 0x258 */ f32 unk_258;
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ f32 unk_260;
} HeroUpdateBlendChannelsHero;

/* The level's runtime block: the three channel floats are set from the mode
   word, the two state words and the mode byte, then the aim check decides
   whether the channels are ramped towards their targets or the distance to
   the target is measured. */
void hero_update_blend_channels_l09_pal(void) {
    int mode;
    int action;
    float distance;

    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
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
        action = g_hero.state.current;
        if (action == HERO_STATE_FALL) {
            g_hero.capsule_bottom_target = 0.5f;
        } else if (action == HERO_STATE_CROUCH) {
            g_hero.capsule_top_target = PER_SEC(21);
        } else if ((u32)(mode - 0x11) < 2) {
            g_hero.capsule_top_target = 0;
            g_hero.capsule_bottom_target = 0;
        } else if (action == HERO_STATE_FREEZE_IN_WATER) {
            g_hero.capsule_radius_target = 0.8f;
        }
    }

    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE || g_hero.state.prev2_control_mode == 0x12) goto slow;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        if (g_hero.capsule_bottom < 0.53f)
            goto slow;
    }
    if (g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water != 0) goto slow;

    distance = vec_distance_xy(g_hero.wall_contact_point, g_hero.motion.pos);
    if (distance > g_hero.capsule_radius * 0.5f)
        goto slow;
    return;

slow:
    {
        /* The channel block sits 0x250 into the runtime block; the block pointer
           is taken first and the runtime block is reached back from it. */
        u8 *channels = &g_hero.capsule_top;
        HeroUpdateBlendChannelsHero *hero = channels - 0x250;
        float step = PAL_SPEED(0.02f);
        ApproachValue((float *)channels, hero->unk_258, step);
        ApproachValue((float *)(channels + 4), hero->unk_25C, step);
        math_spring_float_to_goal(
            (float *)(channels + 0x14),
            (float *)(channels + 0x18),
            hero->unk_260,
            PAL_ACCEL(0.02f),
            PAL_ACCEL(0.3f),
            PAL_SPEED(PER_SEC(4)));
    }
}
