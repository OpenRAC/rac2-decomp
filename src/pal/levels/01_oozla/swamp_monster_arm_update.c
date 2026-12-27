#include "common.h"
#include "structs/particle.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/particles.h"
#include "structs/camera.h"
/* swamp_monster_arm_update_pal, the PAL copy of swamp_monster_arm_update: the same C with 50 Hz values.
 * Timers 240, 180, 120, 40, 20 become 200, 150, 100, 33, 17; per-frame rates are scaled by 6/5
 * (0.05f and 0.050000004f both become 0.060000002f, so retail keeps it in a saved register);
 * 1/60 becomes 0.020000001f. The three random values passed to FloatToInt are floats, so
 * PAL's (x * 5 + 2) / 6 is written out with a multiply by the constant 1/6.
 * -O2 -G16 -Wa,-G16 -ffunction-sections -frac2-hazard-labels, as the template's unit.
 */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/swamp_monster_arm.h"
#include "pvars/swamp_monster.h"

extern s32 g_level_frame_count_l01;
extern Moby *g_moby_pool_start_l01;
extern Cuboid *g_cuboids_l01;
extern s32 g_current_game_mode_l01;
extern s32 g_current_map_index;
extern f32 g_swamp_arm_hero_offset_scale __attribute__((sda));
extern s32 g_swamp_arm_particle_type_a __attribute__((sda));
extern s32 g_swamp_arm_particle_type_b __attribute__((sda));
extern f32 g_swamp_arm_random_min_a __attribute__((sda));
extern f32 g_swamp_arm_random_max_a __attribute__((sda));
extern f32 g_swamp_arm_random_min_b __attribute__((sda));
extern f32 g_swamp_arm_random_max_b __attribute__((sda));
extern f32 g_swamp_arm_random_min_c __attribute__((sda));
extern f32 g_swamp_arm_random_max_c __attribute__((sda));
extern f32 g_swamp_arm_vec_e_w __attribute__((sda));
extern f32 g_swamp_arm_vec_h_w __attribute__((sda));
extern f32 g_swamp_arm_rise_speed __attribute__((sda));
extern f32 g_swamp_arm_spin_x_speed __attribute__((sda));
extern f32 g_swamp_arm_spin_y_speed __attribute__((sda));
extern s32 g_swamp_arm_particle_count __attribute__((sda));
extern s32 g_swamp_arm_anim_frame_limit __attribute__((sda));
extern s32 g_swamp_arm_frame_limit_table[4] __attribute__((sda));
extern LevelPath *g_paths_l01[];
extern CameraSystem g_camera_l01;
extern u8 g_moby_group_flags[];

extern void SetDeathBits_pal(u8 *, s32, s32);
extern void anim_start_blended_pal(u8 *, s32, s32, s32);
extern void MobySpringTurn(u8 *, void *, f32, f32, f32, f32);
extern void swamp_monster_spawn_splash_pal(u8 *, s32, s32, s32);
extern void swamp_monster_release_attack_slot(u8 *);
extern void swamp_monster_arm_init_pal(u8 *);
extern void swamp_monster_release_arm_timers(u8 *);
extern void UpdateOozlaLinkedGroupDamage_pal(u8 *);
extern void swamp_monster_test_attack_segment_hits_hero(u8 *, void *, void *, u8, void *);

