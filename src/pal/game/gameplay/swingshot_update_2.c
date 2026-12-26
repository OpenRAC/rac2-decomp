#include "common.h"
#include "pvars/nanotech_ball.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern char g_camera_eye_state[];
extern int math_random_int_below(int);
extern float g_sparkle_time_min __attribute__((sda));
extern float g_sparkle_time_max __attribute__((sda));
extern unsigned char g_sparkle_life __attribute__((sda));
extern void *g_sparkle_default_color __attribute__((sda));
extern void *g_sparkle_effect_third __attribute__((sda));
extern void *g_sparkle_other_color __attribute__((sda));
extern float g_sparkle_scale __attribute__((sda));
extern float g_sparkle_scale_third __attribute__((sda));
extern void FastVecSub(void *, void *, void *);
extern float math_random_float_range(float, float);
extern void FastVecScale(void *, void *, float);
extern float math_random_angle(void);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void *part_spawn_hero_relative(void *, void *, void *, int, int, int, float);

/* Spawns two sparkle effects at the object, using a random spin and a color chosen by its flag (PAL: 50 Hz timings). */
void part_spawn_sparkles_pal(Moby *object)
{
    char first[16];
    char second[16];
    char third[16];
    NanotechBallVars *state;
    char *basis;
    void *effect;
    unsigned char kind;
    unsigned char random_seed;

    state = object->pvars;
    FastVecSub(first, g_camera_eye_state, object->position);
    basis = g_hero.gravity_dir;
    FastVecScale(second, basis,
                  math_random_float_range(g_sparkle_time_min * 0.020000001f,
                               g_sparkle_time_max * 0.020000001f));
    math_apply_axis_rotation_to_quat(third, second, first, math_random_angle());

    effect = state->uses_second_colors != 0 ? g_sparkle_other_color : g_sparkle_default_color;
    kind = g_sparkle_life;
    random_seed = (unsigned char)math_random_int_below(255);
    part_spawn_hero_relative(object->position, third, effect, kind, random_seed, 1, g_sparkle_scale);

    kind = g_sparkle_life;
    random_seed = (unsigned char)math_random_int_below(255);
    part_spawn_hero_relative(object->position, third, g_sparkle_effect_third, kind, random_seed, 1, g_sparkle_scale_third);
}
