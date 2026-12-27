#ifndef STRUCTS_TRAIL_SAMPLE_H
#define STRUCTS_TRAIL_SAMPLE_H

#include "common.h"
#include "structs/vector.h"

/* One sample of a weapon trail: where it was, its four corners, and how it fades. */

typedef struct {
    Vec4 pos;            /* 0x00 */
    Vec4 a;              /* 0x10 */
    Vec4 b;              /* 0x20 */
    Vec4 c;              /* 0x30 */
    Vec4 d;              /* 0x40 */
    short flag;         /* 0x50 */
    short count;        /* 0x52 */
    float t;            /* 0x54 */
    float u;            /* 0x58 */
    float rate;         /* 0x5C */
} TrailSample;

#endif
