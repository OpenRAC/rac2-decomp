#include "common.h"
#include "structs/arena.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
extern MaktarChallenge *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);

/* Checks whether the current wave is finished so the next one can begin. */
int arena_is_wave_complete_l02(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    MaktarChallenge *challenge_row = g_arena_challenge_table_2[state->challenge];
    MaktarWave *wave_entry = challenge_row->waves + state->wave;
    int ok;

    ok = state->placed[0] == wave_entry->fighters[0];
    if (state->placed[1] != wave_entry->fighters[1])
        ok = 0;
    if (state->placed[2] != wave_entry->fighters[2])
        ok = 0;
    ok &= 1;
    if (state->placed[3] != wave_entry->fighters[3])
        ok = 0;
    if (wave_entry->boss.has.chainblade)
        ok &= state->placed[4];
    if (wave_entry->boss.has.brawler)
        ok &= state->placed[5];
    return state->alive_count == 0 && ok != 0;
}
