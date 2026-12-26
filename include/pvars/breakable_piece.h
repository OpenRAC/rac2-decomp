#ifndef PVARS_BREAKABLE_PIECE_H
#define PVARS_BREAKABLE_PIECE_H

#include "common.h"

/*
 * Class 3341.
 * Its update: breakable_piece_update.
 */
typedef struct BreakablePieceVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} BreakablePieceVars;

typedef char BreakablePieceVarsSizeCheck[(sizeof(BreakablePieceVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_PIECE_H */
