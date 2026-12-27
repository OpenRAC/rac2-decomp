#ifndef STRUCTS_UI_RIPPLE_GRID_UPDATE_H
#define STRUCTS_UI_RIPPLE_GRID_UPDATE_H

#include "common.h"

typedef struct {
    float f[4];
} __attribute__((aligned(16))) L06GridVector;

typedef struct {
    L06GridVector point[4][30][20];
    L06GridVector velocity[4][30][20];
    int timer[4][30];
    float phase;
} Grid;

#endif
