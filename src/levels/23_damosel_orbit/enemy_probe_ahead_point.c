#include "names.h"
/* Casts the ray ahead of the object and, on a hit, places the follow point against the surface. */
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

typedef int TI128 __attribute__((mode(TI)));

extern float g_mothership_surface_radius MACRO_ADDR;
extern int g_enemy_timer_base __attribute__((sda));

extern TI128 g_coll_line_hit_point_2[];

extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void func_L22_002F3B38(void *, void *, void *);
extern int CollLine(void *, void *, int, int, int);

#define F(i, k) (((float *)&loc[i])[k])

/* Fires a ray ahead of the enemy; on a hit it picks a new point to move toward next to the wall and returns 1. */
int enemy_probe_ahead_point(Moby *moby) {
    TI128 loc[8];
    DamoselEnemyProbeVars *vars = moby->pvars;
    int value;
    TI128 *hit_info;
    TI128 *hit_normal;
    TI128 *follow_point;
    TI128 *clamped_point;

    loc[1] = 0;
    F(1, 2) = vars->unk_54 + vars->unk_50;
    loc[2] = 0;
    F(2, 0) = 4.0f;
    loc[0] = loc[1];
    value = math_random_int_below(8);
    F(2, 1) = (float)value * 0.4285714626f + -1.5f;
    F(2, 2) = vars->unk_54 + vars->unk_50;
    loc[1] = loc[2];
    FastVecScale(&loc[0], moby->rot_rows[2], F(0, 2));
    FastVecAdd(&loc[0], &loc[0], moby->position);
    matrix_mul_vec3(&loc[1], &loc[1], moby->rot_rows);
    FastVecAdd(&loc[1], &loc[1], moby->position);
    if (CollLine(&loc[0], &loc[1], 0x12, 0, 0) != 0) {
    hit_info = &g_coll_line_hit_point_2[2];
    hit_normal = &loc[2];
    qcopy(hit_normal, hit_info);
    loc[5] = 0;
    F(5, 0) = 0.0009765625f;
    F(5, 1) = 0.0009765625f;
    F(5, 2) = 0.0009765625f;
    func_L22_002F3B38(hit_normal, hit_normal, &loc[5]);
    hit_info -= 2;
    vec_scale_to_length(hit_normal, hit_normal, 1.0f);
    FastVecSub(&loc[3], &loc[0], hit_info);
    { float distance = FastVecDot(&loc[3], hit_normal);
    FastVecScale(&loc[4], hit_normal, distance); }
    FastVecSub(&loc[6], &loc[3], &loc[4]);
    vec_scale_to_length(&loc[6], &loc[6], -30.0f);
    follow_point = (TI128 *)((char *)vars + 0x2D0);
    FastVecAdd(follow_point, moby->position, &loc[6]);
    clamped_point = &loc[7];
    FastVecSub(clamped_point, follow_point, g_hero.motion.gravity_point);
    vec_scale_to_length(clamped_point, clamped_point, g_mothership_surface_radius);
    FastVecAdd(clamped_point, clamped_point, g_hero.motion.gravity_point);
    qcopy(follow_point, clamped_point);
    value = g_enemy_timer_base;
    vars->unk_26C = 1;
    vars->unk_26E = (unsigned short)g_enemy_timer_base + math_random_int_range(-value / 2, value / 2);
    vec_scale_to_length(hit_normal, hit_normal, 10.0f);
    FastVecAdd(hit_normal, hit_normal, hit_info);
    return 1;
    }
    return 0;
}
