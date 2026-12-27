#include "common.h"
#include "vector_math.h"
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

extern s32 g_disturb_grid_params;
extern s32 g_surface_box_origin_y;
extern f32 g_fixed_position_size __attribute__((sda));

/* Converts a position and a size into fixed-point numbers for the renderer. */
void gfx_convert_position_to_fixed(void *pos, void *out) {
    (*(s32 *)((s8 *)out + 0)) = FloatToInt(((*(f32 *)((s8 *)pos + 0)) + *(f32*)(&g_disturb_grid_params)) * 1024.0f);
    (*(s32 *)((s8 *)out + 4)) = FloatToInt(((*(f32 *)((s8 *)pos + 4)) + *(f32*)(&g_surface_box_origin_y)) * 1024.0f);
    (*(s32 *)((s8 *)out + 8)) = FloatToInt(((*(f32 *)((s8 *)pos + 8)) - 1.0f) * 1024.0f);
    (*(s16 *)((s8 *)out + 0xC)) = FloatToInt(g_fixed_position_size * 1024.0f);
    (*(s16 *)((s8 *)out + 0xE)) = FloatToInt(g_fixed_position_size * 1024.0f);
}
