#ifndef GLOBALS_BILLBOARD_MATRIX_H
#define GLOBALS_BILLBOARD_MATRIX_H
#include "common.h"
#include "structs/vector.h"

/* The record of g_billboard_matrix: copied into billboard matrix. */
typedef struct BillboardMatrix {
    /* 0x000 */ VecQuad unk_000[4];
} BillboardMatrix;

#endif
