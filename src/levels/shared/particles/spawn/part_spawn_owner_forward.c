/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copy. */
#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particles/growing_fading.h"
#include "vector_math.h"


extern u8 *g_forward_particle_byte; /* the picture */
extern void moby_get_facing_direction(void *position, void *out);

/* Spawns a cloud that drifts the way moby_get_facing_direction gives for its owner. When the w of position is -1 it
   starts 0.3 behind the owner. */
Particle *part_spawn_owner_forward(Moby *owner, VecQuad *position, int blend, int min_life, int max_life, float size)
{
    union {
        VecQuad q;
        float f[4];
    } direction;
    Particle *particle = part_alloc(PARTICLE_GROWING_FADING);
    GrowingFading *data;
    float *owner_position;
    int gray;

    if (particle) {
        data = (GrowingFading *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = blend;
        particle->shape = 0;
        particle->spin = math_random_int_below(255);
        particle->texture = *g_forward_particle_byte;
        particle->timer = math_random_int_range(min_life, max_life);
        data->life = particle->timer;
        particle->size = size * (PARTICLE_SIZE_ONE * 3.0f);
        if (((float *)position)[3] == -1.0f) {
            vec_clear_128(&direction.q);
            direction.f[3] = 1.0f;
            direction.f[0] = -0.3f;
            matrix_mul_vec3(&direction, &direction, owner->rot_rows);
            FastVecAdd(particle->position, &direction, owner->position);
        } else {
            *(VecQuad *)particle->position = *position;
        }
        owner_position = owner->position;
        particle->position[0] += math_random_float_range(-0.015f, 0.015f);
        particle->position[1] += math_random_float_range(-0.015f, 0.015f);
        particle->position[2] += math_random_float_range(-0.015f, 0.015f);
        moby_get_facing_direction(owner_position, &direction);
        FastVecScale(data->velocity, &direction, math_random_float_range(0.01f, 0.015f));
        data->alpha = math_random_int_range(80, 200);
        gray = math_random_int_range(96, 128);
        data->color = gray + (gray << 8) + (gray << 16);
        particle->color = data->color | ((unsigned)data->alpha << 24);
    }
    return particle;
}
