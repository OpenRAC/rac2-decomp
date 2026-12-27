#include "common.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "enums/hero_anim.h"
#include "game/hero.h"
#include "game/math.h"

extern int hero_set_move_state_l00_pal(int, int);
extern void set_hero_animation_pal(int, int, float);
extern int g_hero_landing_anim_id __attribute__((sda));

/* Picks what the hero does next after a landing or a stop, such as starting to run or idling. */
void hero_choose_next_move_after_landing_l00_pal(void)
{
    g_hero.camera_id = HERO_CAMERA_FOLLOW;
    if (g_hero.on_ice_ground != 0 && 0.010000001f < g_hero.motion.flat_speed) {
        hero_set_move_state_l00_pal(0x2E, 1);
        return;
    }
    hero_resolve_stick_direction(0, 1.0f);
    if (g_pad_state.held & PAD_R1) {
        hero_set_move_state_l00_pal(4, 0);
        set_hero_animation_pal(HERO_ANIM_CROUCH, 2, -2.0f);
        hero_select_anim_frame(3, 0x12);
        return;
    }
    if (0.3f < g_hero.stick_magnitude && g_hero.move_lock_timer == 0) {
        if (g_hero.on_ice_ground != 0 || g_hero.wading != 0) {
            hero_set_move_state_l00_pal(2, 1);
        } else {
            int amount;
            if (!hero_set_move_state_l00_pal(2, 0)) return;
            amount = 7;
            if (g_hero.frames_since_landing > 4) amount = 12;
            g_hero.state.step = 1;
            set_hero_animation_pal(HERO_ANIM_RUN, g_hero_landing_anim_id, (float)amount);
            g_hero.run_start_blending = 1;
        }
        return;
    }
    if ((0.060000002f < g_hero.motion.forward_speed && g_hero.frames_since_landing > 2) ||
        g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
        if (hero_set_move_state_l00_pal(3, 0)) {
            set_hero_animation_pal(HERO_ANIM_STOP_FROM_STEP, 0, -1.0f);
            vec_clamp_length(g_hero.motion.momentum, 0.10000001f);
        }
        return;
    }
    if (g_hero.frames_since_landing < 11 && (g_hero.anim_flags & MOBY_ANIM_ENDED) == 0) return;
    if (!hero_set_move_state_l00_pal(0, 0)) return;
    if (hero_get_idle_anim(0) == HERO_ANIM_IDLE_HURT) {
        set_hero_animation_pal(hero_get_idle_anim(0), 0, 12.0f);
    } else if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
        set_hero_animation_pal(hero_get_idle_anim(0), 0, -2.0f);
    }
}
