#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "pvars/maktar_nebula_arena.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern u16 g_arena_tally_reload_time __attribute__((sda));

/* Accumulate the active group entries and reset their current report state. */
/* Starts a fresh enemy tally for the arena: counts the enemies in the group and remembers their health total. */
void arena_start_enemy_tally(Moby *object)
{
    MaktarNebulaArenaVars *state = object->pvars;
    u32 index = state->fighter_group;
    u32 entry;
    short *cursor;
    Moby *table;
    Moby *record;

    state->alive_count = 0;
    state->health_sum = 0;
    if (index == 0xFF)
        return;
    entry = g_moby_group_lists_l02[index];
    if (entry == 0)
        return;
    cursor = (short *)entry;
    table = g_moby_pool_start_l02;
    do {
        short type;
        record = (char *)&table->bsphere[((*(u16 *)cursor & 0x7FFF)) * 64];
        if (record == 0)
            continue;
        if ((u8)(s8)record->state == MOBY_FREE)
            continue;
        if ((u8)(s8)record->state == MOBY_DELETED)
            continue;
        if ((u8)(s8)record->state == 1)
            continue;
        type = record->oclass;
        if (type == MOBY_CLASS_MEGACORP_GLADIATOR || type == MOBY_CLASS_MSR_CHAINSAW_MODEL || type == MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER || type == MOBY_CLASS_PX6_BLADEBALL || type == MOBY_CLASS_CHAINBLADE || type == MOBY_CLASS_B2_BRAWLER_LEGS) {
            state->alive_count += 1;
            state->health_sum += ((EnemyVars *)record->pvars)->info.health;
        }
    } while (*cursor++ >= 0);
    state->round_health = (float)g_hero.health.hp;
    state->unwrapped_index = 0;
    do {
        state->reload_time = g_arena_tally_reload_time;
    } while (0);
}
