#include "common.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/feltzin_enemy_b.h"
#include "structs/moby.h"
#include "globals/feltzin_challenge_state.h"

extern char *feltzin_helper_create(char *a0, int a1);
extern void moby_init_spawned_sub_object_pal(char *object, int flag);
extern FeltzinChallengeState g_level_challenge_state_l05;
extern Cuboid *g_spheres_l05 __attribute__((sda));

/* Sets up a new enemy: starts it at a random spot around its spawn point and creates its two helper objects when needed. */
void feltzin_enemy_init_with_helpers_pal(Moby *obj)
{
    FeltzinEnemyBVars *state = obj->pvars;
    FlightMotion *effect_rec;
    Cuboid *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    effect_rec = moby_get_motion_data(obj);
    effect_rec->max_health = 5;
    moby_init_spawned_sub_object_pal(obj, 1);
    table = &g_spheres_l05[g_level_challenge_state_l05.count];
    state->sound = -1;
    state->info.health = 5.0f;
    state->delay = 0;
    radius = math_random_float_range(0.0f, table->axes[0][0]);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, angle_a, angle_b);
    FastVecAdd(obj->position, table->position, obj->position);
    if (effect_rec->is_active == 1) {
        state->left_engine = feltzin_helper_create(obj, 0);
        state->right_engine = feltzin_helper_create(obj, 1);
    } else {
        state->left_engine = 0;
        state->right_engine = 0;
    }
    obj->scale = 0.02f;
}
