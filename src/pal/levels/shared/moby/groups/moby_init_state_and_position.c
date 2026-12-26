#include "include_asm.h"

#include "common.h"
#include "pvars/space_enemy.h"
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

/* func_L05_003D1368 is in L05_003D1368-g8.c. */

/* func_L05_003D15E8 is in L05_003D15E8.c. */

/* Sets the object up in its second mode (mode 5) and places it at a random point in the cone of the current challenge record (PAL). */
void moby_init_state_and_position_pal(Moby *obj)
{
    SpaceEnemyVars *sub = obj->pvars;
    char *table;
    float radius, yaw, pitch;

    obj->state = 1;
    obj->flags = obj->flags | MOBY_OWN_MATRIX;
    *(int *)(moby_get_motion_data(obj) + 0x148) = 5;
    moby_init_spawned_sub_object_pal(obj, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    sub->info.health = 5.0f;
    sub->sound_2F0 = -1;
    sub->sound_2F4 = -1;
    sub->timer = 0;
    obj->scale = 0.04f;
    radius = math_random_float_range(0.0f, *(float *)table);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(obj->position, radius, yaw, pitch);
    FastVecAdd(obj->position, table + 0x30, obj->position);
    sub->unk_26C = 0;
}
