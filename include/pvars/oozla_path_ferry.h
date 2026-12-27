#ifndef PVARS_OOZLA_PATH_FERRY_H
#define PVARS_OOZLA_PATH_FERRY_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

/*
 * Class 2556.
 * Its update: path_ferry_update.
 */
typedef struct OozlaPathFerryVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MobyRide ride;
    /* 0x090 */ JointTurn turns[3];
    /* 0x210 */ u8 pad_210[0x80];
    /* 0x290 */ s32 outbound_path;
    /* 0x294 */ s32 inbound_path;
    /* 0x298 */ s32 next_path;
    /* 0x29C */ f32 stop_distance;
    /* 0x2A0 */ f32 wobble_phase;
    /* 0x2A4 */ f32 wobble_turn;
    /* 0x2A8 */ f32 base_z;
    /* 0x2AC */ CamOverride *camera;
    /* 0x2B0 */ f32 lookahead;
    /* 0x2B4 */ f32 rate_2B4;
    /* 0x2B8 */ f32 rate_2B8;
    /* 0x2BC */ f32 lookahead_velocity;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ f32 max_length;
    /* 0x2C8 */ f32 turn_velocity;
    /* 0x2CC */ f32 sink_goal;
    /* 0x2D0 */ f32 sink;
    /* 0x2D4 */ f32 water_z;
    /* 0x2D8 */ s32 has_rider;
    /* 0x2DC */ u8 pad_2DC[0x14];
    /* 0x2F0 */ s32 rumble;
    /* 0x2F4 */ u8 pad_2F4[0xC];
    /* 0x300 */ JointTurn joint4_turn;
} OozlaPathFerryVars;

typedef char OozlaPathFerryVarsSizeCheck[(sizeof(OozlaPathFerryVars) == 0x380) ? 1 : -1];

#endif /* PVARS_OOZLA_PATH_FERRY_H */
