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
#include "structs/lightning_bolt.h"
#include "vector_math.h"

/* The bolt that a tip belongs to. KEPT: the loop counts up the tip, not the bolt. */
#define PIECE_OF_TIP(tip) ((LightningBolt *)((s8 *)(tip) - 0x30))

extern void gfx_draw_lightning_bolt_variant_pal(s32 owner, s32 piece);
extern void gfx_draw_billboard_quad(void *position, s32 texture, s32 color, s32 blend, f32 size, f32 to_camera,
                                    f32 angle);

/* Draws the lightning bolts of an owner. One whose tip has arrived gets three flickering glows there. */
void part_draw_lightning_bolts_pal(s32 owner) {
    s32 i;
    s32 piece_address;
    f32 *tip;
    s8 *pieces;

    pieces = (s8 *)g_lightning_bolts;
    tip = ((LightningBolt *)pieces)->tip;
    piece_address = (s32)pieces;
    for (i = 0; i < LIGHTNING_BOLT_COUNT; i++) {
        if (PIECE_OF_TIP(tip)->owner == (char *)owner) {
            gfx_draw_lightning_bolt_variant_pal(owner, piece_address);
            if (PIECE_OF_TIP(tip)->travel_timer == 0) {
                gfx_draw_billboard_quad(tip, 49, 0x3F7F0000, 1, math_random_float_range(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                gfx_draw_billboard_quad(tip, 49, 0x5F7F7F7F, 1, math_random_float_range(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                gfx_draw_billboard_quad(tip, 11, 0x103F0000, 1, math_random_float_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
        tip = (f32 *)((LightningBolt *)tip + 1);
        piece_address += sizeof(LightningBolt);
    }
}
