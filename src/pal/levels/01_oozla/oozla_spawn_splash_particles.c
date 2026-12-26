#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern float g_ground_probe_height __attribute__((sda));
extern float coll_probe_ground_height_below(void *, int, float);
extern void *moby_spawn_scaled_effect(void *, float);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void *part_spawn_ripple(void *, void *, int, float, float);
extern void *part_spawn_water_drop_pal(void *, void *, int, int);

/* Makes a water splash at the object: a few big ripples and many small droplets that fly up (PAL version). */
void OozlaSpawnSplashParticles_pal(Moby *moby)
{
    float center[4], velocity[4], position[4];
    float angle, radius;
    int i, j, type, lifetime;
    int scale = 2;

    qcopy(center, moby->position);
    center[2] = g_ground_probe_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    moby_spawn_scaled_effect(center, 4.5f);
    for (i = 4; i >= 0; --i) {
        velocity[0] = moby->position[0] + scale * math_random_float_range(-0.3f, 0.3f);
        velocity[1] = moby->position[1] + scale * math_random_float_range(-0.3f, 0.3f);
        velocity[2] = g_ground_probe_height;
        part_spawn_ripple(velocity, &g_ground_probe_height, -1, scale * math_random_float_range(0.3f, 0.6f), 5250.0f);
    }
    for (j = 39; j >= 0; --j) {
        angle = math_random_angle();
        radius = scale * math_random_float_range(0.0f, 0.060000002f);
        velocity[0] = FastCos(angle) * radius;
        velocity[1] = FastSin(angle) * radius;
        velocity[2] = scale * math_random_float_range(0.040000003f, 0.10000001f);
        position[0] = moby->position[0] + velocity[0] * 8.0f;
        position[1] = moby->position[1] + velocity[0] * 8.0f;
        position[2] = g_ground_probe_height - math_random_float_range(0.0f, 0.2f);
        type = math_random_int_below(2);
        lifetime = math_random_int_range(90, 120);
        part_spawn_water_drop_pal(position, velocity, type, scale * lifetime);
    }
}
