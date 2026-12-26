#ifndef GLOBALS_LIGHT_MATRIX_ENTRY_H
#define GLOBALS_LIGHT_MATRIX_ENTRY_H
#include "common.h"

/* One entry of g_light_matrix_table: indexed light entries. */
typedef struct LightMatrixEntry {
    /* 0x000 */ f32 axis[3][4];
    /* 0x030 */ f32 pos[4];
} LightMatrixEntry;

#endif
