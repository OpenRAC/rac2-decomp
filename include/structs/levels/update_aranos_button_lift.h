#ifndef STRUCTS_LEVELS_UPDATE_ARANOS_BUTTON_LIFT_H
#define STRUCTS_LEVELS_UPDATE_ARANOS_BUTTON_LIFT_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    char pad00[0x10];
    int f10;
} LiftModel;

typedef struct LiftMoby {
    char pad00[0x10];
    Vec4 position;
    unsigned char state;
    char pad21[3];
    LiftModel *model;
    char pad28[8];
    char f30;
    char f31;
    short f32;
    char pad34[4];
    long long f38;
    char pad40[0x28];
    struct LiftContext *ctx;
    char pad6C[0xC];
    unsigned int colour;
    char pad7C[0x1C];
    int f98;
    char pad9C[0x54];
    Vec4 rotation;
} LiftMoby;

/* The per-object context: state 3 descends to bottomHeight, state 2 climbs back to topHeight. */
typedef struct LiftContext {
    char pad00[0x20];
    char mover[0x3C];
    int flags;
    Vec4 home;
    char pad70[0x10];
    int atBottom;
    int travelFrames;
    int soundHandle;
    float otherHeight;
    int startsAtBottom;
    float topHeight;
    float bottomHeight;
    LiftMoby *child;
    float blinkPhase;
    int fA4;
    char smoothing[8];
} LiftContext;

#endif
