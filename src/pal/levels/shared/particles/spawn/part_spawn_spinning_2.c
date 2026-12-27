#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "structs/particles/spinning_fall.h"

extern u8 *g_part_tex_falling_drift_table_l04;

/* Spawns a spinning particle (record kind 0x32) with a random start angle and a random sideways drift (PAL). */
Particle *part_spawn_spinning_l04_pal(void *position, void *velocity, int unk_1C, int color, int picture, float size,
                                  float floor_z, float gravity)
{
    Particle *particle = part_alloc(PARTICLE_SPINNING_FALL);
    SpinningFall *fall;

    if (particle) {
        fall = (SpinningFall *)particle->data;
        qcopy(particle->position, position);
        particle->draw_range = PARTICLE_DRAW_RANGE(0.25f, 4);
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = g_part_tex_falling_drift_table_l04[picture];
        particle->color = color;
        particle->size = size * PARTICLE_SIZE_ONE;
        particle->spin = (int)math_random_float_range(0.0f, 255.0f);
        particle->timer = 12;
        qcopy(fall->velocity, velocity);
        fall->unk_1C = unk_1C;
        fall->floor_z = floor_z;
        fall->spin_speed = FloatToInt(math_random_float_range(-3.0f, 3.0f));
        fall->gravity = gravity;
    }
    return particle;
}
