#include "structs/particle.h"
#include "names.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

/* Helpers under the names of the linker; each comment says what they do here (assumed). */
extern Particle *SpawnSpinningSparkParticle(float jitter, float *position, float size_factor_min, float size_factor_max,
                                     float size, int spin_speed, float *velocity, int color,
                                     int carry); /* SpawnSpinningSparkParticle */

/* Spawns count glows that fly out of a place in random directions and fade out over two seconds, each with its own
   share of the colour's alpha. */
void part_spawn_spark_burst_l01(float *position, float *matrix, int count, int color, int blends, float max_speed,
                                float scale, float size_factor_max)
{
    float velocity[4];
    float size;
    int faded_color;
    Particle *particle;
    FadingPuff *puff;
    int i;

    for (i = 0; i < count; i++) {
        size = scale * math_random_float_range(70000.0f, 150000.0f);
        faded_color = FastTweenColor(0, color, math_random_float_range(0.2f, 1.0f));
        vec_random_direction(velocity, 0.0f, max_speed);
        FastVecAdd(velocity, velocity, matrix);
        particle = SpawnSpinningSparkParticle(scale * 0.5f, position, 1.0f, size_factor_max, size, 0, velocity, color, 0);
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
