#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

#include "structs/vector.h"
typedef struct Sub {
    s8 *p00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    s8 *p18;
    f32 f1C;
} Sub;
typedef struct Obj {
    s8 pad00[4];
    s32 w04;
    u8 b08;
    s8 pad09[3];
    f32 f0C;
    f32 vec[4];
    Sub sub;
} Obj;
typedef struct Fr {
    f32 c[4];
    f32 a[4];
    f32 b[4];
    VecQuad m0;
    VecQuad m1;
    VecQuad m2;
    VecQuad pad;
} Fr;
extern f32 mat_get_product_element(f32 *, s8 *, f32 *, s32);

/* Updates a particle that bounces around a joint and fades in and out, dying when it passes behind the joint's plane (PAL: 50 Hz timings). */
void part_update_spiral_fade_pal(Obj *o)
{
    Sub *s = &o->sub;
    Fr fr;

    if (s->f10 != 0.0f) {
        s8 *m = s->p00;
        f32 *vec = o->vec;
        fr.m0 = *(VecQuad *)m;
        fr.m1 = *(VecQuad *)(m + 0x10);
        fr.m2 = *(VecQuad *)(m + 0x20);
        fr.a[1] = FastSin(s->f14) * s->f10;
        fr.a[2] = FastCos(s->f14) * s->f10;
        fr.a[0] = 0.0f;
        fr.a[3] = 0.0f;
        transform_vector(fr.b, fr.a, (s8 *)&fr.m0);
        FastVecSub(vec, vec, fr.b);
        s->f1C = s->f1C + PAL_SPEED(0.06001f);
        moby_transform_joint_to_world(s->p18, 0, fr.c);
        FastVecSub(fr.a, fr.c, vec);
        vec_scale_to_length(fr.a, fr.a, s->f1C);
        FastVecAdd(vec, vec, fr.a);
        s->f14 = FastAddRotations(s->f14, PAL_SPEED(0.5235988f));
        s->f10 = s->f10 * 0.88f;
        fr.a[1] = FastSin(s->f14) * s->f10;
        fr.a[2] = FastCos(s->f14) * s->f10;
        fr.a[0] = 0.0f;
        fr.a[3] = 0.0f;
        transform_vector(fr.b, fr.a, (s8 *)&fr.m0);
        FastVecAdd(vec, vec, fr.b);
        if (mat_get_product_element(fr.c, s->p18 + 0xC0, vec, 1) > 0.0f) {
            part_kill(o);
            return;
        }
    }

    s->f04 = s->f04 + s->f0C * 0.013200001f;
    if (s->f04 <= 0.0f) {
        part_kill(o);
        return;
    }
    if (FastDecTimer((s8 *)o + 0xA) != 0) {
        part_kill(o);
        return;
    }
    if (1.0f <= s->f04) {
        s->f0C = -s->f0C;
        s->f04 = s->f04 + s->f0C * 0.013200001f;
    }
    o->f0C = o->f0C + (-PAL_SPEED(2940.0f));
    o->w04 = (o->w04 & 0x00FFFFFF) | (FloatToInt(s->f04 * 255.0f) << 24);
    s->f08 = s->f08 + PAL_SPEED(0.006f);
    if (1.0f < s->f08) s->f08 = s->f08 - 1.0f;
    o->b08 = (s32)(s->f08 * 255.0f);
}
