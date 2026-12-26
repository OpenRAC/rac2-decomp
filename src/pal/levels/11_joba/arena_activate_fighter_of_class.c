#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena_activate.h"

extern u8 *g_moby_l11_table __attribute__((sda));
extern u8 *g_group_id_lists[];
extern s32 arena_place_and_start_fighter_pal(u8 *obj, u8 *record);
extern s32 arena_add_fighter_to_squad(u8 *obj, u8 *record);

/* Finds the class record the identifier names: the first live record of the state's
   class list whose identifier matches, and hands it to the class's handler. */
s32 arena_activate_fighter_of_class_pal(Moby *obj, s32 id, s32 flag) {
    JobaArenaActivateVars *state = obj->pvars;
    s32 index = state->unk_C0;
    u16 *cursor;
    Moby *record;
    u8 *base;
    u8 *list;

    if (index == 0xFF) {
        return 0;
    }
    list = g_group_id_lists[index];
    if (list == 0) {
        return 0;
    }
    cursor = (u16 *)list;
    base = g_moby_l11_table;
    do {
        record = base + ((*cursor & 0x7FFF) << 8);

        if (record != 0 && record->state != MOBY_FREE && record->state != MOBY_DELETED &&
            record->oclass == id && record->state == 1) {
            *(u32 *)&record->parent = (u32)obj;
            if (flag != 0) {
                return arena_place_and_start_fighter_pal(obj, record);
            }
            return arena_add_fighter_to_squad(obj, record);
        }
    } while (*(s16 *)cursor++ >= 0);
    return 0;
}
