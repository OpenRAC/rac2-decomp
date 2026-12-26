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
typedef struct MobyDrawVars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} MobyDrawVars;

extern void ref_L00_0040B330_00(void *, void *);
extern void ref_L00_0040B330_01(void *, s32);
extern void ref_L00_0040B330_02(void *, s32, f32, s32, s32, f32);
extern s32 g_moby_glow_beam_color __attribute__((sda));
extern s8 g_moby_glow_beam_paths[];

/* Draws the object's glow: a quad at its position and a tapered beam along the path its private data picks. */
void moby_draw_glow_beam(Moby *moby) {
    s8 beam_origin[0x10];
    MobyDrawVars *vars;

    vars = moby->pvars;
    ref_L00_0040B330_00(moby, beam_origin);
    ref_L00_0040B330_01(beam_origin, g_moby_glow_beam_color);
    ref_L00_0040B330_02(beam_origin, (vars->unk_2C << 6) + (s32)g_moby_glow_beam_paths, 0.0f, g_moby_glow_beam_color, 4, 0.25f);
}
