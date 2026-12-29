#include "common.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/space_mission.h"
#include "pvars/point_route.h"

/* The private data of the object, as far as this file uses it. */

extern Cuboid *g_spheres_l05 __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l05;
extern void space_enemy_spawn_pal(char *object, int flag);

/* Spawns the object's effect: marks the object, takes one record of the shared
   128-byte table by the global index and gives it a random position. */
void moby_init_effect_from_table_pal(Moby *object)
{
    PointRouteVars *sub = object->pvars;
    Cuboid *table;
    float radius, yaw, pitch;

    object->state = 1;
    object->flags = object->flags | MOBY_OWN_MATRIX;
    moby_get_flight_motion(object)->max_health = 1;
    space_enemy_spawn_pal(object, 1);
    table = &g_spheres_l05[g_space_mission_state_l05.arena_sphere];
    sub->timer = 0x64;
    sub->sound_1C0 = -1;
    sub->sound_1C4 = -1;
    sub->info.health = 1.0f;
    radius = math_random_float_range(0.0f, table->axes[0][0]);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(object->position, radius, yaw, pitch);
    FastVecAdd(object->position, table->position, object->position);
    sub->has_arrived = 0;
    object->scale = 0.02f;
}
