#include "common.h"
#include "moby_classes.h"
#include "pal_frames.h"
/* arena_start_enemy_tally_pal, the PAL copy of arena_start_enemy_tally: the same C, where the timer reload is
   scaled for 50 Hz and its source is read as a word. */
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "pvars/maktar_nebula_arena.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern u32 g_moby_group_lists_l02[];
extern int g_arena_tally_reload_time __attribute__((sda));

/* Accumulate the active group entries and reset their current report state. */
void arena_start_enemy_tally_pal(Moby *object)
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
        state->reload_time = PAL_FRAMES(g_arena_tally_reload_time);
    } while (0);
}
