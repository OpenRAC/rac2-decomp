/* func_L00_002D2E68 in its own unit: the mode word is read through $gp, so the unit needs -G8
   (given by its name). */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* Word, byte and pointer views of the resident hero state at the offsets read here. */

extern u8 g_hero_moby_default[];
/* A level object list: its count and its entry pointers. */
typedef struct { u8 pad[0x44]; s16 count; u8 pad46[0x18C - 0x46]; u8 *entries[1]; } ObjectTable;
extern ObjectTable g_tutorial_probe_context;
extern s32 g_game_l00_mode;
extern s32 hero_is_action_allowed(void);

/* Sets bit 0 of the halfword flags at +0x34 of the hero's main object, of the three objects of
   each of the seven hero slots (slot 0 is skipped when func_L00_002D6418 says so; in mode 2 a
   slot is skipped while a listed object has a zero +0xAA, in mode 6 slots 1 and 2 while the
   guard state is 0 or 3) and of the trailing objects; then clears bits 0x41 of the first slot
   object when the word at +0x1248 is 10, the mode is 0 and the object's +0x20 byte is set.
   func_L00_002D3068 clears bit 0 of the same objects. */
/* Turns on the same flag bit for the hero and all the objects attached to it, with a few exceptions for some modes. */
void hero_set_objects_flag_bit(void)
{
    Hero *base;
    u8 *guard;
    u8 *slot;
    Moby *obj;
    u8 *hero;
    u8 *tail;
    s32 i;
    s32 count;
    s32 found;
    s32 mode;

    hero = g_hero.own_moby;
    *(u16 *)(hero + 0x34) |= 1;
    guard = g_hero_moby_default;
    for (i = 0; i < 7; i++) {
        base = &g_hero;
        if (i == 0 && hero_is_action_allowed())
            continue;
        mode = g_game_l00_mode;
        if (mode == 2) {
            found = 0;
            for (count = 0; count < g_tutorial_probe_context.count; count++) {
                if (*(s16 *)(g_tutorial_probe_context.entries[count] + 0xAA) == 0)
                    found = 1;
            }
            if (found)
                continue;
        }
        if (mode == 6 && (*(s16 *)(guard + 0x20) == 0 || *(s16 *)(guard + 0x20) == 3)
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
    if (tail) *(u16 *)(tail + 0x34) |= 1;
    if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        tail = g_hero.antenna_moby;
        if (tail) *(u16 *)(tail + 0x34) |= 1;
    }
    if (g_hero.items[0].item_id == ITEM_WRENCH) {
        tail = g_hero.items[0].moby;
        if (tail && g_game_l00_mode == 0 && tail[0x20])
            *(u16 *)(tail + 0x34) &= ~0x41;
    }
}
