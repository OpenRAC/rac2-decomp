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
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JammingCreatureTickVars {
    /* 0x00 */ u8 pad_00[0x27C];
    /* 0x27C */ f32 angle;
} JammingCreatureTickVars;

extern s8 ref_L26_003DC048_00[];
extern void ref_L26_003DC048_01(s8 *);
extern void ref_L26_003DC048_02(s8 *, s8 *);
extern f32 ref_L26_003DC048_03(f32, f32);
extern void ref_L26_003DC048_04(s8 *, s8 *, s32, s8 *, f32);

/* Counts down two timers, eases a turning angle towards its goal and keeps the age counter going up. */
void creature_tick_timers(Moby *moby) {
    JammingCreatureTickVars *vars;
    f32 angle;
    u16 age;

    vars = moby->pvars;
    ref_L26_003DC048_01((s8 *)vars + 0x220);
    ref_L26_003DC048_01((s8 *)vars + 0x222);
    ref_L26_003DC048_02(moby, (s8 *)vars + 0x278);
    if (moby->behavior == 2) {
        angle = ref_L26_003DC048_03(vars->angle, 0.209439546f);
        vars->angle = angle;
        ref_L26_003DC048_04(moby, (s8 *)vars + 0x270, 1, ref_L26_003DC048_00, angle);
    } else {
        angle = ref_L26_003DC048_03(vars->angle, 0.0116355307f);
        vars->angle = angle;
        ref_L26_003DC048_04(moby, (s8 *)vars + 0x270, 0, ref_L26_003DC048_00, angle);
    }
    age = moby->state_time;
    if (age <= 0xFFFE) {
        moby->state_time = age + 1;
    }
}
