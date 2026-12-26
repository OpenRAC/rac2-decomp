#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int TI128 __attribute__((mode(TI)));
extern float g_flying_shot_child_scale __attribute__((sda));
extern s32 g_flying_shot_spark_effect_a __attribute__((sda));
extern s32 g_flying_shot_spark_effect_b __attribute__((sda));
extern float g_flying_shot_vel_init_a __attribute__((sda));
extern float g_flying_shot_vel_init_b __attribute__((sda));
extern float g_flying_shot_vel_init_c __attribute__((sda));
extern float g_flying_shot_vel_init_d __attribute__((sda));
extern u8 g_zero_l23_vec[] MACRO_ADDR;
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float vec_length_xy(void *);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void euler_rotation_basis(void *, void *);
extern void *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, float, float, float, s32);

/* Creates a child shot of the parent moving along its direction, with a ground effect trail. (PAL) */
u8 *flying_shot_create_child_pal(u8 *parent, TI128 *dir_vec, TI128 *start_pos, s32 hit_state, float shot_damage) {
    Moby *child = CreateMoby(0x1230);
    u8 *payload;
    float rotation_random;
    float particle_random;
    float init_vel_0, init_vel_1, init_vel_2, init_vel_3;

    if (child != 0) {
        child->update_dist = 0xFF;
        child->draw_dist = 0xFF;
        child->in_view = 1;
        child->unk_BC = hit_state;
        child->state = 0;
        child->light = *(s64 *)(parent + 0x38);
        qcopy(child->position, start_pos);
        payload = child->pvars;
        qcopy(payload, dir_vec);
        *(u8 **)(payload + 0x10) = parent;
        *(float *)(payload + 0x14) = shot_damage;
        *(float *)(payload + 0x20) = 0.15f;
        child->flags |= 0x208;
        child->rot[2] = FastAddRotations(fast_arc_tan(((float *)dir_vec)[0], ((float *)dir_vec)[1]), 1.5707965f);
        child->rot[0] = -fast_arc_tan(vec_length_xy(dir_vec), ((float *)dir_vec)[2]);
        rotation_random = math_random_angle();
        math_apply_axis_rotation_to_quat(child->rot_rows[2], child->rot_rows[2], child->rot_rows[1], rotation_random);
        math_apply_axis_rotation_to_quat(child->rot_rows, child->rot_rows, child->rot_rows[1], rotation_random);
        euler_rotation_basis(child->rot_rows, child->rot);
        child->alpha = 0x80;
        child->scale = g_flying_shot_child_scale;
        child->flags |= MOBY_OWN_MATRIX;
        *(s32 *)(payload + 0x24) = 0;
        particle_random = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(child->position, 0xC, g_flying_shot_spark_effect_a, 0, 10, g_zero_l23_vec, particle_random * 0.3f, particle_random, 0.0f, 0);
        part_spawn_ground_effect(child->position, 0xC, g_flying_shot_spark_effect_b, 1, -10, g_zero_l23_vec, particle_random * 0.04f, particle_random * 0.4f, 0.0f, 0);
        init_vel_0 = g_flying_shot_vel_init_a;
        init_vel_1 = g_flying_shot_vel_init_b;
        init_vel_2 = g_flying_shot_vel_init_c;
        init_vel_3 = g_flying_shot_vel_init_d;
        *(float *)(payload + 0x30) = init_vel_0;
        *(float *)(payload + 0x34) = init_vel_1;
        *(float *)(payload + 0x38) = init_vel_2;
        *(float *)(payload + 0x3C) = init_vel_3;
    }
    return child;
}
