#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingL22EnemyUpdateVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x12];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0x4C];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xEC];
    /* 0x178 */ s16 unk_178;
    /* 0x17A */ u8 pad_17A[0xDE];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x24];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 pad_284[0x8];
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ u8 pad_290[0x10];
    /* 0x2A0 */ f32 target[4];
    /* 0x2B0 */ void *unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
} FlyingL22EnemyUpdateVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern unsigned char *g_space_ship_owner_moby[] __attribute__((sda));
extern unsigned char *g_collision_l22_hit NOT_SDA;
extern unsigned char g_camera_l22_position[];
extern int g_space_ship_timer[] __attribute__((sda));
extern float g_enemy_random_scale __attribute__((sda));
extern float g_space_ship_param_w;
extern float g_planet_radius;
extern float g_flyer_near_distance __attribute__((sda));
extern float g_flyer_range_min __attribute__((sda));
extern float g_flyer_range_max __attribute__((sda));
extern float g_flyer_steer_turn_a __attribute__((sda));
extern float g_flyer_steer_turn_b __attribute__((sda));
extern float g_flyer_steer_turn_c __attribute__((sda));
extern float g_flyer_wander_min __attribute__((sda));
extern float g_flyer_wander_max __attribute__((sda));
extern float g_flyer_wander_z_scale __attribute__((sda));
extern void flying_enemy_update_states(void *), flyer_update_timers_anim(void *), moby_call_with_zero_vector(void *);
extern float fast_vec_dist(void *, void *), moby_measure_step_angle(void *, void *, int), gravity_get_center_distance(void *);
extern void moby_set_state(void *, int, int), anim_start_blended(void *, int, int, int);
extern void FastVecSub(void *, void *, void *), FastVecAdd(void *, void *, void *), matrix_mul_vec3(void *, void *, void *);
extern int WalkPathIsClear(void *, void *, void *), flag_set_second_pending(void *), moby_dispatch_action_by_kind(void *, void *);
extern void arena_push_point_out(void *, float);
extern int coll_test_point(void *, int, void *, float);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void DeleteMoby(void *);
extern int math_random_int_below(int), math_random_int_range(int, int);
extern void part_spawn_joint_trails(void *, void *, float), moby_l22_steer_toward_target(void *, void *, int, float);
extern int moby_check_target_point_from_offset(void *, void *);
extern int snd_start_in_slot(int, int, int);
extern int moby_is_counter_below_limit(void);
extern void stored_object_forward(void *, int), vec_random_direction(void *, float, float);
extern float math_fabs(float);
extern unsigned char *cam_moby_create(void *, int, int, int, void *, void *, void *, int, float, float);
extern void moby_fade_out_update(void);
extern void vec_scale_to_length(void *, void *, float), FastVecScale(void *, void *, float);
extern void lane_find_nearest_point(void *, void *, void *, int);
extern int math_is_value_within_step_us2(void *, float);
extern float math_random_float_range(float, float);
extern void part_spawn_random_direction_effect(void *, float, float);

