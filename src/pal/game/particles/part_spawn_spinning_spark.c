#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/particles.h"
/* part_spawn_spinning_spark_pal, the PAL copy of SpawnSpinningSparkParticle: the same C, where 10 becomes 8, 30 becomes 25,
   and the spin is multiplied by 1.2f, written out in each arm of its sign test. */
#include "structs/vector.h"

extern unsigned char *g_part_tex_trail;

/* Spawns a spinning spark near position (jittered by up to jitter on each axis)
   turning about axis at a random speed between lo and hi, in either direction. */
char *part_spawn_spinning_spark_pal(VecQuad *position, int spin, VecQuad *axis, int colour, int count,
                     float jitter, float lo, float hi, float size)
{
    Particle *p = part_alloc(0x17);
    char *m;
    if ((char *)p != 0) {
        *(VecQuad *)p->position = *position;
        p->color = colour | 0x20000000;
        m = p->data;
        p->draw_range = FloatToInt(4.0f) + 0x70;
        p->blend = 0x48;
        *(float *)((u8 *)p + 0xC) = size;
        p->shape = 0;
        p->spin = 0;
        p->texture = *g_part_tex_trail;
        p->position[0] += math_random_signed_float_range(0.0f, jitter);
        p->position[1] += math_random_signed_float_range(0.0f, jitter);
        p->position[2] += math_random_signed_float_range(0.0f, jitter);
        p->position[3] = IntToFloat(count);
        p->timer = 8;
        *(int *)(m + 4) = 0;
        *(int *)p->data = colour;
        if (math_random_int_below(2)) {
            *(short *)(m + 8) = FloatToInt((float)spin * 1.2f);
        } else {
            *(short *)(m + 8) = FloatToInt((float)-spin * 1.2f);
        }
        *(float *)(m + 0xC) = math_random_float_range(lo, hi);
        *(VecQuad *)(m + 0x10) = *axis;
        *(float *)(m + 0x1C) = IntToFloat(0x19);
    }
    return (char *)p;
}
