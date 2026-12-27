#include "common.h"
/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/particle.h"
#include "structs/particles/spinning_fall.h"
#include "vector_math.h"

extern u8 *g_part_tex_falling_drift_table_l04;

/* Spawns a spinning piece that flies for 15 frames, then falls until it is below floor_z. size is a part of
   PARTICLE_SIZE_ONE. */
Particle *part_l04_spawn_spinning(void *position, void *velocity, int unk_1C, int color, int picture, float size,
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
        particle->timer = 15;
        qcopy(fall->velocity, velocity);
        fall->unk_1C = unk_1C;
        fall->floor_z = floor_z;
        fall->spin_speed = FloatToInt(math_random_float_range(-3.0f, 3.0f));
        fall->gravity = gravity;
    }
    return particle;
}
