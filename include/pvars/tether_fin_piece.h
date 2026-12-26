#ifndef PVARS_TETHER_FIN_PIECE_H
#define PVARS_TETHER_FIN_PIECE_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 179.
 * Its update: tether_fin_piece_update.
 */
typedef struct TetherFinPieceVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 phase;
    /* 0x08 */ Moby *owner;
    /* 0x0C */ f32 size;
} TetherFinPieceVars;

#endif /* PVARS_TETHER_FIN_PIECE_H */
