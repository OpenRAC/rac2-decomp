#ifndef PVARS_SPRING_HOLDER_H
#define PVARS_SPRING_HOLDER_H

#include "structs/moby_blocks.h"

#include "common.h"

struct Moby;

/*
 * Class 2378.
 * Its update: spring_holder_update.
 */
typedef struct SpringHolderVars {
    /* 0x000 */ s32 wall_path;
    /* 0x004 */ u8 pad_004[0x1C];
    /* 0x020 */ Manipulator parts[3];
    /* 0x0E0 */ u8 pad_0E0[0x8];
    /* 0x0E8 */ s32 velocity;
    /* 0x0EC */ u8 pad_0EC[0x4];
    /* 0x0F0 */ struct Moby *contact;
    /* 0x0F4 */ f32 hang_z;
    /* 0x0F8 */ f32 base_z;
    /* 0x0FC */ f32 length;
    /* 0x100 */ f32 stretch_speed;
    /* 0x104 */ s16 timer;
    /* 0x106 */ s16 was_released;
    /* 0x108 */ s32 slot;
    /* 0x10C */ s32 has_sound;
} SpringHolderVars;

typedef char SpringHolderVarsSizeCheck[(sizeof(SpringHolderVars) == 0x110) ? 1 : -1];

#endif /* PVARS_SPRING_HOLDER_H */
