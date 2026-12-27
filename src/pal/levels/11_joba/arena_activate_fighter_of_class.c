#include "common.h"
#include "pvars/joba_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern Moby *g_moby_pool_start_l11 __attribute__((sda));
extern u8 *g_moby_group_lists_l11[];
extern s32 arena_place_and_start_fighter_pal(u8 *obj, u8 *record);
extern s32 arena_add_fighter_to_squad(u8 *obj, u8 *record);

/* Finds the class record the identifier names: the first live record of the state's
   class list whose identifier matches, and hands it to the class's handler. */
s32 arena_activate_fighter_of_class_pal(Moby *obj, s32 id, s32 flag) {
    JobaArenaVars *state = obj->pvars;
    s32 index = state->fighter_group;
    u16 *cursor;
    Moby *record;
    Moby *base;
    u8 *list;

    if (index == 0xFF) {
        return 0;
    }
    list = g_moby_group_lists_l11[index];
    if (list == 0) {
        return 0;
    }
    cursor = (u16 *)list;
    base = g_moby_pool_start_l11;
    do {
        record = (unsigned char *)&base->bsphere[((*cursor & 0x7FFF)) * 64];

        if (record != 0 && record->state != MOBY_FREE && record->state != MOBY_DELETED &&
            record->oclass == id && record->state == 1) {
            record->parent = obj;
            if (flag != 0) {
                return arena_place_and_start_fighter_pal(obj, record);
            }
            return arena_add_fighter_to_squad(obj, record);
        }
    } while (*(s16 *)cursor++ >= 0);
    return 0;
}
