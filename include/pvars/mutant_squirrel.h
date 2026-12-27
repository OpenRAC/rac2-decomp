#ifndef PVARS_MUTANT_SQUIRREL_H
#define PVARS_MUTANT_SQUIRREL_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum MutantSquirrelState {
    SQUIRREL_STANDS = 1,
    SQUIRREL_WANDERS = 2,
    SQUIRREL_LISTENS = 3,
    SQUIRREL_NOTICES = 5,
    SQUIRREL_CHASES = 6,
    SQUIRREL_BITES = 7,
    SQUIRREL_WAITS = 9,
    SQUIRREL_TURNS_TO_THROWER = 10,
    SQUIRREL_RUNS_TO_THROWER = 11,
    SQUIRREL_PICKS_UP = 12,
    SQUIRREL_EATS = 13
};

/*
 * Class 4020 (MOBY_CLASS_MUTANT_TEST_SQUIRREL).
 * Its update: mutant_squirrel_update.
 */
typedef struct MutantSquirrelVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ AimTarget aim;
    /* 0x130 */ s32 zone;
    /* 0x134 */ u8 pad_134[0x8];
    /* 0x13C */ s32 start_path;
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0xC];
    /* 0x150 */ MoveController move;
    /* 0x240 */ JointTurn joint1_turn;
    /* 0x2C0 */ JointTurn joint0_turn;
    /* 0x340 */ f32 velocity_step[4];
    /* 0x350 */ f32 step_x;
    /* 0x354 */ f32 step_y;
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ s16 call_delay;
    /* 0x362 */ s16 idle_frames;
    /* 0x364 */ s16 sees_target;
    /* 0x366 */ s16 was_hit;
    /* 0x368 */ Moby *target_368;
    /* 0x36C */ f32 range;
    /* 0x370 */ f32 fade_frames;
    /* 0x374 */ Moby *target_374;
    /* 0x378 */ s32 jump_path;
    /* 0x37C */ u8 pad_37C[0x44];
    /* 0x3C0 */ JointTurn aim_turn;
    /* 0x440 */ u8 pad_440[0x40];
} MutantSquirrelVars;

typedef char MutantSquirrelVarsSizeCheck[(sizeof(MutantSquirrelVars) == 0x480) ? 1 : -1];

#endif /* PVARS_MUTANT_SQUIRREL_H */
