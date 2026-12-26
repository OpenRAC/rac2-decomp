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
#include "structs/hero.h"

extern f32 ref_L04_002D9780_00(void *, void *, void *, s32);
extern void ref_L04_002D9780_01(void *, f32, f32);
extern void ref_L04_002D9780_02(void *, void *, f32, f32, f32, f32);

/* Sets the hero's turn and tilt speeds for its current state, then eases the camera values toward them. */
void hero_update_turn_tilt_speeds(void) {
    Hero *hero;
    Hero *hero_a;
    Hero *hero_b;

    s32 state_b;
    s32 state_a;
    s8 *cam_block;
    s8 *hero_base;
    f32 probe_value;

    hero = &g_hero;
    if ((hero->vehicle_mode) == 0) {
        (hero->capsule_top_target) = 0.8f;
        (hero->capsule_bottom_target) = 0.7f;
        (hero->capsule_radius_target) = 0.45f;
    }
    state_b = (hero->state.control_mode);
    if (state_b == 4) {
        hero_a = &g_hero;
        if ((hero_a->takeoff_frame) < (hero_a->state_timer) && (hero_a->past_jump_apex) == 0) {
            (hero_a->capsule_bottom_target) = (hero_a->jump_capsule_bottom);
        }
    } else {
        state_a = (hero->state.current);
        if (state_a == 6) {
            (hero->capsule_bottom_target) = 0.5f;
        } else if (state_a == 4) {
            (hero->capsule_top_target) = 0.35000002f;
        } else if ((u32)(state_b - 0x11) < 2U) {
            (*(s32 *)((char *)hero + (0x25C))) = 0;
            (*(s32 *)((char *)hero + (0x258))) = 0;
        } else {
            if ((hero->on_ice_ground) != 0 && (hero->grounded_frames) != 0) {
                (hero->capsule_top_target) = 0.8f;
                (hero->capsule_bottom_target) = 0.9f;
            } else {
                hero = &g_hero;
                if ((hero->state.current) == 0x7C) {
                    (hero->capsule_radius_target) = 0.8f;
                }
            }
        }
    }
    hero_b = &g_hero;
    if ((hero_b->wall_hit) == 0 || (hero_b->state.prev_control_mode) == 0x12 || (hero_b->state.prev2_control_mode) == 0x12 || ((hero_b->vehicle_mode) == 0 && (hero_b->capsule_bottom) < 0.53f) || (hero_b->state.control_mode) == 0x11 || (hero_b->in_water) != 0 || ((probe_value = ref_L04_002D9780_00(hero_b->wall_contact_point, &hero_b->motion, hero, state_b)), ((hero_b->capsule_radius) * 0.5f) < probe_value)) {
        cam_block = &g_hero.capsule_top;
        hero_base = cam_block - 0x250;
        ref_L04_002D9780_01(cam_block, (*(f32 *)((char *)(hero_base) + (0x258))), 0.02f);
        ref_L04_002D9780_01(cam_block + 4, (*(f32 *)((char *)(hero_base) + (0x25C))), 0.02f);
        ref_L04_002D9780_02(cam_block + 0x14, cam_block + 0x18, (*(f32 *)((char *)(hero_base) + (0x260))), 0.02f, 0.3f, 0.066666670143604278564453125f);
    }
}
