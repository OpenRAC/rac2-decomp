#ifndef GLOBALS_JOBA_LIGHTS_H
#define GLOBALS_JOBA_LIGHTS_H
#include "common.h"

/* One entry of g_tie_matrix_table_l11: JobaLight array. */
typedef struct JobaLights {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ f32 pos[2];
    /* 0x038 */ f32 height;
    /* 0x03C */ u8 pad_03C[0x4];
} JobaLights;

#endif