/* Updates a swamp monster arm each frame: it rises, follows the hero, swings to hit him, throws up mud and sinks again (PAL: 50 Hz timings). */
void swamp_monster_arm_update_pal(Moby *moby)
{
    f32 vec_a[4];
    f32 vec_b[4];
    f32 vec_c[4];
    f32 vec_d[4];
    f32 vec_e[4];
    f32 vec_f[4];
    f32 vec_g[4];
    f32 particle_acceleration[4];
    SwampMonsterArmVars *vars = 0;
    Moby *partner = 0;
    Moby *partner_to_swing = 0;
    Cuboid *patrol_record = 0;
    u8 *goal_point = 0;
    u8 *unused_target = 0;
    LevelPath *path = 0;
    LevelPath *fallback_path = 0;
    u8 *track_position = 0;
    u8 *swing_position = 0;
    u8 *knockback_position = 0;
    Particle *particle = 0;
    s32 should_wake = 0;
    s32 segment = 0;
    s32 ground_joint = 0;
    s32 particle_index = 0;
    s32 color_a = 0;
    s32 color_b = 0;
    s32 color_c = 0;
    f32 anim_frame = 0.0f;
    f32 target_heading = 0.0f;
    f32 swing_heading = 0.0f;
    f32 ground_height = 0.0f;
    f32 knockback_speed = 0.0f;
    f32 turn_bias = 0.0f;
    f32 turn_unbias = 0.0f;
    f32 swing_bias = 0.0f;
    f32 swing_unbias = 0.0f;
    Moby *partner_to_check = 0;
    Moby *partner_to_release = 0;
    Moby *hero_moby = 0;
    Moby *swing_hero_moby = 0;
    s32 difficulty = 0;
    f32 along_arm = 0.0f;
    f32 color_a_value = 0.0f;
    f32 color_b_value = 0.0f;
    f32 color_c_value = 0.0f;
    s32 surface_type = 0;
    s32 inside_path = 0;
    s32 release_splash_roll = 0;
    s32 rise_splash_roll = 0;
    s32 recover_splash_roll = 0;
    f32 recover_anim_speed = 0.0f;
    f32 biased_yaw = 0.0f;
    f32 unbiased_yaw = 0.0f;
    f32 swing_biased_yaw = 0.0f;
    f32 swing_unbiased_yaw = 0.0f;
    f32 side_speed = 0.0f;
    f32 forward_speed = 0.0f;
    f32 upward_speed = 0.0f;
    f32 swing_anim_speed = 0.0f;
    f32 hurt_anim_speed = 0.0f;
    s32 death_splash_roll = 0;

    vars = moby->pvars;
    UpdateOozlaLinkedGroupDamage_pal(moby);
    switch (moby->behavior) {
    case SWAMP_ARM_STARTS:
        if (g_level_frame_count_l01 < 2)
            return;
        swamp_monster_arm_init_pal(moby);
        break;
    case SWAMP_ARM_SLEEPS:
        partner = &g_moby_pool_start_l01[vars->splash_index];
        if (vars->is_second_kind != 0)
            moby_transform_joint_to_world(moby, 7, partner->position);
        else
            moby_transform_joint_to_world(moby, 8, partner->position);
        qcopy(partner->rot, moby->rot);
        switch (moby->state) {
        case 0:
            should_wake = 0;
            vars->aim_target = vars->asleep_target;
            if (vars->aim.found == 1) {
                if (vars->aim.kind == 1)
                    should_wake = 1;
            }
            if (vars->rest_delay > 0)
                should_wake = 1;
            partner_to_check = &g_moby_pool_start_l01[vars->splash_index];
            if (moby_get_hit(partner_to_check, 0x10001, 0) != 0)
                should_wake = 1;
            if (should_wake) {
                moby->flags &= ~MOBY_IS_TARGET;
                vars->attack_delay = 0;
                moby_set_state(moby, 1, -1);
            }
            break;
        case 1:
            if (vars->attack_delay != 0)
                break;
            partner_to_swing = &g_moby_pool_start_l01[vars->splash_index];
            if (vars->is_second_kind != 0) {
                if (moby->next_seq != 10)
                    anim_start_blended_pal(moby, 10, 0, 7);
                anim_start_blended_pal(partner_to_swing, 8, 0, 7);
            } else {
                if (moby->next_seq != 6)
                    anim_start_blended_pal(moby, 6, 0, 7);
            }
            snd_play_from_class_bank(0, 0, partner_to_swing, 0xB1A);
            moby->flags &= ~MOBY_IS_TARGET;
            moby_set_state(moby, 2, SWAMP_ARM_SLEEPS);
            break;
        case 2:
            release_splash_roll = math_random_int_below(4);
            if (release_splash_roll == 0)
                swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
            if (!(moby->anim_flags & MOBY_ANIM_ENDED))
                break;
            partner_to_release = &g_moby_pool_start_l01[vars->splash_index];
            partner_to_release->behavior = 1;
            if (vars->awake_target == -1)
                goto done;
            if (vars->start_height > 0.0f)
                moby->position[2] = vars->start_height;
            moby->flags &= ~MOBY_IS_TARGET;
            vars->attack_delay = 33;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 1);
            moby->anim_speed = 0.0f;
            vars->aim_target = vars->waiting_target;
            moby_set_state(moby, 0, SWAMP_ARM_IS_UNDER_WATER);
            break;
        }
        break;
    case SWAMP_ARM_GOES_DOWN:
        rise_splash_roll = math_random_int_below(5);
        if (rise_splash_roll == 0)
            swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
        if ((moby->seq == 6 || moby->seq == 10) && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            if (vars->start_height > 0.0f)
                moby->position[2] = vars->start_height;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0);
            moby->anim_speed = 0.0f;
            moby->flags &= ~MOBY_IS_TARGET;
            moby_set_state(moby, 0, SWAMP_ARM_IS_UNDER_WATER);
        }
        break;
    case SWAMP_ARM_COMES_UP:
        recover_splash_roll = math_random_int_below(5);
        if (recover_splash_roll == 0)
            swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET;
            vars->rest_delay = 200;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, math_random_int_range(10, 15));
            recover_anim_speed = math_random_float_range(0.8f, 1.2f);
            moby->anim_speed = recover_anim_speed;
            vars->aim_target = vars->awake_target;
            moby_set_state(moby, 0, SWAMP_ARM_WAITS);
        }
        break;
    case SWAMP_ARM_IS_UNDER_WATER:
        vars->aim_target = vars->waiting_target;
        if (vars->aim.found == 1 && vars->aim.kind == 1) {
            if (vars->attack_delay == 0)
                vars->attack_delay = 100;
            if (vars->attack_delay == 1) {
                if (vars->start_height > 0.0f)
                    moby->position[2] = vars->start_height;
                moby->anim_speed = 1.0f;
                if (moby->next_seq != 0)
                    anim_start_blended_pal(moby, 0, 0, math_random_int_range(10, 15));
                moby_set_state(moby, 0, SWAMP_ARM_COMES_UP);
            }
        }
        break;
    case SWAMP_ARM_WAITS:
        if (vars->aim.found == 1) {
            math_closest_point_on_polygon_edge(vars->goal, vars->aim.position, g_paths_l01[vars->path_index]->points, g_paths_l01[vars->path_index]->count);
            vars->rest_delay = 200;
            goal_point = vars->goal;
        } else {
            qcopy(vars->goal, vars->home);
            goal_point = vars->goal;
        }
        hero_moby = g_hero.moby;
        if (*(u8 **)(&vars->aim.moby) == hero_moby) {
            FastVecScale(vec_a, g_hero.motion.displacement, g_swamp_arm_hero_offset_scale);
            FastVecAdd(vec_a, vec_a, *(u8 **)(&vars->aim.moby) + 0x10);
        } else {
            qcopy(vec_a, *(u8 **)(&vars->aim.moby) + 0x10);
        }
        track_position = moby->position;
        FastVecSub(vec_b, goal_point, track_position);
        FastVecScale(vec_b, vec_b, PAL_SPEED(0.05f));
        clamp_vector_length(vec_b, vec_b, 0.060000002f);
        vec_b[2] = 0.0f;
        FastVecAdd(track_position, track_position, vec_b);
        turn_bias = DEG(5.5f);
        if (vars->is_turned_right != 0)
            turn_bias = -DEG(5.5f);
        biased_yaw = FastAddRotations(moby->rot[2], turn_bias);
        moby->rot[2] = biased_yaw;
        target_heading = fast_arc_tan(vec_a[0] - moby->position[0], vec_a[1] - moby->position[1]);
        MobySpringTurn(moby, vars->turn, target_heading, PAL_ACCEL(DEG_PER_SEC(8)), 0.1f, 0.16755164f);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby->anim_speed = math_random_float_range(0.8f, 1.2f);
        if (g_current_game_mode_l01 != 2 && g_hero.state.current != HERO_STATE_STAND_STILL && vars->timer_C4 == 0 &&
            (moby->group == MOBY_NO_GROUP || **(s32 **)(&vars->shared_delay) <= 0) && vec_distance_xy(track_position, vars->aim.position) < 35.0f &&
            (target_heading = fast_arc_tan(vec_a[0] - moby->position[0], vec_a[1] - moby->position[1]),
             FastDiffRots(moby->rot[2], target_heading) < DEG(2))) {
            vars->is_first_frame = 1;
            if (moby->group != MOBY_NO_GROUP)
                **(s32 **)(&vars->shared_delay) += 1;
            if (moby->next_seq != 2)
                anim_start_blended_pal(moby, 2, 0, math_random_int_range(7, 12));
            moby_set_state(moby, 0, SWAMP_ARM_HITS);
            vars->has_hit = 0;
        } else if (vars->rest_delay == 0) {
            if (moby->next_seq != 6)
                anim_start_blended_pal(moby, 6, 0, 0x14);
            moby->flags &= ~MOBY_IS_TARGET;
            moby_set_state(moby, 0, SWAMP_ARM_GOES_DOWN);
        }
        turn_unbias = DEG(5.5f);
        if (vars->is_turned_right != 0)
            turn_unbias = -DEG(5.5f);
        unbiased_yaw = fast_subtract_rotations(moby->rot[2], turn_unbias);
        moby->rot[2] = unbiased_yaw;
        break;
    case SWAMP_ARM_HITS:
        swing_position = moby->position;
        anim_frame = moby_get_anim_value(moby);
        FastVecSub(vec_a, vars->goal, swing_position);
        FastVecScale(vec_a, vec_a, PAL_SPEED(0.05f));
        clamp_vector_length(vec_a, vec_a, 0.060000002f);
        vec_a[2] = 0.0f;
        FastVecAdd(swing_position, swing_position, vec_a);
        if (anim_frame > 46.0f && anim_frame < 56.0f) {
            for (segment = 1; segment < 8; segment++) {
                moby_transform_joint_to_world(moby, segment, vec_b);
                moby_transform_joint_to_world(moby, segment + 1, vec_d);
                vec_scale_to_length(vec_f, moby->rot_rows[1], 0.3f);
                vec_scale_to_length(vec_g, moby->rot_rows[1], 0.3f);
                FastVecAdd(vec_c, vec_b, vec_f);
                FastVecAdd(vec_e, vec_d, vec_g);
                FastVecSub(vec_b, vec_b, vec_f);
                FastVecSub(vec_d, vec_d, vec_g);
                swamp_monster_test_attack_segment_hits_hero(moby, vec_b, vec_d, vars->info.damage, &vars->has_hit);
                swamp_monster_test_attack_segment_hits_hero(moby, vec_c, vec_e, vars->info.damage, &vars->has_hit);
            }
            moby_transform_joint_to_world(moby, 6, vec_b);
            qcopy(vec_c, vec_b);
            vec_b[2] += 0.5f;
            vec_d[2] += 2.0f;
            vec_c[2] += 2.0f;
            vec_e[2] += 0.5f;
            swamp_monster_test_attack_segment_hits_hero(moby, vec_b, vec_d, vars->info.damage, &vars->has_hit);
            swamp_monster_test_attack_segment_hits_hero(moby, vec_c, vec_e, vars->info.damage, &vars->has_hit);
        }
        if (anim_frame >= 56.0f && vars->has_hit == 0) {
            PlayMobySound(2, 0, moby);
            vars->has_hit = 1;
        }
        difficulty = level_get_difficulty_scaled(moby->mission);
        g_swamp_arm_anim_frame_limit = g_swamp_arm_frame_limit_table[difficulty - 1];
        if (anim_frame < (f32)g_swamp_arm_anim_frame_limit &&
            (anim_frame < 20.0f || (g_hero.grounded_frames != 0 && g_hero.air_frames == 0 &&
                           g_hero.state.control_mode != HERO_MODE_JUMP))) {
            swing_bias = DEG(5.5f);
            if (vars->is_turned_right != 0)
                swing_bias = -DEG(5.5f);
            swing_biased_yaw = FastAddRotations(moby->rot[2], swing_bias);
            moby->rot[2] = swing_biased_yaw;
            swing_hero_moby = g_hero.moby;
            if (*(u8 **)(&vars->aim.moby) == swing_hero_moby) {
                FastVecScale(vec_b, g_hero.motion.displacement, 55.0f - anim_frame);
                FastVecAdd(vec_b, vec_b, *(u8 **)(&vars->aim.moby) + 0x10);
            } else {
                qcopy(vec_b, *(u8 **)(&vars->aim.moby) + 0x10);
            }
            swing_heading = fast_arc_tan(vec_b[0] - moby->position[0], vec_b[1] - moby->position[1]);
            MobySpringTurn(moby, vars->turn, swing_heading, PAL_ACCEL(DEG_PER_SEC(8)), 0.1f, 0.16755164f);
            swing_unbias = DEG(5.5f);
            if (vars->is_turned_right != 0)
                swing_unbias = -DEG(5.5f);
            swing_unbiased_yaw = fast_subtract_rotations(moby->rot[2], swing_unbias);
            moby->rot[2] = swing_unbiased_yaw;
        }
        if (anim_frame > 55.0f && anim_frame < 58.0f) {
            if (anim_frame <= 56.0f) {
                g_camera_l01.shake[0].amplitude = 0.2f;
                g_camera_l01.shake[0].frames = 17;
                g_camera_l01.shake[0].frames_max = 0;
            }
            ground_height = moby->position[2];
            for (ground_joint = 1; ground_joint < 8; ground_joint++) {
                moby_transform_joint_to_world(moby, ground_joint, vec_b);
                ground_height = coll_probe_ground_height_below(vec_b, 2, 0.5f);
                surface_type = GetCollHitMaterial();
                if (surface_type != 3)
                    break;
            }
            vec_b[2] = ground_height;
            moby_transform_joint_to_world(moby, 8, vec_c);
            vec_c[2] = ground_height;
            FastVecSub(vec_c, vec_c, vec_b);
            qzero(particle_acceleration);
            particle_acceleration[3] = g_swamp_arm_vec_h_w;
            for (particle_index = 0; particle_index < g_swamp_arm_particle_count; particle_index++) {
                along_arm = math_random_float_range(0.0f, 1.0f);
                FastVecScale(vec_d, vec_c, along_arm);
                vec_add_random_offset(vec_d, 0.1f);
                FastVecAdd(vec_d, vec_d, vec_b);
                side_speed = math_random_float_range(-(g_swamp_arm_spin_x_speed * PAL_SPEED(PER_SEC(1))), g_swamp_arm_spin_x_speed * PAL_SPEED(PER_SEC(1)));
                vec_scale_to_length(vec_f, moby->rot_rows[1], side_speed);
                forward_speed = math_random_float_range(-(g_swamp_arm_spin_y_speed * PAL_SPEED(PER_SEC(1))), g_swamp_arm_spin_y_speed * PAL_SPEED(PER_SEC(1)));
                vec_scale_to_length(vec_g, moby->rot_rows, forward_speed);
                FastVecAdd(vec_e, vec_f, vec_g);
                upward_speed = math_random_float_range(0.0f, g_swamp_arm_rise_speed * PAL_SPEED(PER_SEC(1)));
                vec_e[2] = upward_speed;
                vec_e[3] = g_swamp_arm_vec_e_w;
                color_a_value = math_random_float_range(g_swamp_arm_random_min_a, g_swamp_arm_random_max_a);
                color_a = FloatToInt((color_a_value * 5.0f + 2.0f) * 0.16666667f);
                color_b_value = math_random_float_range(g_swamp_arm_random_min_b, g_swamp_arm_random_max_b);
                color_b = FloatToInt((color_b_value * 5.0f + 2.0f) * 0.16666667f);
                color_c_value = math_random_float_range(g_swamp_arm_random_min_c, g_swamp_arm_random_max_c);
                color_c = FloatToInt((color_c_value * 5.0f + 2.0f) * 0.16666667f);
                particle = part_spawn_trail(vec_d, vec_e, particle_acceleration, g_swamp_arm_particle_type_a, g_swamp_arm_particle_type_b, color_a, color_b, color_c, -1);
                if ((unsigned char *)particle != 0 && (rand() & 1))
                    particle->blend = 0x48;
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            swamp_monster_release_attack_slot(moby);
            vars->timer_C4 = 150;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, math_random_int_range(10, 15));
            swing_anim_speed = math_random_float_range(0.8f, 1.2f);
            moby->anim_speed = swing_anim_speed;
            moby_set_state(moby, 0, SWAMP_ARM_WAITS);
        }
        break;
    case SWAMP_ARM_IS_HIT:
        moby->hit_slot = MOBY_NO_HIT;
        knockback_position = moby->position;
        FastVecAdd(vec_a, knockback_position, vars->push);
        path = g_paths_l01[vars->path_index];
        inside_path = point_in_path_xy(vec_a, path->points, path->count);
        if (inside_path != 0) {
            qcopy(knockback_position, vec_a);
        } else {
            fallback_path = g_paths_l01[vars->path_index];
            math_closest_point_on_polygon_edge(knockback_position, vec_a, fallback_path->points, fallback_path->count);
            FastVecSub(vec_b, vars->home, knockback_position);
            vec_scale_to_length(vec_b, vec_b, PAL_SPEED(PER_SEC(2)));
            FastVecAdd(knockback_position, knockback_position, vec_b);
        }
        knockback_speed = FastVecLength(vars->push) - 0.0044f;
        if (knockback_speed < 0.0f) {
            knockback_speed = 0.0f;
        }
        vec_scale_to_length(vars->push, vars->push, knockback_speed);
        if (!(moby->anim_flags & MOBY_ANIM_ENDED))
            break;
        qzero_nc(vars->push);
        if (vars->info.health <= 0.0f) {
            if (moby->seq == 3) {
                if (moby->next_seq != 4)
                    anim_start_blended_pal(moby, 4, 0, 10);
            } else {
                moby_set_state(moby, 0, SWAMP_ARM_DIES);
            }
        } else {
            moby->flags |= MOBY_IS_TARGET;
            vars->rest_delay = 200;
            vars->timer_C4 = 0;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, math_random_int_range(10, 15));
            hurt_anim_speed = math_random_float_range(0.8f, 1.2f);
            moby->anim_speed = hurt_anim_speed;
            moby_set_state(moby, 0, SWAMP_ARM_WAITS);
        }
        break;
    case SWAMP_ARM_STARTS_TO_DIE:
        death_splash_roll = math_random_int_below(4);
        if (death_splash_roll == 0)
            swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
        if (!(moby->anim_flags & MOBY_ANIM_ENDED))
            break;
    case SWAMP_ARM_DIES:
        SetDeathBits_pal(moby, 0x200, 3);
        if (vars->drop_index != -1 && !(g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            patrol_record = &g_cuboids_l01[vars->drop_index];
            level_capture_checkpoint_state(patrol_record->position, patrol_record->rotation);
        }
    done:
        DeleteMoby(moby);
        return;
    }
    swamp_monster_release_arm_timers(moby);
}
