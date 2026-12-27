#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"


extern Moby *g_moby_pool_start_l11 __attribute__((sda));
extern u8 *g_moby_group_lists_l11[];

/* Walks the state's class list: the count and the sum of the records of the eight
   known classes go to the state's 0x140 and 0x144 words, the level's default to 0x148. */
/* Counts the arena fighters of the known kinds and adds up their health at the start of a wave. */
void arena_count_fighters(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 index = state->crowd_list;
    u16 *cursor;
    Moby *base;
    Hero *list;

    state->enemies_left = 0;
    state->round_energy = 0.0f;
    if (index == 0xFF) {
        return;
    }
    list = g_moby_group_lists_l11[index];
    if (list == 0) {
        return;
    }
    cursor = (u16 *)list;
    base = g_moby_pool_start_l11;
    do {
        u16 value = *cursor;
        Moby *record = (unsigned char *)&base->bsphere[((value & 0x7FFF)) * 64];

        if (record != 0 && record->state != MOBY_FREE && record->state != MOBY_DELETED && record->state != 1) {
            s16 id = record->oclass;

            if (id == MOBY_CLASS_SECURITY_ROBOT /* Joba security robot */ || id == MOBY_CLASS_SMASHER_ROBOT /* Joba smasher robot */ || id == MOBY_CLASS_FLAMETHROWER_ROBOT || id == MOBY_CLASS_DRONE ||
                id == MOBY_CLASS_JOBA_COMBAT_ACTOR /* Joba fighter */ || id == MOBY_CLASS_FLYING_ENEMY_2 || id == MOBY_CLASS_ROTOR_GROUP_STATE || id == MOBY_CLASS_ARACHNOID) {
                state->enemies_left += 1;
                state->round_energy += ((EnemyVars *)record->pvars)->info.health;
            }
        }
    } while (*(s16 *)cursor++ >= 0);
    list = &g_hero;
    state->round_health = (f32)list->health.hp;
}

extern s32 arena_place_and_start_fighter(u8 *obj, u8 *record);
extern s32 arena_add_fighter_to_squad(u8 *obj, u8 *record);

/* Finds the class record the identifier names: the first live record of the state's
   class list whose identifier matches, and hands it to the class's handler. */
/* Wakes up the first sleeping fighter of the asked kind and sends it into the arena. */
s32 arena_activate_fighter_of_class(Moby *obj, s32 id, s32 flag) {
    JobaArenaVars *state = obj->pvars;
    s32 index = state->crowd_list;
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
                return arena_place_and_start_fighter(obj, record);
            }
            return arena_add_fighter_to_squad(obj, record);
        }
    } while (*(s16 *)cursor++ >= 0);
    return 0;
}
