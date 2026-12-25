#include "structs/particle.h"
#include "structs/particles/fading_puff.h"

/* Helpers under the names of the linker; each comment says what they do here (assumed). */
extern float ref_L01_002E1680_00(float low, float high); /* math_random_float_range */
extern int ref_L01_002E1680_01(int from, int to, float amount); /* FastTweenColor */
extern void ref_L01_002E1680_02(float *out, float low, float high); /* vec_random_direction */
extern void ref_L01_002E1680_03(float *out, float *vector, float *matrix); /* matrix_mul_vec3 */
extern Particle *ref_L01_002E1680_04(float jitter, float *position, float size_factor_min, float size_factor_max,
                                     float size, int spin_speed, float *velocity, int color,
                                     int carry); /* SpawnSpinningSparkParticle */

/* Spawns count glows that fly out of a place in random directions and fade out over two seconds, each with its own
   share of the colour's alpha. */
void part_l01_spawn_spark_burst(float *position, float *matrix, int count, int color, int blends, float max_speed,
                                float scale, float size_factor_max)
{
    float velocity[4];
    float size;
    int faded_color;
    Particle *particle;
    FadingPuff *puff;
    int i;

    for (i = 0; i < count; i++) {
        size = scale * ref_L01_002E1680_00(70000.0f, 150000.0f);
        faded_color = ref_L01_002E1680_01(0, color, ref_L01_002E1680_00(0.2f, 1.0f));
        ref_L01_002E1680_02(velocity, 0.0f, max_speed);
        ref_L01_002E1680_03(velocity, velocity, matrix);
        particle = ref_L01_002E1680_04(scale * 0.5f, position, 1.0f, size_factor_max, size, 0, velocity, color, 0);
        if (particle != 0) {
            particle->timer = 120;
            puff = (FadingPuff *)particle->data;
            puff->state = PUFF_FADES_OUT_FROM_MAX;
            puff->max_alpha = faded_color >> 24;
            puff->max_timer = particle->timer;
            if (blends != 0) {
                particle->blend = PARTICLE_BLENDS;
            }
        }
    }
}
