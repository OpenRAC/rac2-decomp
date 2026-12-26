#ifndef PVARS_SPACE_H
#define PVARS_SPACE_H

#include "common.h"

/*
 * Class 2399.
 * Its update: space_spawn_enemy_wave.
 */
typedef struct SpaceVars {
    /* 0x00 */ s32 start_point;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 first_count;
    /* 0x0C */ s16 second_count;
    /* 0x0E */ s16 third_count;
} SpaceVars;

typedef char SpaceVarsSizeCheck[(sizeof(SpaceVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPACE_H */
