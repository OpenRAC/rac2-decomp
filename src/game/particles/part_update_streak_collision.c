#include "names.h"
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
#include "structs/particle.h"
#include "vector_math.h"

typedef struct {
    f32 velocity[3];
    s32 ignored_moby; /* the line does not hit it (assumed) */
} LineMotion;

/* The type's own data, at Particle.data. */
typedef struct {
    f32 tail[4]; /* the far end of the line */
    LineMotion motion;
} LineShot;

typedef int Quad __attribute__((mode(TI)));

extern Quad g_coll_hit_position;

extern int CollLine(void *from, void *to, int flags, int ignored_moby, int unk_e);

/* Updates a flying line of light. In the frame where it hits something it ends at that point,
   and in the next one it is gone. */
void part_update_streak_collision(Particle *particle)
{
    f32 step[4];
    f32 *tail;
    LineMotion *motion;
    f32 *position;

    position = particle->position;
    motion = &((LineShot *)particle->data)->motion;
    tail = ((LineShot *)particle->data)->tail;
    step[0] = motion->velocity[0];
    step[1] = motion->velocity[1];
    step[2] = motion->velocity[2];
    step[3] = 0.0f;
    FastVecAdd(position, position, step);
    FastVecAdd(tail, tail, step);
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    if (CollLine(tail, position, 0x10, motion->ignored_moby, 0)) {
        *(Quad *)particle->position = g_coll_hit_position;
        particle->timer = 0;
    }
}
