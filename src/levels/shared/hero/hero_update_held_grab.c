#include "names.h"
/* func_L18_002C4000 (496 bytes, 3 places: levels 18, 19 and 20), in its own unit for the hero
 * union view: the hero's fixed-address fields are read through one based register. The last
 * beqz (the % 6 test) reaches the epilogue's ld $s0 through the division-guard barrier on
 * reorg's redundant-insn search (docs/build/compiler-notes.md, "a division guard ends the
 * redundant-insn search"). */
#include "common.h"
#include "structs/hero.h"
typedef unsigned int TI128 __attribute__((mode(TI)));
extern u32 g_pad_pressed_flags;
extern s32 g_hero_frozen_flag MACRO_ADDR;
extern void set_hero_animation(s32, s32, float);
extern u8 *shooter_fire_shot(u8 *, s32);
/* Handles the player grabbing and letting go of a held object, and triggers its pickup effect. */
void hero_update_held_grab(void)
{
    u8 *object;
    object = g_hero.moby;
    if (*(s16 *)(object + 0xAA) != 0xEC0) {
        if ((g_pad_pressed_flags & 0x80) && g_hero_frozen_flag == 0 && g_hero.move_lock_timer == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            g_hero.item_anim_active = 1;
            g_hero.item_anim_held = 1;
            if (object[0x43] != 11) {
                set_hero_animation(11, 1, 5.0f);
                g_hero.anim_speed = 3.0f;
            }
        } else if (g_hero.anim_flags & 2) {
            g_hero.item_anim_active = 0;
            g_hero.item_anim_held = 0;
            if (g_hero.state.current == 0x8E) set_hero_animation(14, 0, 8.0f);
            else set_hero_animation(13, 0, 9.0f);
        }
    }
    object = g_hero.moby;
    if (object[0x42] == 11 || (*(u64 *)(object + 0x40) & 0xFFFF0000ULL) == 0x0BFF0000ULL) {
        g_hero.anim_speed = 3.0f;
        if (*(s16 *)(object + 0xAA) == 0xEE1) {
            if (g_hero.item_anim_frames > 3) {
                if (g_hero.item_anim_frames % 6 == 0) shooter_fire_shot(object, 0);
                if ((g_hero.item_anim_frames + 3) % 6 == 0) shooter_fire_shot(g_hero.moby, 1);
            }
        } else if (*(s16 *)(object + 0xAA) == 0xED4 && g_hero.item_anim_frames % 6 != 0) {
            shooter_fire_shot(object, 0);
        }
    }
}
