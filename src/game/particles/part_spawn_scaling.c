#include "structs/particle.h"
#include "vector_math.h"

/* Particle.data of PARTICLE_SCALING. */
typedef struct {
    f32 velocity[4];
    s32 color_start;
    s32 color_end;
    s16 size_gain; /* in its whole life, in thousands */
    s16 size_start; /* in thousands */
    s32 life; /* what the timer started with */
} ScalingParticle;

extern int func_001163B0(void); /* rand */
extern u8 **g_scaling_particle_texture[];

/* Spawns a particle that slows down, grows by size_gain over its life and changes from color to end_color. With adds
   it makes what is behind it brighter. */
Particle *part_spawn_scaling(void *position, void *velocity, int color, int end_color, int life, int size_start,
                             int size_gain, int adds)
{
    Particle *particle = part_alloc(PARTICLE_SCALING);
    ScalingParticle *scaling;

    if (particle != 0) {
        qcopy(particle->position, position);
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 10);
        particle->blend = adds ? PARTICLE_ADDS : PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = **(u8 **)g_scaling_particle_texture;
        particle->spin = func_001163B0();
        particle->size = 0.0f;
        scaling = (ScalingParticle *)particle->data;
        qcopy(particle->position, position);
        qcopy(scaling->velocity, velocity);
        particle->timer = life;
        scaling->life = life;
        scaling->color_start = color;
        scaling->color_end = end_color;
        scaling->size_gain = size_gain;
        scaling->size_start = size_start;
    }
    return particle;
}
