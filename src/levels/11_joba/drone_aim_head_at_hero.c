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
#include "pvars/tumbling_fighter.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

typedef struct { s8 b00[0x10]; Vec3f v10; s32 p1c; Vec4f v20; Vec4f v30; } Fr;

extern f32 g_drone_head_sway_limit __attribute__((sda));
extern f32 g_drone_head_pitch_max __attribute__((sda));
extern f32 g_drone_head_pitch_min __attribute__((sda));
extern f32 g_drone_head_blend_rate __attribute__((sda));
extern f32 g_drone_head_pitch_offset __attribute__((sda));

/* Turns the drone's head to aim at the hero, with a small left-right sway while it fires. */
void drone_aim_head_at_hero(Moby *moby) {
    Fr fr;
    TumblingFighterVars *vars;
    s8 *aim_target;
    f32 distance;
    f32 pitch, heading_to_hero, turned_heading, smoothed_heading, sway_step, new_sway, sway_limit, sway;
    s16 sway_direction;

    vars = moby->pvars;
    moby_transform_joint_to_world(moby, 3, fr.b00);
    aim_target = ((s16 *)vars->aim.position);
    FastVecSub(&fr.v10.x, (s32)aim_target, fr.b00);
    distance = vec_distance_xy((s32)aim_target, fr.b00);
    vec_clear_128(&fr.v20);
    pitch = fast_arc_tan(fr.v10.z, distance) + -(PI / 2) + g_drone_head_pitch_offset;
    fr.v20.y = pitch;
    if (g_drone_head_pitch_max < pitch) {
        fr.v20.y = g_drone_head_pitch_max;
    } else if (pitch < g_drone_head_pitch_min) {
        fr.v20.y = g_drone_head_pitch_min;
    }
    mat_build_rotation_from_angles(&fr.v30, &fr.v20);
    vec_step_toward_target_limited((s32)vars->part_260.quat.f, &fr.v30, g_drone_head_blend_rate);
    vec_clear_128(&fr.v20);
    heading_to_hero = fast_arc_tan(fr.v10.x, fr.v10.y);
    fr.v20.z = heading_to_hero;
    turned_heading = fast_subtract_rotations(heading_to_hero, moby->rot[2]);
    fr.v20.z = turned_heading;
    smoothed_heading = FastNormalizeAngle(turned_heading);
    fr.v20.z = smoothed_heading;
    fr.v20.z = smoothed_heading + vars->sway;
    sway_step = vars->sway_step * DEG_PER_SEC(1);
    sway_direction = vars->gun_side;
    sway = vars->sway;
    if (sway_direction == 0) {
        new_sway = sway - sway_step;
    } else {
        new_sway = sway + sway_step;
    }
    sway_limit = g_drone_head_sway_limit;
    vars->sway = new_sway;
    if ((sway_limit < new_sway) || (sway_limit = -sway_limit, (new_sway < sway_limit))) {
        vars->sway = sway_limit;
        vars->gun_side = (s16)((u16)vars->gun_side ^ 1);
    }
    mat_build_rotation_from_angles(&fr.v30, &fr.v20);
    quaternion_nlerp(vars->part_220.quat.f, vars->part_220.quat.f, &fr.v30, 0.0625f);
}
