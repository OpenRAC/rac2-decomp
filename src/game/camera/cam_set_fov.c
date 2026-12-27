#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"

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

extern CameraSystem g_camera;

/* Sets the goal of the field of view (mode: enum CamFovMode). The two blends get there in that many
   frames, 0 at once; the spring uses the other three values. */
void cam_set_fov(s32 frames, s32 mode, f32 fov, f32 stiffness, f32 damping, f32 max_step) {
    f32 rate;

    switch (mode) {
    case CAM_FOV_SET:
        g_camera.fov_changes = 1;
        g_camera.fov_goal = fov;
        g_camera.fov_mode = CAM_FOV_SET;
        return;
    case CAM_FOV_LINEAR:
    case CAM_FOV_COSINE:
        if (frames == 0) {
            g_camera.fov_goal = fov;
            g_camera.fov_mode = CAM_FOV_SET;
        } else {
            g_camera.fov_frames = frames;
            rate = 1.0f / IntToFloat(frames);
            g_camera.fov_mode = mode;
            g_camera.fov_start = g_camera.fov;
            g_camera.fov_rate = rate;
        }
        g_camera.fov_changes = 1;
        break;
    case CAM_FOV_SPRING:
        g_camera.fov_mode = mode;
        g_camera.fov_goal = fov;
        g_camera.fov_changes = 1;
        g_camera.fov_stiffness = stiffness;
        g_camera.fov_damping = damping;
        g_camera.fov_max_step = max_step;
        break;
    }
}
