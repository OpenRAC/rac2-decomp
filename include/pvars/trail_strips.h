#ifndef PVARS_TRAIL_STRIPS_H
#define PVARS_TRAIL_STRIPS_H

#include "common.h"
#include "structs/vector.h"

/*
 * Its update: UpdateTrailStrips.
 */
typedef struct TrailStripsVars {
    /* 0x00 */ Vec4 basis[3];
    /* 0x30 */ Vec4 position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ f32 phase;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s16 kind;
} TrailStripsVars;

#endif /* PVARS_TRAIL_STRIPS_H */
