#include "common.h"
#include "vector_math.h"
#include "game/math.h"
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
#include "moby_classes.h"
#include "pvars/siberius_beam.h"
#include "structs/moby.h"
/* Copy both complete vectors, retaining the new object's support record. */
/* Spawns a beam object (moby class 3624) at the owner, running from the first point to the second and optionally attached to a support object. */
u8 *beam_spawn(Moby *owner, Moby *support, void *first, void *second, float scale)
{
    float inverse[16] __attribute__((aligned(16)));
    SiberiusBeamVars *vars;
    u8 *next;
    u8 *supportPosition;
    Moby *beam = CreateMoby(MOBY_CLASS_BEAM);
    if (beam != 0) {
        qcopy(beam->position, owner->position);
        vars = beam->pvars;
        beam->update_dist = 255;
        beam->parent = owner;
        qcopy(vars, first);
        next = ((u8 *)vars->end_offset);
        qcopy(next, second);
        vars->support = support;
        vars->strength = 0;
        vars->angle = math_random_angle();
        vars->distance = scale;
        if (support != 0) {
            matrix_from_basis_rows(inverse, support->rot_rows);
            supportPosition = support->position;
            FastVecSub(vars, vars, supportPosition);
            FastVecSub(next, next, supportPosition);
            matrix_mul_vec3(vars, vars, inverse);
            matrix_mul_vec3(next, next, inverse);
        }
    }
    return beam;
}
