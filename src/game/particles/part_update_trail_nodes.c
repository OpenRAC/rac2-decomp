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
#include "common.h"
#include "pvars/hero_lightning_burst.h"
#include "structs/moby.h"
#include "structs/trail_node.h"
#include "structs/hero.h"
#include "vector_math.h"


/* FastDecTimer for a 32-bit timer. */
extern s32 fast_dec_word_timer(void *timer);
extern void moby_get_facing_direction(void *position, void *out);

/* Updates the trail nodes of an owner: they fade, spin and drift, and each one is removed when its time is over. */
void part_update_trail_nodes(Moby *owner)
{
    TrailNode *nodes;
    TrailNode *node;
    f32 *velocity;
    s32 *timer;
    Hero *hero;
    HeroLightningBurstVars *node_count;
    s32 i;
    f32 drift[3];
    f32 life_left;

    i = 0;
    nodes = g_trail_nodes;
    timer = &nodes->timer;
    velocity = nodes->velocity;
    node = nodes;
    hero = &g_hero;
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
            if (fast_dec_word_timer(timer)) {
                if (node->alpha > 0) {
                    node->alpha--;
                } else {
                    node->owner = 0;
                    (node_count->frames)--;
                }
            }
        }
        timer = (s32 *)((TrailNode *)timer + 1);
        velocity = (f32 *)((TrailNode *)velocity + 1);
        node++;
    } while (i < TRAIL_NODE_COUNT);
}
