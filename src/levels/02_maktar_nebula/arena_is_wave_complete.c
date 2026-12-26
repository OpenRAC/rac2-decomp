#include "common.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
extern char *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);

/* Checks whether the current wave is finished so the next one can begin. */
int arena_l02_is_wave_complete(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    char *challenge_row = g_arena_challenge_table_2[state->unk_120];
    char *wave_entry = *(char **)(challenge_row + 0x4) + state->unk_122 * 0x14;
    int ok;

    ok = state->unk_090 == *(short *)(wave_entry + 0);
    if (state->unk_094 != *(short *)(wave_entry + 2))
        ok = 0;
    if (state->unk_098 != *(short *)(wave_entry + 4))
        ok = 0;
    ok &= 1;
    if (state->unk_09C != *(short *)(wave_entry + 6))
        ok = 0;
    if (*(unsigned char *)(wave_entry + 0x10))
        ok &= state->unk_0A0;
    if (*(unsigned char *)(wave_entry + 0x11))
        ok &= state->unk_0A4;
    return state->alive_count == 0 && ok != 0;
}
