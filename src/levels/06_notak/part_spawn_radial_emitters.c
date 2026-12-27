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
#include "pvars/destructible_machine.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"

extern f32 g_radial_emitter_angles __attribute__((sda));
extern s32 g_zero_vector;
extern s32 g_radial_emitter_config;
extern void *moby_create_configured(void *, void *, s32, void *, s32, s32);

/* Sets up eight effect emitters around the object, each aimed in its own direction. */
void part_spawn_radial_emitters(Moby *moby) {
    f32 *angles;
    f32 pitch_deg;
    f32 yaw;
    s32 *handles;
    s8 *dirs;
    DestructibleMachineVars *vars;
    s32 remaining;

    angles = &g_radial_emitter_angles;
    remaining = 7;
    vars = moby->pvars;
    handles = (s32 *)vars->effects;
    dirs = vars->directions;
    do {
        remaining -= 1;
        yaw = FastNormalizeAngle(angles[0] * DEG(1));
        pitch_deg = angles[1];
        angles += 2;
        vec_build_spherical_offset(dirs, 1.0f, yaw, FastNormalizeAngle(pitch_deg * DEG(1)));
        dirs += 0x10;
        *handles = moby_create_configured(&g_zero_vector, &g_radial_emitter_config, 0x3C3C3C78, moby, 0x19, 0);
        handles += 1;
    } while (remaining >= 0);
}
