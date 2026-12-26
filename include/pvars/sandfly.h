#ifndef PVARS_SANDFLY_H
#define PVARS_SANDFLY_H

#include "structs/moby_blocks.h"

/*
 * Class 4095 (MOBY_CLASS_MUTANT_SANDFLY).
 * Its update: sandfly_update.
 */
typedef struct SandflyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0x20];
    /* 0x120 */ f32 unk_120[4];
    /* 0x130 */ u8 pad_130[0x14];
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ u8 pad_148[0x8];
    /* 0x150 */ f32 unk_150[4];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ f32 angle;
    /* 0x170 */ f32 movement[4];
    /* 0x180 */ s32 moby_index_180;
    /* 0x184 */ s32 moby_index_184;
    /* 0x188 */ u8 unk_188;
    /* 0x189 */ u8 pad_189[0x1];
    /* 0x18A */ u8 unk_18A;
    /* 0x18B */ u8 unk_18B;
    /* 0x18C */ u8 unk_18C;
    /* 0x18D */ u8 plane_list_index;
    /* 0x18E */ u8 pad_18E[0x2];
    /* 0x190 */ s32 face_box_index_190;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ s32 edge_box_index_198;
    /* 0x19C */ s32 face_box_index_19C;
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 edge_box_index_1A4;
    /* 0x1A8 */ u8 pad_1A8[0x4];
    /* 0x1AC */ s32 moby_index_1AC;
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ s16 timer;
    /* 0x1BA */ s16 unk_1BA;
    /* 0x1BC */ s16 unk_1BC;
    /* 0x1BE */ s16 unk_1BE;
    /* 0x1C0 */ f32 speed;
    /* 0x1C4 */ u8 pad_1C4[0x8];
    /* 0x1CC */ void *unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ f32 height;
    /* 0x1D8 */ u8 pad_1D8[0x88];
} SandflyVars;

typedef char SandflyVarsSizeCheck[(sizeof(SandflyVars) == 0x260) ? 1 : -1];

#endif /* PVARS_SANDFLY_H */
