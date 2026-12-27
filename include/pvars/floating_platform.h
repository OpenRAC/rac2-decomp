#ifndef PVARS_FLOATING_PLATFORM_H
#define PVARS_FLOATING_PLATFORM_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 2849.
 * Its update: UpdateFloatingPlatform.
 */
typedef struct FloatingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ MobyRide ride;
    /* 0x90 */ f32 rotation_b[4];
    /* 0xA0 */ f32 tilt_velocity[2];
    /* 0xA8 */ u8 pad_A8[0x2];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 pad_AC[0x4];
    /* 0xB0 */ f32 start_position[4];
    /* 0xC0 */ s32 linked_moby;
    /* 0xC4 */ s32 sink_delay;
    /* 0xC8 */ struct Moby *attached;
    /* 0xCC */ u8 pad_CC[0x4];
    /* 0xD0 */ f32 bob_phase;
    /* 0xD4 */ f32 bob_speed;
    /* 0xD8 */ f32 bob_size;
    /* 0xDC */ f32 bob_offset;
} FloatingPlatformVars;

typedef char FloatingPlatformVarsSizeCheck[(sizeof(FloatingPlatformVars) == 0xE0) ? 1 : -1];

#endif /* PVARS_FLOATING_PLATFORM_H */
