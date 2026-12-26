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
typedef struct TodanoMobySyncVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} TodanoMobySyncVars;

extern s32 g_todano_frame_counter;
extern s8 ref_L12_003A6EF8_01[];
extern void ref_L12_003A6EF8_02(void *, void *, s32 *);

/* Checks a level-wide setting and, when it differs from the one this object remembers, saves
   the new one and calls a callback for the object. */
void moby_sync_level_setting(Moby *moby) {
    s32 *current;
    TodanoMobySyncVars *vars;

    if (moby->group != MOBY_NO_GROUP) {
        s32 wanted  = g_todano_frame_counter;
        vars = moby->pvars;
        if (wanted != 0) {
            current = vars->unk_08;
            if (wanted != *current) {
                *current = wanted;
                ref_L12_003A6EF8_02(ref_L12_003A6EF8_01, moby, current);
            }
        }
    }
}
