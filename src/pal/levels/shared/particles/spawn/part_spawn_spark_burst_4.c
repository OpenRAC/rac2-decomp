#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"

#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern char *part_spawn_spinning_spark_pal(float, float *, float, float, float, int, float *, int, int);

/* Spawns count short-lived sparks at a position, each with a random spread, a direction from the matrix and a tint taken from the colour; optionally marks them with effect type 0x44. */
void part_spawn_spark_burst_l01_pal(float *position, float *matrix, int count, int color, int flag, float max_speed, float scale, float k) {
    float velocity[4];
    float size;
    int faded_color;
    char *particle;
    char *spark_data;
    int i;

    for (i = 0; i < count; i++) {
        size = scale * math_random_float_range(70000.0f, 150000.0f);
        faded_color = FastTweenColor(0, color, math_random_float_range(0.2f, 1.0f));
        vec_random_direction(velocity, 0.0f, max_speed);
        FastVecAdd(velocity, velocity, matrix);
        particle = part_spawn_spinning_spark_pal(scale * 0.5f, position, 1.0f, k, size, 0, velocity, color, 0);
        if (particle != 0) {
            FLD(particle, s16, 0xA) = 0x64;
            spark_data = particle + 0x20;
            FLD(spark_data, int, 4) = 2;
            FLD(spark_data, u8, 0xA) = faded_color >> 24;
            FLD(spark_data, u8, 0xB) = FLD(particle, u8, 0xA);
            if (flag != 0) {
                FLD(particle, u8, 3) = PARTICLE_BLENDS;
            }
        }
    }
}
