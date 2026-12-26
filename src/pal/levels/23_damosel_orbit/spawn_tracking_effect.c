#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselOrbitHomingShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 timer;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ void *target;
    /* 0x30 */ f32 unk_30[4];
} DamoselOrbitHomingShotVars;

typedef int TI16 __attribute__((mode(TI)));
extern float g_shot_l23_speed_scale __attribute__((sda));
extern float g_shot_min_aim_dot __attribute__((sda));
extern u8 *g_mothership_boss_moby __attribute__((sda));
extern s32 g_boss_effect_position;
extern TI16 g_hero_back_dir MACRO_ADDR;
extern void moby_init_child_from_parent(u8 *, u8 *);
extern void mothership_project_point_onto_surface(void *, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float gravity_get_center_distance(void *);
extern float fast_vec_dist(void *, void *);
extern float math_fabs(float);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern s32 mothership_is_held(void);
extern s32 PlayMobySound(s32, s32, u8 *);

/* Creates the follower object for `src` (the effect that tracks `target`, or the hero, or nothing): copies
   the pose rows, fills the state, and when it has a live target works out the direction, the distance and
   the aim test, dropping the target when the aim, the range or the helper says so. */
u8 *SpawnTrackingEffect_pal(u8 *src, TI16 *pos, u8 *target, s32 track_flag, s32 chase_flag) {
    Moby *follower;
    u8 *vars;
    TI16 path_pts[4];
    float target_height;
    float src_height;
    float target_dist;
    float dot;
    s32 too_far_up;
    u8 *hero;
    TI16 row0;
    TI16 row1;
    TI16 row2;
    TI16 *back_row;

    follower = CreateMoby(0x118F);
    if (follower != 0) {
        vars = follower->pvars;
        moby_init_child_from_parent(follower, src);
        follower->scale = follower->scale * g_shot_l23_speed_scale;
        follower->flags = follower->flags | MOBY_OWN_MATRIX;
        *(float *)(vars + 0x1C) = 0.40000004f;
        row0 = *(TI16 *)(src + 0xC0);
        *(TI16 *)follower->rot_rows = row0;
        row1 = *(TI16 *)(src + 0xD0);
        *(TI16 *)follower->rot_rows[1] = row1;
        row2 = *(TI16 *)(src + 0xE0);
        *(TI16 *)follower->rot_rows[2] = row2;
        *(u8 **)(vars + 0x10) = src;
        qcopy(follower->position, pos);
        *(s32 *)(vars + 0x14) = 0x7D;
        follower->scale = follower->scale + follower->scale;
        vars[0x28] = track_flag;
        vars[0x29] = chase_flag;
        hero = g_mothership_boss_moby;
        if (target != 0) {
            *(u8 **)(vars + 0x18) = target;
            *(s32 *)(vars + 0x24) = 0x890000;
        } else {
            if (hero != 0) {
                *(u8 **)(vars + 0x18) = hero;
                if (*(s16 *)(hero + 0xAA) == 0xF7F) {
                    *(s32 **)(vars + 0x2C) = &g_boss_effect_position;
                } else {
                    *(u8 **)(vars + 0x2C) = hero + 0x10;
                }
                *(s32 *)(vars + 0x24) = 0x890000;
            } else {
                *(s32 *)(vars + 0x18) = 0;
                *(s32 *)(vars + 0x24) = 0x890000;
                vars[0x29] = 0;
                vars[0x28] = 0;
            }
        }
        if (src == g_hero.moby) {
            vars[0x29] = 1;
        }
        if (vars[0x28] == 0 && *(s32 *)(vars + 0x18) != 0) {
            qcopy(&path_pts[0], *(void **)(vars + 0x2C));
            mothership_project_point_onto_surface(&path_pts[0], 0.0f);
            FastVecSub(vars + 0x30, *(u8 **)(vars + 0x2C), follower->position);
            qcopy(&path_pts[1], follower->position);
            mothership_project_point_onto_surface(&path_pts[1], 0.0f);
            FastVecSub(&path_pts[2], &path_pts[0], &path_pts[1]);
            too_far_up = 0;
            vec_scale_to_length(&path_pts[2], &path_pts[2], 1.0f);
            vec_scale_to_length(vars + 0x30, vars + 0x30, 1.0f);
            src_height = gravity_get_center_distance(src + 0x10);
            target_height = gravity_get_center_distance(*(u8 **)(vars + 0x2C));
            target_dist = fast_vec_dist(&path_pts[0], &path_pts[1]);
            if (target_dist < 5.0f) {
                if (math_fabs(src_height - target_height) > 10.0f) {
                    too_far_up = 1;
                }
            }
            qcopy(&path_pts[3], follower->rot_rows);
            dot = FastVecDot(&path_pts[2], &path_pts[3]);
            if ((src == g_hero.moby && *(*(u8 **)(vars + 0x18) + 0x31) == 0) ||
                dot < g_shot_min_aim_dot || 50.0f < target_dist || too_far_up != 0 || mothership_is_held() != 0) {
                *(s32 *)(vars + 0x18) = 0;
            }
            if (src == g_hero.moby) {
                if (*(s32 *)(vars + 0x18) != 0) {
                    g_hero.unk_188C = vars + 0x30;
                } else if (g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP) {
                    back_row = (TI16 *)(src + 0xE0);
                    qcopy(&g_hero_back_dir, back_row);
                    FastVecScale(&g_hero_back_dir, &g_hero_back_dir, -1.0f);
                    g_hero.unk_188C = (u8 *)&g_hero_back_dir;
                    qcopy(vars + 0x30, &g_hero_back_dir);
                    vars[0x28] = 0;
                    *(s32 *)(vars + 0x18) = 1;
                    vars[0x29] = 0;
                }
            }
        }
        *(s32 *)(vars + 0x20) = 0;
        PlayMobySound(1, 0, follower);
        follower->flags = follower->flags | (MOBY_HIDDEN | MOBY_NO_ANIM);
        follower->unk_BC = 0;
    }
    return follower;
}

extern int PlayMobySound(int, int, u8 *);
extern void DeleteMoby(u8 *object);
extern float g_homing_shot_param_a __attribute__((sda));
extern float g_homing_shot_param_b __attribute__((sda));
extern float g_homing_shot_param_c __attribute__((sda));
extern float g_homing_shot_param_d __attribute__((sda));
extern float g_homing_l23_shot_quat_scale __attribute__((sda));
extern float g_homing_shot_vec_scale __attribute__((sda));
extern float g_mothership_state_param_a[] __attribute__((sda));
extern u8 g_zero_l23_vec[] __attribute__((sda));
typedef struct {
    u8 pad[0x18];
    u8 *f18;
    s32 f1C;
    TI16 f20;
} L23Hit;
extern L23Hit g_last_ray_hit;
typedef struct {
    float v[4] __attribute__((aligned(16)));
    u8 *obj;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    float f1C;
    s32 f20;
} L23Rec;
extern void gravity_get_up_direction(void *, void *, s32);
extern float ApproachValue(float *, float, float);
extern void FastVecCross(void *, void *, void *);
extern float FastVecLength(void *);
extern float square_root(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float math_random_float_range(float, float);
extern s32 math_random_int_below(s32);
extern void vec_random_direction(void *, float, float);
extern s32 CollLine(void *, void *, s32, s32, void *);
extern s32 fast_dec_word_timer(void *);
extern void SpawnExplosionEffects_pal(u8 *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          float, float, float, float, float, float, float);
extern int coll_process_hit(void *, s32, s32, void *, float);
extern void vec_turn_toward_target(void *, void *, void *, void *, void *, void *, float, float, float, float);
extern void *part_spawn_gravity_fade(void *, void *, s32, s32, s32, s32, s32, float, float, float, s32);

void homing_l23_shot_update_pal(Moby *shot) {
    float up[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float basis[12] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float vec_a[4] __attribute__((aligned(16)));
    float vec_b[4] __attribute__((aligned(16)));
    float vec_c[4] __attribute__((aligned(16)));
    L23Rec rec;
    DamoselOrbitHomingShotVars *vars;
    u8 *ray_hit;
    u8 *hit_target;
    float quat_len;
    float rand_scale;
    s32 rand_color;
    s32 hit_special;
    u16 hit_class;

    shot->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    vars = shot->pvars;
    gravity_get_up_direction(shot->position, up, 0);
    ApproachValue(&vars->unk_1C, 2.8000002f, 0.080000006f);
    vec_scale_to_length(vel, shot->rot_rows, vars->unk_1C);
    vec_scale_to_length(axis, up, 1.0f);
    FastVecCross(quat, shot->rot_rows[2], axis);
    FastVecScale(quat, quat, g_homing_l23_shot_quat_scale * 0.5f);
    quat_len = FastVecLength(quat);
    quat[3] = -square_root(1.0f - quat_len * quat_len);
    quaternion_to_rotation_basis(quat, basis);
    multiply_matrix3x3(shot->rot_rows, basis, shot->rot_rows);
    if (vars->unk_18 != 0) {
        if (((u8 *)vars)[0x28] != 0) {
            FastVecScale(vec_c, ((u8 *)vars->unk_18) + 0xE0, g_homing_shot_vec_scale);
            FastVecAdd(vec_b, ((u8 *)vars->unk_18) + 0x10, vec_c);
            vec_turn_toward_target(shot->position, shot->rot_rows, vec_b, (u8 *)vars + 0x20, up, vec_a,
                              g_homing_shot_param_a, g_homing_shot_param_b, 0.0f, g_homing_shot_param_d);
            vec_scale_to_length(shot->rot_rows, shot->rot_rows, 1.0f);
            FastVecScale(vel, shot->rot_rows, vars->unk_1C);
        } else if (((u8 *)vars)[0x29] != 0) {
            if (vars->timer < 0x79) {
                FastVecSub(vec_a, shot->position, vars->target);
                if (FastVecDot(vec_a, vel) < 0.0f) {
                    vec_turn_toward_target(shot->position, shot->rot_rows, vars->target, (u8 *)vars + 0x20, up, vec_b,
                                      g_homing_shot_param_a, g_homing_shot_param_b, 0.0f, g_homing_shot_param_c);
                    vec_scale_to_length(shot->rot_rows, shot->rot_rows, 1.0f);
                    FastVecScale(vel, shot->rot_rows, vars->unk_1C);
                }
            }
        } else {
            FastVecScale(vel, vars->unk_30, vars->unk_1C);
            vec_scale_to_length(vec_a, vel, 1.0f);
            qcopy(shot->rot_rows, vec_a);
        }
    }
    qcopy(vec_b, shot->position);
    FastVecScale(vec_c, vel, 0.7f);
    rand_scale = math_random_float_range(0.1f, 0.3f);
    rand_color = math_random_int_below(0xFF);
    vec_random_direction(vec_a, 0.0f, 0.1f);
    FastVecAdd(vec_a, vec_a, vec_b);
    part_spawn_gravity_fade(vec_a, g_zero_l23_vec, 0xC, 0x808080, rand_color, 0x20, 0, rand_scale * 210000.0f, rand_scale * 42000.0f, 0.0f, 0);
    FastVecAdd(vec_b, vec_b, vec_c);
    qcopy(vec_a, shot->position);
    FastVecAdd(shot->position, shot->position, vel);
    if (shot->position[0] < 0.0f || shot->position[1] < 0.0f || shot->position[2] < 0.0f) {
        DeleteMoby(shot);
        return;
    }
    rec.obj = shot;
    rec.flags = 0x8B0003;
    rec.f1C = g_mothership_state_param_a[0];
    rec.f20 = 0;
    rec.b18 = 3;
    rec.b19 = 3;
    rec.h1A = (u16)shot->oclass;
    if (shot->unk_BC == 0 && CollLine(vec_a, shot->position, 0x10, vars->unk_10, &rec) != 0) {
        ray_hit = g_last_ray_hit.f18;
        if (ray_hit != 0) {
            if (ray_hit != shot->parent) {
                shot->unk_BC = 2;
                qcopy(shot->position, &g_last_ray_hit.f20);
            }
        } else if (g_last_ray_hit.f1C > 0) {
            shot->unk_BC = 1;
            qcopy(shot->position, &g_last_ray_hit.f20);
        }
        hit_special = 0;
        hit_target = g_last_ray_hit.f18;
        if (hit_target != 0) {
            hit_class = *(u16 *)(hit_target + 0xAA);
            if (hit_class == 0xF7E || hit_class == 0xF7F || (s16)hit_class == 0x120F) {
                PlayMobySound(2, 0, shot);
                hit_special = 1;
            }
        }
        if (hit_special == 0) {
            PlayMobySound(0, 0, shot);
        }
    } else if (fast_dec_word_timer((u8 *)vars + 0x14) != 0) {
        DeleteMoby(shot);
        return;
    }
    if (shot->unk_BC != 0) {
        SpawnExplosionEffects_pal(shot, g_zero_l23_vec, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
                      0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        coll_process_hit(shot->position, 0, vars->unk_10, &rec, 2.0f);
        DeleteMoby(shot);
    }
}
