#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/dobbo_orbit_homing_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"

extern float g_shot_speed_scale_l23 __attribute__((sda));
extern float g_shot_min_aim_dot __attribute__((sda));
extern Moby *g_mothership_boss_moby __attribute__((sda));
extern s32 g_boss_effect_position;
extern VecQuad g_hero_back_dir MACRO_ADDR;
extern void mothership_project_point_onto_surface(void *, float);
extern s32 mothership_is_held(void);

/* Creates the follower object for `src` (the effect that tracks `target`, or the hero, or nothing): copies
   the pose rows, fills the state, and when it has a live target works out the direction, the distance and
   the aim test, dropping the target when the aim, the range or the helper says so. */
u8 *SpawnTrackingEffect_pal(Moby *src, VecQuad *pos, u8 *target, s32 track_moby, s32 track_point) {
    Moby *obj;
    DobboOrbitHomingShotVars *vars;
    VecQuad loc[4];
    float target_value;
    float source_value;
    float distance;
    float aim_dot;
    s32 too_far_off;
    Moby *hero;
    VecQuad row0;
    VecQuad row1;
    VecQuad row2;
    VecQuad *back_dir;

    obj = CreateMoby(MOBY_CLASS_HOMING_SHOT_4);
    if (obj != 0) {
        vars = obj->pvars;
        moby_init_child_from_parent(obj, src);
        obj->scale = obj->scale * g_shot_speed_scale_l23;
        obj->flags = obj->flags | MOBY_OWN_MATRIX;
        vars->speed = PAL_SPEED(PER_SEC(20));
        row0 = *(VecQuad *)src->rot_rows;
        *(VecQuad *)obj->rot_rows = row0;
        row1 = *(VecQuad *)src->rot_rows[1];
        *(VecQuad *)obj->rot_rows[1] = row1;
        row2 = *(VecQuad *)src->rot_rows[2];
        *(VecQuad *)obj->rot_rows[2] = row2;
        *(u8 **)&vars->owner = src;
        qcopy(obj->position, pos);
        vars->timer = 0x7D;
        obj->scale = obj->scale + obj->scale;
        vars->track_flag = track_moby;
        vars->chase_flag = track_point;
        hero = g_mothership_boss_moby;
        if (target != 0) {
            vars->target_18 = target;
            vars->color = 0x890000;
        } else {
            if (hero != 0) {
                vars->target_18 = hero;
                if (hero->oclass == MOBY_CLASS_MOTHERSHIP_BOSS_PART) {
                    vars->target_2C = &g_boss_effect_position;
                } else {
                    vars->target_2C = hero->position;
                }
                vars->color = 0x890000;
            } else {
                vars->target_18 = 0;
                vars->color = 0x890000;
                vars->chase_flag = 0;
                vars->track_flag = 0;
            }
        }
        if (src == g_hero.moby) {
            vars->chase_flag = 1;
        }
        if (vars->track_flag == 0 && vars->target_18 != 0) {
            qcopy(loc, vars->target_2C);
            mothership_project_point_onto_surface(loc, 0.0f);
            FastVecSub(vars->direction, vars->target_2C, obj->position);
            qcopy(&loc[1], obj->position);
            mothership_project_point_onto_surface(&loc[1], 0.0f);
            FastVecSub(&loc[2], loc, &loc[1]);
            too_far_off = 0;
            vec_scale_to_length(&loc[2], &loc[2], 1.0f);
            vec_scale_to_length(vars->direction, vars->direction, 1.0f);
            source_value = gravity_get_center_distance(src->position);
            target_value = gravity_get_center_distance(vars->target_2C);
            distance = fast_vec_dist(loc, &loc[1]);
            if (distance < 5.0f) {
                if (math_fabs(source_value - target_value) > 10.0f) {
                    too_far_off = 1;
                }
            }
            qcopy(&loc[3], obj->rot_rows);
            aim_dot = FastVecDot(&loc[2], &loc[3]);
            if ((src == g_hero.moby && *(&vars->target_18->in_view) == 0) ||
                aim_dot < g_shot_min_aim_dot || 50.0f < distance || too_far_off != 0 || mothership_is_held() != 0) {
                vars->target_18 = 0;
            }
            if (src == g_hero.moby) {
                if (vars->target_18 != 0) {
                    g_hero.giant_clank_aim = (vars->direction);
                } else if (g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP) {
                    back_dir = (VecQuad *)(src->rot_rows[2]);
                    qcopy(&g_hero_back_dir, back_dir);
                    FastVecScale(&g_hero_back_dir, &g_hero_back_dir, -1.0f);
                    g_hero.giant_clank_aim = &g_hero_back_dir;
                    qcopy(vars->direction, &g_hero_back_dir);
                    vars->track_flag = 0;
                    *(s32 *)&vars->target_18 = 1;
                    vars->chase_flag = 0;
                }
            }
        }
        vars->turn_speed = 0;
        PlayMobySound(1, 0, obj);
        obj->flags = obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM);
        obj->command = 0;
    }
    return obj;
}

