#include "common.h"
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
#include "game/moby.h"
#include "pvars/museum_effect.h"

extern f32 g_museum_effect_camera_distance __attribute__((sda));
extern s8 g_museum_effect_camera_basis[];

/* Updates the helper effect object this object owns and runs the effect's own update callback if it has one. */
void museum_effect_holder_update(Moby *moby) {
    MuseumEffectVars *vars;
    Moby *effect;
    Moby *holder;
    s32 effect_pos;
    s8 *table;

    table = g_museum_effect_camera_basis;
    vars = moby->pvars;
    effect = vars->holder;
    effect_pos = (s32)effect->position;
    vec_scale_to_length(effect_pos, table, g_museum_effect_camera_distance);
    FastVecAdd(effect_pos, effect_pos, table - 0x230);
    if ((void *)effect->update != 0) {
        holder = vars->holder;
        ((void (*)(s8 *))holder->update)((signed char *)effect);
    }
    refresh_moby_spatial_bounds(vars->holder);
}
