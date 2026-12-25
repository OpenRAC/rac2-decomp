#ifndef STRUCTS_DEBRIS_PIECE_H
#define STRUCTS_DEBRIS_PIECE_H

#include "common.h"

/* A piece that circles the hero and leaves trail nodes behind. */
typedef struct {
    /* 0x00 */ f32 offset[4]; /* from the hero */
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 turn; /* added to the angle each frame */
    /* 0x18 */ s32 timer; /* frames left */
    /* 0x1C */ void *owner; /* 0: the slot is free */
    /* 0x20 */ f32 distance; /* from the hero, at the start */
    /* 0x24 */ u8 unk_24[12];
} DebrisPiece;

#define DEBRIS_PIECE_COUNT 12
#define DEBRIS_PIECE_LIFE 37 /* frames */

extern DebrisPiece g_debris_pieces[];

#endif /* STRUCTS_DEBRIS_PIECE_H */
