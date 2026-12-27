#ifndef PVARS_RIDE_PLATFORM_H
#define PVARS_RIDE_PLATFORM_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum RidePlatformState {
    RIDE_PLATFORM_IS_AWAY = 1,
    RIDE_PLATFORM_COMES = 2, /* along the entry path */
    RIDE_PLATFORM_WAITS = 3, /* for the hero to press triangle */
    RIDE_PLATFORM_STARTS = 4,
    RIDE_PLATFORM_CARRIES_HERO = 5,
    RIDE_PLATFORM_HAS_ARRIVED = 6,
    RIDE_PLATFORM_LEAVES = 7, /* along the exit path */
    RIDE_PLATFORM_WAITS_AT_END = 8,
    RIDE_PLATFORM_STARTS_BACK = 9,
    RIDE_PLATFORM_CARRIES_HERO_BACK = 10
};

typedef struct RidePlatformPaths {
    s32 paths[5];
} RidePlatformPaths;

/*
 * Class 2338.
 * Its update: UpdateRidePlatform. Moby.command says which of the five routes it takes.
 */
typedef struct RidePlatformVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 motion[0x3C];
    /* 0x08C */ s32 flags_8C;
    /* 0x090 */ f32 speed_squared;
    /* 0x094 */ s32 path_point;
    /* 0x098 */ f32 yaw_speed;
    /* 0x09C */ f32 pitch_velocity;
    /* 0x0A0 */ f32 roll_velocity;
    /* 0x0A4 */ s32 selection;
    /* 0x0A8 */ s32 sound;
    /* 0x0AC */ s32 enabled;
    /* 0x0B0 */ s32 triggers[5];
    /* 0x0C4 */ s32 entry_paths[5];
    /* 0x0D8 */ s32 middle_paths[5];
    /* 0x0EC */ s32 exit_paths[5];
    /* 0x100 */ u8 pad_100[0x14];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ f32 bob_offset;
    /* 0x11C */ f32 bob_phase;
    /* 0x120 */ f32 wobble_phase;
    /* 0x124 */ f32 wobble_turn;
    /* 0x128 */ s32 path_ref;
    /* 0x12C */ f32 base_height;
    /* 0x130 */ u8 pad_130[0xB0];
} RidePlatformVars;

typedef char RidePlatformVarsSizeCheck[(sizeof(RidePlatformVars) == 0x1E0) ? 1 : -1];

#endif /* PVARS_RIDE_PLATFORM_H */
