#ifndef STRUCTS_GAMEPLAY_INITIALIZE_LEVEL_RUNTIME_H
#define STRUCTS_GAMEPLAY_INITIALIZE_LEVEL_RUNTIME_H

#include "common.h"

typedef struct {
    char pad[0x2c0];
    int x, y;
    float time;
    char gap[0x1fc4];
    int flag;
} LoadEngine;

typedef struct {
    int texture, data, textureCount, textureInfo;
    int mobyCount, mobys, classCount, classes;
    int partCount, parts, pointCount, points;
    int classData, partData, textureData, partInfo;
    int unknown40, unknown44, sky;
    int unknown4c, unknown50, unknown54, unknown58, unknown5c, unknown60;
    int sound[5];
} ArchiveHeader;

typedef struct {
    int offset;
    unsigned short dimension, pad6;
    int pad8[2];
} TextureRecord;

typedef struct {
    int offset, id, special, padC;
    char map[16];
} MobyRecord;

typedef struct {
    char pad[0x28];
    int left, right;
} BankVolume;

#endif
