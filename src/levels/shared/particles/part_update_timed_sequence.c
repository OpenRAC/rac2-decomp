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
#include "structs/timed_sequence.h"
#include "pvars/damosel_group_trigger.h"

typedef f32 Vec4[4];

/* One entry for each scene, and aliases that are part of the object. What they are is assumed from
   part_start_timed_sequence. KEPT: declared with one word, the size that the object notes. */
extern s32 ref_L18_003F9EF0_00[1] __attribute__((sda)); /* g_selected_object_vec_table */
extern s32 ref_L18_003F9EF0_01[1] __attribute__((sda)); /* g_camera_rotation_table */
extern s32 g_timed_sequence_intro_frames[1] __attribute__((sda));
extern s32 g_timed_sequence_hold_frames[1] __attribute__((sda));
extern void ref_L18_003F9EF0_04(s32); /* gives the camera back (assumed) */
extern void ref_L18_003F9EF0_05(void *vector); /* object_copy_vector_to_selected */
extern void ref_L18_003F9EF0_06(void *rotation); /* cam_set_state_rotation */
extern void ref_L18_003F9EF0_07(s32, s32);
extern void ref_L18_003F9EF0_08(s32 state, s16); /* hero_l18_set_move_state */

/* Runs the scene for one frame, and ends it when its time is up. */
void part_update_timed_sequence(Moby *moby)
{
    s16 frame;
    s32 scene;
    s32 hold_frames;
    s32 intro_frames;
    DamoselGroupTriggerVars *sequence;

    sequence = moby->pvars;
    frame = sequence->is_active;
    scene = sequence->chosen;
    intro_frames = g_timed_sequence_intro_frames[scene];
    hold_frames = g_timed_sequence_hold_frames[scene];

    if ((intro_frames + hold_frames) < frame) {
        sequence->is_active = 0;
        ref_L18_003F9EF0_08(0, frame);
        ref_L18_003F9EF0_04(0);
        sequence->chosen = -1;
        return;
    }
    if (intro_frames < frame) {
        ref_L18_003F9EF0_07(1, 0);
    }
    ref_L18_003F9EF0_05(((Vec4 *)ref_L18_003F9EF0_00)[sequence->chosen]);
    ref_L18_003F9EF0_06(((Vec4 *)ref_L18_003F9EF0_01)[sequence->chosen]);
    sequence->is_active++;
}
