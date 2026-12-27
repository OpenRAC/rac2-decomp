#ifndef PVARS_MUCKDWELLER_H
#define PVARS_MUCKDWELLER_H

#include "structs/moby_blocks.h"

struct Particle;

/* Moby.behavior */
enum MuckdwellerBehavior {
    MUCKDWELLER_STARTS = 0,
    MUCKDWELLER_WAITS = 1,
    MUCKDWELLER_JUMPS_OUT = 2,
    MUCKDWELLER_IS_ON_LAND = 3, /* state says what it does */
    MUCKDWELLER_SPITS = 4,
    MUCKDWELLER_IS_HIT = 5,
    MUCKDWELLER_DIES = 6
};

/*
 * Class 2859 (MOBY_CLASS_MUTANT_MUCKDWELLER).
 * Its update: muckdweller_update.
 */
typedef struct MuckdwellerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x70];
    /* 0x0C0 */ void *unk_0C0;
    /* 0x0C4 */ u8 pad_0C4[0x1C];
    /* 0x0E0 */ f32 aim_height;
    /* 0x0E4 */ u8 pad_0E4[0xC];
    /* 0x0F0 */ f32 scale;
    /* 0x0F4 */ u8 pad_0F4[0xC];
    /* 0x100 */ ColorFade fade;
    /* 0x110 */ HitReaction reaction;
    /* 0x1C0 */ MoveController move;
    /* 0x2B0 */ f32 target_2B0[4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 pad_2C4[0x8];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ u8 pad_2D4[0xC];
    /* 0x2E0 */ AimTarget aim;
    /* 0x300 */ JointTurn joint1_turn;
    /* 0x380 */ f32 mouth_x;
    /* 0x384 */ f32 mouth_y;
    /* 0x388 */ s32 mouth_z;
    /* 0x38C */ u8 pad_38C[0x4];
    /* 0x390 */ f32 target_390[4];
    /* 0x3A0 */ f32 home[4];
    /* 0x3B0 */ u8 pad_3B0[0xC];
    /* 0x3BC */ s32 start_path;
    /* 0x3C0 */ s32 chase_path;
    /* 0x3C4 */ s32 ids[3];
    /* 0x3D0 */ u8 starts_hidden;
    /* 0x3D1 */ u8 starts_on_land;
    /* 0x3D2 */ u8 starts_waiting;
    /* 0x3D3 */ u8 unk_3D3;
    /* 0x3D4 */ s16 timer_3D4;
    /* 0x3D6 */ s16 timer_3D6;
    /* 0x3D8 */ s16 timer_3D8;
    /* 0x3DA */ s16 idle_frames;
    /* 0x3DC */ f32 turn_offset;
    /* 0x3E0 */ u8 pad_3E0[0x4];
    /* 0x3E4 */ u8 avoids_others;
    /* 0x3E5 */ u8 pad_3E5[0x3];
    /* 0x3E8 */ f32 yaw_velocity;
    /* 0x3EC */ f32 pitch_velocity;
    /* 0x3F0 */ struct Particle *particle;
    /* 0x3F4 */ f32 distance;
    /* 0x3F8 */ s32 aim_target;
    /* 0x3FC */ void *group_stage;
    /* 0x400 */ void *target_uid;
    /* 0x404 */ s32 timer_404;
    /* 0x408 */ s32 linked_moby;
    /* 0x40C */ s32 stage_seen;
    /* 0x410 */ s32 group_index;
    /* 0x414 */ s32 path_a;
    /* 0x418 */ s32 path_b;
    /* 0x41C */ s32 path_c;
} MuckdwellerVars;

typedef char MuckdwellerVarsSizeCheck[(sizeof(MuckdwellerVars) == 0x420) ? 1 : -1];

#endif /* PVARS_MUCKDWELLER_H */
