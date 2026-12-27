#include "common.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
extern char *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
} ArenaIsWaveCompleteWaveEntry;

/* Checks whether the current wave is finished so the next one can begin. */
int arena_is_wave_complete_l02(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    char *challenge_row = g_arena_challenge_table_2[state->challenge];
    ArenaIsWaveCompleteWaveEntry *wave_entry = *(char **)(challenge_row + 0x4) + state->wave * 0x14;
    int ok;

    ok = state->placed[0] == *(short *)wave_entry;
    if (state->placed[1] != wave_entry->unk_02)
        ok = 0;
    if (state->placed[2] != wave_entry->unk_04)
        ok = 0;
    ok &= 1;
    if (state->placed[3] != wave_entry->unk_06)
        ok = 0;
    if (wave_entry->unk_10)
        ok &= state->placed[4];
    if (wave_entry->unk_11)
        ok &= state->placed[5];
    return state->alive_count == 0 && ok != 0;
}
