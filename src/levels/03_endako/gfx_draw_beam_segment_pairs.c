#include "common.h"
#include "pvars/timed_effect.h"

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
#include "structs/moby.h"

extern void gfx_draw_glow_ribbon(s8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s8 g_beam_strand_points[];

/* Draws four pairs of beam or ray segments for an object, one pair per step, using values from its private data. */
void gfx_draw_beam_segment_pairs(Moby *moby) {
    TimedEffectVars *vars;
    s32 i;
    s32 table_low;
    s32 table_high;

    i = 0;
    table_low = (s32)g_beam_strand_points;
    vars = moby->pvars;
    table_high = table_low + 0x400;
    do {
        gfx_draw_glow_ribbon(moby, ((vars->first_ribbon + i) << 8) + table_low, vars->point_count, vars->look.core_color, vars->pulse_look.core_color, vars->look.glow_color, vars->pulse_look.glow_color, vars->look.core_width, vars->pulse_look.core_width, vars->look.glow_width, vars->pulse_look.glow_width, 0.9f);
        gfx_draw_glow_ribbon(moby, ((vars->first_ribbon + i) << 8) + table_high, vars->point_count, vars->look.sway_core_color, vars->pulse_look.sway_core_color, vars->look.sway_glow_color, vars->pulse_look.sway_glow_color, vars->look.sway_core_width, vars->pulse_look.sway_core_width, vars->look.sway_glow_width, vars->pulse_look.sway_glow_width, 0.1f);
        i += 1;
    } while (i < 4);
}
