#ifndef STRUCTS_GAMEPLAY_THROWN_ITEM_LAUNCH_H
#define STRUCTS_GAMEPLAY_THROWN_ITEM_LAUNCH_H

#include "common.h"

/* The thrown moby's instance data. */
typedef struct {
    float velocity[4];          /* 0x00 */
    char pad10[0x34 - 0x10];
    short lifetime;             /* 0x34 */
    char pad36[0x5C - 0x36];
    int spawnFrame;             /* 0x5C: the frame counter when it was spawned */
} ThrownVars;

#endif
