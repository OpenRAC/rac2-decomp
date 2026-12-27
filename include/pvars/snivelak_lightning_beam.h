#ifndef PVARS_SNIVELAK_LIGHTNING_BEAM_H
#define PVARS_SNIVELAK_LIGHTNING_BEAM_H

#include "common.h"
#include "structs/vector.h"

/*
 * Class 2043.
 * Its update: lightning_beam_update_l16.
 */
typedef struct SnivelakLightningBeamVars {
    /* 0x000 */ s32 index;
    /* 0x004 */ u8 pad_004[0x2];
    /* 0x006 */ s16 starts_on;
    /* 0x008 */ s16 unk_008;
    /* 0x00A */ s16 unk_00A;
    /* 0x00C */ u16 off_frames;
    /* 0x00E */ u8 pad_00E[0x2];
    /* 0x010 */ s16 timer;
    /* 0x012 */ s16 fade_frames;
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ u8 branch_starts[8];
    /* 0x020 */ Vec4 points[32];
    /* 0x220 */ Vec4 point_steps[32];
    /* 0x420 */ Vec4 branch_points[4][4];
    /* 0x520 */ Vec4 branch_steps[4][4];
    /* 0x620 */ s32 fade_length;
    /* 0x624 */ f32 radius;
    /* 0x628 */ s32 linked_moby;
    /* 0x62C */ s32 watched_group;
    /* 0x630 */ u8 pad_630[0x20];
    /* 0x650 */ f32 rotation[3];
    /* 0x65C */ u8 pad_65C[0x4];
    /* 0x660 */ s32 cuboid_index;
    /* 0x664 */ void *sound;
    /* 0x668 */ void *voice_owner;
    /* 0x66C */ u8 pad_66C[0x4];
} SnivelakLightningBeamVars;

typedef char SnivelakLightningBeamVarsSizeCheck[(sizeof(SnivelakLightningBeamVars) == 0x670) ? 1 : -1];

#endif /* PVARS_SNIVELAK_LIGHTNING_BEAM_H */
