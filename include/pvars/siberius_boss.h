#ifndef PVARS_SIBERIUS_BOSS_H
#define PVARS_SIBERIUS_BOSS_H

#include "structs/moby_blocks.h"

/*
 * Class 3679.
 * Its update: boss_update.
 */
typedef struct SiberiusBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ AimTarget aim;
    /* 0x160 */ u8 pad_160[0x7];
    /* 0x167 */ u8 unk_167;
    /* 0x168 */ u8 pad_168[0x8];
    /* 0x170 */ s32 cuboid_index;
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 group_180;
    /* 0x184 */ void *group_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 request_key;
    /* 0x190 */ u8 pad_190[0x130];
    /* 0x2C0 */ f32 bank_2C0;
    /* 0x2C4 */ f32 bank_2C4;
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x74];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ u8 pad_350[0x78];
    /* 0x3C8 */ f32 unk_3C8;
    /* 0x3CC */ u8 pad_3CC[0x14];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ u8 pad_3F0[0x10];
    /* 0x400 */ f32 unk_400[4];
    /* 0x410 */ void *main_part;
    /* 0x414 */ Moby *child;
    /* 0x418 */ Moby *target;
    /* 0x41C */ s32 unk_41C;
    /* 0x420 */ s32 tier;
    /* 0x424 */ u8 pad_424[0x8];
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ f32 unk_430;
    /* 0x434 */ f32 unk_434;
    /* 0x438 */ s32 unk_438;
    /* 0x43C */ s32 unk_43C;
    /* 0x440 */ s32 unk_440;
    /* 0x444 */ s32 handler_a;
    /* 0x448 */ s32 length;
    /* 0x44C */ u8 pad_44C[0x4];
    /* 0x450 */ void *unk_450;
    /* 0x454 */ f32 unk_454;
    /* 0x458 */ s32 unk_458;
    /* 0x45C */ u8 pad_45C[0x24];
} SiberiusBossVars;

typedef char SiberiusBossVarsSizeCheck[(sizeof(SiberiusBossVars) == 0x480) ? 1 : -1];

#endif /* PVARS_SIBERIUS_BOSS_H */
