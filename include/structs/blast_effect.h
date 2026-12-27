#ifndef STRUCTS_BLAST_EFFECT_H
#define STRUCTS_BLAST_EFFECT_H

#include "common.h"

/*
 * The effect of a blast: one record (g_blast_effect_records) and the sprites that belong to it
 * (g_blast_pool_l00). blast_init_effect_record and AllocateOwnedEffectParticle fill them in.
 */

#define BLAST_RECORD_COUNT 1
#define BLAST_PIECE_COUNT 320

typedef struct BlastRecord {
    /* 0x00 */ f32 direction[4]; /* the caller's start vector (assumed) */
    /* 0x10 */ f32 side[4]; /* the pieces fly out along this, turned around direction */
    /* 0x20 */ f32 position[4];
    /* 0x30 */ void *owner; /* 0: the record is free */
    /* 0x34 */ s32 timer; /* new pieces come until it has run out (assumed) */
    /* 0x38 */ s32 piece_count; /* pieces that are still there */
    /* 0x3C */ f32 scale;
    /* 0x40 */ s32 kind_0_count; /* pieces of BlastPiece.kind 0 */
    /* 0x44 */ s32 kind_1_count;
    /* 0x48 */ s32 unk_48[2];
} BlastRecord;

/* Each "start", "end" pair is what the value between them goes from and to. */
typedef struct BlastPiece {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 spin_start; /* radians a frame */
    /* 0x2C */ f32 spin;
    /* 0x30 */ f32 spin_end;
    /* 0x34 */ f32 angle;
    /* 0x38 */ f32 offset_start;
    /* 0x3C */ f32 offset;
    /* 0x40 */ f32 offset_end;
    /* 0x44 */ f32 size_start;
    /* 0x48 */ f32 size;
    /* 0x4C */ f32 size_end;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 timer;
    /* 0x58 */ s32 life; /* what the timer started with */
    /* 0x5C */ s32 alpha_start;
    /* 0x60 */ s32 alpha;
    /* 0x64 */ s32 color_start; /* the colours are without alpha */
    /* 0x68 */ s32 color;
    /* 0x6C */ s32 color_end;
    /* 0x70 */ s32 unk_70; /* how it is drawn; always 2 */
    /* 0x74 */ s32 state;
    /* 0x78 */ s32 kind; /* 0 to 2 */
    /* 0x7C */ struct BlastRecord *owner; /* 0: the piece is free */
} BlastPiece;

#endif /* STRUCTS_BLAST_EFFECT_H */
