#ifndef GLOBALS_GROUND_SHADOWS_H
#define GLOBALS_GROUND_SHADOWS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_ground_shadows: part_queue_ground_shadow fills it (was g_light_records). */
typedef struct GroundShadows {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 size;
    /* 0x010 */ VecQuad normal;
} GroundShadows;

#endif
