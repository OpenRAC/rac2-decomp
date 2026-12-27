#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* flying_enemy_update_l22_pal, the PAL copy of flying_enemy_update_l22: the same C, with the 50 Hz values below.
 *
 * The 50 Hz scale is on both math_random_int_range stores, not only the second. Retail cross-jumps their tails.
 *
 * case 9 reads the timer into a local. Its two narrow reads otherwise cost 2 more RTL insns (925, not
 * 923), which keeps gcse's expression table at 463 buckets instead of 461. That table size puts the
 * spilled vars + 0x2A0 and &old the wrong way round in 0xC0($sp) and 0xC4($sp), the order USA v1.01 has.
 */
#include "moby_classes.h"
#include "pvars/flying_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern unsigned char *g_space_ship_owner_moby[] __attribute__((sda));
extern unsigned char *g_collision_hit_l22 NOT_SDA;
extern unsigned char g_camera_position_l22[];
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
extern void flying_enemy_update_states_pal(void *), l22_manipulator_spin_update_pal(void *), moby_call_with_zero_vector(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void ship_fire_trail_effects_pal(void *, void *, float), moby_steer_toward_point_pal(void *, void *, int, float);
extern int moby_is_counter_below_limit(void);
extern Moby *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, int, float, float);
extern int moby_anim_passes_pal(void *, float);

