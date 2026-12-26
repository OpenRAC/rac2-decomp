#include "common.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/cloud.h"
#include "vector_math.h"


extern u8 *g_part_tex_burst;

/* Creates a cloud with a velocity, a colour and a size that changes. A carry other than 0 lets it move along with what
   the hero stands on (assumed). */
Particle *part_spawn_cloud(Moby *position, f32 *velocity, int life, int alpha, int rgb, int spin_speed, float size,
                           float size_step, float velocity_scale, float up_speed, float carry)
{
    Particle *particle = part_alloc(PARTICLE_CLOUD);

    if (particle) {
        DriftingCloud *cloud;

        *(VecQuad *)particle->position = *(VecQuad *)position->bsphere;
        cloud = (DriftingCloud *)particle->data;
        particle->color = (alpha << 24) | rgb;
        particle->position[3] = carry;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->size = size;
        particle->shape = 0;
        particle->blend = PARTICLE_ADDS;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_part_tex_burst;
        particle->timer = life;
        cloud->velocity[0] = velocity[0];
        cloud->velocity[1] = velocity[1];
        cloud->velocity[2] = velocity[2];
        cloud->spin_speed = FloatToInt((float)spin_speed);
        cloud->size_step = size_step;
        cloud->green = rgb >> 8;
        cloud->velocity_scale = (velocity_scale - 1.0f) + 1.0f;
        cloud->red = rgb;
        cloud->blue = rgb >> 16;
        cloud->life = life;
        cloud->max_alpha = alpha;
        cloud->up_speed = up_speed;
    }
    return particle;
}
