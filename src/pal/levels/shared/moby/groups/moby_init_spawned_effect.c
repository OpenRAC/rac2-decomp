#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern char *g_feltzin_enemy_table __attribute__((sda));
extern int g_feltzin_challenge_state[];
extern char *moby_get_motion_data(char *object);
extern void moby_init_spawned_sub_object_pal(char *object, int flag);
extern float math_random_float_range(float a, float b);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(char *dst, float a, float b, float c);
extern void FastVecAdd(char *dst, char *src, char *src2);

/* Spawns the object's effect: marks the object, takes one record of the shared
   128-byte table by the global index and gives it a random position. */
void moby_init_spawned_effect_pal(Moby *object)
{
    char *sub = object->pvars;
    char *table;
    float radius, yaw, pitch;

    object->state = 1;
    object->flags = object->flags | 0x100;
    *(int *)(moby_get_motion_data(object) + 0x148) = 1;
    moby_init_spawned_sub_object_pal(object, 1);
    table = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    *(int *)(sub + 0x1C8) = 0x64;
    *(int *)(sub + 0x1C0) = -1;
    *(int *)(sub + 0x1C4) = -1;
    *(float *)(sub + 0x180) = 1.0f;
    radius = math_random_float_range(0.0f, *(float *)table);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(object->position, radius, yaw, pitch);
    FastVecAdd(object->position, table + 0x30, object->position);
    *(int *)(sub + 0x1B8) = 0;
    object->scale = 0.02f;
}