void flying_enemy_update_l22_pal(Moby *enemy) {
    Vec4 delta, temp, push, old, posx, negx, posy, negy, offset, scatter;
    FlyingEnemyVars *vars = enemy->pvars;
    Moby *part;
    Moby *hit;
    int collision, facing, visible, flags, i, choice;
    unsigned int timer;
    float distance;
    flying_enemy_update_states_pal(enemy);
    if (!g_space_ship_owner_moby[0]) return;
    collision = 0; facing = 0; distance = 0.0f; visible = 0;
    if (enemy->state != FLYING_ENEMY_IS_OFF && enemy->behavior != 5) {
        if (fast_vec_dist(g_space_ship_owner_moby[0] + 0x10, enemy->position) < g_flyer_near_distance) {
            collision = 1;
            moby_set_state(enemy, FLYING_ENEMY_IS_HIT, FLYING_ENEMY_WAS_HIT);
        }
        FastVecSub(&delta, g_hero.motion.pos, enemy->position);
        if (moby_measure_step_angle(enemy, &delta, 0) <= (PI / 4)) facing = 1;
        if (WalkPathIsClear(g_space_ship_owner_moby[0], g_hero.motion.pos, enemy->position)) visible = 1;
        distance = fast_vec_dist(g_hero.motion.pos, enemy->position);
        if (gravity_get_center_distance(enemy->position) - g_planet_radius > 9.2f) {
            qcopy(&temp, enemy->position);
            arena_push_point_out(&temp, 2.0f);
            if (coll_test_point(&temp, 0, enemy, 5.0f) && (hit = g_collision_hit_l22) && hit->oclass == MOBY_CLASS_TEXT_SHOW_MESSAGE_SOUND_CLEAR_FLAG) {
                SpawnExplosion_pal(hit->position, 0, 0x19, 0x14, 0x14, 0xA, 0xF, 1, 1, 0, 0, 0, 1.5f, 20.0f);
                DeleteMoby(hit);
            }
        }
    }
    switch (enemy->behavior) {
        case FLYING_ENEMY_IS_CALM:
            if (moby_enters_behavior(enemy) && enemy->next_seq != 1) anim_start_blended_pal(enemy, 1, 0, 17);
            if (g_space_ship_timer[0]) break;
            if (visible && distance < 40.0f) {
                moby_set_state(enemy, FLYING_ENEMY_FOLLOWS_HERO, FLYING_ENEMY_IS_ALERT);
                if (vars->attack_delay < 250) vars->attack_delay = PAL_FRAMES(math_random_int_range(480, 600));
            } else if (enemy->in_view && distance < 80.0f) {
                moby_steer_toward_point_pal(enemy, vars->target, 1, g_flyer_steer_turn_a);
            } else moby_call_with_zero_vector(enemy);
            break;
        case FLYING_ENEMY_IS_ALERT:
            if (moby_enters_behavior(enemy) && enemy->next_seq != 1) anim_start_blended_pal(enemy, 1, 0, 17);
            if (!vars->attack_delay) {
                moby_set_state(enemy, FLYING_ENEMY_PATROLS, FLYING_ENEMY_IS_CALM);
            } else if (visible && facing && distance < 30.0f) {
                moby_set_state(enemy, FLYING_ENEMY_SHOOTS, FLYING_ENEMY_FIGHTS);
                moby_call_with_zero_vector(enemy);
            } else moby_steer_toward_point_pal(enemy, g_hero.motion.pos, 1, g_flyer_steer_turn_c);
            break;
        case FLYING_ENEMY_FIGHTS:
            if (facing || moby_enters_behavior(enemy)) {
                if (enemy->next_seq != 3) anim_start_blended_pal(enemy, 3, 0, 8);
                enemy->anim_speed = g_space_ship_param_w;
            } else if ((enemy->anim_flags & MOBY_ANIM_ENDED) && enemy->next_seq == 3) anim_start_blended_pal(enemy, 1, 0, 8);
            if (!visible || distance > 50.0f) {
                moby_set_state(enemy, FLYING_ENEMY_PATROLS, FLYING_ENEMY_IS_CALM);
                vars->attack_delay = 0;
            } else if (distance > 20.0f) moby_steer_toward_point_pal(enemy, g_hero.motion.pos, 1, g_flyer_steer_turn_c);
            else moby_check_target_point_from_offset(enemy, g_hero.motion.pos);
            break;
        case FLYING_ENEMY_WAS_HIT:
            flags = moby_dispatch_action_by_kind(enemy, &vars->reaction.fade.timer);
            if ((flags & 1) || collision) {
                Vec4 *saved_position;
                snd_start_in_slot(17, 0, 0);
                if ((void *)vars->info.attacker == g_hero.moby && moby_is_counter_below_limit()) stored_object_forward(g_hero.motion.pos, 0);
                for (i = 0; i < 5; i++) {
                    vec_random_direction(&delta, g_flyer_wander_min * PAL_SPEED(PER_SEC(1)), g_flyer_wander_max * PAL_SPEED(PER_SEC(1)));
                    delta.f[2] = math_fabs(delta.f[2]) * g_flyer_wander_z_scale;
                    matrix_mul_vec3(&delta, &delta, enemy->rot_rows);
                    part = cam_moby_create_pal(enemy, 1, enemy->oclass, i, enemy->position, enemy->rot, &delta, 255, 30.0f, 15.0f);
                    part->update = moby_fade_out_update;
                }
                FastVecSub(&temp, g_camera_position_l22, &delta);
                vec_scale_to_length(&temp, &temp, 1.0f);
                SpawnExplosion_pal(enemy->position, 0, 25, 20, 20, 10, 15, 1, 1, 0, 0, 0, 1.5f, 20.0f);
                vars->reaction.flags = 0;
                enemy->collision = enemy->pclass->collision;
                vars->info.health = vars->info.max_health;
                saved_position = &old;
                /* This fresh scratch vector is consumed through calls; no C field
                 * access depends on moving across its copy. */
                qcopy_nc(saved_position, g_hero.motion.pos);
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
                arena_push_point_out(enemy->position, 7.2f);
                if (coll_test_point(enemy->position, 1, 0, 3.0f) && ((Moby *)g_collision_hit_l22)->oclass == MOBY_CLASS_FLYING_ENEMY_3 && g_collision_hit_l22[0x20] != 6) {
                    FastVecScale(&scatter, (unsigned char *)enemy + 0xC0 + math_random_int_below(2) * 16,
                                  2.0f * (math_random_int_below(2) ? g_enemy_random_scale : -g_enemy_random_scale));
                    FastVecAdd(enemy->position, enemy->position, &scatter);
                    arena_push_point_out(enemy->position, 7.2f);
                }
                qcopy(vars->target, enemy->position);
                moby_set_state(enemy, FLYING_ENEMY_PATROLS, FLYING_ENEMY_IS_CALM);
            } else if (flags & 2) {
                moby_set_state(enemy, FLYING_ENEMY_FOLLOWS_HERO, FLYING_ENEMY_IS_ALERT);
                vars->attack_delay = PAL_FRAMES(math_random_int_range(580, 600));
            }
            break;
        case 4: case 5: break;
        }
    switch (enemy->state) {
    case FLYING_ENEMY_PATROLS: case FLYING_ENEMY_FOLLOWS_HERO: case FLYING_ENEMY_IS_HIT: case FLYING_ENEMY_IS_OFF: break;
    case FLYING_ENEMY_SHOOTS:
        if (moby_anim_passes_pal(enemy, 1.5f)) ship_fire_trail_effects_pal(enemy, g_hero.motion.body_center, 0.0f);
        break;
    case FLYING_ENEMY_COMES_BACK:
        qcopy(&delta, enemy->position);
        arena_push_point_out(&delta, 7.2f);
        timer = enemy->state_time;
        if (timer >= 51 && !(timer & 63)) ship_fire_trail_effects_pal(enemy, vars->target, 50.0f);
        if (fast_vec_dist(enemy->position, &delta) < 0.1f) {
            moby_set_state(enemy, FLYING_ENEMY_PATROLS, FLYING_ENEMY_IS_CALM);
            vars->move.flags &= ~0x10;
        } else moby_steer_toward_point_pal(enemy, &delta, 0, g_flyer_steer_turn_b);
        break;
    case FLYING_ENEMY_FLIES_BESIDE_HERO:
        if ((enemy->state_time & 7) == 7) {
            qcopy(&delta, vars->hero_rotation);
            vec_scale_to_length(&delta, &delta, vars->flank_distance);
            FastVecAdd(&delta, g_hero.motion.pos, &delta);
            arena_push_point_out(&delta, 7.2f);
            qcopy(vars->target, &delta);
        }
        if (enemy->state_time >= 51 && !(enemy->state_time & 511)) ship_fire_trail_effects_pal(enemy, vars->target, 50.0f);
        if (fast_vec_dist(enemy->position, vars->target) < 2.0f || fast_vec_dist(enemy->position, g_hero.motion.pos) < 20.0f) {
            moby_set_state(enemy, FLYING_ENEMY_COMES_BACK, 5);
            vars->unk_280 = 0;
        } else moby_steer_toward_point_pal(enemy, vars->target, 0, g_flyer_steer_turn_c);
        break;
    case FLYING_ENEMY_APPEARS: {
        float min, max;
        vars->flank_distance = math_random_float_range(0.0f, 15.0f) + 10.0f;
        choice = math_random_int_below(4);
        switch (choice) {
        case 0: qcopy(&temp, g_hero.moby->rot_rows[1]); FastVecScale(&temp, &temp, -1.0f); break;
        case 1: qcopy(&temp, g_hero.moby->rot_rows[1]); break;
        case 2: qcopy(&temp, g_hero.moby->rot_rows); FastVecScale(&temp, &temp, -1.0f); break;
        case 3: qcopy(&temp, g_hero.moby->rot_rows); break;
        }
        min = g_flyer_range_min; max = g_flyer_range_max;
        vars->hero_rotation = g_hero.moby->rot_rows;
        FastVecScale(&delta, &temp, math_random_float_range(min, max));
        FastVecAdd(&delta, &delta, g_hero.motion.pos);
        part_spawn_random_direction_effect(&push, 0.1f, g_flyer_range_min * PER_SEC(20));
        FastVecAdd(&delta, &delta, &push);
        qcopy(enemy->position, &delta);
        qcopy(&old, vars->hero_rotation);
        vec_scale_to_length(&old, &old, vars->flank_distance);
        FastVecAdd(&old, g_hero.motion.pos, &old);
        arena_push_point_out(&old, 7.2f);
        qcopy(vars->target, &old);
        moby_set_state(enemy, FLYING_ENEMY_FLIES_BESIDE_HERO, 5);
        vars->has_crashed = 0;
        vars->move.flags |= 0x10;
        break;
    }
    }
    l22_manipulator_spin_update_pal(enemy);
}
