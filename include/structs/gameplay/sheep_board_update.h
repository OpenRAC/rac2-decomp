#ifndef STRUCTS_GAMEPLAY_SHEEP_BOARD_UPDATE_H
#define STRUCTS_GAMEPLAY_SHEEP_BOARD_UPDATE_H

#include "common.h"

typedef struct {
    char pad00[0x24];
    char *cls;
    char pad28[0x34 - 0x28];
    u16 flags;
} Tile;

typedef struct {
    char pad00[0x50];
    float x;
    float y;
    float pad58;
    float sway;
    char pad60[0x6C - 0x60];
    s32 liftTimer;
    s32 rounds;
    float drop;
    s32 timer;
} Board;

#endif
