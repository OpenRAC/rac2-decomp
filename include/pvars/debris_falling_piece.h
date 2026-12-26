#ifndef PVARS_DEBRIS_FALLING_PIECE_H
#define PVARS_DEBRIS_FALLING_PIECE_H

#include "common.h"

/*
 * Class 428.
 * Its update: debris_update_falling_piece.
 */
typedef struct DebrisFallingPieceVars {
    /* 0x00 */ f32 velocity_x;
    /* 0x04 */ f32 velocity_y;
    /* 0x08 */ f32 fall_speed;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ s32 life;
    /* 0x20 */ f32 min_fall;
    /* 0x24 */ s32 direction;
    /* 0x28 */ f32 yaw_speed;
    /* 0x2C */ f32 pitch_speed;
} DebrisFallingPieceVars;

#endif /* PVARS_DEBRIS_FALLING_PIECE_H */
