#include "names.h"
/* KEPT: the qcopy options (config/cflags.txt) keep both addresses of each 16-byte copy in registers. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


extern u8 *g_particle_picture_pointer_a; /* the picture; this is the linker's name for it */

/* Spawns a faint grey puff that flies with a velocity, slows down, grows and fades out. The update also reads a spin
   speed, which is not set here. */
Particle *part_spawn_two_point_effect(void *position, void *velocity, f32 size)
{
    Particle *particle = part_alloc(PARTICLE_SLOWING_FADE);

    if (particle != 0) {
        vec_copy(particle->position, position);
        particle->color = ((math_random_int_below(8) + 40) << 24) | 0x808080;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 2);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 0;
        particle->texture = *g_particle_picture_pointer_a;
        particle->size = size;
        vec_copy(particle->data, velocity);
        particle->spin = math_random_int_below(256);
    }
    return particle;
}
