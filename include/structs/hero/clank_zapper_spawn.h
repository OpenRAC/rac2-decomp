#ifndef STRUCTS_HERO_CLANK_ZAPPER_SPAWN_H
#define STRUCTS_HERO_CLANK_ZAPPER_SPAWN_H

#include "common.h"

typedef struct {
    char pad[0x10];
    f32 f10;
    char pad14[0xA];
    u16 flags;
} ClankZapperLink;

#endif
