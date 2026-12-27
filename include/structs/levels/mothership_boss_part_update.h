#ifndef STRUCTS_LEVELS_MOTHERSHIP_BOSS_PART_UPDATE_H
#define STRUCTS_LEVELS_MOTHERSHIP_BOSS_PART_UPDATE_H

#include "common.h"

typedef struct LvlSlotNode {
    char prefix[0x1c];
    struct LvlSlotNode *next;
} LvlSlotNode;

typedef struct LvlSlotCtx {
    char prefix[0x50];
    LvlSlotNode *head;
} LvlSlotCtx;

typedef struct {
    char *value;
} StatePointer;

/* The five attached objects listed at state + 0x358. */
typedef struct {
    char *entry[5];
} LinkTable;

#endif
