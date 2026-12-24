#include "names.h"
/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "structs/moby.h"
#include "vector_math.h"

typedef struct {
    /* 0x00 */ f32 offset[4]; /* from the hero */
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 turn; /* added to the angle each frame */
    /* 0x18 */ s32 timer; /* frames left */
    /* 0x1C */ void *owner; /* 0: the slot is free */
    /* 0x20 */ u8 unk_20[0x10];
} DebrisPiece;

#define DEBRIS_PIECE_COUNT 12
#define DEBRIS_PIECE_LIFE 37 /* frames */

/* The hero's state, as far as this file reads it. */
typedef struct {
    u8 unk_00[0x2290];
    Moby *moby; /* his own (assumed) */
} HeroState;

extern DebrisPiece g_debris_pieces[];
extern HeroState g_hero_state;

extern s32 math_fast_float_d(s32 *timer);
extern void math_apply_axis_rotation_to_quat(void *out, void *vector, void *axis, f32 angle);
extern void moby_get_facing_direction(void *position, void *out);
extern void part_claim_trail_node(void *owner, void *offset, s32 alpha);

/* Moves the debris pieces of an owner: they circle the hero's facing direction and move along it, leave a glowing
   trail that fades with their life, and are freed when it runs out. */
void part_update_debris_pieces(void *owner)
{
    f32 facing[4];
    f32 trail_offset[4];
    f32 time_left;
    f32 life_ratio;
    s32 *timer; /* KEPT: the timer of the piece, stepped on its own; piece->timer changes the bytes. */
    DebrisPiece *pieces;
    DebrisPiece *piece;
    HeroState *hero;

    pieces = g_debris_pieces;
    timer = &pieces->timer;
    piece = pieces;
    hero = &g_hero_state;
    do {
        if (piece->owner == owner) {
            moby_get_facing_direction(hero->moby->position, facing);
            time_left = IntToFloat(piece->timer);
            life_ratio = time_left / IntToFloat(DEBRIS_PIECE_LIFE);
            math_apply_axis_rotation_to_quat(trail_offset, piece->offset, facing, piece->angle);
            part_claim_trail_node(owner, trail_offset, FloatToInt(life_ratio * 128.0f));
            piece->angle = FastAddRotations(piece->angle, piece->turn);
            vec_scale_to_length(facing, facing, 0.04f);
            FastVecAdd(piece->offset, piece->offset, facing);
            if (math_fast_float_d(timer)) {
                piece->owner = 0;
            }
        }
        piece++;
        timer += sizeof(DebrisPiece) / sizeof(s32);
        /* KEPT: the addresses are compared as signed numbers. */
    } while ((s32)piece < (s32)&pieces[DEBRIS_PIECE_COUNT]);
}
