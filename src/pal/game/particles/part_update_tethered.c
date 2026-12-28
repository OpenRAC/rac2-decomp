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
#include "pal_units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 tail[4]; /* the far end of the line */
    Moby *moby;
} PulledLine;


extern f32 g_tether_scale_a __attribute__((sda));
extern f32 g_tether_scale_b __attribute__((sda));

/* Updates a line whose two ends are pulled towards a moby. It disappears when the moby is gone, when the line
   gets too short or when it has reached the moby. */
void part_update_tethered_pal(Particle *particle)
{
    f32 scaled[4];
    VecQuad result;
    Moby *moby;
    f32 *tail;
    f32 *position;

    moby = ((PulledLine *)particle->data)->moby;
    if ((moby == 0) || (moby->state == MOBY_FREE) || (moby->state == MOBY_DELETED)
        || FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }

    /* BUG: the scaled way to the moby is added to the moby, so each frame both ends jump to its other side. */
    position = particle->position;
    FastVecSub(&result, ((PulledLine *)particle->data)->moby->position, position);
    tail = ((PulledLine *)particle->data)->tail;
    *(VecQuad *)scaled = result;
    FastVecScale(scaled, scaled, PAL_SPEED(g_tether_scale_a - 1.0f) + 1.0f);
    FastVecAdd(&result, scaled, ((PulledLine *)particle->data)->moby->position);
    *(VecQuad *)particle->position = result;

    FastVecSub(&result, ((PulledLine *)particle->data)->moby->position, tail);
    *(VecQuad *)scaled = result;
    FastVecScale(scaled, scaled, PAL_SPEED(g_tether_scale_b - 1.0f) + 1.0f);
    FastVecAdd(&result, scaled, ((PulledLine *)particle->data)->moby->position);
    *(VecQuad *)((PulledLine *)particle->data)->tail = result;

    if ((fast_vec_dist(position, tail) < 0.1f)
        || (fast_vec_dist(position, ((PulledLine *)particle->data)->moby->position) < 1.0f)) {
        part_kill(particle);
    }
}
