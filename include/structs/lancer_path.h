#ifndef STRUCTS_LANCER_PATH_H
#define STRUCTS_LANCER_PATH_H

#include "common.h"

/* An object that follows another: its matrix and the number of the one it follows. */

typedef struct {
    float m0[4];
    float m10[4];
    float m20[4];
    float m30[4];
    char pad40[0x84 - 0x40];
    short idx;
} MobyPathVars;

#endif
