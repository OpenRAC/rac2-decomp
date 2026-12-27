#ifndef STRUCTS_ENEMIES_UPDATE_HELD_BOT_H
#define STRUCTS_ENEMIES_UPDATE_HELD_BOT_H

#include "common.h"
#include "structs/vector.h"

typedef struct MobyData {
    char pad00[0x10];
    Vec4 pos;                 /* 0x10 */
    unsigned char state;          /* 0x20 */
    char pad21[3];
    char *pClass;                 /* 0x24 */
    char pad28[0xC];
    unsigned short flags;         /* 0x34 */
    char pad36[0xC];
    unsigned char b42;            /* 0x42 */
    unsigned char b43;            /* 0x43 */
    char pad44[0x1C];
    unsigned char b60;            /* 0x60 */
    char pad61[7];
    struct UpdateHeldBotVars *vars;       /* 0x68 */
    char pad6C[0x2C];
    int collData;                 /* 0x98 */
    char pad9C[0xC];
    unsigned char bA8;            /* 0xA8 */
    char padA9;
    short oClass;                 /* 0xAA */
    char padAC[0x10];
    unsigned char bBC;            /* 0xBC */
    char padBD[3];
    char matrix[0x30];            /* 0xC0 */
    float rot[4];                 /* 0xF0 */
} MobyData;

typedef struct UpdateHeldBotVars {
    Vec4 vel;                 /* 0x00: vel.f[2] is the vertical speed */
    char pad10[0x20];
    MobyData *owner;             /* 0x30 */
    short timer34;                /* 0x34 */
    short s36;                    /* 0x36 */
    char pad38[8];
    float pull;                   /* 0x40 */
    char pad44[4];
    short timer48;                /* 0x48 */
    char pad4A[2];
    MobyData *ground;            /* 0x4C */
    short inWater;                /* 0x50 */
    short bob;                    /* 0x52 */
    MobyData *target;            /* 0x54 */
    int timer58;                  /* 0x58 */
    int i5C;                      /* 0x5C */
    float f60;                    /* 0x60 */
    float f64;                    /* 0x64 */
    int sound;                    /* 0x68 */
    float amp;                    /* 0x6C */
    float phase;                  /* 0x70 */
    int frame;                    /* 0x74 */
    int i78;                      /* 0x78 */
} UpdateHeldBotVars;

/* Sound state has a 0x70-byte header followed by 52 0x70-byte voices. */
typedef struct {
    unsigned int handle;
    unsigned char active;
    char unknown05[0x13];
    MobyData *owner;
    char unknown1C[0x54];
} Slot __attribute__((aligned(16)));

typedef struct {
    char header[0x70];
    Slot slots[52];
} SoundVoiceTable;

/* Four per-kind rates, 4-byte aligned: copied with unaligned doubleword moves. */
typedef struct {
    float v[4];
} RatesAE900;

#endif
