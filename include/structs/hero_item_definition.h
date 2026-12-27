#ifndef STRUCTS_HERO_ITEM_DEFINITION_H
#define STRUCTS_HERO_ITEM_DEFINITION_H

#include "common.h"

/* The part of an item's definition that the code for held items reads. */

typedef struct {
    char pad0[0x14];
    int object;
    int other;
    unsigned char flag;
    char pad1[0x71];
    unsigned short ammo;
    char pad2[0x50];
} HeroItemDefinition;

#endif
