#include "common.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"

/* UpdateRotatingBouncingEffect_pal, the PAL copy of UpdateRotatingBouncingEffect: the same C, where 10.0f becomes
   8.666667f and 12.8f becomes 14.76923f. */

extern void part_spawn_explosion_burst_l00_pal(void *, float, float, void *, int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern char g_impact_effect_data[] __attribute__((sda));
extern int coll_test_point(void *, float, int, void *);
extern char g_bounce_surface_normal[];
typedef struct BounceState {
    float velocity[4];
    float spin[4];
    float pivot[3];
    float radius;
    int timer;
    int flags;
    float gravity;
} BounceState;

/* Per-frame update of a bouncing object: runs its timed phases, then moves and bounces it. */
void UpdateRotatingBouncingEffect_pal(Moby *object)
{
    float point[4];
    float rotation[12];
    float after[4], delta[4], probe[4];
    float matrix[16], normalStep[4], axis[4];
    BounceState *state = object->pvars;
    float radius, length, projection;
    switch (object->state) {
    case 0:
        DeleteMoby(object);
        return;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            object->state = 3;
            state->timer = FloatToInt(8.666667f);
            object->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        matrix_mul_vec3(point, state->pivot, object->rot_rows[0]);
        FastVecAdd(point, point, object->position);
        if (state->flags & 2) {
            part_spawn_explosion_burst_l00_pal(object, 0.3f, 10.0f, point, -1);
        } else {
            SpawnExplosionEffects_pal(object, g_impact_effect_data, point, 0.0f, 0.0f,
                5, 3, 5, 1.0f, 0.5f, 9.0f, 0.333f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        }
        DeleteMoby(object);
        return;
    case 3:
        if (fast_dec_word_timer(&state->timer)) {
            DeleteMoby(object);
            return;
        }
        object->alpha = FloatToInt((float)state->timer * 14.76923f);
        break;
    }
    euler_rotation_basis(rotation, state->spin);
    matrix_mul_vec3(point, state->pivot, object->rot_rows[0]);
    multiply_matrix3x3(object->rot_rows[0], rotation, object->rot_rows[0]);
    matrix_mul_vec3(after, state->pivot, object->rot_rows[0]);
    FastVecSub(delta, after, point);
    FastVecSub(object->position, object->position, delta);
    FastVecAdd(object->position, object->position, state->velocity);
    radius = state->radius;
    state->velocity[2] -= state->gravity;
    matrix_mul_vec3(probe, state->pivot, object->rot_rows[0]);
    FastVecAdd(probe, probe, object->position);
    if (coll_test_point(probe, radius, 0, object)) {
        vec_scale_to_length(g_bounce_surface_normal, g_bounce_surface_normal, 1.0f);
        length = FastVecLength(state->velocity);
        projection = FastVecDot(state->velocity, g_bounce_surface_normal);
        if (projection < 0.0f) {
            reflect_vector(state->velocity, state->velocity, g_bounce_surface_normal);
            vec_scale_to_length(normalStep, g_bounce_surface_normal, projection * 0.5f);
            FastVecAdd(state->velocity, state->velocity, normalStep);
            vec_scale_to_length(state->velocity, state->velocity, length);
            FastVecCross(axis, g_bounce_surface_normal, state->velocity);
            vec_scale_to_length(axis, axis, 1.0f);
            math_build_axis_angle_quat(axis, axis, FastVecLength(state->spin));
            quaternion_to_matrix(axis, matrix);
            mat_get_euler_angles(matrix, state->spin);
        }
    }
}
