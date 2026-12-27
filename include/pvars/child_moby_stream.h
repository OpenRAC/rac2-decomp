#ifndef PVARS_CHILD_MOBY_STREAM_H
#define PVARS_CHILD_MOBY_STREAM_H

#include "common.h"

struct Moby;

/*
 * Class 1140 (MOBY_CLASS_HOVERBOARD_BOOST_PAD), 3311 (MOBY_CLASS_CHILD_MOBY_STREAM).
 * Its update: UpdateChildMobyStream.
 */
typedef struct ChildMobyStreamVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ struct Moby *children[5]; /* 0x04 */
    /* 0x18 */ f32 offsets[5]; /* 0x18: each child's distance along the forward axis */
} ChildMobyStreamVars;

#endif /* PVARS_CHILD_MOBY_STREAM_H */
