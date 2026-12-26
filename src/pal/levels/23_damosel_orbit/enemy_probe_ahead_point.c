#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemyProbeVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x214];
    /* 0x26C */ s16 unk_26C;
    /* 0x26E */ u16 unk_26E;
} DamoselEnemyProbeVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselChildVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 rate_a;
    /* 0x68 */ f32 rate_b;
    /* 0x6C */ f32 rate_c;
    /* 0x70 */ u8 pad_70[0x210];
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ u8 pad_290[0x10];
    /* 0x2A0 */ void *unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0x2];
    /* 0x2A6 */ s16 timer;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ s32 brake;
} DamoselChildVars;

typedef int TI128 __attribute__((mode(TI)));
extern int g_child_orientation_timer __attribute__((sda));
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern void moby_transform_joint_point(void *, int, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float vec_get_heading_angle(void *, void *, int);
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void func_PAL_002A0F68(void *);
extern void func_002A0F48(void *);
extern void FastVecScale(void *, void *, float);
extern void mat_align_to_dir(void *, void *, void *);
extern int FastDecTimer(short *);
extern void FastVecSub(void *, void *, void *);

extern float g_mothership_surface_radius MACRO_ADDR;
extern int g_enemy_timer_base __attribute__((sda));
extern TI128 g_coll_line_hit_point_2[];
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void func_L22_002F3B38(void *, void *, void *);
extern int CollLine(void *, void *, int, int, int);

#define F(i, k) (((float *)&loc[i])[k])

/* func_PAL_L23_003C4CE8, the PAL copy of func_L23_003C1420: the same C, with the follow timer scaled to 50 Hz. */
/* Looks for a point to move to by casting a ray ahead; on a wall hit picks a point away from it and starts a timed dodge. Returns 1 if one was found. (PAL) */
int enemy_probe_ahead_point_pal(Moby *moby) {
    TI128 loc[8];
    DamoselEnemyProbeVars *vars = moby->pvars;
    int random_index;
    TI128 *hit_ptr;
    TI128 *normal_ptr;
    TI128 *target_ptr;
    TI128 *dest_ptr;

    loc[1] = 0;
    F(1, 2) = vars->unk_54 + vars->unk_50;
    loc[2] = 0;
    F(2, 0) = 4.0f;
    loc[0] = loc[1];
    random_index = math_random_int_below(8);
    F(2, 1) = (float)random_index * 0.4285714626f + -1.5f;
    F(2, 2) = vars->unk_54 + vars->unk_50;
    loc[1] = loc[2];
    FastVecScale(&loc[0], moby->rot_rows[2], F(0, 2));
    FastVecAdd(&loc[0], &loc[0], moby->position);
    matrix_mul_vec3(&loc[1], &loc[1], moby->rot_rows);
    FastVecAdd(&loc[1], &loc[1], moby->position);
    if (CollLine(&loc[0], &loc[1], 0x12, 0, 0) != 0) {
    hit_ptr = &g_coll_line_hit_point_2[2];
    normal_ptr = &loc[2];
    qcopy(normal_ptr, hit_ptr);
    loc[5] = 0;
    F(5, 0) = 0.0009765625f;
    F(5, 1) = 0.0009765625f;
    F(5, 2) = 0.0009765625f;
    func_L22_002F3B38(normal_ptr, normal_ptr, &loc[5]);
    hit_ptr -= 2;
    vec_scale_to_length(normal_ptr, normal_ptr, 1.0f);
    FastVecSub(&loc[3], &loc[0], hit_ptr);
    { float d = FastVecDot(&loc[3], normal_ptr);
    FastVecScale(&loc[4], normal_ptr, d); }
    FastVecSub(&loc[6], &loc[3], &loc[4]);
    vec_scale_to_length(&loc[6], &loc[6], -30.0f);
    target_ptr = (TI128 *)((char *)vars + 0x2D0);
    FastVecAdd(target_ptr, moby->position, &loc[6]);
    dest_ptr = &loc[7];
    FastVecSub(dest_ptr, target_ptr, g_hero.motion.gravity_point);
    vec_scale_to_length(dest_ptr, dest_ptr, g_mothership_surface_radius);
    FastVecAdd(dest_ptr, dest_ptr, g_hero.motion.gravity_point);
    qcopy(target_ptr, dest_ptr);
    random_index = g_enemy_timer_base;
    vars->unk_26C = 1;
    vars->unk_26E = ((s32)(g_enemy_timer_base + math_random_int_range(-random_index / 2, random_index / 2)) * 5 + 2) / 6;
    vec_scale_to_length(normal_ptr, normal_ptr, 10.0f);
    FastVecAdd(normal_ptr, normal_ptr, hit_ptr);
    return 1;
    }
    return 0;
}

/* Turns the linked child part toward the hero (or toward its joint) with a timed twist and aligns it to the enemy's direction. (PAL) */
void child_update_orientation_pal(Moby *moby) {
    TI128 hero_dir[1], joint_matrix[3], twist_a[1], back_dir[1], twist_matrix[3], back_dir_2[1];
    float zero_a, zero_b;
    DamoselChildVars *vars = moby->pvars;
    float heading;
    float min_speed;
    float max_speed;
    float accel;

    if (moby->behavior == 2 || vars->timer != 0)
        moby_transform_joint_to_world(moby, 1, ((char *)vars->unk_2A0) + 0x10);
    else
        moby_copy_joint_transform_to_object(moby, vars->unk_2A0, 1, 0);
    if (moby->behavior == 2) {
        if (vars->timer == 0)
            vars->brake = 0;
        FastVecSub(hero_dir, g_hero.motion.pos, ((char *)vars->unk_2A0) + 0x10);
        heading = vec_get_heading_angle(vars->unk_2A0, hero_dir, 0);
        max_speed = vars->rate_b + vars->rate_b;
        min_speed = vars->rate_a;
        accel = vars->rate_c;
        zero_a = 0;
        math_approach_target_with_direction_mode(&zero_a, heading, min_speed, max_speed, accel, &vars->brake, 0);
        qzero_nc(twist_a);
        ((float *)twist_a)[2] = *(float *)&vars->brake;
        euler_rotation_basis(joint_matrix, twist_a);
        multiply_matrix3x3(((char *)vars->unk_2A0) + 0xC0, ((char *)vars->unk_2A0) + 0xC0, joint_matrix);
        func_PAL_002A0F68(vars->unk_2A0);
        *(unsigned short *)(((char *)vars->unk_2A0) + 0x34) |= 0x106;
        func_002A0F48(vars->unk_2A0);
        FastVecScale(back_dir, vars->unk_280, -1.0f);
        mat_align_to_dir(((char *)vars->unk_2A0) + 0xC0, back_dir, 0);
        vars->timer = ((s32)(g_child_orientation_timer) * 5 + 2) / 6;
        return;
    }
    {
        short v = vars->timer;

        if (v != 0) {
            if (v == ((s32)(g_child_orientation_timer) * 5 + 2) / 6)
                vars->brake = 0;
            *hero_dir = 0;
            ((float *)hero_dir)[0] = 1.0f;
            ((float *)hero_dir)[3] = 1.0f;
            moby_transform_joint_point(moby, 1, joint_matrix);
            qzero_nc(twist_a);
            matrix_mul_vec3(hero_dir, hero_dir, joint_matrix);
            heading = vec_get_heading_angle(vars->unk_2A0, hero_dir, 0);
            min_speed = vars->rate_a + vars->rate_a;
            accel = vars->rate_c;
            max_speed = vars->rate_b * 4.0f;
            zero_b = 0;
            math_approach_target_with_direction_mode(&zero_b, heading, min_speed, max_speed, accel, &vars->brake, 0);
            qzero_nc(back_dir);
            ((float *)back_dir)[2] = *(float *)&vars->brake;
            euler_rotation_basis(twist_matrix, back_dir);
            multiply_matrix3x3(((char *)vars->unk_2A0) + 0xC0, ((char *)vars->unk_2A0) + 0xC0, twist_matrix);
            func_PAL_002A0F68(vars->unk_2A0);
            *(unsigned short *)(((char *)vars->unk_2A0) + 0x34) |= 0x106;
            func_002A0F48(vars->unk_2A0);
            FastVecScale(back_dir_2, vars->unk_280, -1.0f);
            mat_align_to_dir(((char *)vars->unk_2A0) + 0xC0, back_dir_2, 0);
            FastDecTimer((short *)&vars->timer);
        }
    }
}
