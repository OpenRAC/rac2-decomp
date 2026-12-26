#ifndef PVARS_SPAWNER3098_H
#define PVARS_SPAWNER3098_H

#include "structs/moby_blocks.h"

/*
 * Class 3098 (MOBY_CLASS_SPAWNER).
 * Its update: spawner_l08_update.
 */
typedef struct Spawner3098Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x70];
    /* 0x0C0 */ f32 unk_0C0[4];
    /* 0x0D0 */ u8 pad_0D0[0x30];
    /* 0x100 */ Moby *target;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ u8 pad_108[0x18];
    /* 0x120 */ f32 radius;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ u16 unk_12C;
    /* 0x12E */ u16 timer;
    /* 0x130 */ u8 unk_130;
    /* 0x131 */ u8 unk_131;
    /* 0x132 */ u8 unk_132;
    /* 0x133 */ u8 pad_133[0x1];
    /* 0x134 */ s32 group_134;
    /* 0x138 */ s32 group_138;
    /* 0x13C */ u8 pad_13C[0x14];
} Spawner3098Vars;

typedef char Spawner3098VarsSizeCheck[(sizeof(Spawner3098Vars) == 0x150) ? 1 : -1];

#endif /* PVARS_SPAWNER3098_H */
