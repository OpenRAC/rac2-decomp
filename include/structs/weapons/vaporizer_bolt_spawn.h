#ifndef STRUCTS_WEAPONS_VAPORIZER_BOLT_SPAWN_H
#define STRUCTS_WEAPONS_VAPORIZER_BOLT_SPAWN_H

#include "common.h"
#include "structs/vector.h"

/* Only the measured header fields are viewed; this is not a whole-object size. */
typedef struct {
    char prefix[0x30];
    unsigned char stamp,enabled;
    short tag;
} HeaderView;

typedef struct {
    char pad00[0x10];
    int frames;
    float rate;
    short slot, id;
    char *target;
    short age, fadeFrames;
    float fadeRate;
    int mode;
    char pad2C[4];
    VecQuad velocity, origin;
} BoltState;

#endif
