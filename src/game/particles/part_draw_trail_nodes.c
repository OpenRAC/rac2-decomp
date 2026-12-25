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
#include "structs/trail_node.h"

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x2290];
    /* 0x2290 */ Moby *moby;
} HeroState;

extern void FastVecAdd(void *out, void *a, void *b);
extern void gfx_draw_facing_sprite_copy(void *position, s32 color, s32 alpha, s32 texture, s32 blend, f32 size,
                                        f32 angle, f32 to_camera);
extern HeroState g_hero_state;

/* Draws every trail node of an owner as two glowing sprites, a white one and a larger, fainter one in its own
   colour. */
void part_draw_trail_nodes(Moby *owner) {
    f32 position[4];
    HeroState *hero = &g_hero_state;
    s32 i;

    for (i = 0; i < TRAIL_NODE_COUNT; i++) {
        TrailNode *node = (TrailNode *)((s32)g_trail_nodes + i * sizeof(TrailNode));

        if (node->owner == owner) {
            f32 second_size;

            FastVecAdd(position, node->position, hero->moby->position);
            gfx_draw_facing_sprite_copy(position, 0x7F7F7F, node->alpha, 49, 2, node->size, node->angle, 0.001f);
            /* KEPT: the volatile read keeps this load ahead of the other arguments. */
            second_size = *(volatile f32 *)&node->second_size;
            gfx_draw_facing_sprite_copy(position, node->second_color, node->alpha >> 1, 49, 2, second_size,
                                        node->angle, 0.001f);
        }
    }
}
