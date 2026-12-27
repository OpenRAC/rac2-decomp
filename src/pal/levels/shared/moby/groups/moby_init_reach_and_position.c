#include "common.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/space_enemy_and.h"
#include "structs/moby.h"

extern int g_level_challenge_state_l05[];
extern int g_level_challenge_state_l05[];
extern Cuboid *g_spheres_l05 __attribute__((sda));
extern void moby_init_spawned_sub_object_pal(char *, int);

/* Gives the object its reach: the table's entry for the object's id picks the record, and
 * the record takes the cone the object was given. */
void moby_init_reach_and_position_pal(Moby *obj)
{
    SpaceEnemyAndVars *sub = obj->pvars;
    Cuboid *table;
    float radius, yaw, pitch;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    moby_get_motion_data(obj)->max_health = 1;
    moby_init_spawned_sub_object_pal(obj, 1);
    table = &g_spheres_l05[g_level_challenge_state_l05[0]];
    sub->loop_sound = -1;
    sub->near_sound = -1;
    sub->info.health = 1.0f;
    sub->fire_delay = 0;
    obj->scale = 0.06f;
    radius = math_random_float_range(0.0f, table->axes[0][0]);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, yaw, pitch);
    FastVecAdd(obj->position, table->position, obj->position);
}
