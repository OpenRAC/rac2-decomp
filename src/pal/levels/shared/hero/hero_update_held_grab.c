#include "common.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "structs/pad.h"
#include "structs/moby.h"

#include "structs/hero.h"
#include "structs/vector.h"
extern s32 g_target_lock_disabled_l18 MACRO_ADDR;
extern void set_hero_animation_pal(s32, s32, float);
extern u8 *shooter_fire_shot_pal(u8 *, s32);

/* Handles the player grabbing and letting go of a held object, and triggers its pickup effect (PAL: 50 Hz timings). */
void hero_update_held_grab_pal(void)
{
    Moby *object;
    object = g_hero.moby;
    if (object->oclass != MOBY_CLASS_RECEIVER_BOT_2) {
        if ((g_pad_state.held & PAD_SQUARE) && g_target_lock_disabled_l18 == 0 && g_hero.move_lock_timer == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            g_hero.item_anim_active = 1;
            g_hero.item_anim_held = 1;
            if (object->next_seq != 11) {
                set_hero_animation_pal(11, 1, 4.0f);
                g_hero.anim_speed = 3.0f;
            }
        } else if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            g_hero.item_anim_active = 0;
            g_hero.item_anim_held = 0;
            if (g_hero.state.current == HERO_STATE_RECEIVER_BOT_RUN) set_hero_animation_pal(14, 0, 7.0f);
            else set_hero_animation_pal(13, 0, 7.0f);
        }
    }
    object = g_hero.moby;
    if (object->seq == 11 || (*(u64 *)&object->frame & 0xFFFF0000ULL) == 0x0BFF0000ULL) {
        g_hero.anim_speed = 3.0f;
        if (object->oclass == MOBY_CLASS_RECEIVER_BOT) {
            if (g_hero.item_anim_frames > 2) {
                if (g_hero.item_anim_frames % 5 == 0) shooter_fire_shot_pal(object, 0);
                if ((g_hero.item_anim_frames + 2) % 5 == 0) shooter_fire_shot_pal(g_hero.moby, 1);
            }
        } else if (object->oclass == MOBY_CLASS_RECEIVER_BOT_3 && g_hero.item_anim_frames % 5 != 0) {
            shooter_fire_shot_pal(object, 0);
        }
    }
}
