#ifndef PVARS_BEAM_LINK_EMITTER_H
#define PVARS_BEAM_LINK_EMITTER_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum BeamLinkEmitterBehavior {
    BEAM_EMITTER_IS_CALM = 1,
    BEAM_EMITTER_FIGHTS = 2
};

/* Moby.state */
enum BeamLinkEmitterState {
    BEAM_EMITTER_WAITS = 1,
    BEAM_EMITTER_OPENS = 2,
    BEAM_EMITTER_HAS_FIRED = 3,
    BEAM_EMITTER_CLOSES = 4,
    BEAM_EMITTER_IS_HIT = 5,
    BEAM_EMITTER_EXPLODES = 6
};

/*
 * Class 3306.
 * Its update: UpdateBeamLinkEmitter.
 */
typedef struct BeamLinkEmitterVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ AimTarget aim;
    /* 0x70 */ u8 pad_70[0x7];
    /* 0x77 */ s8 unk_77;
    /* 0x78 */ u8 pad_78[0x8];
    /* 0x80 */ f32 max_distance;
    /* 0x84 */ u8 pad_84[0x8];
    /* 0x8C */ s32 color;
    /* 0x90 */ u8 pad_90[0x2];
    /* 0x92 */ s16 timer;
    /* 0x94 */ f32 radius;
    /* 0x98 */ f32 speed;
    /* 0x9C */ u16 on_frames;
    /* 0x9E */ u16 off_frames;
    /* 0xA0 */ s16 delay_step;
    /* 0xA2 */ s16 delay_start;
    /* 0xA4 */ s32 on_color;
    /* 0xA8 */ s32 off_color;
    /* 0xAC */ u8 pad_AC[0x4];
} BeamLinkEmitterVars;

typedef char BeamLinkEmitterVarsSizeCheck[(sizeof(BeamLinkEmitterVars) == 0xB0) ? 1 : -1];

#endif /* PVARS_BEAM_LINK_EMITTER_H */
