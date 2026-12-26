#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "enums/hero_anim.h"
#include "game/hero.h"
#include "game/math.h"

extern int ref_L00_002CA898_00(int, int);

extern int ref_L00_002CA898_01(int);
extern int g_hero_landing_anim_id __attribute__((sda));

/* Picks what the hero does next after a landing or a stop, such as starting to run or idling. */
void hero_choose_next_move_after_landing(void)
{
    g_hero.camera_id = HERO_CAMERA_FOLLOW;
    if (g_hero.on_ice_ground != 0 && PER_SEC_SQ(30) < g_hero.motion.flat_speed) {
        ref_L00_002CA898_00(0x2E, 1);
        return;
    }
    hero_resolve_stick_direction(0, 1.0f);
    if (g_pad_state.held & PAD_R1) {
        ref_L00_002CA898_00(4, 0);
        set_hero_animation(HERO_ANIM_CROUCH, 2, -2.0f);
        hero_select_anim_frame(3, 0x12);
        return;
    }
    if (0.3f < g_hero.stick_magnitude && g_hero.move_lock_timer == 0) {
        if (g_hero.on_ice_ground != 0 || g_hero.wading != 0) {
            ref_L00_002CA898_00(2, 1);
        } else {
            int amount;
            if (!ref_L00_002CA898_00(2, 0)) return;
            amount = 8;
            if (g_hero.frames_since_landing > 5) amount = 14;
            g_hero.state.step = 1;
            set_hero_animation(HERO_ANIM_RUN, g_hero_landing_anim_id, (float)amount);
            g_hero.run_start_blending = 1;
        }
        return;
    }
    if ((PER_SEC(3) < g_hero.motion.forward_speed && g_hero.frames_since_landing > 3) ||
        g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
        if (ref_L00_002CA898_00(3, 0)) {
            set_hero_animation(HERO_ANIM_STOP_FROM_STEP, 0, -1.0f);
            vec_clamp_length(g_hero.motion.momentum, PER_SEC(5));
        }
        return;
    }
    if (g_hero.frames_since_landing < 13 && (g_hero.anim_flags & 2) == 0) return;
    if (!ref_L00_002CA898_00(0, 0)) return;
    if (ref_L00_002CA898_01(0) == HERO_ANIM_IDLE_HURT) {
        set_hero_animation(ref_L00_002CA898_01(0), 0, 15.0f);
    } else if (g_hero.anim_flags & 2) {
        set_hero_animation(ref_L00_002CA898_01(0), 0, -2.0f);
    }
}
