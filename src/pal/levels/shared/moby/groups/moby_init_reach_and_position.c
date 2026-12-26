#include "include_asm.h"

#include "common.h"
#include "pvars/space_enemy_and.h"
#include "structs/moby.h"

extern void vec_build_spherical_offset(void *, float, float, float);
extern int g_feltzin_challenge_state[];
extern float math_random_float_range(float, float);
extern char *moby_get_motion_data(char *);
extern void FastVecAdd(void *, void *, void *);
extern int g_feltzin_challenge_state[];
extern char *g_feltzin_enemy_table __attribute__((sda));
extern void moby_init_spawned_sub_object_pal(char *, int);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(void *, float, float, float);

/* Gives the object its reach: the table's entry for the object's id picks the record, and
 * the record takes the cone the object was given. */
void moby_init_reach_and_position_pal(Moby *obj)
{
    SpaceEnemyAndVars *sub = obj->pvars;
    char *table;
    float radius, yaw, pitch;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    *(int *)(moby_get_motion_data(obj) + 0x148) = 1;
    moby_init_spawned_sub_object_pal(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    sub->unk_1BC = -1;
    sub->unk_1C0 = -1;
    sub->info.health = 1.0f;
    sub->fire_delay = 0;
    obj->scale = 0.06f;
    radius = math_random_float_range(0.0f, *(float *)table);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, yaw, pitch);
    FastVecAdd(obj->position, table + 0x30, obj->position);
}

