#include "common.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
extern char *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);

/* Checks whether the current wave is finished so the next one can begin. */
int arena_is_wave_complete_l02(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    char *challenge_row = g_arena_challenge_table_2[state->challenge];
    char *wave_entry = *(char **)(challenge_row + 0x4) + state->wave * 0x14;
    int ok;

    ok = state->placed[0] == *(short *)wave_entry;
    if (state->placed[1] != *(short *)(wave_entry + 2))
        ok = 0;
    if (state->placed[2] != *(short *)(wave_entry + 4))
        ok = 0;
    ok &= 1;
    if (state->placed[3] != *(short *)(wave_entry + 6))
        ok = 0;
    if (*(unsigned char *)(wave_entry + 0x10))
        ok &= state->placed[4];
    if (*(unsigned char *)(wave_entry + 0x11))
        ok &= state->placed[5];
    return state->alive_count == 0 && ok != 0;
}
