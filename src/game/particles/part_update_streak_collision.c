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
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"

typedef struct {
    f32 velocity[3];
    s32 ignored_moby; /* the line does not hit it (assumed) */
} LineMotion;

/* The type's own data, at Particle.data. */
typedef struct {
    f32 tail[4]; /* the far end of the line */
    LineMotion motion;
} LineShot;


/* Type 49 as a whole: its struct is not only of the data. */
typedef struct BeamShotParticle {
    u8 pad[10];
    s16 timer; /* 0x0A */
    u8 pad_0C[4];
    Vec4 front; /* 0x10 */
    Vec4 back; /* 0x20 */
    Vec4 vel; /* 0x30; w: the moby it does not hit */
} BeamShotParticle;
#define COLL_BOTH_SIDES 0x10 /* triangles count from behind too */
extern Vec4 g_coll_hit_position;

/* Updates a flying line of light. In the frame where it hits something it ends at that point,
   and in the next one it is gone. */
/* rac1-decomp src/overlays/shared/alpha_fade_particle_updates.c: update_beam_shot_particle() */
void part_update_streak_collision(BeamShotParticle *part) {
    Vec4 step;
    Vec4 *vel = &part->vel;
    Vec4 *front = &part->front;
    Vec4 *back = &part->back;
    step.f[0] = vel->f[0];
    step.f[1] = vel->f[1];
    step.f[2] = vel->f[2];
    step.f[3] = 0.0f;
    FastVecAdd(front, front, &step);
    FastVecAdd(back, back, &step);
    if (FastDecTimer(&part->timer)) {
        part_kill(part);
    } else if (CollLine(back, front, COLL_BOTH_SIDES, vel->i[3], 0)) {
        part->front.q = g_coll_hit_position.q;
        part->timer = 0;
    }
}
