#ifndef PVARS_JOBA_ENEMY3_H
#define PVARS_JOBA_ENEMY3_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.state */
enum JobaEnemy3State {
    JOBA_FLYER_STANDS = 3,
    JOBA_FLYER_TAKES_OFF = 4,
    JOBA_FLYER_STARTS_FIGHT = 5,
    JOBA_FLYER_IS_PUSHED = 6,
    JOBA_FLYER_CHASES = 7,
    JOBA_FLYER_HITS = 8,
    JOBA_FLYER_BACKS_AWAY = 9,
    JOBA_FLYER_IS_HIT = 10,
    JOBA_FLYER_IS_THROWN_OUT = 11 /* of the arena */
};

/*
 * Class 3383.
 * Its update: flying_enemy_update_l11.
 */
typedef struct JobaEnemy3Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ f32 rot_rows[4];
    /* 0x220 */ u8 pad_220[0x20];
    /* 0x240 */ f32 up[4];
    /* 0x250 */ f32 home[4];
    /* 0x260 */ f32 spin[4];
    /* 0x270 */ struct Moby *target;
    /* 0x274 */ f32 angle;
    /* 0x278 */ s32 group;
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ s16 unk_280;
    /* 0x282 */ s16 has_attack_turn; /* the arena lets it attack now */
    /* 0x284 */ s16 state_frames;
    /* 0x286 */ s16 was_hit;
    /* 0x288 */ u8 pad_288[0x8];
    /* 0x290 */ JointTurn joint1_turn;
} JobaEnemy3Vars;

typedef char JobaEnemy3VarsSizeCheck[(sizeof(JobaEnemy3Vars) == 0x310) ? 1 : -1];

#endif /* PVARS_JOBA_ENEMY3_H */
