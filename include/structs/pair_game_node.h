#ifndef STRUCTS_PAIR_GAME_NODE_H
#define STRUCTS_PAIR_GAME_NODE_H

#include "common.h"

/* One of the two objects of the pair game. */

typedef struct PairGameNode {
    char pad0[0x8];
    int f08;
    int f0C;
    char pad1[0x24 - 0x10];
    int f24;
    int f28;
    int f2C;
    unsigned char f30;
    char pad2[0x40 - 0x31];
    int f40;
    char pad3[0x68 - 0x44];
    void *f68;
    char pad4[0xB8 - 0x6C];
    int fB8;
    unsigned char fBC;
} PairGameNode;

#endif
