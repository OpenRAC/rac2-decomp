#include "names.h"
/* hero_set_objects_flag_bit in its own unit: the mode word is read through $gp, so the unit needs -G8
   (given by its name). */
#include "common.h"
#include "globals/scene_playback_state.h"
#include "globals/hero_moby_default.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/hero.h"
#include "globals/tutorial_probe_context.h"

/* Word, byte and pointer views of the resident hero state at the offsets read here. */

extern HeroMobyDefault g_hero_moby_default;
extern ScenePlaybackState g_scene_playback_state_l00;
extern s32 g_current_game_mode_l00;

/* Sets bit 0 of the halfword flags at +0x34 of the hero's main object, of the three objects of
   each of the seven hero slots (slot 0 is skipped when hero_is_action_allowed says so; in mode 2 a
   slot is skipped while a listed object has a zero +0xAA, in mode 6 slots 1 and 2 while the
   guard state is 0 or 3) and of the trailing objects; then clears bits 0x41 of the first slot
   object when the word at +0x1248 is 10, the mode is 0 and the object's +0x20 byte is set.
   hero_clear_objects_flag_bit clears bit 0 of the same objects. */
/* Turns on the same flag bit for the hero and all the objects attached to it, with a few exceptions for some modes. */
void hero_set_objects_flag_bit(void)
{
    Hero *base;
    HeroMobyDefault *guard;
    u8 *slot;
    Moby *obj;
    Moby *hero;
    Moby *tail;
    s32 i;
    s32 count;
    s32 found;
    s32 mode;

    hero = g_hero.own_moby;
    hero->flags |= MOBY_HIDDEN;
    guard = &g_hero_moby_default;
    for (i = 0; i < 7; i++) {
        base = &g_hero;
        if (i == 0 && hero_is_action_allowed())
            continue;
        mode = g_current_game_mode_l00;
        if (mode == 2) {
            found = 0;
            for (count = 0; count < g_scene_playback_state_l00.count; count++) {
                if (((Moby *)g_scene_playback_state_l00.objects[count])->oclass == MOBY_CLASS_RATCHET)
                    found = 1;
            }
            if (found)
                continue;
        }
        if (mode == 6 && (guard->mode == 0 || guard->mode == 3)
            && (u32)(i - 1) < 2)
            continue;
        slot = (char *)(u8 *)base + i * 0x50;
        obj = *(u8 **)(slot + 0x1220);
        if (obj) obj->flags |= MOBY_HIDDEN;
        obj = *(u8 **)(slot + 0x1224);
        if (obj) obj->flags |= MOBY_HIDDEN;
        obj = *(u8 **)(slot + 0x1228);
        if (obj) obj->flags |= MOBY_HIDDEN;
    }
    tail = g_hero.items[3].glow_moby;
    if (tail) tail->flags |= MOBY_HIDDEN;
    if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        tail = g_hero.antenna_moby;
        if (tail) tail->flags |= MOBY_HIDDEN;
    }
    if (g_hero.items[0].item_id == ITEM_WRENCH) {
        tail = g_hero.items[0].moby;
        if (tail && g_current_game_mode_l00 == GAME_MODE_PLAY && tail->state)
            tail->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    }
}
