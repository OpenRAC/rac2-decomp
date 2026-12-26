#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern unsigned int g_pad_pressed_flags[];
extern void hero_resolve_stick_direction(int, float);
extern void set_hero_animation_pal(int, int, float);
extern void hero_select_anim_frame(int, int);
extern void vec_clamp_length(void *, float);
extern int g_hero_landing_anim_id __attribute__((sda));

/* Picks the hero's next move after landing: roll, hard landing, run or idle, depending on input, fall timer and speed (PAL). Hand-adapted from func_L00_002CA898. */
void hero_l01_choose_next_move_after_landing_pal(void)
{
    g_hero.camera_id = HERO_CAMERA_FOLLOW;
    hero_resolve_stick_direction(0, 1.0f);
    if (g_pad_pressed_flags[0] & 8) {
        ref_L01_002C2CF0_00(4, 0);
        set_hero_animation_pal(0xD, 2, -2.0f);
        hero_select_anim_frame(3, 0x12);
        return;
    }
    if (0.3f < g_hero.stick_magnitude && g_hero.move_lock_timer == 0) {
        if (g_hero.on_ice_ground != 0 || g_hero.wading != 0) {
            ref_L01_002C2CF0_00(2, 1);
        } else {
            int amount;
            if (!ref_L01_002C2CF0_00(2, 0)) return;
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
        if (ref_L01_002C2CF0_00(3, 0)) {
            set_hero_animation_pal(5, 0, -1.0f);
            vec_clamp_length((g_hero.motion.momentum), 0.10000001f);
        }
        return;
    }
    if (g_hero.frames_since_landing < 11 && (g_hero.anim_flags & 2) == 0) return;
    if (!ref_L01_002C2CF0_00(0, 0)) return;
    if (ref_L01_002C2CF0_01(0) == 0x51) {
        set_hero_animation_pal(ref_L01_002C2CF0_01(0), 0, 12.0f);
    } else if (g_hero.anim_flags & 2) {
        set_hero_animation_pal(ref_L01_002C2CF0_01(0), 0, -2.0f);
    }
}
