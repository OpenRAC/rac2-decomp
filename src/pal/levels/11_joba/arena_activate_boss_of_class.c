#include "common.h"
#include "moby_classes.h"
/* arena_activate_boss_of_class_pal, the PAL copy of arena_activate_boss_of_class: the same C with the callee is PAL's
   joba_rail_reset_pal. */
#include "pvars/joba_arena.h"
#include "structs/moby.h"

extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));

extern void joba_rail_reset_pal(u8 *);

extern void rotor_reset_group(u8 *);

/* Finds the first free boss of the given class (chain creature or arachnoid) in the object's group,
   hands it to the object and starts it. */
u8 *arena_activate_boss_of_class_pal(Moby *obj, s32 id) {
    JobaArenaVars *state = obj->pvars;
    s32 index = state->fighter_group;
    u16 *cursor;
    Moby *record;
    u8 *list;

    if (index == 0xFF) {
        return 0;
    }
    list = g_moby_group_lists_l11[index];
    if (list == 0) {
        return 0;
    }
    cursor = (u16 *)list;
    do {
        u16 value = *cursor & 0x7FFF;
        record = &g_moby_pool_start_l11[value];

        if (record != 0 && record->state != MOBY_FREE && record->state != MOBY_DELETED &&
            record->oclass == id && record->state == 1) {
            record->parent = obj;
            switch (id) {
            case MOBY_CLASS_ROTOR_GROUP_STATE:
                rotor_reset_group(record);
                state->placed[6] += 1;
                return record;
            case MOBY_CLASS_ARACHNOID:
                joba_rail_reset_pal(record);
                state->placed[7] += 1;
                return record;
            }
        }
    } while (*(s16 *)cursor++ >= 0);
    return 0;
}
