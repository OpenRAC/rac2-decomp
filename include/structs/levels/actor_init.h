#ifndef STRUCTS_LEVELS_ACTOR_INIT_H
#define STRUCTS_LEVELS_ACTOR_INIT_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    unsigned char pad00[0x20];
    float f20;
    unsigned short h24;
    unsigned char pad26[0x28 - 0x26];
    unsigned char b28;
    unsigned char pad29[0x70 - 0x29];
    unsigned char b70;
    unsigned char b71;
    unsigned char b72;
    unsigned char pad73[0x76 - 0x73];
    unsigned char b76;
    unsigned char b77;
    unsigned char pad78[0x7C - 0x78];
    float f7C;
    float f80;
    float f84;
    float f88;
    float f8C;
    float f90;
    float f94;
    unsigned char pad98[0x9C - 0x98];
    float f9C;
    unsigned char padA0[0xA8 - 0xA0];
    int iA8;
    unsigned char padAC[0xCC - 0xAC];
    unsigned char bCC;
    unsigned char bCD;
    unsigned char bCE;
    unsigned char bCF;
    unsigned char padD0[0xD2 - 0xD0];
    unsigned char bD2;
    unsigned char bD3;
    unsigned char padD4[0x110 - 0xD4];
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    unsigned char pad124[0x13C - 0x124];
    float f13C;
    float f140;
    float f144;
    unsigned char pad148[0x14C - 0x148];
    int i14C;
    unsigned char pad150[0x158 - 0x150];
    char *p158;
    char *p15C;
    unsigned char pad160[0x200 - 0x160];
    char area200[0x400];
    char area600[0x80];
    char area680[0x90];
    VecQuad vec710;
    unsigned char pad720[0x730 - 0x720];
    int i730;
    unsigned char unknown734[4];
    int i738;
    int i73C;
    float f740;
    unsigned char pad744[0x750 - 0x744];
    int i750;
    unsigned char pad754[0x774 - 0x754];
    short h774;
    unsigned char pad776[0x77C - 0x776];
    short h77C;
} State;

#endif
