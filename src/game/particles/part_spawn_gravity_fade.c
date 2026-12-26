#include "common.h"
#include "pvars/museum_particle_tester.h"
#include "structs/particle.h"
#include "structs/particles/fading_drift_alt.h"
#include "vector_math.h"

extern int subtract_integer_with_clamp(int value);
extern void part_update_spin_falling(Particle *particle);
extern u8 *g_gravity_fade_particle_texture[];

/* Spawns a particle that falls while its size and alpha go from their start to their end values. Its life is adjusted
   to a whole number of alpha steps. It returns the particle, or 0 when none is free. */
Particle *part_spawn_gravity_fade(const float *position, MuseumParticleTesterVars *velocity, float start_size, float end_size,
                                  float gravity, int life, u32 color, int spin_speed, int start_alpha, int end_alpha,
                                  int position_w)
{
    Particle *particle = part_alloc(PARTICLE_DISPATCHED);

    if (particle != 0) {
        FadingFall *fall;
        int draw_range;
        int alpha_change, alpha_rate;
        float duration;

        qcopy(particle->position, position);
        fall = (FadingFall *)particle->data;
        particle->position[3] = IntToFloat(position_w);
        particle->color = ((u32)start_alpha << 24) | color;
        draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->size = start_size;
        particle->blend = PARTICLE_ADDS;
        particle->draw_range = draw_range;
        particle->spin = math_random_int_below(255);
        alpha_change = end_alpha - start_alpha;
        particle->texture = g_gravity_fade_particle_texture[0][0];
        fall->velocity[0] = velocity->velocity_x;
        fall->velocity[1] = velocity->velocity_y;
        fall->velocity[2] = velocity->velocity_z;
        fall->gravity = gravity;
        fall->spin_speed = spin_speed;
        alpha_rate = alpha_change / life;
        if (alpha_rate != 0) {
            life = alpha_change / alpha_rate;
        }
        fall->alpha_rate = alpha_rate;
        duration = IntToFloat(life);
        fall->size_rate = (end_size - start_size) / duration;
        particle->timer = subtract_integer_with_clamp(life);
        fall->update = part_update_spin_falling;
    }
    return particle;
}
