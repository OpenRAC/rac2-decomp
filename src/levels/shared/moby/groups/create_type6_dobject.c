#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"


extern char *g_object_particle_byte;

/* Create a type-0x6D object with two vector records and a packed identifier. */
/* Spawns a short-lived particle with a random lifetime and a fading tint. */
char *CreateType6DObject(char *position, char *velocity, int flags, float scale)
{
    Particle *particle = part_alloc(PARTICLE_SWIRLING);
    char *motion;
    float tint;

    if (particle) {
        qcopy(particle->position, position);
        motion = particle->data;
        {
            int value = FloatToInt(4.0f) + 0x40;
            particle->blend = flags;
            particle->shape = 0;
            particle->draw_range = value;
        }
        particle->spin = math_random_int_below(0xFF);
        particle->texture = *(unsigned char *)g_object_particle_byte;
        particle->timer = math_random_int_range(5, 0x32);
        qcopy(motion, velocity);
        particle->size = scale * 525000.0f;
        *(unsigned int *)(motion + 0x10) = math_random_int_range(0x40, 0x80);
        tint = math_random_float_range(0.0f, 0.5f);
        particle->color = FastTweenColor(0x103080, 0, tint) |
                                    (*(unsigned int *)(motion + 0x10) << 24);
    }
    return particle;
}
