#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
#include "pvars/joba_arena_activate.h"


extern u8 *g_moby_l11_table __attribute__((sda));
extern u8 *g_group_id_lists[];

/* Walks the state's class list: the count and the sum of the records of the eight
   known classes go to the state's 0x140 and 0x144 words, the level's default to 0x148. */
/* Counts the arena fighters of the known kinds and adds up their health at the start of a wave. */
void arena_count_fighters(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 index = state->unk_C0;
    u16 *cursor;
    u8 *base;
    u8 *list;

    state->active = 0;
    state->unk_144 = 0.0f;
    if (index == 0xFF) {
        return;
    }
    list = g_group_id_lists[index];
    if (list == 0) {
        return;
    }
    cursor = (u16 *)list;
    base = g_moby_l11_table;
    do {
        u16 value = *cursor;
        Moby *record = base + ((value & 0x7FFF) << 8);

        if (record != 0 && record->state != MOBY_FREE && record->state != MOBY_DELETED && record->state != 1) {
            s16 id = record->oclass;

            if (id == 0xD98 /* Joba security robot */ || id == 0xDCF /* Joba smasher robot */ || id == 0xDF4 /* moby class 3572 */ || id == 0xDF7 /* moby class 3575 */ ||
                id == 0xDF9 /* Joba fighter */ || id == 0xD37 /* moby class 3383 */ || id == 0xD4A /* moby class 3402 */ || id == MOBY_CLASS_ARACHNOID) {
                state->active += 1;
                state->unk_144 += *(f32 *)((u32)record->pvars + 0x20);
            }
        }
    } while (*(s16 *)cursor++ >= 0);
    list = &g_hero;
    state->unk_148 = (f32)*(s32 *)(list + 0x24CC);
}

extern s32 arena_place_and_start_fighter(u8 *obj, u8 *record);
extern s32 arena_add_fighter_to_squad(u8 *obj, u8 *record);

/* Finds the class record the identifier names: the first live record of the state's
   class list whose identifier matches, and hands it to the class's handler. */
/* Wakes up the first sleeping fighter of the asked kind and sends it into the arena. */
s32 arena_activate_fighter_of_class(Moby *obj, s32 id, s32 flag) {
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
                return arena_place_and_start_fighter(obj, record);
            }
            return arena_add_fighter_to_squad(obj, record);
        }
    } while (*(s16 *)cursor++ >= 0);
    return 0;
}
