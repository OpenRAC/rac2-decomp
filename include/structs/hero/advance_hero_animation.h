#ifndef STRUCTS_HERO_ADVANCE_HERO_ANIMATION_H
#define STRUCTS_HERO_ADVANCE_HERO_ANIMATION_H

#include "common.h"

typedef struct {
    u8 pad0[0x10]; u8 count; u8 sound; u8 triggers; u8 pad1[9]; s32 frames[1];
} AnimEntry;

typedef struct {
    u8 pad[0x48];
    AnimEntry *seqs[1];
} AnimModel;

#endif
