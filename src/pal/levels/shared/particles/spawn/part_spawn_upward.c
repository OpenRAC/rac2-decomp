#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/particles/keyframes.h"

extern f32 g_upward_particle_offset[4] __attribute__((sda));
extern ParticleKeyframes g_upward_particle_settings __attribute__((sda));

/* Spawns a few upward-moving particles from the object's transformed effect point. */
void part_spawn_upward_pal(Moby *self) {
    f32 point[4];
    f32 velocity[4];
    s32 count, i, adds;
    *(VecQuad *)velocity = 0;
    velocity[2] = 1.0f;
    count = math_random_int_below(2);
    for (i = 0; i < count + 1; i++) {
        matrix_mul_vec3(point, g_upward_particle_offset, self->rot_rows[0]);
        FastVecAdd(point, point, self->position);
        vec_add_random_offset(point, 0.5f);
        vec_scale_to_length(velocity, velocity, math_random_float_range(8.0f, 12.0f) * PAL_SPEED(PER_SEC(1)));
        vec_add_random_offset(velocity, PAL_SPEED(PER_SEC(4)));
        adds = math_random_int_below(2);
        enemy_spawn_record(point, velocity, &g_upward_particle_settings, (void *)adds, math_random_int_range(-2, 2));
    }
}

extern ParticleKeyframes g_spray_particle_settings __attribute__((sda));

/* Emits a small randomized spray from the object's saved effect origin. */
void part_spawn_spray_pal(Moby *self) {
    f32 position[4];
    f32 velocity[4];
    char *state = self->pvars;
    s32 count, i;
    *(VecQuad *)velocity = 0;
    count = math_random_int_below(5);
    for (i = 0; i < count + 1; i++) {
        vec_copy(position, state + 0x90);
        vec_add_random_offset(position, 0.5f);
        vec_add_random_offset(velocity, PAL_SPEED(PER_SEC_SQ(30)));
        enemy_spawn_record(position, velocity, &g_spray_particle_settings, (void *)1, math_random_int_range(-5, 5));
    }
}
