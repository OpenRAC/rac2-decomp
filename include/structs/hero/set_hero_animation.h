#ifndef STRUCTS_HERO_SET_HERO_ANIMATION_H
#define STRUCTS_HERO_SET_HERO_ANIMATION_H

#include "common.h"

typedef struct {
    u8 pad0[0x10]; u8 count; u8 sound; u8 triggers;
} AnimEntry;

typedef struct {
    u8 pad[0x48];
    AnimEntry *seqs[1];
} AnimModel;

#endif
