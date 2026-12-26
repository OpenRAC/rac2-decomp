/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/falling_smoke.h"
#include "vector_math.h"


extern u8 *g_spinning_effect_byte; /* the picture */

/* Spawns a flake of dark smoke that flies off, slows down and sways to the ground. It fades out in the second half
   of its life. */
Particle *part_l00_spawn_spinning(VecQuad *position, VecQuad *velocity, int life)
{
    Particle *particle = part_alloc(PARTICLE_FALLING_SMOKE);
    FallingSmoke *smoke;

    if (particle) {
        smoke = (FallingSmoke *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 4);
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = *g_spinning_effect_byte;
        particle->size = math_random_float_range(0.03f, 0.175f) * PARTICLE_SIZE_ONE;
        particle->spin = math_random_int_below(255);
        particle->timer = life;
        *(VecQuad *)particle->position = *position;
        *(VecQuad *)smoke->velocity = *velocity;
        smoke->gravity = math_random_float_range(4.6f, 8.6f) * PER_SEC_SQ(1) /* 1 / (60 * 60) */;
        smoke->full_size = particle->size * 2.0f;
        smoke->spin_speed = math_random_int_range(0, 3);
        smoke->fade_frames = life / 2;
        smoke->sway_angle = math_random_angle();
    }
    return particle;
}
