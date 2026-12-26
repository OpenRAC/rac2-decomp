#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"
/* part_spawn_short_lived_pal, the PAL copy of part_spawn_short_lived: the same C, where scale math_random_int_range(10, 30). */
extern unsigned char *g_part_tex_l08_short_lived;
/* Spawns a short-lived particle at a position with a velocity, a random size and color, linked to an owner (PAL: 50 Hz lifetime). */
unsigned char *part_spawn_short_lived_pal(void *position, void *velocity, int kind, void *owner)
{
    Particle *particle = part_alloc(0x45);
    if (particle) {
        unsigned char *data;
        int lifetime;
        qcopy(particle->position, position);
        {
            int display = FloatToInt(4.0f);
            data = particle->data;
            particle->draw_range = display + 0x70;
        }
        particle->shape = 0;
        particle->blend = 0x48;
        particle->size = math_random_float_range(8000.0f, 50000.0f);
        particle->spin = math_random_int_below(256);
        particle->texture = *g_part_tex_l08_short_lived;
        lifetime = PAL_FRAMES(math_random_int_range(10, 30));
        particle->timer = lifetime;
        {
            float age = IntToFloat((short)lifetime);
            *(void **)(data + 0x1c) = owner;
            *(float *)(data + 0x10) = 1.0f / age;
        }
        *(short *)(data + 0x14) = kind;
        *(int *)(data + 0x18) = 0x7f7f7f;
        *(short *)(data + 0x16) = 0;
        qcopy(data, velocity);
        particle->color = (kind << 24) | 0x7f7f7f;
    }
    return particle;
}
