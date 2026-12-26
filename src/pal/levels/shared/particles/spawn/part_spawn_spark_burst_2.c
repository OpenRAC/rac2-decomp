#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
/* part_l00_spawn_spark_burst_2_pal, the PAL copy of part_l00_spawn_spark_burst_2: the same C, where the lifetime 60
   becomes 50, the rise 0.05 becomes 0.06 and the drag 0.002 becomes 0.00288. The alpha word sits
   in a local set before saved: loop.c then hoists it in pass 1, ahead of saved, which is the order
   of the two in PAL's preheader. */

extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Emits count pairs of sparks at position, moving along direction turned by a random rotation;
   position is jittered a little before each pair. Both arms of the random-bit test are the same
   code: retail keeps the test, so it stays. */
void part_l00_spawn_spark_burst_2_pal(float *position, float *direction, int count, int color)
{
    float velocity[4];
    float previous[4];
    float angles[4];
    char matrix[48];
    float *saved;
    float scale;
    int alpha;
    int spin;
    Particle *particle;
    int i;

    for (i = 0; i < count; i++) {
        scale = math_random_float_range(1.75f, 2.0f);
        spin = math_random_int_below(2);
        if (!spin)
            spin--;
        angles[3] = 0;
        angles[1] = math_random_float_range(-(PI / 2), (PI / 2));
        angles[0] = math_random_float_range(-(PI / 2), (PI / 2));
        angles[2] = math_random_float_range(-(PI / 2), (PI / 2));
        euler_rotation_basis(matrix, angles);
        matrix_mul_vec3(velocity, direction, matrix);

        alpha = 0x4F000000;
        saved = previous;
        vec_scale_to_length(velocity, velocity, 0.05f);
        velocity[2] += PAL_SPEED(0.05f);
        qcopy(saved, position);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);

        if (rand() & 1) {
            particle = part_spawn_ground_effect(position, 50, scale * 0.1f, scale, color | alpha, 0,
                                     spin, velocity, 1, PAL_ACCEL(0.002f));
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 112;
            particle = part_spawn_ground_effect(position, 50, scale * 0.07f, scale * 0.7f, 0x7FFFFFFF, 1,
                                     -spin, velocity, 1, PAL_ACCEL(0.002f));
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 112;
        } else {
            particle = part_spawn_ground_effect(position, 50, scale * 0.1f, scale, color | alpha, 0,
                                     spin, velocity, 1, PAL_ACCEL(0.002f));
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 112;
            particle = part_spawn_ground_effect(position, 50, scale * 0.07f, scale * 0.7f, 0x7FFFFFFF, 1,
                                     -spin, velocity, 1, PAL_ACCEL(0.002f));
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 112;
        }
    }
}
