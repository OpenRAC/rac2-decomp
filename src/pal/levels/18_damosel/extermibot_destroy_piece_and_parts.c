#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ExtermibotPalVars {
    /* 0x00 */ u8 pad_00[0x7C0];
    /* 0x7C0 */ u32 unk_7C0;
    /* 0x7C4 */ u32 unk_7C4;
    /* 0x7C8 */ u32 unk_7C8;
    /* 0x7CC */ u8 pad_7CC[0x24];
    /* 0x7F0 */ s32 voice_slot;
} ExtermibotPalVars;

extern u8 g_beam_target_vec[];
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern s32 g_max_l18_group_index[] __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern s32 IsPointInCuboid(u8 *, s32);
extern s32 CollLine(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
extern u8 *g_moby_l18_table[] __attribute__((sda));
extern s32 g_max_l18_group_index[] __attribute__((sda));
extern u8 g_data_block_base[];
extern void snd_stop_voice(s32 arg0);
extern int PlayMobySound(s32 arg0, s32 arg1, u8 *arg2);
extern void DeleteMoby(void *arg0);
extern char *SpawnExplosion(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                           s32 arg6, s32 arg7, float arg8, float arg9, s32 arg10, s32 arg11,
                           s32 arg12, s32 arg13);

/* Destroys a piece and its three linked parts, stops its sound, and makes an explosion. */
void extermibot_destroy_piece_and_parts_pal(Moby *moby) {
    ExtermibotPalVars *vars;
    s32 voice_slot;
    vars = moby->pvars;
    voice_slot = vars->voice_slot;
    if (voice_slot != -1) {
        u8 *record = g_data_block_base - 0x79A0 + voice_slot * 0x70;
        if (*(u32 *)(record + 0x88) != (u32)moby) goto end;
        if (record[0x74] == 0) goto end;
        snd_stop_voice(voice_slot);
    }
end:
    vars->voice_slot = -1;
    SpawnExplosion(moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
    PlayMobySound(6, 0, moby);
    if (vars->unk_7C0) {
        DeleteMoby((void *)vars->unk_7C0);
        vars->unk_7C0 = 0;
    }
    if (vars->unk_7C4) {
        DeleteMoby((void *)vars->unk_7C4);
        vars->unk_7C4 = 0;
    }
    if (vars->unk_7C8) {
        DeleteMoby((void *)vars->unk_7C8);
        vars->unk_7C8 = 0;
    }
    DeleteMoby(moby);
}

