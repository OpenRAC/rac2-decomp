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
typedef struct ShotSaveVars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} ShotSaveVars;

extern void ref_L00_003ACCF8_00(void *, void *);
extern void ref_L00_003ACCF8_01(void *, s32);
extern void ref_L00_003ACCF8_02(void *, s32, f32, s32, s32, f32);
extern s32 ref_L00_003ACCF8_03 __attribute__((sda));
extern s8 ref_L00_003ACCF8_04[];

/* Saves the shot's current position and direction into its slot of the trail table. */
void shot_save_trail_transform(Moby *moby) {
    s8 transform[0x10];
    ShotSaveVars *vars;

    vars = moby->pvars;
    ref_L00_003ACCF8_00(moby, transform);
    ref_L00_003ACCF8_01(transform, ref_L00_003ACCF8_03);
    ref_L00_003ACCF8_02(transform, (vars->unk_2C << 6) + (s32)ref_L00_003ACCF8_04, 0.0f, ref_L00_003ACCF8_03, 4, 0.25f);
}
