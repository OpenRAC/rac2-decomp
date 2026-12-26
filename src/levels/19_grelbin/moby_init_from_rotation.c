#include "common.h"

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
#include "pvars/hud_display.h"
#include "structs/moby.h"

extern double __extendsfdf2(float value);
extern double math_sqrt_with_errno(double value);
extern double __muldf3(double a, double b);
extern double __divdf3(double a, double b);
extern float __truncdfsf2(double value);
extern void ref_L19_0041C3D8_00(void *, s32, s32);

/* On its first frame, works out a value from the object's turn and stores it in the object's data, then moves to state 1. */
void moby_init_from_rotation(Moby *moby) {
    HudDisplayVars *vars;
    double size;

    vars = (moby->pvars);
    if ((moby->state) == 0) {
        size = __extendsfdf2(moby->bsphere[3]);
        vars->width = __truncdfsf2(__divdf3(size, __muldf3(math_sqrt_with_errno(2.0), 1024.0)));
        ref_L19_0041C3D8_00(moby, 1, -1);
    }
}
