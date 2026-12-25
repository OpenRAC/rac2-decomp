#include "structs/particle.h"
#include "structs/particles/spinning_spark.h"
#include "vector_math.h"

extern u8 *g_part_tex_random_tinted_effect;

/* Spawns a flat faint grey splash that moves, grows and spins. It sticks to surface_z when that is near; surface_z
   may be 0. size is a part of PARTICLE_SIZE_ONE. */
Particle *part_spawn_random_tinted_effect(void *position, void *velocity, f32 *surface_z, f32 size, f32 turn_speed)
{
    Particle *particle = part_alloc(PARTICLE_SPINNING_SPARK);
    f32 turn;
    u8 texture;
    SplashMotion *splash;

    if (particle != 0) {
        qcopy(particle->position, position);
        splash = (SplashMotion *)particle->data;
        particle->color = ((math_random_int_below(10) + 38) << 24) | 0x808080;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.25f, 2);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 1; /* it lies flat (assumed) */
        texture = *g_part_tex_random_tinted_effect;
        particle->timer = 5;
        particle->texture = texture;
        particle->size = size * PARTICLE_SIZE_ONE;
        qcopy(splash->velocity, velocity);
        turn = math_random_float_range(0.0f, 256.0f);
        splash->turn = turn;
        particle->spin = FloatToInt(turn);
        splash->turn_speed = turn_speed;
        splash->surface_z = surface_z;
    }
    return particle;
}
