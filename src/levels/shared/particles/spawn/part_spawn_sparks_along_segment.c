/* KEPT: built with -g (config/cflags.txt), for the nop that its line label puts before the divide. */
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

#define ALPHA 0x7F000000U

/* KEPT: another linker name for math_random_int_below, which is part of the object. */
extern int func_002A77E0_3(int limit);
/* KEPT: the floats come first; they go to registers of their own. */
extern Particle *SpawnSpinningSparkParticle(float jitter, float min_growth, float max_growth, float size,
                                            void *position, int spin_speed, void *velocity, unsigned int color,
                                            int position_w);

/* Spawns six grey puffs half a unit from a position in a direction; they last two seconds. */
void part_spawn_sparks_along_segment(void *unused, void *position, void *direction)
{
    float place[4], half_unit[4], velocity[4];
    float length = FastVecLength(direction);
    float size;
    int i;
    unsigned int gray, green, color;
    unsigned int alpha;
    Particle *particle;

    if (length == 0.0f) {
        return;
    }
    {
        float inverse;

        inverse = 1.0f / length;
        FastVecScale(half_unit, direction, inverse * 0.5f);
    }
    FastVecAdd(place, position, half_unit);

    alpha = ALPHA;
    for (i = 5; i >= 0; i--) {
        /* Nothing uses these two. */
        func_002A77E0_3(2);
        func_002A77E0_3(2);
        size = math_random_float_range(70000.0f, 150000.0f);
        gray = math_random_int_range(10, 127);
        green = (gray << 8) | alpha;
        color = (gray << 16) | green;
        gray = color | gray;
        vec_random_direction(velocity, 0.001f * (1.0f / 60.0f), 0.4f * (1.0f / 60.0f));
        particle = SpawnSpinningSparkParticle(0.3f, 1.0f, 1.01f, size, place, 0, velocity, gray, 1);
        if (particle != 0) {
            FadingPuff *puff = (FadingPuff *)particle->data;

            particle->timer = 120;
            puff->state = PUFF_FADES_OUT_FROM_MAX;
            puff->max_alpha = 127;
            puff->max_timer = *(u8 *)&particle->timer;
        }
    }
}
