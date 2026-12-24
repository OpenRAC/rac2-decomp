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
#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

/* One node of a trail. */
typedef struct {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ f32 size;
    /* 0x24 */ f32 second_size; /* of its second sprite */
    /* 0x28 */ f32 turn_speed;
    /* 0x2C */ f32 angle;
    /* 0x30 */ s32 max_alpha;
    /* 0x34 */ s32 alpha;
    /* 0x38 */ s32 second_color;
    /* 0x3C */ s32 timer; /* frames left */
    /* 0x40 */ s32 life; /* what timer started with */
    /* 0x44 */ Moby *owner; /* 0: the node is free */
    /* 0x48 */ u8 unk_48[8];
} TrailNode;

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x2290];
    /* 0x2290 */ Moby *moby;
} HeroState;

#define TRAIL_NODE_COUNT 128

/* FastDecTimer for a 32-bit timer. */
extern s32 math_fast_float_d(void *timer);
extern void moby_get_facing_direction(void *position, void *out);
extern TrailNode g_trail_nodes[];
extern HeroState g_hero_state;

/* Updates the trail nodes of an owner: they fade, spin and drift, and each one is removed when its time is over. */
void part_update_trail_nodes(Moby *owner)
{
    TrailNode *nodes;
    TrailNode *node;
    f32 *velocity;
    s32 *timer;
    HeroState *hero;
    s32 *node_count;
    s32 i;
    f32 drift[3];
    f32 life_left;

    i = 0;
    nodes = g_trail_nodes;
    timer = &nodes->timer;
    velocity = nodes->velocity;
    node = nodes;
    hero = &g_hero_state;
    node_count = owner->pvars;
    do {
        i++;
        if (node->owner == owner) {
            life_left = IntToFloat(node->timer);
            life_left /= IntToFloat(node->life);
            node->alpha = FloatToInt(IntToFloat(node->max_alpha) * life_left);
            node->angle = FastAddRotations(node->angle, node->turn_speed);
            FastVecAdd(node->position, node->position, velocity);
            moby_get_facing_direction(hero->moby->position, drift);
            FastVecScale(drift, drift, -0.0009f);
            FastVecAdd(velocity, velocity, drift);
            /* When its time is over the node is free again, but only once it cannot be seen. */
            if (math_fast_float_d(timer)) {
                if (node->alpha > 0) {
                    node->alpha--;
                } else {
                    node->owner = 0;
                    (*node_count)--;
                }
            }
        }
        timer = (s32 *)((TrailNode *)timer + 1);
        velocity = (f32 *)((TrailNode *)velocity + 1);
        node++;
    } while (i < TRAIL_NODE_COUNT);
}
