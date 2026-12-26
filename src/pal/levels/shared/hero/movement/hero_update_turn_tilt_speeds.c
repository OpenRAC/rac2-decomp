#include "common.h"
#include "pal_units.h"
/* hero_update_turn_tilt_speeds_pal, the PAL copy of hero_update_turn_tilt_speeds: the same C, where lit 0.024f becomes 0.0288f. */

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
#include "enums/hero_state.h"
#include "structs/hero.h"

extern f32 ref_L04_002D9780_00(void *, void *, void *, s32);
extern void ref_L04_002D9780_01(void *, f32, f32);
extern void ref_L04_002D9780_02(void *, void *, f32, f32, f32, f32);

/* Sets the hero's turn and tilt speeds for the current state and eases the camera block towards them (PAL: 50 Hz rate). */
void hero_update_turn_tilt_speeds_pal(void) {
    Hero *hero;

    s32 state_a;
    s32 state_b;
    s8 *camera_block;
    s8 *hero_base;
    f32 reach;

    hero = &g_hero;
    if (hero->vehicle_mode == HERO_AS_RATCHET) {
        hero->capsule_top_target = 0.8f;
        hero->capsule_bottom_target = 0.7f;
        hero->capsule_radius_target = 0.45f;
    }
    state_a = hero->state.control_mode;
    if (state_a == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer && g_hero.past_jump_apex == 0) {
            g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
        }
    } else {
        state_b = hero->state.current;
        if (state_b == HERO_STATE_FALL) {
            hero->capsule_bottom_target = 0.5f;
        } else if (state_b == HERO_STATE_CROUCH) {
            hero->capsule_top_target = PER_SEC(21);
        } else if ((u32)(state_a - 0x11) < 2U) {
            (*(s32 *)((char *)hero + 0x25C)) = 0;
            (*(s32 *)((char *)hero + 0x258)) = 0;
        } else {
            if (hero->on_ice_ground != 0 && hero->grounded_frames != 0) {
                hero->capsule_top_target = 0.8f;
                hero->capsule_bottom_target = 0.9f;
            } else {
                hero = &g_hero;
                if (hero->state.current == HERO_STATE_FREEZE_IN_WATER) {
                    hero->capsule_radius_target = 0.8f;
                }
            }
        }
    }
    if (g_hero.wall_hit == 0 || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE || g_hero.state.prev2_control_mode == 0x12 || (g_hero.vehicle_mode == HERO_AS_RATCHET && g_hero.capsule_bottom < 0.53f) || g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water != 0 || ((reach = ref_L04_002D9780_00(g_hero.wall_contact_point, &g_hero.motion, hero, state_a)), (g_hero.capsule_radius * 0.5f) < reach)) {
        camera_block = &g_hero.capsule_top;
        hero_base = camera_block - 0x250;
        ref_L04_002D9780_01(camera_block, (*(f32 *)((char *)hero_base + 0x258)), 0.024f);
        ref_L04_002D9780_01(camera_block + 4, (*(f32 *)((char *)hero_base + 0x25C)), 0.024f);
        ref_L04_002D9780_02(camera_block + 0x14, camera_block + 0x18, (*(f32 *)((char *)hero_base + 0x260)), PAL_ACCEL(0.02f), PAL_ACCEL(0.3f), PAL_SPEED(PER_SEC(4)));
    }
}
