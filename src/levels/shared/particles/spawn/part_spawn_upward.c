#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particles/keyframes.h"
#include "vector_math.h"


extern f32 g_upward_particle_offset[4] __attribute__((sda)); /* from the moby, turned with it */
extern ParticleKeyframes g_upward_particle_settings __attribute__((sda));

/* Spawns one or two particles near a point of the moby; they fly up, a little to one side. */
void part_spawn_upward(Moby *moby)
{
    f32 position[4];
    f32 velocity[4];
    s32 count, i, adds;

    *(VecQuad *)velocity = 0;
    velocity[2] = 1.0f;
    count = math_random_int_below(2);
    for (i = 0; i < count + 1; i++) {
        matrix_mul_vec3(position, g_upward_particle_offset, moby->rot_rows);
        FastVecAdd(position, position, moby->position);
        vec_add_random_offset(position, 0.5f);
        vec_scale_to_length(velocity, velocity, math_random_float_range(8.0f, 12.0f) * PER_SEC(1) /* 1 / 60 */);
        vec_add_random_offset(velocity, PER_SEC(4));
        adds = math_random_int_below(2);
        enemy_spawn_record(position, velocity, &g_upward_particle_settings, (void *)adds,
                           math_random_int_range(-2, 2));
    }
}
