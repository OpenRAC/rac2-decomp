#ifndef STRUCTS_LEVELS_UPDATE_CHARGED_BLAST_H
#define STRUCTS_LEVELS_UPDATE_CHARGED_BLAST_H

#include "common.h"

typedef struct {
    char prefix[0x10];
    float inverse;
    char gap[2];
    short kind;
    int color;
} ParticleTail;

#endif
