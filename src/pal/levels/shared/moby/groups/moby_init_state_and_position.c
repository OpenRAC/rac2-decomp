#include "common.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/space_enemy.h"
#include "structs/moby.h"

extern int g_level_challenge_state_l05[];
extern int g_level_challenge_state_l05[];
extern Cuboid *g_spheres_l05 __attribute__((sda));
extern void moby_init_spawned_sub_object_pal(char *, int);

/* Sets the object up in its second mode (mode 5) and places it at a random point in the cone of the current challenge record (PAL). */
void moby_init_state_and_position_pal(Moby *obj)
{
    SpaceEnemyVars *sub = obj->pvars;
    Cuboid *table;
    float radius, yaw, pitch;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    moby_get_motion_data(obj)->max_health = 5;
    moby_init_spawned_sub_object_pal(obj, 1);
    table = &g_spheres_l05[g_level_challenge_state_l05[0]];
    sub->info.health = 5.0f;
    sub->sound_2F0 = -1;
    sub->sound_2F4 = -1;
    sub->timer = 0;
    obj->scale = 0.04f;
    radius = math_random_float_range(0.0f, table->axes[0][0]);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, yaw, pitch);
    FastVecAdd(obj->position, table->position, obj->position);
    sub->unk_26C = 0;
}
