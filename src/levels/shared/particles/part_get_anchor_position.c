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
#include "structs/anchor_ring.h"
#include "structs/moby.h"

extern f32 g_anchor_position_offsets[][4];
extern f32 g_anchor_position_up_offset __attribute__((sda));

/* Aliases that are part of the object; which helpers they are is assumed. */
extern void ref_L22_003FBF00_02(void *out, void *vector, void *axis, f32 angle); /* math_apply_axis_rotation_to_quat */
extern void ref_L22_003FBF00_03(void *out, void *vector, f32 length); /* vec_scale_to_length or FastVecScale */
extern void ref_L22_003FBF00_04(void *out, void *vector, f32 length); /* the same */
extern void ref_L22_003FBF00_05(void *out, void *a, void *b); /* FastVecAdd */

/* Gives the position of one of the eight anchors around a moby. While the moby is in its first state, the light's own
   radius counts. */
void part_get_anchor_position(Moby *moby, void *out_position, s32 index)
{
    AnchorRing *ring;
    f32 offset[4];
    f32 center[4];
    f32 up[4];
    Particle *light;

    ring = moby->pvars;
    ref_L22_003FBF00_02(offset, g_anchor_position_offsets[index], ring->axis, ring->angle);
    light = ring->lights[index];
    if (light != 0) {
        if (moby->state == 0) {
            ref_L22_003FBF00_03(offset, offset, ANCHOR_LIGHT(light)->radius);
        }
    }
    ref_L22_003FBF00_04(up, moby->rot_rows[2], g_anchor_position_up_offset);
    ref_L22_003FBF00_05(center, moby->position, up);
    ref_L22_003FBF00_05(out_position, center, offset);
}
