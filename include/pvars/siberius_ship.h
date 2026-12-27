#ifndef PVARS_SIBERIUS_SHIP_H
#define PVARS_SIBERIUS_SHIP_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Classes 4569, 4570, 4571, 4572, 4573.
 * Its update: siberius_ship_update.
 */
typedef struct SiberiusShipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x0020 */ MobyRide ride;
    /* 0x0060 */ u8 pad_0060[0x30];
    /* 0x090 */ s32 pathid;
    /* 0x094 */ s32 groups[3];
    /* 0x0A0 */ s32 guard_group;
    /* 0x00A4 */ u8 pad_00A4[0x14];
    /* 0x0B8 */ s32 switch_moby;
    /* 0x00BC */ u8 pad_00BC[0x8];
    /* 0x0C4 */ s32 linked_moby;
    /* 0x0C8 */ s32 checkpoint_index;
    /* 0x0CC */ s32 tie_group;
    /* 0x0D0 */ s32 mode;
    /* 0x0D4 */ s32 music_track;
    /* 0x0D8 */ void *camera;
    /* 0x00DC */ u8 pad_00DC[0x4];
    /* 0x0E0 */ s32 unk_0E0;
    /* 0x00E4 */ f32 start;
    /* 0x00E8 */ f32 distance[3];
    /* 0x0F4 */ struct Moby *ship_part;
    /* 0x0F8 */ Moby *target_F8;
    /* 0x0FC */ void *lift_moby;
    /* 0x100 */ Moby *target_100;
    /* 0x0104 */ u8 pad_0104[0x4];
    /* 0x0108 */ u8 *unk_0108;
    /* 0x010C */ u8 *unk_010C;
    /* 0x110 */ f32 hatch_angle;
    /* 0x114 */ f32 hatch_angle_2;
    /* 0x118 */ f32 hatch_velocity;
    /* 0x11C */ f32 fly_height;
    /* 0x0120 */ u8 pad_0120[0x80];
    /* 0x1A0 */ f32 chain_speed_fast;
    /* 0x1A4 */ f32 chain_speed_slow;
    /* 0x1A8 */ f32 aim_turn;
    /* 0x1AC */ s32 sound;
    /* 0x01B0 */ u8 pad_01B0[0x1500];
    /* 0x16B0 */ f32 height_offset;
    /* 0x16B4 */ f32 roll_speed;
    /* 0x16B8 */ f32 engine_scale;
    /* 0x16BC */ s32 has_bounced;
    /* 0x16C0 */ struct Moby *attachment;
    /* 0x16C4 */ f32 tilt;
    /* 0x16C8 */ f32 tilt_goal;
    /* 0x16CC */ s32 sound_id;
} SiberiusShipVars;

typedef char SiberiusShipVarsSizeCheck[(sizeof(SiberiusShipVars) == 0x16D0) ? 1 : -1];

#endif /* PVARS_SIBERIUS_SHIP_H */
