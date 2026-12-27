#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"

/* part_spawn_drifting_2_pal, the PAL copy of part_spawn_drifting_2: the same C, with the life and timer scaled for 50 Hz, the
   scaled timer computed before the float load, and the final factor 0.00040000002f. */
extern u8 *g_part_tex_drifting_table[];
extern float g_drift_speed_range_low __attribute__((sda));
extern float g_drift_speed_range_high __attribute__((sda));
extern float g_drift_gravity_min __attribute__((sda));
/* Spawns a drifting particle at pos with velocity that lasts life frames (PAL: scaled to
   50 Hz). */
char *part_spawn_drifting_2_pal(char *pos, char *velocity, int life)
{
    char *state;
    Particle *particle = part_alloc(PARTICLE_SLOWING_FADE_2);
    float scale;
    if (particle) {
        state = particle->data;
        scale = 2.0f;
        particle->draw_range = FloatToInt(scale) + 64;
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = g_part_tex_drifting_table[0][0];
        particle->size = math_random_float_range(g_drift_speed_range_low, g_drift_speed_range_high)
            * (PARTICLE_SIZE_ONE / 2.0f);
        particle->spin = math_random_int_below(255);
        particle->timer = PAL_FRAMES(life);
        particle->color = 0x40808080;
        qcopy(particle->position, pos);
        qcopy(state, velocity);
        *(int *)(state + 0xC) = 0;
        *(float *)(state + 0x18) = particle->size * 2;
        {
            int random = math_random_int_range(0, 3);
            int timer;
            float min;
            float max;
            *(int *)(state + 0x14) = random;
            timer = PAL_FRAMES(life / 2);
            min = g_drift_gravity_min;
            max = min + scale;
            *(int *)(state + 0x10) = timer;
            *(float *)(state + 0x1C) = math_random_float_range(min, max) * 0.00040000002f;
        }
    }
    return particle;
}
