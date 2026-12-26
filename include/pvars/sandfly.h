#ifndef PVARS_SANDFLY_H
#define PVARS_SANDFLY_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SandflyVars {
    /* 0x00 */ u8 pad_00[0x120];
    /* 0x120 */ f32 unk_120[4];
    /* 0x130 */ u8 pad_130[0x20];
    /* 0x150 */ f32 unk_150[4];
    /* 0x160 */ f32 unk_160[4];
    /* 0x170 */ f32 movement[4];
    /* 0x180 */ s32 moby_index_180;
    /* 0x184 */ s32 moby_index_184;
    /* 0x188 */ u8 unk_188;
    /* 0x189 */ u8 pad_189[0x2];
    /* 0x18B */ u8 unk_18B;
    /* 0x18C */ u8 pad_18C[0x1];
    /* 0x18D */ u8 plane_list_index;
    /* 0x18E */ u8 pad_18E[0x2];
    /* 0x190 */ s32 face_box_index;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ s32 edge_box_index;
    /* 0x19C */ u8 pad_19C[0x10];
    /* 0x1AC */ s32 moby_index_1AC;
    /* 0x1B0 */ u8 pad_1B0[0x8];
    /* 0x1B8 */ s16 timer;
    /* 0x1BA */ u8 pad_1BA[0x6];
    /* 0x1C0 */ f32 speed;
    /* 0x1C4 */ u8 pad_1C4[0x8];
    /* 0x1CC */ void *unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ f32 height;
} SandflyVars;

#endif /* PVARS_SANDFLY_H */
