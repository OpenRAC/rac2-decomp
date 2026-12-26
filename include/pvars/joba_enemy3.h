#ifndef PVARS_JOBA_ENEMY3_H
#define PVARS_JOBA_ENEMY3_H

#include "structs/moby_blocks.h"

/*
 * Class 3383.
 * Its update: flying_l11_enemy_update.
 */
typedef struct JobaEnemy3Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ u8 pad_220[0x30];
    /* 0x250 */ f32 unk_250[4];
    /* 0x260 */ f32 unk_260[4];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ f32 angle;
    /* 0x278 */ u8 pad_278[0x4];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ s16 unk_280;
    /* 0x282 */ s16 unk_282;
    /* 0x284 */ s16 unk_284;
    /* 0x286 */ s16 unk_286;
    /* 0x288 */ u8 pad_288[0x88];
} JobaEnemy3Vars;

typedef char JobaEnemy3VarsSizeCheck[(sizeof(JobaEnemy3Vars) == 0x310) ? 1 : -1];

#endif /* PVARS_JOBA_ENEMY3_H */
