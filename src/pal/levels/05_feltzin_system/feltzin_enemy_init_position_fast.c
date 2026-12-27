#include "common.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "vector_math.h"
#include "game/moby.h"

#include "pvars/feltzin_enemy_c.h"
#include "structs/moby.h"
#include "structs/space_mission.h"

extern void space_enemy_spawn_pal(char *object, int flag);
extern SpaceMissionState g_space_mission_state_l05;
extern Cuboid *g_spheres_l05 __attribute__((sda));

/* Sets up a new enemy: starts it at a random spot around its spawn point and resets its timers (faster movement). */
void feltzin_enemy_init_position_fast_pal(Moby *obj)
{
    FeltzinEnemyCVars *state = obj->pvars;
    Cuboid *table;
    float radius, angle_a, angle_b;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    moby_get_flight_motion(obj)->max_health = 5;
    space_enemy_spawn_pal(obj, 1);
    table = &g_spheres_l05[g_space_mission_state_l05.arena_sphere];
    state->delay = 0;
    state->info.health = 5.0f;
    obj->scale = 0.08f;
    radius = math_random_float_range(0.0f, table->axes[0][0]);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, angle_a, angle_b);
    FastVecAdd(obj->position, table->position, obj->position);
}
