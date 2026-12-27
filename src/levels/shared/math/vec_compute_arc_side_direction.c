#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"

/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 Forja contributors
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

struct Ent {
    s32 x0;
    f32 x4;
    f32 x8;
    s32 xc;
};

struct Fr {
    struct Ent e[2];
    s8 pad20[0xB0];
    s8 b0[0x10];
    s8 b1[0x10];
};

/* Works out a sideways direction for the lightning arcs from two points on a small circle. */
void vec_compute_arc_side_direction(Moby *moby, s8 *center, s8 *out_direction, f32 radius) {
    struct Fr frame;
    s32 remaining;
    f32 angle;
    f32 angle_step;
    f32 side_value;
    f32 depth_value;
    struct Ent *entry;

    angle = 0.0f;
    angle_step = (2 * PI) / IntToFloat(11);
    remaining = 1;
    entry = &frame.e[0];
    do {
        angle = FastAddRotations(angle, angle_step);
        entry->xc = 0;
        side_value = FastCos(angle) * radius;
        entry->x0 = 0;
        entry->x4 = side_value;
        depth_value = FastSin(angle);
        entry->x8 = -depth_value * radius;
        matrix_mul_vec3(entry, entry, moby->rot_rows);
        FastVecAdd(entry, entry, center);
        entry += 1;
        remaining -= 1;
    } while (remaining >= 0);
    FastVecSub(frame.b0, frame.e, center);
    FastVecSub(frame.b1, &frame.e[1], center);
    FastVecCross(out_direction, frame.b0, frame.b1);
    vec_scale_to_length(out_direction, out_direction, 1.0f);
}
