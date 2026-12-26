#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern unsigned int g_pad_pressed_flags[];
extern int ref_L00_002CA898_00(int, int);
extern void hero_resolve_stick_direction(int, float);
extern void set_hero_animation_pal(int, int, float);
extern void hero_select_anim_frame(int, int);
extern int ref_L00_002CA898_01(int);
extern void vec_clamp_length(void *, float);
extern int g_hero_landing_anim_id __attribute__((sda));

/* Picks what the hero does next after a landing or a stop, such as starting to run or idling. */
void hero_l00_choose_next_move_after_landing_pal(void)
{
    g_hero.camera_id = HERO_CAMERA_FOLLOW;
    if (g_hero.on_ice_ground != 0 && 0.010000001f < g_hero.motion.flat_speed) {
        ref_L00_002CA898_00(0x2E, 1);
        return;
    }
    hero_resolve_stick_direction(0, 1.0f);
    if (g_pad_pressed_flags[0] & 8) {
        ref_L00_002CA898_00(4, 0);
        set_hero_animation_pal(0xD, 2, -2.0f);
        hero_select_anim_frame(3, 0x12);
        return;
    }
    if (0.3f < g_hero.stick_magnitude && g_hero.move_lock_timer == 0) {
        if (g_hero.on_ice_ground != 0 || g_hero.wading != 0) {
            ref_L00_002CA898_00(2, 1);
        } else {
            int amount;
            if (!ref_L00_002CA898_00(2, 0)) return;
            amount = 7;
            if (g_hero.frames_since_landing > 4) amount = 12;
            g_hero.state.step = 1;
            set_hero_animation_pal(4, g_hero_landing_anim_id, (float)amount);
            g_hero.run_start_blending = 1;
        }
        return;
    }
    if ((0.060000002f < g_hero.motion.forward_speed && g_hero.frames_since_landing > 2) ||
        g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
        if (ref_L00_002CA898_00(3, 0)) {
            set_hero_animation_pal(5, 0, -1.0f);
            vec_clamp_length((g_hero.motion.momentum), 0.10000001f);
        }
        return;
    }
    if (g_hero.frames_since_landing < 11 && (g_hero.anim_flags & 2) == 0) return;
    if (!ref_L00_002CA898_00(0, 0)) return;
    if (ref_L00_002CA898_01(0) == 0x51) {
        set_hero_animation_pal(ref_L00_002CA898_01(0), 0, 12.0f);
    } else if (g_hero.anim_flags & 2) {
        set_hero_animation_pal(ref_L00_002CA898_01(0), 0, -2.0f);
    }
}
