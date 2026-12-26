#include "common.h"
/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/particle.h"
#include "structs/particles/spinning_frame.h"
#include "vector_math.h"

extern u8 *g_part_tex_l04_random_effect_table;

/* Spawns a white particle of a random size that spins at a random speed, twice as big when mode is below 0. Its
   update only spins it and removes it at size 0. */
Particle *part_spawn_random_effect_record(void *position, void *velocity, int mode, float unk_0C)
{
    Particle *particle = part_alloc(PARTICLE_SPINNING_FRAME);
    SpinningFrame *data;

    if (particle) {
        qcopy(particle->position, position);
        particle->color = 0x7FFFFFFF;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 0;
        if (mode >= 0) {
            particle->size = math_random_float_range(20000.0f, 40000.0f);
        } else {
            particle->size = math_random_float_range(40000.0f, 80000.0f);
        }
        data = (SpinningFrame *)particle->data;
        particle->spin = math_random_int_below(8) + 28;
        particle->texture = g_part_tex_l04_random_effect_table[0];
        data->mode = mode;
        qcopy(data->velocity, velocity);
        data->unk_14 = 0;
        data->spin_speed = math_random_int_below(12) - 6;
        data->unk_0C = unk_0C;
        data->size_part = particle->size * 0.1f;
        if (mode >= 0) {
            data->size_part = particle->size * 0.05f;
            /* Two draws of their own: one in 30, and one in 30 of the rest. */
            if (math_random_int_below(30) == 0) {
                data->unk_14 = -40;
            } else if (math_random_int_below(30) == 0) {
                data->unk_14 = -1;
            }
        }
    }
    return particle;
}
