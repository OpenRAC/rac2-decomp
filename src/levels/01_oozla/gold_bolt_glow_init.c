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
#include "pvars/gold_bolt4688.h"
#include "structs/moby.h"
#include "vector_math.h"

/* Sets up the gold bolt glow values and brightness steps. */
void gold_bolt_glow_init(Moby *moby) {
    GoldBolt4688Vars *vars  = moby->pvars;
    f32 *value_ptr  = (f32 *)vars->phases;
    s32 count  = 3;
    s32 *slot_ptr ;
    s32 brightness ;

    do {
        count--;
        *value_ptr = (f32)math_random_int_below(0xFF);
        value_ptr++;
    } while (count >= 0);

    vars->ring_speeds[0] = -1.0f;
    count = 3;
    vars->ring_speeds[1] = -2.25f;
    slot_ptr = (s32 *)(&vars->effect);
    vars->ring_speeds[2] = 1.25f;
    brightness = 0xFF;
    vars->ring_speeds[3] = 2.5f;

    do {
        *slot_ptr = brightness;
        count--;
        slot_ptr--;
        brightness -= 0x40;
    } while (count >= 0);

    *(volatile f32 *)(&vars->ring_sizes[3]) = 2.5f;
    *(volatile f32 *)(&vars->ring_sizes[2]) = 3.0f;
    *(volatile f32 *)(&vars->ring_sizes[0]) = 2.5f;
    *(volatile f32 *)(&vars->ring_sizes[1]) = 3.0f;
}
