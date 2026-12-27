#ifndef STRUCTS_EFFECTS_UPDATE_HELD_BEAM_WEAPON_H
#define STRUCTS_EFFECTS_UPDATE_HELD_BEAM_WEAPON_H

#include "common.h"

typedef struct {
    unsigned char pad[0x38];
    int sound;
    unsigned char tail[4];
} UpdateArc;

typedef struct {
    unsigned char pad[0x30];
    int active;
    unsigned char tail[0xC];
} UpdatePoint;

typedef struct {
    unsigned char pad[0x514];
    int active;
    unsigned char tail[0x18];
} UpdateBeam;

#endif
