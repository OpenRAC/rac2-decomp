#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void *part_spawn_random_tinted_effect(float, float, float *, float *, float *);

/* Every so often, puffs out two small particles to the sides of the hero (PAL). */
void part_emit_hero_side_particles_pal(char *self, int threshold)
{
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    float f;
    float r;
    int n;
    int i;


    n = g_hero.wake_count + 1;
    g_hero.wake_count = n;
    if (threshold < (short)n) {
        for (i = 0; i < 2; i++) {
            if (i == 0)
                f = FastAddRotations(g_hero.motion.rot[2], 0.785398006f);
            else
                f = fast_subtract_rotations(g_hero.motion.rot[2], 0.785398006f);
            v[0] = FastCos(f) * 0.012000001f;
            v[1] = FastSin(f) * 0.012000001f;
            w[0] = g_hero.motion.pos[0] + v[0] * 18.0f;
            w[1] = g_hero.motion.pos[1] + v[1] * 18.0f;
            w[2] = g_hero.water_surface_z;
            v[2] = 0.0f;
            v[0] = v[0] - FastCos(g_hero.motion.rot[2]) * 0.030000001f;
            v[1] = v[1] - FastSin(g_hero.motion.rot[2]) * 0.030000001f;
            r = math_random_float_range(0.4f, 0.5f);
            part_spawn_random_tinted_effect(r, i == 0 ? 2.0f : -2.0f, w, v, &g_hero.water_surface_z);
            g_hero.wake_count = self == 0 ? 0 : math_random_int_below((int)self);
        }
    }
}


typedef struct { u8 pos[16]; s32 kind, life; f32 z, rate; } Spark;
typedef struct {
    u8 f0, f1, f2, f3;
    u32 color;
    u8 f8, f9, padA[2];
    f32 fC, pos[4];
    Spark s;
} Effect;
extern float math_random_angle(void);
extern int math_random_int_range(int, int);
extern Effect *part_spawn_water_drop_pal(void *, void *, int, int);

/* Every so often, sprinkles a small spark particle near the hero that drifts the way the hero moves (PAL). */
void part_emit_hero_trail_spark_pal(int period, int threshold)
{
    Hero *state = &g_hero;
    float position[4];
    float velocity[4];
    float angle;
    float radius;
    int lifetime;
    (state->spray_count)++;
    if (threshold < state->spray_count) {
        position[0] = state->motion.pos[0] + math_random_float_range(-0.15f, 0.15f) + state->motion.displacement[0] * 8.0f;
        position[1] = state->motion.pos[1] + math_random_float_range(-0.15f, 0.15f) + state->motion.displacement[1] * 8.0f;
        position[2] = state->water_surface_z + 0.1f;
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.060000002f);
        velocity[0] = FastCos(angle) * radius + state->motion.displacement[0] * 0.75f;
        velocity[1] = FastSin(angle) * radius + state->motion.displacement[1] * 0.75f;
        velocity[2] = math_random_float_range(0.060000002f, 0.13000001f);
        lifetime = math_random_int_range(90, 120);
        if (state->water_depth < 0.25f)
            part_spawn_water_drop_pal(position, velocity, 3, lifetime);
        else
            part_spawn_water_drop_pal(position, velocity, 1, lifetime);
        g_hero.spray_count = math_random_int_below(period);
    }
}




