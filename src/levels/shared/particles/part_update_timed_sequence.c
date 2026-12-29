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
#include "structs/timed_sequence.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/moby.h"
#include "pvars/damosel_group_trigger.h"

/* One entry for each scene, and aliases that are part of the object. What they are is assumed from
   part_start_timed_sequence. KEPT: declared with one word, the size that the object notes. */
extern s32 g_selected_object_vec_table[1] __attribute__((sda)); /* g_selected_object_vec_table */
extern s32 g_camera_rotation_table[1] __attribute__((sda)); /* g_camera_rotation_table */
extern s32 g_timed_sequence_intro_frames[1] __attribute__((sda));
extern s32 g_timed_sequence_hold_frames[1] __attribute__((sda));
extern void cam_set_pose_rotation(void *rotation); /* cam_set_pose_rotation */
extern void SetCamera5Mode(s32, s32);
extern void cam_set_mode_state(s32 state, s16); /* hero_set_move_state_l18 */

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
        cam_set_mode_state(0, frame);
        snd_start_mode_sound(0);
        sequence->chosen = -1;
        return;
    }
    if (intro_frames < frame) {
        SetCamera5Mode(1, 0);
    }
    cam_set_pose_position(((Vec4 *)g_selected_object_vec_table)[sequence->chosen].f);
    cam_set_pose_rotation(((Vec4 *)g_camera_rotation_table)[sequence->chosen].f);
    sequence->is_active++;
}
