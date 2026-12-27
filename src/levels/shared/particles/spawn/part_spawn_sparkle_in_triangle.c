#include "names.h"
/* KEPT: built with -g (config/cflags.txt), for the nop that its line label puts before the divide. */
#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "globals/sparkle_triangle.h"

extern struct Particle *part_spawn_trail_2(void *origin, void *velocity, int life, float gravity);

/* How fast it rises, in units per second squared. */
extern float g_sparkle_l16_speed_min __attribute__((sda));
extern float g_sparkle_l16_speed_max[] __attribute__((sda));
extern int g_sparkle_lifetime_min __attribute__((sda));
extern int g_sparkle_lifetime_max[] __attribute__((sda));
extern int g_sparkle_l16_color __attribute__((sda));
extern int g_sparkle_field_b[] __attribute__((sda)); /* the colour of its other end (assumed) */
extern SparkleTriangle g_sparkle_triangle; /* as the moby sees it */
extern Vec4 g_zero_vector_l16 __attribute__((sda)); /* the velocity */

/* Spawns a sparkle that rises from a random place in a triangle on a moby. */
void part_spawn_sparkle_in_triangle(Moby *moby)
{
    float weights[4];
    VecQuad position[1], part[1];
    SparkleTriangle triangle;
    int life;
    float gravity, inverse_sum;
    Particle *particle;
    f32 *moby_position;
    void *matrix;

    gravity = -(math_random_float_range(g_sparkle_l16_speed_min, g_sparkle_l16_speed_max[0])
                * 0.00027777778f /* 1 / (60 * 60) */);
    life = math_random_int_range(g_sparkle_lifetime_min, g_sparkle_lifetime_max[0]);
    {
        float *weight = weights;
        int i;

        for (i = 2; i >= 0; i--) {
            *weight++ = math_random_float_range(0.0f, 1.0f);
        }
    }
    matrix = moby->rot_rows;
    moby_position = moby->position;
    inverse_sum = 1.0f / (weights[0] + weights[1] + weights[2]);
    {
        float *weight = weights;
        int i;

        for (i = 2; i >= 0; i--, weight++) {
            *weight *= inverse_sum;
        }
    }
    triangle.corners[0] = g_sparkle_triangle.corners[0];
    triangle.corners[1] = g_sparkle_triangle.corners[1];
    triangle.corners[2] = g_sparkle_triangle.corners[2];
    FastVecScale(position, triangle.corners, weights[0]);
    FastVecScale(part, &triangle.corners[1], weights[1]);
    FastVecAdd(position, position, part);
    FastVecScale(part, &triangle.corners[2], weights[2]);
    FastVecAdd(position, position, part);
    matrix_mul_vec3(position, position, matrix);
    FastVecAdd(position, position, moby_position);
    particle = part_spawn_trail_2(position, &g_zero_vector_l16, life, gravity);
    if (particle != 0) {
        particle->color = g_sparkle_l16_color;
        *(s32 *)&particle->size = g_sparkle_field_b[0];
    }
}
