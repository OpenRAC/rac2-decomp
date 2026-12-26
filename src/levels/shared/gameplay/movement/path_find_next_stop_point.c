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
#include "pvars/path_enemy.h"
#include "structs/moby.h"

extern s32 *ref_L12_0041A578_00[];

/* Finds the next point on the route, after the given one, that is marked as a stopping point. Returns the last point if none is marked. */
s32 path_find_next_stop_point(Moby *moby, s32 start_index) {
    s32 i  = start_index + 1;
    f32 zero  = 0.0f;
    s32 **tables  = (s32 **)ref_L12_0041A578_00;
    s32 byte_offset  = (i << 4) + 0x1C;
    s8 *path;
    s32 count;
    s32 last_index;
    f32 *flag_ptr;

    path = (s8 *)tables[((PathEnemyVars *)moby->pvars)->unk_110];
    count = *(s32 *)path;
    last_index = count - 1;
    flag_ptr = (f32 *)(byte_offset + (s32)path);
loop:
    if (i >= count) {
        return last_index;
    }
    if (*flag_ptr == zero) {
        return i;
    }
    flag_ptr += 4;
    i += 1;
    goto loop;
}
