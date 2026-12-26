/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy, and -g puts a nop before a divide. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/fading_drift_alt.h"
#include "vector_math.h"


extern u8 *g_fading_particle_params; /* the picture */
extern void part_l00_update_fading_effect_3(Particle *particle);

/* Spawns a particle that flies and falls while its alpha and size go from their start to their end. */
Particle *part_spawn_fading_particle(float *position, float *velocity, int life, int color, int spin_speed,
                                     int start_alpha, int end_alpha, float start_size, float end_size, float gravity)
{
    Particle *particle = part_alloc(PARTICLE_FADING_FALLING);
    FadingFall *fall;

    if (particle) {
        *(VecQuad *)particle->position = *(VecQuad *)position;
        particle->color = (start_alpha << 24) | color;
        fall = (FadingFall *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->size = start_size;
        particle->blend = PARTICLE_ADDS;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_fading_particle_params;
        particle->timer = life;
        fall->velocity[0] = velocity[0];
        fall->velocity[1] = velocity[1];
        fall->velocity[2] = velocity[2];
        fall->gravity = gravity;
        fall->spin_speed = spin_speed;
        fall->size_rate = (end_size - start_size) / IntToFloat(life);
        fall->alpha_rate = (end_alpha - start_alpha) / life;
        fall->update = part_l00_update_fading_effect_3;
    }
    return particle;
}
