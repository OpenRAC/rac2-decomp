#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern u16 *g_entity_group_lists[];
extern u8 *D_L02_001B359C_1[] __attribute__((sda));
extern int g_group_max_index __attribute__((sda));
extern float g_enemy_aim_range __attribute__((sda));
extern float g_enemy_l02_aim_cone_degrees __attribute__((sda));
extern float g_enemy_turn_angle_degrees __attribute__((sda));
extern void FastVecSub(float *, float *, float *);
extern int moby_get_busy_flag(u8 *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void math_apply_axis_rotation_to_quat(float *, float *, char *, float);
extern void FastVecAdd(float *, float *, u8 *);
extern int moby_l01_turn_toward_target_pal(char *, float *);
extern float vec_distance_xy(char *, void *);

/* Looks for a group member in front of the enemy and turns the enemy toward it. Returns 1 if one was found. */
int AimAtGroupEntityInConeL02_pal(char *self) {
    char *state = ((Moby *)self)->pvars;
    float buf[4];
    u16 *entry;
    char *e;
    float saved;
    float turn_radians;
    char *axis;

#define GROUP (*(int *)(state + 0x2EC))
#define ANGLE()                                                                       \
    func_00283248(*(float *)(e + 0x10) - *(float *)(self + 0x10),                    \
                  *(float *)(e + 0x14) - *(float *)(self + 0x14))
    if (GROUP == -1)
        return 0;
    for (entry = g_entity_group_lists[GROUP];
         (GROUP & 0xFF) != 0xFF && GROUP <= g_group_max_index && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_entity_group_lists[GROUP]);
         entry++) {
        e = (char *)D_L02_001B359C_1[0] + ((*entry & 0x7FFF) << 8);
        if (e == 0)
            return 0;
        if (moby_get_busy_flag(e) == 0)
            continue;
        if (!(vec_distance_xy(((Moby *)self)->position, e + 0x10) < g_enemy_aim_range))
            continue;
        if (!(FastDiffRots(((Moby *)self)->rot[2], ANGLE()) < g_enemy_l02_aim_cone_degrees * 0.017453294f))
            continue;
        if (entry == 0)
            return 0;

        FastVecSub(buf, (float *)((Moby *)self)->position, (float *)(e + 0x10));
        axis = ((char *)((Moby *)self)->rot_rows[2]);
        turn_radians = g_enemy_turn_angle_degrees * 0.017453294f;
        math_apply_axis_rotation_to_quat(buf, buf, axis,
                      0.0f <= fast_subtract_rotations(((Moby *)self)->rot[2], ANGLE()) ? -turn_radians : turn_radians);
        FastVecAdd(buf, buf, e + 0x10);
        saved = *(float *)(state + 0x134);
        *(float *)(state + 0x134) = 0.0001f;
        moby_l01_turn_toward_target_pal(self, buf);
        *(float *)(state + 0x134) = saved;
        return 1;
    }
#undef ANGLE
#undef GROUP
    return 0;
}
