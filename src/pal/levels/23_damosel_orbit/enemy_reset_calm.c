#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemyResetVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x150];
    /* 0x178 */ s16 unk_178;
    /* 0x17A */ u8 pad_17A[0x1E];
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 pad_1A0[0xBC];
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x40];
    /* 0x2A0 */ void *unk_2A0;
    /* 0x2A4 */ s16 unk_2A4;
    /* 0x2A6 */ u8 pad_2A6[0xA];
    /* 0x2B0 */ s16 unk_2B0;
    /* 0x2B2 */ u8 pad_2B2[0x102];
    /* 0x3B4 */ s32 unk_3B4;
} DamoselEnemyResetVars;

extern int g_enemy_effect_param __attribute__((sda));
extern void moby_play_anim_and_link(char *arg0, int arg1, int arg2, int arg3, int arg4, float arg5);
extern void func_367150(int);

/* Calms the enemy down: clears its attack flags, resets the linked part and its animation and stops its looping sound. (PAL) */
void enemy_reset_calm_pal(Moby *moby) {
    DamoselEnemyResetVars *vars = moby->pvars;
    int none = -1;

    vars->unk_178 = 0;
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    *(unsigned short *)(((char *)vars->unk_2A0) + 0x34) &= 0xFFBE;
    *(unsigned short *)(((char *)vars->unk_2A0) + 0x34) |= 0x1000;
    *(int *)(((char *)vars->unk_2A0) + 0x98) = *(int *)(*(char **)(((char *)vars->unk_2A0) + 0x24) + 0x10);
    vars->unk_2B0 = 0;
    vars->unk_25C = 0;
    vars->unk_26 = 2;
    vars->unk_20 = (float)vars->unk_24;
    moby_play_anim_and_link(moby, 1, 0, 0, 3, 1.0f);
    {
        unsigned short param_int = g_enemy_effect_param;
        float param_float = (float)g_enemy_effect_param;

        vars->unk_24 = param_int;
        vars->unk_20 = param_float;
        vars->unk_2A4 = 0;
        vars->unk_19C = 150.0f / param_float;
        vars->unk_198 = 40.0f / param_float;
    }
    if (vars->unk_3B4 != none) {
        func_367150(vars->unk_3B4);
        vars->unk_3B4 = none;
    }
}
