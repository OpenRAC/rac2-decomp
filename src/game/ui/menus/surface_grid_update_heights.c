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
#include "pvars/rise_fall_moby.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s8 g_surface_grid_points[];
extern s8 g_surface_grid_noise_table[];
extern s32 IsPointInCuboid(s32 noise_ptr, s32 index);

/* Sets the height of each surface grid point from its base height plus the wave noise. */
void surface_grid_update_heights(Moby *object) {
    RiseFallMobyVars *state;
    s32 index;
    s32 flags;
    s32 row;
    s32 table_offset;
    s8 *noise_ptr;
    s8 *height_ptr;
    s8 *table_ptr;

    state = (object->pvars);
    index = (state->cuboid);
    if (index != -1 && IsPointInCuboid((s32)&g_hero.motion, index) != 0 && !(((u32)state->surface_flags) & 4)) {
        table_offset = (state->surface) << 10;
        table_ptr = (s8 *)g_surface_grid_points;
        table_ptr += 8;
        height_ptr = table_ptr + table_offset;
        noise_ptr = g_surface_grid_noise_table;
        for (index = 0; index < 0x40; index++) {
            *(f32 *)height_ptr = (state->base_z) + (state->speed);
            flags = (state->surface_flags);
            if (~flags & 0x10) {
                if ((index % 8 != 0 && index % 8 != 7) || ((flags ^ 1) & 1)) {
                    row = index / 8;
                    if ((row != 0 && row != 7) || !((state->surface_flags) & 2)) {
                        *(f32 *)height_ptr += *(f32 *)noise_ptr * (state->height_scale);
                    }
                }
            }
            noise_ptr += 0x20;
            height_ptr += 0x10;
        }
    }
}