extern float g_homing_shot_param_a __attribute__((sda));
extern float g_homing_shot_param_b __attribute__((sda));
extern float g_homing_shot_param_c __attribute__((sda));
extern float g_homing_shot_param_d __attribute__((sda));
extern float g_homing_shot_quat_scale_l23 __attribute__((sda));
extern float g_homing_shot_vec_scale __attribute__((sda));
extern float g_mothership_state_param_a[] __attribute__((sda));
extern u8 g_zero_vec_l23[] __attribute__((sda));
extern CollisionHit g_last_ray_hit;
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
extern void SpawnExplosionEffects_pal(u8 *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          float, float, float, float, float, float, float);
extern int coll_process_hit(void *, s32, s32, void *, float);

void homing_shot_update_l23_pal(Moby *shot) {
    float up[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float mtx[12] __attribute__((aligned(16)));
    float quat[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float vec_a[4] __attribute__((aligned(16)));
    float vec_b[4] __attribute__((aligned(16)));
    float vec_c[4] __attribute__((aligned(16)));
    L23Rec rec;
    DobboOrbitHomingShotVars *vars;
    Moby *hit;
    Moby *other;
    float quat_len;
    float spark_size;
    s32 color_rand;
    s32 hit_boss;
    u16 other_class;

    shot->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    vars = shot->pvars;
    gravity_get_up_direction(shot->position, up, 0);
    ApproachValue(&vars->speed, PAL_SPEED(PER_SEC(140)), PAL_ACCEL(PER_SEC_SQ(200)));
    vec_scale_to_length(vel, shot->rot_rows, vars->speed);
    vec_scale_to_length(axis, up, 1.0f);
    FastVecCross(quat, shot->rot_rows[2], axis);
    FastVecScale(quat, quat, g_homing_shot_quat_scale_l23 * 0.5f);
    quat_len = FastVecLength(quat);
    quat[3] = -square_root(1.0f - quat_len * quat_len);
    quaternion_to_rotation_basis(quat, mtx);
    multiply_matrix3x3(shot->rot_rows, mtx, shot->rot_rows);
    if ((void *)vars->target_18 != 0) {
        if (vars->track_flag != 0) {
            FastVecScale(vec_c, vars->target_18->rot_rows[2], g_homing_shot_vec_scale);
            FastVecAdd(vec_b, vars->target_18->position, vec_c);
            vec_turn_toward_target(shot->position, shot->rot_rows, vec_b, &vars->turn_speed, up, vec_a,
                              g_homing_shot_param_a, g_homing_shot_param_b, 0.0f, g_homing_shot_param_d);
            vec_scale_to_length(shot->rot_rows, shot->rot_rows, 1.0f);
            FastVecScale(vel, shot->rot_rows, vars->speed);
        } else if (vars->chase_flag != 0) {
            if (vars->timer < 0x79) {
                FastVecSub(vec_a, shot->position, vars->target_2C);
                if (FastVecDot(vec_a, vel) < 0.0f) {
                    vec_turn_toward_target(shot->position, shot->rot_rows, vars->target_2C, &vars->turn_speed, up, vec_b,
                                      g_homing_shot_param_a, g_homing_shot_param_b, 0.0f, g_homing_shot_param_c);
                    vec_scale_to_length(shot->rot_rows, shot->rot_rows, 1.0f);
                    FastVecScale(vel, shot->rot_rows, vars->speed);
                }
            }
        } else {
            FastVecScale(vel, vars->direction, vars->speed);
            vec_scale_to_length(vec_a, vel, 1.0f);
            qcopy(shot->rot_rows, vec_a);
        }
    }
    qcopy(vec_b, shot->position);
    FastVecScale(vec_c, vel, 0.7f);
    spark_size = math_random_float_range(0.1f, 0.3f);
    color_rand = math_random_int_below(0xFF);
    vec_random_direction(vec_a, 0.0f, 0.1f);
    FastVecAdd(vec_a, vec_a, vec_b);
    part_spawn_gravity_fade(vec_a, g_zero_vec_l23, 0xC, 0x808080, color_rand, 0x20, 0, spark_size * 210000.0f, spark_size * 42000.0f, 0.0f, 0);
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
    if (shot->command == 0 && CollLine(vec_a, shot->position, 0x10, vars->owner, &rec) != 0) {
        hit = g_last_ray_hit.moby;
        if (hit != 0) {
            if (hit != shot->parent) {
                shot->command = 2;
                qcopy(shot->position, &g_last_ray_hit.point.q);
            }
        } else if (g_last_ray_hit.surface > 0) {
            shot->command = 1;
            qcopy(shot->position, &g_last_ray_hit.point.q);
        }
        hit_boss = 0;
        other = g_last_ray_hit.moby;
        if (other != 0) {
            other_class = (u16)other->oclass;
            if (other_class == 0xF7E || other_class == MOBY_CLASS_MOTHERSHIP_BOSS_PART || (s16)other_class == MOBY_CLASS_BOSS_PART) {
                PlayMobySound(2, 0, shot);
                hit_boss = 1;
            }
        }
        if (hit_boss == 0) {
            PlayMobySound(0, 0, shot);
        }
    } else if (fast_dec_word_timer(&vars->timer) != 0) {
        DeleteMoby(shot);
        return;
    }
    if (shot->command != 0) {
        SpawnExplosionEffects_pal(shot, g_zero_vec_l23, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
                      0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        coll_process_hit(shot->position, 0, vars->owner, &rec, 2.0f);
        DeleteMoby(shot);
    }
}
