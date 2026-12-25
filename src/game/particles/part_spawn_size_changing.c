#include "structs/particle.h"
#include "structs/particles/fading_drift_alt.h"
#include "vector_math.h"

extern u8 *g_part_tex_size_changing_table;
extern void part_update_size_changing(Particle *particle);

/* Spawns a particle that falls while its size and alpha go from their start to their end values. It returns the
   particle, or 0 when none is free. */
Particle *part_spawn_size_changing(void *position, float *velocity, int life, int color, int spin_speed,
                                   int start_alpha, int end_alpha, float start_size, float end_size, float gravity,
                                   int picture)
{
    Particle *particle = part_alloc(PARTICLE_SIZE_CHANGING);
    FadingFall *fall;

    if (particle != 0) {
        qcopy(particle->position, position);
        particle->color = (start_alpha << 24) | color;
        fall = (FadingFall *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->size = start_size;
        particle->blend = PARTICLE_ADDS;
        particle->spin = math_random_int_range(0, spin_speed * 100) % 255;
        particle->texture = g_part_tex_size_changing_table[picture];
        particle->timer = life;
        fall->velocity[0] = velocity[0];
        fall->velocity[1] = velocity[1];
        fall->velocity[2] = velocity[2];
        fall->gravity = gravity;
        fall->spin_speed = spin_speed;
        fall->size_rate = (end_size - start_size) / IntToFloat(life);
        {
            int alpha_rate = (end_alpha - start_alpha) / life;

            fall->alpha_rate = alpha_rate;
        }
        fall->update = part_update_size_changing;
        fall->unk_18 = 60;
    }
    return particle;
}
