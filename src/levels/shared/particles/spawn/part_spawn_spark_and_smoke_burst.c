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
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

/* KEPT: in one struct, for their places on the stack. */
typedef struct {
    f32 velocity[3];
    s32 unk_0C;
    VecQuad drift;
} BurstVectors;

/* Helpers under the names of the linker; each comment says what they do here (assumed). */
extern void *part_spawn_streak(s32 owner, void *velocity, s32 life, f32 gravity, f32 size,
                                s32 color); /* spawns a spark */

/* Throws 30 sparks, times the intensity, and unless is_quiet also 5 small pieces, times the intensity. Each spark
   changes the velocity of the one before it a little. */
void part_spawn_spark_and_smoke_burst(s32 owner, VecQuad *drift, s32 is_quiet, Moby *offset, f32 intensity)
{
    BurstVectors vectors;
    VecQuad start_drift = *drift;
    s32 spark_index = 0;
    s32 piece_index;
    Moby *piece;

    vectors.drift = start_drift;
    FastVecSub(&vectors, owner, (int)offset->position);
    vec_scale_to_length(&vectors, &vectors, 0.01f);
    while (spark_index < FloatToInt(intensity * 30.0f)) {
        spark_index += 1;
        vectors.velocity[0] += math_random_signed_float_range(0.01f, 0.03f);
        vectors.velocity[1] += math_random_signed_float_range(0.01f, 0.015f);
        vectors.velocity[2] += math_random_signed_float_range(0.01f, 0.02f);
        FastVecScale(&vectors.drift, &vectors.drift, 0.6f);
        FastVecAdd(&vectors, &vectors, &vectors.drift);
        part_spawn_streak(owner, &vectors, 15, PER_SEC_SQ(10), intensity, 0x7FFFFFFF);
    }
    if (is_quiet == 0) {
        piece_index = 0;
        while (piece_index < FloatToInt(intensity * 5.0f)) {
            piece_index += 1;
            /* BUG: does not check for 0, when there is no room (assumed). */
            piece = part_spawn_spinning_debris(owner, &vectors, math_random_int_range(30, 60), 0, 0);
            piece->scale *= math_random_float_range(0.2f, 0.4f);
        }
    }
}
