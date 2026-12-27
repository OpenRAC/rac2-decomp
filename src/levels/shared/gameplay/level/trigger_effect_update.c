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
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern u16 g_trigger_debris_part_count_a __attribute__((sda));
extern u16 g_trigger_debris_part_count_b __attribute__((sda));
extern s32 g_trigger_debris_mask __attribute__((sda));
extern f32 g_trigger_debris_value_a __attribute__((sda));
extern f32 g_trigger_debris_value_b __attribute__((sda));
extern f32 g_trigger_debris_value_c __attribute__((sda));
extern f32 g_trigger_debris_value_d __attribute__((sda));
extern s8 g_zero_vector;

extern void part_spawn_masked_debris(void *, s32, s8 *, s32, f32, f32, f32, f32);

/* Runs a simple trigger object: waits for the player to come close, then plays an effect and settles. */
void trigger_effect_update(Moby *moby) {
    u8 state;

    state = moby->state;
    switch (state) {
    case 0:
        moby->parts_left = g_trigger_debris_part_count_a;
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if (moby_get_hit(moby, 0x10000, 0) != 0) {
            PlayMobySound(0, 0, moby);
            part_spawn_masked_debris(moby, g_trigger_debris_mask, &g_zero_vector, 0xFF, g_trigger_debris_value_a, g_trigger_debris_value_b, g_trigger_debris_value_c, g_trigger_debris_value_d);
            moby_set_state(moby, 2, -1);
        }
        return;
    case 2:
        if (flag_set_first_pending(moby) != 0) {
            moby->parts_left = g_trigger_debris_part_count_b;
            moby_set_flag_bit(moby, 1);
            moby->ray_collision = 0xF;
        }
        break;
    }
}
