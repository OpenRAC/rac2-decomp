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
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));

/* The type's own data, at Particle.data. */
typedef struct {
    TI128 *rotation; /* three rows: the axes it circles in */
    f32 alpha; /* 0 to 1 */
    f32 turn; /* 1 is a whole turn */
    f32 alpha_direction; /* its sign changes when the alpha is full */
    f32 radius; /* of the circle; 0: it does not move */
    f32 angle; /* on the circle */
    Moby *target;
    f32 pull; /* distance to the target each frame, more and more */
} SpiralFade;

typedef struct {
    f32 target_position[4];
    f32 offset[4];
    f32 circle_offset[4];
    TI128 rotation[3];
    TI128 unk_60;
} SpiralWork;

#define ALPHA_STEP 0.011f

extern f32 math_fast_sin_or_cos_b(f32 angle);
extern f32 math_fast_sin_or_cos_a(f32 angle);
extern void transform_vector(void *out, void *vector, void *matrix);
extern void moby_transform_joint_to_world(void *moby, s32 joint, void *out);
extern f32 mat_get_product_element(void *origin, void *matrix, void *point, s32 index);

/* Updates a particle that spirals towards its target, gets brighter and then fades out. It disappears when it has
   passed the target, has faded away or its timer runs out. */
void part_update_bouncing_fade(Particle *particle)
{
    SpiralFade *spiral = (SpiralFade *)particle->data;
    SpiralWork work;

    if (spiral->radius != 0.0f) {
        TI128 *rotation = spiral->rotation;
        f32 *position = particle->position;

        work.rotation[0] = rotation[0];
        work.rotation[1] = rotation[1];
        work.rotation[2] = rotation[2];
        /* Move the centre of the circle to the target, then put the particle on the next place of a smaller circle. */
        work.offset[1] = math_fast_sin_or_cos_b(spiral->angle) * spiral->radius;
        work.offset[2] = math_fast_sin_or_cos_a(spiral->angle) * spiral->radius;
        work.offset[0] = 0.0f;
        work.offset[3] = 0.0f;
        transform_vector(work.circle_offset, work.offset, work.rotation);
        FastVecSub(position, position, work.circle_offset);
        spiral->pull += 0.06001f;
        moby_transform_joint_to_world(spiral->target, 0, work.target_position);
        FastVecSub(work.offset, work.target_position, position);
        vec_scale_to_length(work.offset, work.offset, spiral->pull);
        FastVecAdd(position, position, work.offset);
        spiral->angle = FastAddRotations(spiral->angle, 0.5235988f /* 30 degrees */);
        spiral->radius *= 0.9f;
        work.offset[1] = math_fast_sin_or_cos_b(spiral->angle) * spiral->radius;
        work.offset[2] = math_fast_sin_or_cos_a(spiral->angle) * spiral->radius;
        work.offset[0] = 0.0f;
        work.offset[3] = 0.0f;
        transform_vector(work.circle_offset, work.offset, work.rotation);
        FastVecAdd(position, position, work.circle_offset);
        /* It has passed the target. */
        if (mat_get_product_element(work.target_position, spiral->target->rot_rows, position, 1) > 0.0f) {
            part_kill(particle);
            return;
        }
    }

    spiral->alpha += spiral->alpha_direction * ALPHA_STEP;
    if (spiral->alpha <= 0.0f) {
        part_kill(particle);
        return;
    }
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    if (spiral->alpha >= 1.0f) {
        spiral->alpha_direction = -spiral->alpha_direction;
        spiral->alpha += spiral->alpha_direction * ALPHA_STEP;
    }
    particle->size += -2940.0f;
    particle->color = (particle->color & PARTICLE_RGB) | (FloatToInt(spiral->alpha * 255.0f) << 24);
    spiral->turn += 0.006f;
    if (spiral->turn > 1.0f) {
        spiral->turn -= 1.0f;
    }
    particle->spin = (s32)(spiral->turn * 255.0f);
}
