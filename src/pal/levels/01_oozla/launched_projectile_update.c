#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LaunchedProjectileVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 segment;
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ s16 sound;
} LaunchedProjectileVars;

extern SoundVoices g_sound_state;
extern u8 *g_moby_l01_table MACRO_ADDR;
extern u8 *g_path_l01_table[];
extern f32 g_l01_moby_scale_factor __attribute__((sda));
extern s32 AdvancePointAlongPolyline(u8 *object, u8 *entry, void *out, s32 current, s32 direction, f32 step);
extern s32 PlayMobySound(s32 a0, s32 a1, void *a2);
extern void DeleteMoby(void *a0);
extern void FastVecSub(void *a0, void *a1, void *a2);
extern void mat_combine_and_store(void *a0, void *a1, void *a2, void *a3);

/* Moves a launched projectile along its path, plays its sounds and removes it at the end of the path (PAL: 50 Hz speed). */
void launched_projectile_update_pal(Moby *moby)
{
    LaunchedProjectileVars *vars = moby->pvars;
    u8 *owner_vars = *(u8 **)(((u8 *)vars->unk_70) + 0x68);
    u8 *path;
    VoicePoolRow *sound_slot;
    f32 delta[4];

    moby->scale = moby->pclass->scale * g_l01_moby_scale_factor;
    qcopy(vars->unk_60, moby->position);
    path = g_path_l01_table[vars->unk_74];
    vars->segment =
        AdvancePointAlongPolyline(moby, path, moby->position, vars->segment, 1,
                          *(f32 *)(owner_vars + 0x20) * 0.020000001f);
    if (moby->position[2] < vars->unk_60[2]) {
        if (!(vars->unk_7C & 0x80)) {
            PlayMobySound(1, 0, moby);
            vars->unk_7C = vars->unk_7C | 0x80;
        }
        g_moby_l01_table[(*(s32 *)(*(u8 **)(((u8 *)vars->unk_70) + 0x68) + 0xC) << 8) + 0xBC] = 1;
    }
    sound_slot = VOICE_ROW(vars->sound);
    if ((u8 *)sound_slot->voice.moby != moby || sound_slot->voice.state == VOICE_FREE)
        vars->sound = PlayMobySound(0, 4, moby);
    if (vars->segment == *(s32 *)path - 1) {
        g_moby_l01_table[(*(s32 *)(*(u8 **)(((u8 *)vars->unk_70) + 0x68) + 0xC) << 8) + 0xBC] = 0;
        DeleteMoby(moby);
    } else {
        FastVecSub(delta, moby->position, vars->unk_60);
        mat_combine_and_store((u8 *)vars + 0x20, delta, moby->rot, moby->rot);
        qcopy(vars->unk_60, moby->position);
    }
}
