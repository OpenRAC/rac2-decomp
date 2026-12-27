#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/nanotech_ball.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

extern CameraSystem g_camera;
extern float g_sparkle_time_min __attribute__((sda));
extern float g_sparkle_time_max __attribute__((sda));
extern unsigned char g_sparkle_life __attribute__((sda));
extern void *g_sparkle_default_color __attribute__((sda));
extern void *g_sparkle_effect_third __attribute__((sda));
extern void *g_sparkle_other_color __attribute__((sda));
extern float g_sparkle_scale __attribute__((sda));
extern float g_sparkle_scale_third __attribute__((sda));
extern void *part_spawn_hero_relative(void *, void *, void *, int, int, int, float);

/* Spawns two sparkle effects at the object, using a random spin and a color chosen by its flag (PAL: 50 Hz timings). */
void part_spawn_sparkles_pal(Moby *moby)
{
    char to_camera[16];
    char speed[16];
    char velocity[16];
    NanotechBallVars *vars;
    char *basis;
    void *effect;
    unsigned char kind;
    unsigned char random_seed;

    vars = moby->pvars;
    FastVecSub(to_camera, g_camera.pos, moby->position);
    basis = g_hero.gravity_dir;
    FastVecScale(speed, basis,
                  math_random_float_range(g_sparkle_time_min * PAL_SPEED(PER_SEC(1)),
                               g_sparkle_time_max * PAL_SPEED(PER_SEC(1))));
    math_apply_axis_rotation_to_quat(velocity, speed, to_camera, math_random_angle());

    effect = vars->uses_second_colors != 0 ? g_sparkle_other_color : g_sparkle_default_color;
    kind = g_sparkle_life;
    random_seed = (unsigned char)math_random_int_below(255);
    part_spawn_hero_relative(moby->position, velocity, effect, kind, random_seed, 1, g_sparkle_scale);

    kind = g_sparkle_life;
    random_seed = (unsigned char)math_random_int_below(255);
    part_spawn_hero_relative(moby->position, velocity, g_sparkle_effect_third, kind, random_seed, 1, g_sparkle_scale_third);
}
