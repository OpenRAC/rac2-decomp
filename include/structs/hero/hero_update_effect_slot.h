#ifndef STRUCTS_HERO_HERO_UPDATE_EFFECT_SLOT_H
#define STRUCTS_HERO_HERO_UPDATE_EFFECT_SLOT_H

#include "common.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Counts;

typedef struct {
    char pad0[5];
    unsigned char flags;
    char pad6[2];
    float fade;
    char padC[0x21 - 0xC];
    unsigned char state;
    char pad22[0x28 - 0x22];
    float unk28;
} Effect;

#endif
