#ifndef STRUCTS_SYSTEM_LOAD_LEVEL_DATA_H
#define STRUCTS_SYSTEM_LOAD_LEVEL_DATA_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    char pad00[8];
    int i8;
    char pad0C[0x84];
} SoundInstance;

typedef struct {
    Vec4 bounds;              /* 0x00 */
    unsigned short occlusion;
    short index;
    unsigned short h14;
    short h16;
    short h18;
    unsigned short h1A;
    unsigned char draw_distance;
    unsigned char class_slot;            /* class index */
    unsigned char b1E;
    unsigned char b1F;
} TieInstance;

typedef struct {
    Vec4 row[4];
} InstanceMatrix;

typedef struct {
    char pad00[0x20];
    TieInstance *first_instance;              /* 0x20 */
    char pad24[0xC];
    char *instance_data;                  /* 0x30 */
    char pad34[4];
    short h38;
    char pad3A[4];
    unsigned short instance_count;
    float scale;
    char pad44[0xC];
    Vec4 sphere;              /* 0x50: centreXYZ and radius */
} TieClass;

typedef struct {
    Vec4 bounds;              /* 0x00 */
    float draw_distance;
    char pad14[3];
    unsigned char b17;
    short index;
    unsigned char class_slot;            /* class index */
    unsigned char b1B;
    unsigned short h1C;
    unsigned short h1E;
} ShrubInstance;

typedef struct {
    char pad00[0x36];
    unsigned short h36;
    char pad38[2];
    unsigned short h3A;
    char pad3C;
    unsigned char b3D;
    char pad3E[2];
} TfragInstance;

#endif
