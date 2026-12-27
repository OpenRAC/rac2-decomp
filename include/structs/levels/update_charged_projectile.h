#ifndef STRUCTS_LEVELS_UPDATE_CHARGED_PROJECTILE_H
#define STRUCTS_LEVELS_UPDATE_CHARGED_PROJECTILE_H

#include "common.h"

typedef union {
    unsigned int q __attribute__((mode(TI)));
    struct { float x,y,z,w; } f;
} V413;

typedef struct {
    float inner, outer;
    char pad[8];
    V413 position;
} Light413;

#endif
