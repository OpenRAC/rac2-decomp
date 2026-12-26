#include "common.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/feltzin_enemy_c.h"
#include "structs/moby.h"
#include "globals/feltzin_challenge_state.h"

extern void moby_init_spawned_sub_object_pal(char *object, int flag);
extern void feltzin_enemy_init_position_fast(char *obj);
extern FeltzinChallengeState g_feltzin_challenge_state;
extern char *g_feltzin_enemy_table __attribute__((sda));

/* Sets up a new enemy: starts it at a random spot around its spawn point and resets its timers (faster movement). */
void feltzin_enemy_init_position_fast_pal(Moby *obj)
{
    FeltzinEnemyCVars *state = obj->pvars;
    char *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    *(int *)(moby_get_motion_data(obj) + 0x148) = 5;
    moby_init_spawned_sub_object_pal(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state.count * 128;
    state->delay = 0;
    state->info.health = 5.0f;
    obj->scale = 0.08f;
    radius = math_random_float_range(0.0f, *(float *)table);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, angle_a, angle_b);
    FastVecAdd(obj->position, table + 0x30, obj->position);
}
