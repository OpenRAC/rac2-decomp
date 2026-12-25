#include "structs/particle.h"
#include "structs/particles/fading_drift_alt.h"
#include "vector_math.h"

extern u8 *g_part_tex_fading_drift_table;
extern void part_update_fading_drift_alt(Particle *particle);

/* Spawns a particle that drifts and falls while its size and alpha go from their start to their end values. It
   returns the particle, or 0 when none is free. */
Particle *part_spawn_fading_drift(void *position, float *velocity, int life, int color, int spin_speed,
                                  int start_alpha, int end_alpha, int picture, float start_size, float end_size,
                                  float gravity)
{
    Particle *particle = part_alloc(PARTICLE_FADING_DRIFT_ALT);
    FadingFall *fall;

    if (particle != 0) {
        qcopy(particle->position, position);
        particle->color = (start_alpha << 24) | color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->size = start_size;
        particle->blend = PARTICLE_ADDS;
        particle->spin = math_random_int_below(255);
        particle->texture = g_part_tex_fading_drift_table[picture];
        particle->timer = life;
        fall = (FadingFall *)particle->data;
        fall->velocity[0] = velocity[0];
        fall->velocity[1] = velocity[1];
        fall->velocity[2] = velocity[2];
        fall->gravity = gravity;
        fall->spin_speed = spin_speed;
        fall->size_rate = (end_size - start_size) / IntToFloat(life);
        fall->alpha_rate = (end_alpha - start_alpha) / life;
        fall->update = part_update_fading_drift_alt;
    }
    return particle;
}
