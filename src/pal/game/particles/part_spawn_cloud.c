#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


extern Particle *part_alloc(int);
extern unsigned char *g_part_tex_burst;

/* Another part_spawn_ground_effect-style effect record (kind 0x2C): the colour split into its bytes in
   the payload, a byte count from `count` and the remaining sizes as given. */
Particle *part_spawn_cloud_pal(VecQuad *position, float *vector, int size, int alpha, int rgb, int count,
                        float life, float second, float third, float fourth, float phase)
{
    Particle *p = part_alloc(0x2C);
    if (p) {
        unsigned char *out;
        (*(VecQuad *)p->position) = *position;
        out = (unsigned char *)p->data;
        p->color = (alpha << 24) | rgb;
        p->position[3] = phase;
        p->draw_range = FloatToInt(4.0f) + 0x40;
        p->size = life;
        p->shape = 0;
        p->blend = 0x48;
        p->spin = math_random_int_below(255);
        p->texture = *g_part_tex_burst;
        p->timer = size;
        ((float *)out)[0] = vector[0];
        ((float *)out)[1] = vector[1];
        ((float *)out)[2] = vector[2];
        out[0x10] = FloatToInt((float)count * 1.2f);
        ((float *)out)[5] = second * 1.2f;
        out[0x12] = rgb >> 8;
        ((float *)out)[6] = (third - 1.0f) * 1.2f + 1.0f;
        out[0x11] = rgb;
        out[0x13] = rgb >> 16;
        *(short *)(out + 0x1C) = size;
        *(short *)(out + 0x1E) = alpha;
        ((float *)out)[3] = fourth;
    }
    return p;
}
