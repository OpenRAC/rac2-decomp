#include "common.h"
#include "structs/space_mission.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/space_enemy_and.h"
#include "structs/moby.h"

extern SpaceMissionState g_space_mission_state_l05;
extern SpaceMissionState g_space_mission_state_l05;
extern Cuboid *g_spheres_l05 __attribute__((sda));
extern void space_enemy_spawn_pal(char *, int);

/* Gives the object its reach: the table's entry for the object's id picks the record, and
 * the record takes the cone the object was given. */
void moby_init_reach_and_position_pal(Moby *moby)
{
    SpaceEnemyAndVars *sub = moby->pvars;
    Cuboid *spawn_cuboid;
    float radius, angle_a, angle_b;

    moby->state = 1;
    moby->flags = moby->flags | MOBY_OWN_MATRIX;
    moby_get_flight_motion(moby)->max_health = 1;
    space_enemy_spawn_pal(moby, 1);
    spawn_cuboid = &g_spheres_l05[g_space_mission_state_l05.arena_sphere];
    sub->loop_sound = -1;
    sub->near_sound = -1;
    sub->info.health = 1.0f;
    sub->fire_delay = 0;
    moby->scale = 0.06f;
    radius = math_random_float_range(0.0f, spawn_cuboid->axes[0][0]);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(moby->position, radius, angle_a, angle_b);
    FastVecAdd(moby->position, spawn_cuboid->position, moby->position);
}
