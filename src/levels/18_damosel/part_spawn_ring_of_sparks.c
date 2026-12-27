#include "common.h"
#include "units.h"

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
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern f32 g_ring_spark_outward_speed_min __attribute__((sda));
extern f32 g_ring_spark_outward_speed_max __attribute__((sda));
extern f32 g_ring_spark_up_speed_min __attribute__((sda));
extern f32 g_ring_spark_up_speed_max __attribute__((sda));
extern s32 g_ring_spark_record __attribute__((sda));

/* Spawns a ring of small sparks around a point, each flying outward at its own random speed. */
void part_spawn_ring_of_sparks_l18(void *position, s32 count) {
    f32 radial_speed;
    f32 angle_step;
    f32 angle;
    s32 random_bit;
    s32 remaining;
    s32 random_offset;
    Vec3f velocity;

    angle_step = (2 * PI) / IntToFloat(count);
    angle = math_random_float_range(-PI, PI);
    if (count > 0) {
        remaining = count;
        do {
            remaining -= 1;
            radial_speed = math_random_float_range(g_ring_spark_outward_speed_min, g_ring_spark_outward_speed_max) * PER_SEC(1);
            velocity.x = radial_speed * FastCos(angle);
            velocity.y = radial_speed * FastSin(angle);
            velocity.z = math_random_float_range(g_ring_spark_up_speed_min, g_ring_spark_up_speed_max) * PER_SEC(1);
            random_bit = math_random_int_below(2);
            random_offset = math_random_int_range(-2, 2);
            enemy_spawn_record(position, &velocity, &g_ring_spark_record, random_bit, random_offset);
            angle = FastAddRotations(angle, angle_step);
        } while (remaining != 0);
    }
}
