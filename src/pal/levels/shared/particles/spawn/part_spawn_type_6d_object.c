#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "vector_math.h"

extern char *g_object_particle_byte;

/* Create a type-0x6D object with two vector records and a packed identifier. */
/* PAL version of CreateType6DObject. */
char *part_spawn_type_6d_object_pal(char *position, char *velocity, int flags, float scale)
{
    Particle *particle = part_alloc(PARTICLE_SWIRLING);
    char *motion;
    float blend;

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
        particle->timer = PAL_FRAMES(math_random_int_range(5, 0x32));
        qcopy(motion, velocity);
        particle->size = scale * 525000.0f;
        *(unsigned int *)(motion + 0x10) = math_random_int_range(0x40, 0x80);
        blend = math_random_float_range(0.0f, 0.5f);
        particle->color = FastTweenColor(0x103080, 0, blend) |
                                    (*(unsigned int *)(motion + 0x10) << 24);
    }
    return particle;
}
