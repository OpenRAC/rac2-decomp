#include "common.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"

#include "structs/vector.h"
extern int g_current_game_mode_l00;
extern s32 g_trail_particle_params_a __attribute__((sda));
extern s32 g_trail_particle_params_b __attribute__((sda));
extern s32 g_trail_particle_params_c __attribute__((sda));

/* Spawns three trail marks at the object's tail unless the game is in state 2. */
void space_draw_tail_trails_pal(Moby *obj)
{
    Vec4 dir, drift, tail, mark1, mark2, mark3;
    float k;

    if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE) return;
    dir.q = 0;
    dir.f[0] = -0.3f;
    dir.f[3] = 1.0f;
    drift.q = 0;
    matrix_mul_vec3(&tail, &dir, obj->rot_rows);
    FastVecAdd(&tail, &tail, obj->position);
    k = 0.4f;
    tail.i[3] = 0;
    qcopy(&mark1, &tail);
    qcopy(&mark2, &tail);
    qcopy(&mark3, &tail);
    vec_add_random_offset(&tail, 0.1f);
    vec_add_random_offset(&mark1, 0.1f);
    vec_add_random_offset(&mark2, 0.1f);
    vec_add_random_offset(&mark3, 0.1f);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * 0.020000001f) * k;
    part_spawn_object_relative_particle(obj, &mark1, &drift, &g_trail_particle_params_a, 1);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * 0.020000001f) * k;
    part_spawn_object_relative_particle(obj, &mark2, &drift, &g_trail_particle_params_b, 1);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * 0.020000001f) * k;
    part_spawn_object_relative_particle(obj, &mark3, &drift, &g_trail_particle_params_c, 1);
}
