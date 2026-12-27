#ifndef STRUCTS_PARTICLE_BURST_H
#define STRUCTS_PARTICLE_BURST_H

#include "common.h"

/* The settings of a burst of particles, and what every particle of it gets. */

typedef struct BurstPayload {
    u8 pad00[4];
    int kind;
    u8 pad08[2];
    u8 alpha, fade;
    u8 pad0C[0x10];
    float size;
} BurstPayload;

typedef struct BurstSettings {
    u8 pad00[0x14];
    float scale;
    u8 pad18[8];
    int count20, count24, count28, count2C, count30, enabled34;
} BurstSettings;

#endif
