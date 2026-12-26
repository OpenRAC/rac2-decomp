#ifndef PVARS_SNIVELAK_LIGHTNING_BEAM_H
#define PVARS_SNIVELAK_LIGHTNING_BEAM_H

#include "common.h"

/*
 * Class 2043.
 * Its update: lightning_l16_beam_update.
 */
typedef struct SnivelakLightningBeamVars {
    /* 0x000 */ u8 pad_000[0x6];
    /* 0x006 */ s16 starts_on;
    /* 0x008 */ s16 unk_008;
    /* 0x00A */ s16 unk_00A;
    /* 0x00C */ u16 off_frames;
    /* 0x00E */ u8 pad_00E[0x2];
    /* 0x010 */ s16 timer;
    /* 0x012 */ s16 on_frames;
    /* 0x014 */ u8 pad_014[0x610];
    /* 0x624 */ f32 unk_624;
    /* 0x628 */ s32 linked_moby;
    /* 0x62C */ s32 watched_group;
    /* 0x630 */ u8 pad_630[0x30];
    /* 0x660 */ s32 cuboid_index;
    /* 0x664 */ void *sound;
    /* 0x668 */ void *voice_owner;
    /* 0x66C */ u8 pad_66C[0x4];
} SnivelakLightningBeamVars;

typedef char SnivelakLightningBeamVarsSizeCheck[(sizeof(SnivelakLightningBeamVars) == 0x670) ? 1 : -1];

#endif /* PVARS_SNIVELAK_LIGHTNING_BEAM_H */
