#ifndef STRUCTS_LEVELS_ENEMY_HANDLE_HIT_SPARKS_H
#define STRUCTS_LEVELS_ENEMY_HANDLE_HIT_SPARKS_H

#include "common.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemyHandleVars {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x20 */ f32 damage_ratio;
    /* 0x024 */ u8 pad_024[0x2];
    /* 0x26 */ s16 timer;
    /* 0x028 */ u8 pad_028[0x118];
    /* 0x140 */ ColorFade fade;
} DamoselEnemyHandleVars;

#endif
