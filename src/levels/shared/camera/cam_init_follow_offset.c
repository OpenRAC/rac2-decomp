#include "common.h"
#include "vector_math.h"
#include "game/camera.h"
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

typedef struct {
    s8 pad0[0x70];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    s8 pad84[0x0C];
    f32 f90;
    s32 f94;
    s32 f98;
} Entity;

typedef struct {
    s8 pad0[0x70];
    Entity * volatile entity;
} Outer;

extern f32 g_cam_offset_x __attribute__((sda));
extern f32 g_cam_offset_y __attribute__((sda));
extern f32 g_cam_offset_z __attribute__((sda));
extern f32 g_follow_camera_distance __attribute__((sda));
extern s32 g_cam_side_flip __attribute__((sda));

/* Sets up the follow-camera offset in its record, mirrored and slightly higher when asked to. */
void cam_init_follow_offset(Outer *camera, s32 mirrored) {
    Entity *record = camera->entity;
    f32 *base = &record->f70;
    Entity *record_again ;

    record->f70 = g_cam_offset_x;
    if (mirrored != 0) {
        if (g_cam_side_flip != 0) {
            record->f70 = -g_cam_offset_x;
        }
    }
    base[1] = g_cam_offset_y;
    base[2] = g_cam_offset_z;
    base[3] = 1.0f;
    base[4] = FastVecLength(base);

    record_again = camera->entity;
    record_again->f90 = g_follow_camera_distance;
    if (mirrored != 0) {
        record_again->f90 = g_follow_camera_distance * 1.1f;
    }

    record_again = camera->entity;
    record_again->f94 = 0;
    record_again->f98 = 0;
    cam_update_follow_placement(camera);
}
