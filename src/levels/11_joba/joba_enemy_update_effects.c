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
#include "pvars/arachnoid.h"
#include "structs/moby.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/animation.h"

extern void joba_beams_update(void);
extern f32 g_joba_enemy_cheat_head_scale __attribute__((sda));
extern u8 joba_beams_draw[];
extern u8 UpdateJobaFourFramePoses[];

/* Runs the enemy's effect and sound helpers each frame, sets them up once, and counts up
   its small frame counters. */
void joba_enemy_update_effects(Moby *moby) {
    ArachnoidVars *vars = moby->pvars;
    s32 *state = (s32 *)((u8 *)vars + 0x28C);
    s8 *counter;
    void *call_buffer;
    s32 countdown;
    u16 frame_count;

    joba_beams_update();
    gfx_add_draw_callback_third(joba_beams_draw, moby);
    gfx_add_draw_callback_third(UpdateJobaFourFramePoses, moby);
    gfx_update_color_fade(moby, &vars->hit_info);

    if (vars->hit_info == 0) {
        if (*state != 0) {
            counter = (u8 *)vars + 0x274;
            goto loop_setup;
        }
        set_moby_color(moby,
                      vars->unk_280,
                      vars->unk_284,
                      vars->unk_288);
        *state = 1;
    } else {
        *state = 0;
    }
    counter = (u8 *)vars + 0x274;
loop_setup:
    call_buffer = (u8 *)vars + 0x2A0;
    countdown = 1;
    do {
        if (*(s16 *)counter < 0x7FFF) {
            *(s16 *)counter = (u16)*(s16 *)counter + 1;
        }
        countdown--;
        counter += 2;
    } while (countdown >= 0);

    frame_count = moby->state_time;
    if (frame_count <= 0xFFFE) {
        moby->state_time = frame_count + 1;
    }
    joint_turn_set_cheat_scale(moby, call_buffer, 0xC, 1, g_joba_enemy_cheat_head_scale);
}
