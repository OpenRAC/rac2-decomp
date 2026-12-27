#include "common.h"
#include "enums/hero_state.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "enums/hero_anim.h"
#include "game/hero.h"
/* hero_update_held_grab (496 bytes, 3 places: levels 18, 19 and 20), in its own unit for the hero
 * union view: the hero's fixed-address fields are read through one based register. The last
 * beqz (the % 6 test) reaches the epilogue's ld $s0 through the division-guard barrier on
 * reorg's redundant-insn search (docs/build/compiler-notes.md, "a division guard ends the
 * redundant-insn search"). */
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/particles.h"
extern s32 g_target_lock_disabled_l18 MACRO_ADDR;
/* Handles the player grabbing and letting go of a held object, and triggers its pickup effect. */
void hero_update_held_grab(void)
{
    Moby *object;
    object = g_hero.moby;
    if (object->oclass != MOBY_CLASS_RECEIVER_BOT_2) {
        if ((g_pad_state.held & PAD_SQUARE) && g_target_lock_disabled_l18 == 0 && g_hero.move_lock_timer == 0 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            g_hero.item_anim_active = 1;
            g_hero.item_anim_held = 1;
            if (object->next_seq != 11) {
                set_hero_animation(11, 1, 5.0f);
                g_hero.anim_speed = 3.0f;
            }
        } else if (g_hero.anim_flags & MOBY_ANIM_ENDED) {
            g_hero.item_anim_active = 0;
            g_hero.item_anim_held = 0;
            if (g_hero.state.current == HERO_STATE_RECEIVER_BOT_RUN) set_hero_animation(14, 0, 8.0f);
            else set_hero_animation(13, 0, 9.0f);
        }
    }
    object = g_hero.moby;
    if (object->seq == 11 || (*(u64 *)&object->frame & 0xFFFF0000ULL) == 0x0BFF0000ULL) {
        g_hero.anim_speed = 3.0f;
        if (object->oclass == MOBY_CLASS_RECEIVER_BOT) {
            if (g_hero.item_anim_frames > 3) {
                if (g_hero.item_anim_frames % 6 == 0) shooter_fire_shot(object, 0);
                if ((g_hero.item_anim_frames + 3) % 6 == 0) shooter_fire_shot(g_hero.moby, 1);
            }
        } else if (object->oclass == MOBY_CLASS_RECEIVER_BOT_3 && g_hero.item_anim_frames % 6 != 0) {
            shooter_fire_shot(object, 0);
        }
    }
}
