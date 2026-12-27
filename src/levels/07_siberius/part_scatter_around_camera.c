#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/snowfall.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

extern CameraSystem g_camera_l07;
extern char *part_spawn_snow(float *, float *, s32, s32);

/* Scatter 200 particles around the camera target, then set the moby's position 4 ahead of it. */
void part_scatter_around_camera(Moby *moby)
{
    f32 pos[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 ahead[4] __attribute__((aligned(16)));
    SnowfallVars *vars = moby->pvars;
    s32 i;

    for (i = 0; i < 200; i++) {
        math_random_planar_offset(pos, 15.0f);
        pos[2] = math_random_float_range(-7.0f, 7.0f);
        FastVecAdd(pos, pos, g_camera_l07.pos);
        FastVecScale(ahead, g_camera_l07.matrix[0], 4.0f);
        FastVecAdd(pos, ahead, pos);
        math_random_planar_offset(vel, vars->drift_speed * PER_SEC(1));
        vel[2] = -(vars->fall_speed * PER_SEC(1)) * math_random_float_range(0.8f, 1.2f);
        part_spawn_snow(pos, vel, 0, 1);
    }
    FastVecScale(ahead, g_camera_l07.matrix[0], 4.0f);
    FastVecAdd(vars->center, ahead, g_camera_l07.pos);
}
