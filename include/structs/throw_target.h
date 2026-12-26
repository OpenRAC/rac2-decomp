#ifndef STRUCTS_THROW_TARGET_H
#define STRUCTS_THROW_TARGET_H

#include "common.h"

/* Where a thrown shot will land. The weapons that throw something keep it at the start of their private data, and
   part_draw_spinning_billboard_pair draws the marker there. */
typedef struct ThrowTarget {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 normal[4]; /* of the ground */
    /* 0x20 */ f32 time; /* of the flight */
    /* 0x24 */ s32 will_hit; /* 0: there is no ground in range */
} ThrowTarget;

#endif /* STRUCTS_THROW_TARGET_H */
