#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"

extern unsigned char *g_part_tex_falling_drift_table_l04;

/* Spawns a spinning particle (record kind 0x32) with a random start angle and a random sideways drift (PAL). */
char *part_l04_spawn_spinning_pal(void *position, void *velocity, int word, int color,
                           int index, float lifetime, float scale, float size)
{
    Particle *particle = part_alloc(0x32);
    char *data;
    if (particle) {
        data = particle->data;
        qcopy(particle->position, position);
        particle->draw_range = FloatToInt(1.0f) + 0x40;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = g_part_tex_falling_drift_table_l04[index];
        particle->color = color;
        particle->size = lifetime * 210000.0f;
        particle->spin = (int)math_random_float_range(0.0f, 255.0f);
        particle->timer = 12;
        qcopy(data, velocity);
        *(int *)(data + 0x1C) = word;
        *(float *)(data + 0x10) = scale;
        *(int *)(data + 0x14) = FloatToInt(math_random_float_range(-3.0f, 3.0f));
        *(float *)(data + 0x18) = size;
    }
    return particle;
}
