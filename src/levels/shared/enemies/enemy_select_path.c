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
#include "game/moby.h"
#include "pvars/trooper.h"

/* Chooses a path for the enemy to follow and returns its current point, or -1 if there is no path. */
s32 enemy_select_path(Moby *moby, s32 path_index, s32 mode) {
    TrooperVars *vars;
    s32 path_param;

    vars = moby->pvars;
    (vars->path) = path_index;
    if (path_index == -1) {
        (vars->move.path_point) = (s16) path_index;
        return -1;
    }
    path_param = path_measure_moby_against_entry(moby->position, path_index, 0.0f);
    if (path_apply_entry_to_moby(moby, path_index, mode, path_param) != 0) {
        return (vars->move.path_point);
    }
    (vars->move.path_point) = 0;
    return -1;
}
