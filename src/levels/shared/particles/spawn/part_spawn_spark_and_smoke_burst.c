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


/* KEPT: in one struct, for their places on the stack. */
typedef struct {
    f32 velocity[3];
    s32 unk_0C;
    VecQuad drift;
} BurstVectors;

/* Helpers under the names of the linker; each comment says what they do here (assumed). */
extern void ref_L04_0040BED0_00(void *out, void *a, VecQuad *b); /* FastVecAdd */
extern void ref_L04_0040BED0_01(void *out, s32 owner, s32 place); /* a vector that goes with a place on the owner */
extern void ref_L04_0040BED0_02(VecQuad *out, VecQuad *vector, f32 scale); /* FastVecScale */
extern void ref_L04_0040BED0_03(void *out, void *vector, f32 length); /* vec_scale_to_length */
extern s32 ref_L04_0040BED0_04(f32 value); /* FloatToInt */
extern s32 ref_L04_0040BED0_05(s32 low, s32 high); /* math_random_int_range */
extern f32 ref_L04_0040BED0_06(f32 low, f32 high); /* math_random_float_range */
extern f32 ref_L04_0040BED0_07(f32 low, f32 high); /* math_random_signed_float_range */
extern void ref_L04_0040BED0_08(s32 owner, void *velocity, s32 life, f32 gravity, f32 size,
                                s32 color); /* spawns a spark */
extern Moby *ref_L04_0040BED0_09(s32 owner, void *velocity, s32 life, s32 mode, s32 flag); /* spawns a piece */

/* Throws 30 sparks, times the intensity, and unless is_quiet also 5 small pieces, times the intensity. Each spark
   changes the velocity of the one before it a little. */
void part_spawn_spark_and_smoke_burst(s32 owner, VecQuad *drift, s32 is_quiet, s32 offset, f32 intensity)
{
    BurstVectors vectors;
    VecQuad start_drift = *drift;
    s32 spark_index = 0;
    s32 piece_index;
    Moby *piece;

    vectors.drift = start_drift;
    ref_L04_0040BED0_01(&vectors, owner, offset + 0x10);
    ref_L04_0040BED0_03(&vectors, &vectors, 0.01f);
    while (spark_index < ref_L04_0040BED0_04(intensity * 30.0f)) {
        spark_index += 1;
        vectors.velocity[0] += ref_L04_0040BED0_07(0.01f, 0.03f);
        vectors.velocity[1] += ref_L04_0040BED0_07(0.01f, 0.015f);
        vectors.velocity[2] += ref_L04_0040BED0_07(0.01f, 0.02f);
        ref_L04_0040BED0_02(&vectors.drift, &vectors.drift, 0.6f);
        ref_L04_0040BED0_00(&vectors, &vectors, &vectors.drift);
        ref_L04_0040BED0_08(owner, &vectors, 15, PER_SEC_SQ(10), intensity, 0x7FFFFFFF);
    }
    if (is_quiet == 0) {
        piece_index = 0;
        while (piece_index < ref_L04_0040BED0_04(intensity * 5.0f)) {
            piece_index += 1;
            /* BUG: does not check for 0, when there is no room (assumed). */
            piece = ref_L04_0040BED0_09(owner, &vectors, ref_L04_0040BED0_05(30, 60), 0, 0);
            piece->scale *= ref_L04_0040BED0_06(0.2f, 0.4f);
        }
    }
}
