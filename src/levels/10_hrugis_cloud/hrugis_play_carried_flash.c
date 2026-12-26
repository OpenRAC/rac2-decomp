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
typedef struct CarriedFlashVars {
    /* 0x00 */ u8 pad_00[0x2C0];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0x1C];
    /* 0x2E4 */ s32 unk_2E4;
} CarriedFlashVars;

#ifndef NULL
#define NULL 0
#endif

extern void *ref_L10_004176C0_00();
extern void ref_L10_004176C0_01(s32, s32, s8 *, s32);
extern void ref_L10_004176C0_02(s8 *, s32, s32, f32, s32, f32, f32, f32, s32, s32, s32);
extern s32 ref_L10_004176C0_03(s32, s32);

/* When the target is close enough, plays a sound and a green flash on both carried
   objects, then waits a random time before it can happen again. */
void hrugis_play_carried_flash(Moby *moby) {
    CarriedFlashVars *vars;
    s8 *target;

    vars = moby->pvars;
    target = (s8 *)ref_L10_004176C0_00();
    if (target != NULL && *(s32 *)(target + 0x120) != 0 && vars->unk_2E4 == 0) {
        ref_L10_004176C0_01(0, 0, moby, 0xF86 /* moby class 3974 */);
        ref_L10_004176C0_02(moby, 0x6000FF00, 1, 0.5f, 0, 2.0f, 0.9f, 1.3f, 0x1E, 2, vars->unk_2C0);
        ref_L10_004176C0_02(moby, 0x6000FF00, 1, 0.5f, 0, 2.0f, 0.9f, 1.3f, 0x1E, 2, vars->unk_2C4);
        vars->unk_2E4 = ref_L10_004176C0_03(0x32, 0x78);
    }
}
