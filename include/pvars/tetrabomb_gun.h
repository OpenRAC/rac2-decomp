#ifndef PVARS_TETRABOMB_GUN_H
#define PVARS_TETRABOMB_GUN_H

#include "common.h"

/*
 * Class 3631 (MOBY_CLASS_TETRABOMB_GUN).
 * Its update: tetrabomb_gun_update.
 */
typedef struct TetrabombGunVars {
    /* 0x00 */ f32 timer;
    /* 0x04 */ s16 delay;
    /* 0x06 */ s16 repeat;
    /* 0x08 */ s32 index;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ void *list[0];
} TetrabombGunVars;

#endif /* PVARS_TETRABOMB_GUN_H */
