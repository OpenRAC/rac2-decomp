#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"

extern struct Particle *part_spawn_water_drop(void *position, void *velocity, int mode, int frames);

/* part_spawn_splash_burst_pal, the PAL copy of part_spawn_splash_burst: the same C, where the two velocity
   ranges are scaled by 6/5 and the FloatToInt argument by 5/6 as x * 5 + 2 over 6. */
extern void *part_spawn_random_tinted_effect(char *, char *, int, float, float);
extern float g_splash_burst_data MACRO_ADDR;
extern Vec4 g_zero_vector_l06 MACRO_ADDR;

/* Spawns a splash burst at a position: sixteen spark particles thrown upward and sixteen tinted splash effects (PAL: velocities and lifetimes scaled for 50 Hz). */
void part_spawn_splash_burst_pal(void *unused, void *position)
{
    float vector[4];
    float angle, speed;
    int frames, mode;
    Particle *effect;
    int i;
    float *data = &g_splash_burst_data;
    for (i = 15; i >= 0; --i) {
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, PAL_SPEED(0.05f));
        vector[0] = FastCos(angle) * speed;
        vector[1] = FastSin(angle) * speed;
        vector[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(6.5f)));
        frames = math_random_int_range(90, 120);
        mode = math_random_int_below(2);
        part_spawn_water_drop(position, vector, mode, frames);
    }
    for (i = 0; i < 16; ++i) {
        vec_random_direction(vector, 1.0f, 1.0f);
        FastVecAdd(vector, vector, position);
        vector[2] = g_splash_burst_data + 0.05f;
        effect = part_spawn_random_tinted_effect((char *)vector, &g_zero_vector_l06, (int)data, math_random_float_range(0.7f, 1.0f), i == 0 ? 2.0f : -2.0f);
        if (effect != 0)
            effect->timer = FloatToInt((math_random_float_range(30.0f, 60.0f) * 5.0f + 2.0f) * 0.16666667f);
    }
}
