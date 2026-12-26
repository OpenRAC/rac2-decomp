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
#include "pvars/falling_debris.h"

extern f32 g_001B1B24 __attribute__((sda));
extern void ref_L01_0041C890_00(void *, void *, void *);
extern f32 ref_L01_0041C890_01(f32, f32);
extern void ref_L01_0041C890_02(void *);

/* Moves a falling piece with gravity and spin, and finishes it when its countdown reaches zero. */
void falling_l01_debris_update(Moby *moby) {
    FallingDebrisVars *vars;
    s8 *position_ptr;
    s8 *rotation_ptr;
    s32 countdown;

    position_ptr = moby->position;
    vars = moby->pvars;
    moby->scale = moby->pclass->scale * g_001B1B24;
    vars->velocity_z = vars->velocity_z - 0.0041666668839752674103f;
    ref_L01_0041C890_00(position_ptr, position_ptr, vars);
    rotation_ptr = moby->rot;
    ref_L01_0041C890_00(rotation_ptr, rotation_ptr, vars->spin);
    moby->rot[0] = ref_L01_0041C890_01(moby->rot[0], vars->spin[0]);
    moby->rot[1] = ref_L01_0041C890_01(moby->rot[1], vars->spin[1]);
    moby->rot[2] = ref_L01_0041C890_01(moby->rot[2], vars->spin[2]);
    countdown = moby->command - 1;
    moby->command = countdown;
    if ((countdown & 0xFF) == 0) {
        ref_L01_0041C890_02(moby);
    }
}
