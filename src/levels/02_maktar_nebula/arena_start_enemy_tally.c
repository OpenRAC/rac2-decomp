#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/maktar_nebula_arena.h"

extern char *g_moby_l02_pool __attribute__((sda));
extern u32 g_entity_group_lists[];
extern u16 g_arena_tally_reload_time __attribute__((sda));

/* Accumulate the active group entries and reset their current report state. */
/* Starts a fresh enemy tally for the arena: counts the enemies in the group and remembers their health total. */
void arena_start_enemy_tally(Moby *object)
{
    MaktarNebulaArenaVars *state = object->pvars;
    u32 index = state->crowd_list;
    u32 entry;
    short *cursor;
    char *table;
    Moby *record;
    Hero *hero;

    state->alive_count = 0;
    state->health_sum = 0;
    if (index == 0xFF)
        return;
    entry = g_entity_group_lists[index];
    if (entry == 0)
        return;
    cursor = (short *)entry;
    table = g_moby_l02_pool;
    do {
        short type;
        record = table + ((*(u16 *)cursor & 0x7FFF) << 8);
        if (record == 0)
            continue;
        if ((u8)(s8)record->state == MOBY_FREE)
            continue;
        if ((u8)(s8)record->state == MOBY_DELETED)
            continue;
        if ((u8)(s8)record->state == 1)
            continue;
        type = record->oclass;
        if (type == 0x9CA /* moby class 2506 */ || type == 0xB22 /* moby class 2850 */ || type == MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER || type == MOBY_CLASS_PX6_BLADEBALL || type == MOBY_CLASS_CHAINBLADE || type == MOBY_CLASS_B2_BRAWLER_LEGS) {
            state->alive_count += 1;
            state->health_sum += *(float *)(record->pvars + 0x20);
        }
    } while (*cursor++ >= 0);
    hero = &g_hero;
    state->round_health = (float)hero->health.hp;
    state->unwrapped_index = 0;
    do {
        state->reload_time = g_arena_tally_reload_time;
    } while (0);
}
