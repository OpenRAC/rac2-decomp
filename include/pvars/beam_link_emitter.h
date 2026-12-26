#ifndef PVARS_BEAM_LINK_EMITTER_H
#define PVARS_BEAM_LINK_EMITTER_H

#include "structs/moby_blocks.h"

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
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x2];
    /* 0x92 */ s16 timer;
    /* 0x94 */ f32 radius;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u16 unk_9C;
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ s16 unk_A0;
    /* 0xA2 */ s16 unk_A2;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x4];
} BeamLinkEmitterVars;

typedef char BeamLinkEmitterVarsSizeCheck[(sizeof(BeamLinkEmitterVars) == 0xB0) ? 1 : -1];

#endif /* PVARS_BEAM_LINK_EMITTER_H */
