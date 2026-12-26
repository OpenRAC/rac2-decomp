#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
typedef unsigned int TI128 __attribute__((mode(TI)));
extern u32 g_pad_pressed_flags;
extern s32 g_hero_frozen_flag MACRO_ADDR;
extern void set_hero_animation_pal(s32, s32, float);
extern u8 *shooter_fire_shot_pal(u8 *, s32);

/* Handles the player grabbing and letting go of a held object, and triggers its pickup effect (PAL: 50 Hz timings). */
void hero_update_held_grab_pal(void)
{
    u8 *object;
    object = g_hero.moby;
    if (*(s16 *)(object + 0xAA) != 0xEC0) {
        if ((g_pad_pressed_flags & 0x80) && g_hero_frozen_flag == 0 && g_hero.move_lock_timer == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            g_hero.item_anim_active = 1;
            g_hero.item_anim_held = 1;
            if (object[0x43] != 11) {
                set_hero_animation_pal(11, 1, 4.0f);
                g_hero.anim_speed = 3.0f;
            }
        } else if (g_hero.anim_flags & 2) {
            g_hero.item_anim_active = 0;
            g_hero.item_anim_held = 0;
            if (g_hero.state.current == 0x8E) set_hero_animation_pal(14, 0, 7.0f);
            else set_hero_animation_pal(13, 0, 7.0f);
        }
    }
    object = g_hero.moby;
    if (object[0x42] == 11 || (*(u64 *)(object + 0x40) & 0xFFFF0000ULL) == 0x0BFF0000ULL) {
        g_hero.anim_speed = 3.0f;
        if (*(s16 *)(object + 0xAA) == MOBY_CLASS_RECEIVER_BOT) {
            if (g_hero.item_anim_frames > 2) {
                if (g_hero.item_anim_frames % 5 == 0) shooter_fire_shot_pal(object, 0);
                if ((g_hero.item_anim_frames + 2) % 5 == 0) shooter_fire_shot_pal(g_hero.moby, 1);
            }
        } else if (*(s16 *)(object + 0xAA) == 0xED4 && g_hero.item_anim_frames % 5 != 0) {
            shooter_fire_shot_pal(object, 0);
        }
    }
}
