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
#include "structs/moby.h"

/* What this file reads of the moby's own data. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 size;
} BurstVars;

#define COLOR_ORANGE 0x103080
#define COLOR_GREY 0x3F3F3F

extern s32 math_random_int_range(s32 low, s32 high);
extern f32 math_random_angle(void);
extern void gfx_draw_camera_facing_sprite_b(void *position, s32 color, f32 size, s32 alpha, f32 angle, s32 texture, s32 unk_kind,
                         f32 unk_offset);

/* Draws a flickering glow at a moby in its states 0 and 1: a large orange sprite and a grey one of half its size. */
void part_spawn_bursts_at_moby(Moby *moby)
{
    f32 size_a;
    f32 size_b;
    f32 size_c;
    f32 size_d;
    s32 alpha_a;
    s32 alpha_b;
    s32 alpha_c;
    s32 alpha_d;
    u8 state;
    void *position;
    void *position2;
    BurstVars *vars;

    state = moby->state;
    vars = moby->pvars;
    /* KEPT: both cases are the same, but retail has the code twice. */
    switch (state) {
    case 0:
        position = moby->position;
        size_a = moby->scale * (vars->size * 45.0f);
        alpha_a = math_random_int_range(95, 111);
        gfx_draw_camera_facing_sprite_b(position, COLOR_ORANGE, size_a, alpha_a, math_random_angle(), 11, 2, 1.0f);
        size_b = moby->scale * (vars->size * 22.5f);
        alpha_b = math_random_int_range(111, 127);
        gfx_draw_camera_facing_sprite_b(position, COLOR_GREY, size_b, alpha_b, math_random_angle(), 11, 2, 1.0f);
        return;
    case 1:
        position2 = moby->position;
        size_c = moby->scale * (vars->size * 45.0f);
        alpha_c = math_random_int_range(95, 111);
        gfx_draw_camera_facing_sprite_b(position2, COLOR_ORANGE, size_c, alpha_c, math_random_angle(), 11, 2, 1.0f);
        size_d = moby->scale * (vars->size * 22.5f);
        alpha_d = math_random_int_range(111, 127);
        gfx_draw_camera_facing_sprite_b(position2, COLOR_GREY, size_d, alpha_d, math_random_angle(), 11, 2, 1.0f);
        return;
    }
}
