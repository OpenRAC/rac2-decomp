#include "common.h"
#include "structs/water_pool.h"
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

extern s32 ref_L04_003A0008_literal_0;
extern void water_update_ripple_patches_2(void *patches, void *count, void *arg2, f32 arg3);
extern void water_update_active_patches(void);
extern s32 g_water_ripple_blend_current_row;
extern s32 g_water_ripple_blend_previous_row;
extern s32 g_water_ripple_display_row;
extern f32 g_water_ripple_blend_phase __attribute__((sda));

/* Advances the water ripple animation by one step and blends the patches. */
void water_advance_ripple_step(PoolTile *tiles, s32 count) {
    f32 step = *(f32*)(&ref_L04_003A0008_literal_0);

    if ((1.0f - step) <= g_water_ripple_blend_phase) {
        g_water_ripple_blend_phase = step;
        water_update_active_patches();
        g_water_ripple_display_row = g_water_ripple_blend_previous_row;
    } else {
        g_water_ripple_display_row = 2;
        if (count > 0) {
            PoolTile *tile = tiles;
            s32 remaining = count;
            do {
                if (tile->blocks != 0) {
                    water_update_ripple_patches_2(
                        tile->height[g_water_ripple_display_row],
                        tile->height[g_water_ripple_blend_previous_row],
                        tile->height[g_water_ripple_blend_current_row],
                        g_water_ripple_blend_phase);
                }
                remaining -= 1;
                tile++;
            } while (remaining != 0);
        }
    }
    g_water_ripple_blend_phase += *(f32*)(&ref_L04_003A0008_literal_0);
}
