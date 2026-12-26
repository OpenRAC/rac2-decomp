#ifndef PVARS_OOZLA_HERO_GRABBER_H
#define PVARS_OOZLA_HERO_GRABBER_H

#include "structs/moby_blocks.h"

/*
 * Class 2590.
 * Its update: hero_grabber_update.
 */
typedef struct OozlaHeroGrabberVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ f32 grab_time;
    /* 0x54 */ u8 pad_54[0xC];
    /* 0x60 */ s32 timer_60;
    /* 0x64 */ s32 pull_frames;
    /* 0x68 */ s32 is_pulling;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ s32 timer_70;
    /* 0x74 */ f32 frame;
    /* 0x78 */ s32 rumble;
    /* 0x7C */ u8 pad_7C[0x4];
} OozlaHeroGrabberVars;

typedef char OozlaHeroGrabberVarsSizeCheck[(sizeof(OozlaHeroGrabberVars) == 0x80) ? 1 : -1];

#endif /* PVARS_OOZLA_HERO_GRABBER_H */
