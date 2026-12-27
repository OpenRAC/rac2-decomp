#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"

extern struct Particle *part_spawn_water_drop(void *position, void *velocity, int mode, int frames);

#define DROP_COUNT 16
#define RING_COUNT 16

/* A random direction (not even: the pitch is random too), with a random length. */
extern Particle *part_spawn_random_tinted_effect(float size, float rate, void *position, void *velocity, float *surface_z);

extern float g_splash_burst_data MACRO_ADDR; /* the height of the surface */
extern Vec4 g_zero_vector_l06 MACRO_ADDR;

/* Makes a splash: 16 drops that fly up, and 16 rings on the surface around the position. */
void part_spawn_splash_burst(void *unused, void *position)
{
    float vector[4];
    float angle, speed;
    int frames, mode;
    Particle *ring;
    int i;
    float *surface_z = &g_splash_burst_data;

    for (i = DROP_COUNT - 1; i >= 0; --i) {
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, PER_SEC(3));
        vector[0] = FastCos(angle) * speed;
        vector[1] = FastSin(angle) * speed;
        vector[2] = math_random_float_range(PER_SEC(3), PER_SEC(6.5f));
        frames = math_random_int_range(90, 120);
        mode = math_random_int_below(2);
        part_spawn_water_drop(position, vector, mode, frames);
    }
    for (i = 0; i < RING_COUNT; ++i) {
        vec_random_direction(vector, 1.0f, 1.0f);
        FastVecAdd(vector, vector, position);
        vector[2] = g_splash_burst_data + 0.05f;
        ring = part_spawn_random_tinted_effect(math_random_float_range(0.7f, 1.0f), (i == 0) ? 2.0f : -2.0f, vector, &g_zero_vector_l06, surface_z);
        if (ring != 0) {
            ring->timer = FloatToInt(math_random_float_range(30.0f, 60.0f));
        }
    }
}
