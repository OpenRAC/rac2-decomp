#ifndef GLOBALS_MAP_COEFFICIENT_TABLE2_H
#define GLOBALS_MAP_COEFFICIENT_TABLE2_H
#include "common.h"

/* One entry of D_001A9428_gp, D_001A94E8_gp, g_map_coefficient_table_2: Quad16 per level index. */
typedef struct MapCoefficientTable2 {
    /* 0x000 */ f32 offset_x;
    /* 0x004 */ f32 scale_x;
    /* 0x008 */ f32 offset_y;
    /* 0x00C */ f32 scale_y;
} MapCoefficientTable2;

#endif
