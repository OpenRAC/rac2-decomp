#ifndef PVARS_TRACTOR_BEAM_H
#define PVARS_TRACTOR_BEAM_H

#include "common.h"
#include "structs/vector.h"

/*
 * Its update: tractor_beam_update, tractor_beam_update_l00.
 */
typedef struct TractorBeamVars {
    /* 0x00 */ Vec4 start;
    /* 0x10 */ Vec4 end;
    /* 0x20 */ void *target;
    /* 0x24 */ f32 length;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 timer;
    /* 0x30 */ s32 light;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s16 cooldown;
    /* 0x3A */ u8 unknown3_a[6];
    /* 0x40 */ s32 sound;
} TractorBeamVars;

#endif /* PVARS_TRACTOR_BEAM_H */
