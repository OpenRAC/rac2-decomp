#ifndef STRUCTS_ARANOS_SPARKS_H
#define STRUCTS_ARANOS_SPARKS_H

#include "common.h"
#include "structs/vector.h"

/* The sparks of Aranos and the object that makes them. */

typedef struct {
    char pad00[0x24];
    float f24;
} AranosModel;
/* The generic object these functions work on: position at 0x10, state at 0x20, context at 0x68. */
typedef struct AranosMoby {
    char pad00[0x10];
    Vec4 position;
    unsigned char state;
    char pad21[2];
    unsigned char f23;
    AranosModel *model;
    char pad28[4];
    float f2C;
    char pad30;
    unsigned char f31;
    char pad32[2];
    unsigned short flags;
    char pad36[0x2E];
    void (*hook)(void *);
    void *ctx;
    char pad6C[0x10];
    unsigned short f7C;
    char pad7E[0x1A];
    int f98;
    char pad9C[0xC];
    unsigned char fA8;
    char padA9;
    short classId;
    char padAC[0x14];
    char matrix[0x30];
    Vec4 rotation;
} AranosMoby;
/* Context of aranos_spark_burst_update's object: the sparks it spawned and their decay rates. */
typedef struct {
    AranosMoby *sparks[16];
    float decay[16];
    int hold;
    int timer;
} AranosSparkerCtx;

#endif