/* Per-frame update of a flying enemy. It chases and attacks the hero, dodges, and breaks off with a burst when it hits something (USA v2.00). */
void flying_l22_enemy_update_us2(Moby *enemy) {
    Vec delta, temp, push, old, posx, negx, posy, negy, offset, scatter;
    FlyingL22EnemyUpdateVars *vars = enemy->pvars;
    unsigned char *hit, *part;
    int collision, facing, visible, flags, i, choice;
    float distance;
    flying_enemy_update_states(enemy);
    if (!g_space_ship_owner_moby[0]) return;
    collision = 0; facing = 0; distance = 0.0f; visible = 0;
    if (enemy->state != 6 && enemy->behavior != 5) {
        if (fast_vec_dist(g_space_ship_owner_moby[0] + 0x10, enemy->position) < g_flyer_near_distance) {
            collision = 1;
            moby_set_state(enemy, 5, 3);
        }
        FastVecSub(&delta, ((Vec *)&g_hero.motion), enemy->position);
        if (moby_measure_step_angle(enemy, &delta, 0) <= 0.785398185f) facing = 1;
        if (WalkPathIsClear(g_space_ship_owner_moby[0], ((Vec *)&g_hero.motion), enemy->position)) visible = 1;
        distance = fast_vec_dist(((Vec *)&g_hero.motion), enemy->position);
        if (gravity_get_center_distance(enemy->position) - g_planet_radius > 9.19999981f) {
            qcopy(&temp, enemy->position);
            arena_push_point_out(&temp, 2.0f);
            if (coll_test_point(&temp, 0, enemy, 5.0f) && (hit = g_collision_l22_hit) && *(short *)(hit + 0xAA) == 0xDCE) {
                SpawnExplosion(hit + 0x10, 0, 0x19, 0x14, 0x14, 0xA, 0xF, 1, 1, 0, 0, 0, 1.5f, 20.0f);
                DeleteMoby(hit);
            }
        }
    }
    switch (enemy->behavior) {
        case 0:
            if (flag_set_second_pending(enemy) && enemy->next_seq != 1) anim_start_blended(enemy, 1, 0, 20);
            if (g_space_ship_timer[0]) break;
            if (visible && distance < 40.0f) {
                moby_set_state(enemy, 3, 1);
                if (vars->unk_258 < 300) vars->unk_258 = math_random_int_range(480, 600);
            } else if (enemy->in_view && distance < 80.0f) {
                moby_l22_steer_toward_target(enemy, vars->target, 1, g_flyer_steer_turn_a);
            } else moby_call_with_zero_vector(enemy);
            break;
        case 1:
            if (flag_set_second_pending(enemy) && enemy->next_seq != 1) anim_start_blended(enemy, 1, 0, 20);
            if (!vars->unk_258) {
                moby_set_state(enemy, 2, 0);
            } else if (visible && facing && distance < 30.0f) {
                moby_set_state(enemy, 4, 2);
                moby_call_with_zero_vector(enemy);
            } else moby_l22_steer_toward_target(enemy, ((Vec *)&g_hero.motion), 1, g_flyer_steer_turn_c);
            break;
        case 2:
            if (facing || flag_set_second_pending(enemy)) {
                if (enemy->next_seq != 3) anim_start_blended(enemy, 3, 0, 10);
                enemy->anim_speed = g_space_ship_param_w;
            } else if ((enemy->anim_flags & MOBY_ANIM_ENDED) && enemy->next_seq == 3) anim_start_blended(enemy, 1, 0, 10);
            if (!visible || distance > 50.0f) {
                moby_set_state(enemy, 2, 0);
                vars->unk_258 = 0;
            } else if (distance > 20.0f) moby_l22_steer_toward_target(enemy, ((Vec *)&g_hero.motion), 1, g_flyer_steer_turn_c);
            else moby_check_target_point_from_offset(enemy, ((Vec *)&g_hero.motion));
            break;
        case 3:
            flags = moby_dispatch_action_by_kind(enemy, (unsigned char *)vars + 0x140);
            if ((flags & 1) || collision) {
                Vec *saved_position;
                snd_start_in_slot(17, 0, 0);
                if (vars->unk_38 == g_hero.moby && moby_is_counter_below_limit()) stored_object_forward(((Vec *)&g_hero.motion), 0);
                for (i = 0; i < 5; i++) {
                    vec_random_direction(&delta, g_flyer_wander_min * 0.0166666675f, g_flyer_wander_max * 0.0166666675f);
                    delta.f[2] = math_fabs(delta.f[2]) * g_flyer_wander_z_scale;
                    matrix_mul_vec3(&delta, &delta, enemy->rot_rows);
                    part = cam_moby_create(enemy, 1, enemy->oclass, i, enemy->position, enemy->rot, &delta, 255, 30.0f, 15.0f);
                    *(void **)(part + 0x64) = moby_fade_out_update;
                }
                FastVecSub(&temp, g_camera_l22_position, &delta);
                vec_scale_to_length(&temp, &temp, 1.0f);
                SpawnExplosion(enemy->position, 0, 25, 20, 20, 10, 15, 1, 1, 0, 0, 0, 1.5f, 20.0f);
                vars->unk_178 = 0;
                enemy->collision = enemy->pclass->collision;
                vars->unk_20 = vars->unk_24;
                saved_position = &old;
                /* This fresh scratch vector is consumed through calls; no C field
                 * access depends on moving across its copy. */
                qcopy_nc(saved_position, ((Vec *)&g_hero.motion));
                arena_push_point_out(saved_position, 0.0f);
                FastVecScale(&push, g_hero.moby->rot_rows[2], -80.0f);
                switch (math_random_int_below(7)) {
                case 0: FastVecScale(&offset, g_hero.moby->rot_rows, -50.0f); break;
                case 1: FastVecScale(&offset, g_hero.moby->rot_rows[1], 50.0f); break;
                case 2: FastVecScale(&offset, g_hero.moby->rot_rows[1], -50.0f); break;
                case 3:
                    FastVecScale(&posy, g_hero.moby->rot_rows[1], 50.0f);
                    FastVecScale(&posx, g_hero.moby->rot_rows, 50.0f);
                    FastVecAdd(&offset, &posy, &posx); FastVecScale(&offset, &offset, 0.5f); break;
                case 4:
                    FastVecScale(&posx, g_hero.moby->rot_rows, 50.0f);
                    FastVecScale(&negy, g_hero.moby->rot_rows[1], -50.0f);
                    FastVecAdd(&offset, &posx, &negy); FastVecScale(&offset, &offset, 0.5f); break;
                case 5:
                    FastVecScale(&negy, g_hero.moby->rot_rows[1], -50.0f);
                    FastVecScale(&negx, g_hero.moby->rot_rows, -50.0f);
                    FastVecAdd(&offset, &negy, &negx); FastVecScale(&offset, &offset, 0.5f); break;
                case 6:
                    FastVecScale(&negx, g_hero.moby->rot_rows, -50.0f);
                    FastVecScale(&posy, g_hero.moby->rot_rows[1], 50.0f);
                    FastVecAdd(&offset, &negx, &posy); FastVecScale(&offset, &offset, 0.5f); break;
                }
                FastVecAdd(&push, &push, &offset);
                FastVecAdd(&push, &push, saved_position);
                lane_find_nearest_point(g_space_ship_owner_moby[0], enemy->position, &push, 1);
                arena_push_point_out(enemy->position, 7.19999981f);
                if (coll_test_point(enemy->position, 1, 0, 3.0f) && *(short *)(g_collision_l22_hit + 0xAA) == 0xEDD && g_collision_l22_hit[0x20] != 6) {
                    FastVecScale(&scatter, (unsigned char *)enemy + 0xC0 + math_random_int_below(2) * 16,
                                  2.0f * (math_random_int_below(2) ? g_enemy_random_scale : -g_enemy_random_scale));
                    FastVecAdd(enemy->position, enemy->position, &scatter);
                    arena_push_point_out(enemy->position, 7.19999981f);
                }
                qcopy(vars->target, enemy->position);
                moby_set_state(enemy, 2, 0);
            } else if (flags & 2) {
                moby_set_state(enemy, 3, 1);
                vars->unk_258 = math_random_int_range(580, 600);
            }
            break;
        case 4: case 5: break;
        }
    switch (enemy->state) {
    case 2: case 3: case 5: case 6: break;
    case 4:
        if (math_is_value_within_step_us2(enemy, 1.5f)) part_spawn_joint_trails(enemy, g_hero.motion.body_center, 0.0f);
        break;
    case 9:
        qcopy(&delta, enemy->position);
        arena_push_point_out(&delta, 7.19999981f);
        if (enemy->state_time >= 61 && !(enemy->state_time & 63)) part_spawn_joint_trails(enemy, vars->target, 50.0f);
        if (fast_vec_dist(enemy->position, &delta) < 0.1f) {
            moby_set_state(enemy, 2, 0);
            vars->unk_88 &= ~0x10;
        } else moby_l22_steer_toward_target(enemy, &delta, 0, g_flyer_steer_turn_b);
        break;
    case 7:
        if ((enemy->state_time & 7) == 7) {
            qcopy(&delta, vars->unk_2B0);
            vec_scale_to_length(&delta, &delta, vars->unk_2B4);
            FastVecAdd(&delta, ((Vec *)&g_hero.motion), &delta);
            arena_push_point_out(&delta, 7.19999981f);
            qcopy(vars->target, &delta);
        }
        if (enemy->state_time >= 61 && !(enemy->state_time & 511)) part_spawn_joint_trails(enemy, vars->target, 50.0f);
        if (fast_vec_dist(enemy->position, vars->target) < 2.0f || fast_vec_dist(enemy->position, ((Vec *)&g_hero.motion)) < 20.0f) {
            moby_set_state(enemy, 9, 5);
            vars->unk_280 = 0;
        } else moby_l22_steer_toward_target(enemy, vars->target, 0, g_flyer_steer_turn_c);
        break;
    case 8: {
        float min, max;
        vars->unk_2B4 = math_random_float_range(0.0f, 15.0f) + 10.0f;
        choice = math_random_int_below(4);
        switch (choice) {
        case 0: qcopy(&temp, g_hero.moby->rot_rows[1]); FastVecScale(&temp, &temp, -1.0f); break;
        case 1: qcopy(&temp, g_hero.moby->rot_rows[1]); break;
        case 2: qcopy(&temp, g_hero.moby->rot_rows); FastVecScale(&temp, &temp, -1.0f); break;
        case 3: qcopy(&temp, g_hero.moby->rot_rows); break;
        }
        min = g_flyer_range_min; max = g_flyer_range_max;
        vars->unk_2B0 = g_hero.moby->rot_rows;
        FastVecScale(&delta, &temp, math_random_float_range(min, max));
        FastVecAdd(&delta, &delta, ((Vec *)&g_hero.motion));
        part_spawn_random_direction_effect(&push, 0.1f, g_flyer_range_min * 0.333333343f);
        FastVecAdd(&delta, &delta, &push);
        qcopy(enemy->position, &delta);
        qcopy(&old, vars->unk_2B0);
        vec_scale_to_length(&old, &old, vars->unk_2B4);
        FastVecAdd(&old, ((Vec *)&g_hero.motion), &old);
        arena_push_point_out(&old, 7.19999981f);
        qcopy(vars->target, &old);
        moby_set_state(enemy, 7, 5);
        vars->unk_28C = 0;
        vars->unk_88 |= 0x10;
        break;
    }
    }
    flyer_update_timers_anim(enemy);
}
