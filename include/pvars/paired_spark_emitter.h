#ifndef PVARS_PAIRED_SPARK_EMITTER_H
#define PVARS_PAIRED_SPARK_EMITTER_H

#include "common.h"

/*
 * Class 2779.
 * Its update: UpdatePairedSparkEmitter.
 */
typedef struct PairedSparkEmitterVars {
    /* 0x00 */ f32 bob_offset;
    /* 0x04 */ f32 wobble_phase;
    /* 0x08 */ f32 wobble_turn;
    /* 0x0C */ f32 bob_phase;
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ f32 base_height;
    /* 0x2C */ u8 pad_2C[0x4];
} PairedSparkEmitterVars;

typedef char PairedSparkEmitterVarsSizeCheck[(sizeof(PairedSparkEmitterVars) == 0x30) ? 1 : -1];

#endif /* PVARS_PAIRED_SPARK_EMITTER_H */
