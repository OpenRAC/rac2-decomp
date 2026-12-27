#include "common.h"
#include "units.h"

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
#include "structs/hero.h"
#include "vector_math.h"

extern f32 g_weapon_arc_throw_speed __attribute__((sda));
extern f32 g_weapon_arc_throw_max_distance __attribute__((sda));
extern f32 g_weapon_arc_throw_min_distance __attribute__((sda));
extern f32 g_weapon_arc_throw_gravity __attribute__((sda));
extern void *SelectBestEligibleTarget(s32, s32, s32, s32, f32, f32, f32, f32);
extern void CalculateAimedLaunchVelocity(s32, s32, s32, s32, f32, f32, f32, f32);

/* Tries to throw something in an arc away from the camera and, if that fails, tilts the vector a little. */
s32 weapon_throw_along_camera_arc(s32 object, s32 out_vector, s32 unused, s32 flags) {
    s32 camera_up;
    s32 result;

    result = SelectBestEligibleTarget((s32)g_hero.moby + 0xC0, 5, 0, flags, g_weapon_arc_throw_max_distance, g_hero.motion.rot[2], 0.3926991f, 0.3926991f);
    CalculateAimedLaunchVelocity(out_vector, object + 0x10, result, 0, g_weapon_arc_throw_min_distance, math_random_float_range(g_weapon_arc_throw_min_distance, g_weapon_arc_throw_max_distance), g_weapon_arc_throw_speed * PER_SEC(1), g_weapon_arc_throw_gravity * PER_SEC_SQ(1));
    if (result == 0) {
        camera_up = (s32)g_hero.moby + 0xE0;
        math_apply_axis_rotation_to_quat(out_vector, out_vector, camera_up, math_random_float_range(-0.19634955f, 0.19634955f));
    }
    return result;
}
