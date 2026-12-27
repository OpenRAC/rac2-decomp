#include "common.h"
#include "structs/space_mission.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/space_enemy.h"
#include "structs/moby.h"

extern SpaceMissionState g_space_mission_state_l05;
extern SpaceMissionState g_space_mission_state_l05;
extern Cuboid *g_spheres_l05 __attribute__((sda));
extern void space_enemy_spawn_pal(char *, int);

/* Sets the object up in its second mode (mode 5) and places it at a random point in the cone of the current challenge record (PAL). */
void moby_init_state_and_position_pal(Moby *moby)
{
    SpaceEnemyVars *sub = moby->pvars;
    Cuboid *spawn_cuboid;
    float radius, angle_a, angle_b;

    moby->state = 1;
    moby->flags = moby->flags | MOBY_OWN_MATRIX;
    moby_get_flight_motion(moby)->max_health = 5;
    space_enemy_spawn_pal(moby, 1);
    spawn_cuboid = &g_spheres_l05[g_space_mission_state_l05.arena_sphere];
    sub->info.health = 5.0f;
    sub->sound_2F0 = -1;
    sub->sound_2F4 = -1;
    sub->timer = 0;
    moby->scale = 0.04f;
    radius = math_random_float_range(0.0f, spawn_cuboid->axes[0][0]);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(moby->position, radius, angle_a, angle_b);
    FastVecAdd(moby->position, spawn_cuboid->position, moby->position);
    sub->unk_26C = 0;
}
