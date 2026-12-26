#ifndef PVARS_TETRABOMB_GUN_H
#define PVARS_TETRABOMB_GUN_H

#include "common.h"

/*
 * Class 3631 (MOBY_CLASS_TETRABOMB_GUN).
 * Its update: tetrabomb_gun_update.
 */
typedef struct TetrabombGunVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 delay;
    /* 0x06 */ s16 repeat;
} TetrabombGunVars;

#endif /* PVARS_TETRABOMB_GUN_H */
