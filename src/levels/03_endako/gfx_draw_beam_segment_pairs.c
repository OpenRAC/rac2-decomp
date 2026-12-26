#include "names.h"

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
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoGfxDrawVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 pad_80[0x5C];
    /* 0xDC */ s32 unk_DC;
} EndakoGfxDrawVars;

extern void ref_L03_0038AA20_00(s8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s8 g_beam_strand_points[];

/* Draws four pairs of beam or ray segments for an object, one pair per step, using values from its private data. */
void gfx_draw_beam_segment_pairs(Moby *moby) {
    EndakoGfxDrawVars *vars;
    s32 i;
    s32 table_low;
    s32 table_high;

    i = 0;
    table_low = (s32)g_beam_strand_points;
    vars = moby->pvars;
    table_high = table_low + 0x400;
    do {
        ref_L03_0038AA20_00(moby, ((vars->unk_DC + i) << 8) + table_low, vars->unk_38, vars->unk_40, vars->unk_60, vars->unk_44, vars->unk_64, vars->unk_50, vars->unk_70, vars->unk_54, vars->unk_74, 0.89999997615814208984375f);
        ref_L03_0038AA20_00(moby, ((vars->unk_DC + i) << 8) + table_high, vars->unk_38, vars->unk_48, vars->unk_68, vars->unk_4C, vars->unk_6C, vars->unk_58, vars->unk_78, vars->unk_5C, vars->unk_7C, 0.100000001490116119384765625f);
        i += 1;
    } while (i < 4);
}
