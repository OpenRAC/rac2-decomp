#ifndef GLOBALS_MATRIXGP_H
#define GLOBALS_MATRIXGP_H
#include "common.h"

/* The record of g_water_wave_matrix, matrixGP. */
typedef struct Matrixgp {
    /* 0x000 */ f32 rows[4][4];
} Matrixgp;

#endif
