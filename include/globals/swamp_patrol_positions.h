#ifndef GLOBALS_SWAMP_PATROL_POSITIONS_H
#define GLOBALS_SWAMP_PATROL_POSITIONS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_swamp_patrol_positions, ref_L01_003D4270_00: 0x80 byte entries. */
typedef struct SwampPatrolPositions {
    /* 0x000 */ VecQuad unk_000;
    /* 0x010 */ u8 pad_010[0x20];
    /* 0x030 */ f32 position[4];
    /* 0x040 */ Vec4 inverse[4];
} SwampPatrolPositions;

#endif
