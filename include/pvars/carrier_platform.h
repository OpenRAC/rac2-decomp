#ifndef PVARS_CARRIER_PLATFORM_H
#define PVARS_CARRIER_PLATFORM_H

#include "common.h"

/*
 * Class 2225.
 * Its update: UpdateCarrierPlatform.
 */
typedef struct CarrierVars {
    /* 0x00 */ f32 bob_phase;
    /* 0x04 */ f32 bob_offset;
    /* 0x08 */ f32 sway_phase;
    /* 0x0C */ f32 tilt_phase;
    /* 0x10 */ s32 platform;
    /* 0x14 */ s32 passenger;
    /* 0x18 */ s32 destination;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 path;
    /* 0x24 */ s32 flags;
    /* 0x28 */ f32 rise_time;
    /* 0x2C */ f32 fall_time;
    /* 0x30 */ f32 rise;
    /* 0x34 */ s32 motion_state;
    /* 0x38 */ s32 motion_timer;
    /* 0x3C */ f32 base_z;
    /* 0x40 */ f32 min_rise;
    /* 0x44 */ f32 max_rise;
    /* 0x48 */ f32 min_wait;
    /* 0x4C */ f32 max_wait;
    /* 0x50 */ f32 spin;
    /* 0x54 */ s32 sound;
    /* 0x58 */ s32 source;
    /* 0x5C */ s32 stopped;
    /* 0x60 */ s32 idle_sound;
    /* 0x64 */ u8 pad_64[0x3C];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0x8];
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0xC];
    /* 0xBC */ s32 unk_BC;
} CarrierVars;

#endif /* PVARS_CARRIER_PLATFORM_H */
