#ifndef STRUCTS_PARTICLE_DATA_H
#define STRUCTS_PARTICLE_DATA_H

#include "common.h"

/* From rac1-decomp (include/structs/particle_data.h, GPL-3.0): only what the code here uses. */

/* PART_TYPE_TUMBLING */
typedef struct TumblingData {
    Vec4f vel; /* 0x00 */
    f32 inv_half_life; /* 0x10: 2 / its life */
    s32 color_start; /* 0x14: also at the end: without alpha */
    s32 color_middle; /* 0x18 */
    s8 spin_speed; /* 0x1C */
} TumblingData;

#endif /* STRUCTS_PARTICLE_DATA_H */
