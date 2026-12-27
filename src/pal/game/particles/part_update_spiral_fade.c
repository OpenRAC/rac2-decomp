#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

#include "structs/vector.h"
typedef struct PartSpiralFadePart {
    s8 *p00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    s8 *p18;
    f32 f1C;
} PartSpiralFadePart;
typedef struct PartSpiralFadeObject {
    s8 pad00[4];
    s32 w04;
    u8 b08;
    s8 pad09[3];
    f32 f0C;
    f32 vec[4];
    PartSpiralFadePart sub;
} PartSpiralFadeObject;
typedef struct Fr {
    f32 c[4];
    f32 a[4];
    f32 b[4];
    VecQuad m0;
    VecQuad m1;
    VecQuad m2;
    VecQuad pad;
} Fr;

/* Updates a particle that bounces around a joint and fades in and out, dying when it passes behind the joint's plane (PAL: 50 Hz timings). */
void part_update_spiral_fade_pal(PartSpiralFadeObject *particle)
{
    PartSpiralFadePart *spiral = &particle->sub;
    Fr work;

    if (spiral->f10 != 0.0f) {
        s8 *m = spiral->p00;
        f32 *position = particle->vec;
        work.m0 = *(VecQuad *)m;
        work.m1 = *(VecQuad *)(m + 0x10);
        work.m2 = *(VecQuad *)(m + 0x20);
        work.a[1] = FastSin(spiral->f14) * spiral->f10;
        work.a[2] = FastCos(spiral->f14) * spiral->f10;
        work.a[0] = 0.0f;
        work.a[3] = 0.0f;
        transform_vector(work.b, work.a, (s8 *)&work.m0);
        FastVecSub(position, position, work.b);
        spiral->f1C = spiral->f1C + PAL_SPEED(0.06001f);
        moby_transform_joint_to_world(spiral->p18, 0, work.c);
        FastVecSub(work.a, work.c, position);
        vec_scale_to_length(work.a, work.a, spiral->f1C);
        FastVecAdd(position, position, work.a);
        spiral->f14 = FastAddRotations(spiral->f14, PAL_SPEED(0.5235988f));
        spiral->f10 = spiral->f10 * 0.88f;
        work.a[1] = FastSin(spiral->f14) * spiral->f10;
        work.a[2] = FastCos(spiral->f14) * spiral->f10;
        work.a[0] = 0.0f;
        work.a[3] = 0.0f;
        transform_vector(work.b, work.a, (s8 *)&work.m0);
        FastVecAdd(position, position, work.b);
        if (mat_get_product_element(work.c, spiral->p18 + 0xC0, position, 1) > 0.0f) {
            part_kill(particle);
            return;
        }
    }

    spiral->f04 = spiral->f04 + spiral->f0C * 0.013200001f;
    if (spiral->f04 <= 0.0f) {
        part_kill(particle);
        return;
    }
    if (FastDecTimer((s8 *)particle + 0xA) != 0) {
        part_kill(particle);
        return;
    }
    if (1.0f <= spiral->f04) {
        spiral->f0C = -spiral->f0C;
        spiral->f04 = spiral->f04 + spiral->f0C * 0.013200001f;
    }
    particle->f0C = particle->f0C + (-PAL_SPEED(2940.0f));
    particle->w04 = (particle->w04 & PARTICLE_RGB) | (FloatToInt(spiral->f04 * 255.0f) << 24);
    spiral->f08 = spiral->f08 + PAL_SPEED(0.006f);
    if (1.0f < spiral->f08) spiral->f08 = spiral->f08 - 1.0f;
    particle->b08 = (s32)(spiral->f08 * 255.0f);
}
