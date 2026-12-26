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
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusJointQueryVars {
    /* 0x00 */ u8 pad_00[0x35];
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 pad_36[0x3E2];
    /* 0x418 */ s32 unk_418;
} SiberiusJointQueryVars;


extern void ref_L07_003F8BB0_00(s32, s32, s8 *);
extern void ref_L07_003F8BB0_01(s8 *, s32, VecQuad *);
extern void ref_L07_003F8BB0_02(s8 *, VecQuad *);
extern void ref_L07_003F8BB0_03(s8 *, s32, VecQuad *, VecQuad *, f32);

/* Looks up a joint position and direction on the object and passes them, with the target and a power value, to an effect routine. */
void joint_query_pose_effect(Moby *moby) {
    VecQuad joint_pos;
    VecQuad joint_dir;
    SiberiusJointQueryVars *vars;

    vars = moby->pvars;
    ref_L07_003F8BB0_00(3, 0, moby);
    ref_L07_003F8BB0_01(moby, 0, &joint_pos);
    ref_L07_003F8BB0_02(moby, &joint_dir);
    ref_L07_003F8BB0_03(moby, vars->unk_418, &joint_pos, &joint_dir, (f32)vars->unk_35);
}
