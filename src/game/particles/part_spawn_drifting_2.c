#include "common.h"
#include "pvars/falling_chunk.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/particles/slowing_fade_2.h"
#include "vector_math.h"

extern u8 *g_part_tex_drifting_table[];
extern float g_drift_speed_range_low __attribute__((sda)); /* of its size */
extern float g_drift_speed_range_high __attribute__((sda));
extern float g_drift_gravity_min __attribute__((sda));

/* Spawns a grey particle with a random size, weight and spin that slows down. It fades out in the second half of its
   life. */
Particle *part_spawn_drifting_2(void *position, FallingChunkVars *velocity, int life)
{
    SlowingFade *fade;
    Particle *particle = part_alloc(PARTICLE_SLOWING_FADE_2);

    if (particle != 0) {
        fade = (SlowingFade *)particle->data;
        /* KEPT: one variable for the draw range and the gravity, for the same register. */
        particle->draw_range = FloatToInt(2.0f) + 0x40;
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = g_part_tex_drifting_table[0][0];
        particle->size = math_random_float_range(g_drift_speed_range_low, g_drift_speed_range_high)
            * (PARTICLE_SIZE_ONE / 2.0f);
        particle->spin = math_random_int_below(255);
        particle->timer = life;
        particle->color = 0x40808080;
        qcopy(particle->position, position);
        qcopy(fade->velocity, velocity);
        fade->velocity[3] = 0.0f;
        fade->full_size = particle->size * 2.0f;
        {
            int spin_speed = math_random_int_range(0, 3);
            float gravity_min = g_drift_gravity_min;
            float gravity_max = gravity_min + 2.0f;

            fade->spin_speed = spin_speed;
            fade->fade_frames = life / 2;
            fade->gravity = math_random_float_range(gravity_min, gravity_max) * PER_SEC_SQ(1) /* 1 / 3600 */;
        }
    }
    return particle;
}
