#ifndef PVARS_JOBA_DRONE_H
#define PVARS_JOBA_DRONE_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum JobaDroneBehavior {
    JOBA_DRONE_FIGHTS = 3,
    JOBA_DRONE_WAS_HIT = 4
};

/* Moby.state */
enum JobaDroneState {
    JOBA_DRONE_IS_OFF = 1,
    JOBA_DRONE_ENTERS = 3,
    JOBA_DRONE_PAUSES = 4,
    JOBA_DRONE_FOLLOWS_PATH = 7,
    JOBA_DRONE_FLIES_AT_HERO = 8,
    JOBA_DRONE_STARTS_BLADES = 9,
    JOBA_DRONE_PREPARES = 10,
    JOBA_DRONE_ATTACKS = 11,
    JOBA_DRONE_ENDS_ATTACK = 12,
    JOBA_DRONE_IS_HIT = 13
};

/*
 * Class 3575.
 * Its update: drone_update.
 */
typedef struct JobaDroneVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ s16 flash;
    /* 0x052 */ u8 pad_052[0xE];
    /* 0x060 */ MoveController move;
    /* 0x150 */ AimTarget aim;
    /* 0x170 */ f32 inverse_rot[12];
    /* 0x1A0 */ f32 up[4];
    /* 0x1B0 */ f32 spin[4];
    /* 0x1C0 */ s32 path;
    /* 0x1C4 */ struct Moby *target;
    /* 0x1C8 */ f32 fly_height;
    /* 0x1CC */ f32 rise_goal;
    /* 0x1D0 */ f32 turn_speed;
    /* 0x1D4 */ s32 point_index;
    /* 0x1D8 */ f32 speed;
    /* 0x1DC */ s32 slot;
    /* 0x1E0 */ s32 second_path;
    /* 0x1E4 */ u32 area;
    /* 0x1E8 */ s16 goes_backwards;
    /* 0x1EA */ s16 sees_target;
    /* 0x1EC */ s16 has_aimed;
    /* 0x1EE */ s16 delay;
    /* 0x1F0 */ s32 color;
    /* 0x1F4 */ s32 color_2;
    /* 0x1F8 */ s32 color_3;
    /* 0x1FC */ s16 mode;
    /* 0x1FE */ s16 is_dying;
} JobaDroneVars;

typedef char JobaDroneVarsSizeCheck[(sizeof(JobaDroneVars) == 0x200) ? 1 : -1];

#endif /* PVARS_JOBA_DRONE_H */
