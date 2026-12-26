#include "common.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/feltzin_enemy_b.h"
#include "structs/moby.h"
#include "globals/feltzin_challenge_state.h"

extern char *feltzin_helper_create(char *a0, int a1);
extern void moby_init_spawned_sub_object_pal(char *object, int flag);
extern FeltzinChallengeState g_feltzin_challenge_state;
extern char *g_feltzin_enemy_table __attribute__((sda));

/* Sets up a new enemy: starts it at a random spot around its spawn point and creates its two helper objects when needed. */
void feltzin_enemy_init_with_helpers_pal(Moby *obj)
{
    FeltzinEnemyBVars *state = obj->pvars;
    char *effect_rec;
    char *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    effect_rec = moby_get_motion_data(obj);
    *(int *)(effect_rec + 0x148) = 5;
    moby_init_spawned_sub_object_pal(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state.count * 128;
    state->sound = -1;
    state->info.health = 5.0f;
    state->delay = 0;
    radius = math_random_float_range(0.0f, *(float *)table);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, angle_a, angle_b);
    FastVecAdd(obj->position, table + 0x30, obj->position);
    if (*(int *)(effect_rec + 0x110) == 1) {
        state->left_engine = feltzin_helper_create(obj, 0);
        state->right_engine = feltzin_helper_create(obj, 1);
    } else {
        state->left_engine = 0;
        state->right_engine = 0;
    }
    obj->scale = 0.02f;
}
