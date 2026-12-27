#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/particles/cloud.h"

extern u8 *g_part_tex_burst;

/* Another part_spawn_ground_effect-style effect record (kind 0x2C): the colour split into its bytes in
   the payload, a byte count from `count` and the remaining sizes as given. */
Particle *part_spawn_cloud_pal(VecQuad *position, float *vector, int size, int alpha, int rgb, int count,
                        float life, float second, float third, float fourth, float phase)
{
    Particle *particle = part_alloc(PARTICLE_CLOUD);

    if (particle) {
        DriftingCloud *cloud;
        (*(VecQuad *)particle->position) = *position;
        cloud = (unsigned char *)particle->data;
        particle->color = (alpha << 24) | rgb;
        particle->position[3] = phase;
        particle->draw_range = FloatToInt(4.0f) + 0x40;
        particle->size = life;
        particle->shape = 0;
        particle->blend = PARTICLE_ADDS;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_part_tex_burst;
        particle->timer = size;
        ((float *)cloud)[0] = vector[0];
        ((float *)cloud)[1] = vector[1];
        ((float *)cloud)[2] = vector[2];
        cloud->spin_speed = FloatToInt((float)count * 1.2f);
        ((float *)cloud)[5] = second * 1.2f;
        cloud->green = rgb >> 8;
        ((float *)cloud)[6] = (third - 1.0f) * 1.2f + 1.0f;
        cloud->red = rgb;
        cloud->blue = rgb >> 16;
        cloud->life = size;
        cloud->max_alpha = alpha;
        ((float *)cloud)[3] = fourth;
    }
    return particle;
}
