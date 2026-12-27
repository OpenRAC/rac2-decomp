#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/particle.h"


extern unsigned char *g_part_tex_trail;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ VecQuad unk_10;
} SpawnSpinningSparkParticleM;

/* Spawns a spinning spark near position (jittered by up to jitter on each axis)
   turning about axis at a random speed between lo and hi, in either direction. */
Particle *SpawnSpinningSparkParticle(VecQuad *position, int spin, VecQuad *axis, int colour, int count,
                     float jitter, float lo, float hi, float size)
{
    Particle *p = part_alloc(PARTICLE_FADING_PUFF);
    SpawnSpinningSparkParticleM *m;
    if (p != 0) {
        *(VecQuad *)(p->position) = *position;
        p->color = colour | 0x20000000;
        m = p->data;
        p->draw_range = FloatToInt(4.0f) + 0x70;
        p->blend = 0x48;
        *(float *)(((u8 *)p) + 0xC) = size;
        p->shape = 0;
        p->spin = 0;
        p->texture = *g_part_tex_trail;
        p->position[0] += math_random_signed_float_range(0.0f, jitter);
        p->position[1] += math_random_signed_float_range(0.0f, jitter);
        p->position[2] += math_random_signed_float_range(0.0f, jitter);
        p->position[3] = IntToFloat(count);
        p->timer = 10;
        m->unk_04 = 0;
        *(int *)(p->data) = colour;
        m->unk_08 = FloatToInt(math_random_int_below(2) ? (float)spin : (float)-spin);
        m->unk_0C = math_random_float_range(lo, hi);
        *(VecQuad *)(&m->unk_10) = *axis;
        *(float *)((u8 *)m + 0x1C) = IntToFloat(0x1E);
    }
    return p;
}
