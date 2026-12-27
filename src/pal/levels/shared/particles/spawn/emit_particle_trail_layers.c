#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "globals/part_tex_by_type.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

#include "pvars/lancer.h"
#include "structs/moby.h"
extern PartTexByType g_particle_texture_table_l00;
extern Vec4 g_zero_vector_l00 __attribute__((sda));

/* Emit the two layers of a short particle trail. */
void EmitParticleTrailLayers_pal(Moby *moby)
{
    float point[3], offset[3], step[3], jitter[3];
    float *state = (float *)(((LancerVars *)moby->pvars)->values_14);
    float size = 0.175f;
    int i;
    point[0] = state[0];
    point[1] = state[1];
    point[2] = state[2];
    point[3] = 0.0f;
    FastVecScale(offset, moby->rot_rows[1], -0.1f);
    FastVecAdd(point, point, offset);
    FastVecScale(step, moby->rot_rows[2], 0.15f);
    FastVecAdd(point, point, step);
    FastVecScale(step, moby->rot_rows[2], -PER_SEC(2));
    for (i = 8; i >= 0; i--) {
        Particle *particle;
        int rotation;
        jitter[0] = point[0] + math_random_signed_float_range(0.0f, 0.1f);
        jitter[1] = point[1] + math_random_signed_float_range(0.0f, 0.1f);
        jitter[2] = point[2] + math_random_signed_float_range(0.0f, 0.1f);
        rotation = math_random_int_below(255);
        part_spawn_gravity_fade(jitter, &g_zero_vector_l00, 3, 0x808080, rotation, 127, 127,
                      size * 210000.0f, size * 210000.0f, 0.0f, 1);
        particle = part_spawn_gravity_fade(point, &g_zero_vector_l00, 3, 0x203080, rotation, 16, 16,
                                 262500.0f, 262500.0f, 0.0f, 1);
        if (particle)
            particle->texture = *g_particle_texture_table_l00.spark_colors;
        FastVecAdd(point, point, step);
    }
}
