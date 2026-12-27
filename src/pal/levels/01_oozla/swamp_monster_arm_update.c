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
    f32 vec_h[4];
    SwampMonsterArmVars *vars = 0;
    Moby *linked_moby_1 = 0;
    Moby *linked_moby_2 = 0;
    Cuboid *patrol_point = 0;
    u8 *target_pos = 0;
    u8 *unused_target = 0;
    LevelPath *path_a = 0;
    LevelPath *path_b = 0;
    u8 *moby_pos = 0;
    u8 *moby_pos_b = 0;
    u8 *moby_pos_c = 0;
    Particle *particle = 0;
    s32 start_attack = 0;
    s32 seg_a = 0;
    s32 seg_b = 0;
    s32 j = 0;
    s32 frames_a = 0;
    s32 frames_b = 0;
    s32 frames_c = 0;
    f32 arm_dist = 0.0f;
    f32 face_angle = 0.0f;
    f32 face_angle_b = 0.0f;
    f32 ground_z = 0.0f;
    f32 drag_speed = 0.0f;
    f32 turn_dir_a = 0.0f;
    f32 turn_dir_b = 0.0f;
    f32 turn_dir_c = 0.0f;
    f32 turn_dir_d = 0.0f;
    Moby *linked_moby_0 = 0;
    Moby *linked_moby_3 = 0;
    Moby *hero_target_a = 0;
    Moby *hero_target_b = 0;
    s32 level = 0;
    f32 blend = 0.0f;
    f32 rand_a = 0.0f;
    f32 rand_b = 0.0f;
    f32 rand_c = 0.0f;
    s32 ground_kind = 0;
    s32 on_path = 0;
    s32 splash_wait_a = 0;
    s32 splash_wait_b = 0;
    s32 splash_wait_c = 0;
    f32 anim_speed_a = 0.0f;
    f32 new_yaw_a = 0.0f;
    f32 new_yaw_b = 0.0f;
    f32 new_yaw_c = 0.0f;
    f32 new_yaw_d = 0.0f;
    f32 spin_x = 0.0f;
    f32 spin_y = 0.0f;
    f32 rise = 0.0f;
    f32 anim_speed_b = 0.0f;
    f32 anim_speed_c = 0.0f;
    s32 splash_wait_d = 0;

    vars = moby->pvars;
    UpdateOozlaLinkedGroupDamage_pal(moby);
    switch (moby->behavior) {
    case 0:
        if (g_level_frame_count_l01 < 2)
            return;
        swamp_monster_arm_init_pal(moby);
        break;
    case 1:
        linked_moby_1 = &g_moby_pool_start_l01[vars->splash_index];
        if (vars->is_second_kind != 0)
            moby_transform_joint_to_world(moby, 7, linked_moby_1->position);
        else
            moby_transform_joint_to_world(moby, 8, linked_moby_1->position);
        qcopy(linked_moby_1->rot, moby->rot);
        switch (moby->state) {
        case 0:
            start_attack = 0;
            vars->aim_target = vars->asleep_target;
            if (vars->aim.found == 1) {
                if (vars->aim.kind == 1)
                    start_attack = 1;
            }
            if (vars->rest_delay > 0)
                start_attack = 1;
            linked_moby_0 = &g_moby_pool_start_l01[vars->splash_index];
            if (moby_get_hit(linked_moby_0, 0x10001, 0) != 0)
                start_attack = 1;
            if (start_attack) {
                moby->flags &= ~MOBY_IS_TARGET;
                vars->attack_delay = 0;
                moby_set_state(moby, 1, -1);
            }
            break;
        case 1:
            if (vars->attack_delay != 0)
                break;
            linked_moby_2 = &g_moby_pool_start_l01[vars->splash_index];
            if (vars->is_second_kind != 0) {
                if (moby->next_seq != 10)
                    anim_start_blended_pal(moby, 10, 0, 7);
                anim_start_blended_pal(linked_moby_2, 8, 0, 7);
            } else {
                if (moby->next_seq != 6)
                    anim_start_blended_pal(moby, 6, 0, 7);
            }
            snd_play_from_class_bank(0, 0, linked_moby_2, 0xB1A);
            moby->flags &= ~MOBY_IS_TARGET;
            moby_set_state(moby, 2, 1);
            break;
        case 2:
            splash_wait_a = math_random_int_below(4);
            if (splash_wait_a == 0)
                swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
            if (!(moby->anim_flags & MOBY_ANIM_ENDED))
                break;
            linked_moby_3 = &g_moby_pool_start_l01[vars->splash_index];
            linked_moby_3->behavior = 1;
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
            moby_set_state(moby, 0, 4);
            break;
        }
        break;
    case 2:
        splash_wait_b = math_random_int_below(5);
        if (splash_wait_b == 0)
            swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
        if ((moby->seq == 6 || moby->seq == 10) && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            if (vars->start_height > 0.0f)
                moby->position[2] = vars->start_height;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0);
            moby->anim_speed = 0.0f;
            moby->flags &= ~MOBY_IS_TARGET;
            moby_set_state(moby, 0, 4);
        }
        break;
    case 3:
        splash_wait_c = math_random_int_below(5);
        if (splash_wait_c == 0)
            swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET;
            vars->rest_delay = 200;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, math_random_int_range(10, 15));
            anim_speed_a = math_random_float_range(0.8f, 1.2f);
            moby->anim_speed = anim_speed_a;
            vars->aim_target = vars->awake_target;
            moby_set_state(moby, 0, 5);
        }
        break;
    case 4:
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
                moby_set_state(moby, 0, 3);
            }
        }
        break;
    case 5:
        if (vars->aim.found == 1) {
            math_closest_point_on_polygon_edge(vars->goal, vars->aim.position, g_paths_l01[vars->path_index]->points, g_paths_l01[vars->path_index]->count);
            vars->rest_delay = 200;
            target_pos = vars->goal;
        } else {
            qcopy(vars->goal, vars->home);
            target_pos = vars->goal;
        }
        hero_target_a = g_hero.moby;
        if (*(u8 **)(&vars->aim.moby) == hero_target_a) {
            FastVecScale(vec_a, g_hero.motion.displacement, g_swamp_arm_hero_offset_scale);
            FastVecAdd(vec_a, vec_a, *(u8 **)(&vars->aim.moby) + 0x10);
        } else {
            qcopy(vec_a, *(u8 **)(&vars->aim.moby) + 0x10);
        }
        moby_pos = moby->position;
        FastVecSub(vec_b, target_pos, moby_pos);
        FastVecScale(vec_b, vec_b, PAL_SPEED(0.05f));
        clamp_vector_length(vec_b, vec_b, 0.060000002f);
        vec_b[2] = 0.0f;
        FastVecAdd(moby_pos, moby_pos, vec_b);
        turn_dir_a = DEG(5.5f);
        if (vars->is_turned_right != 0)
            turn_dir_a = -DEG(5.5f);
        new_yaw_a = FastAddRotations(moby->rot[2], turn_dir_a);
        moby->rot[2] = new_yaw_a;
        face_angle = fast_arc_tan(vec_a[0] - moby->position[0], vec_a[1] - moby->position[1]);
        MobySpringTurn(moby, vars->turn, face_angle, PAL_ACCEL(DEG_PER_SEC(8)), 0.1f, 0.16755164f);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby->anim_speed = math_random_float_range(0.8f, 1.2f);
        if (g_current_game_mode_l01 != 2 && g_hero.state.current != HERO_STATE_STAND_STILL && vars->timer_C4 == 0 &&
            (moby->group == MOBY_NO_GROUP || **(s32 **)(&vars->shared_delay) <= 0) && vec_distance_xy(moby_pos, vars->aim.position) < 35.0f &&
            (face_angle = fast_arc_tan(vec_a[0] - moby->position[0], vec_a[1] - moby->position[1]),
             FastDiffRots(moby->rot[2], face_angle) < DEG(2))) {
            vars->is_first_frame = 1;
            if (moby->group != MOBY_NO_GROUP)
                **(s32 **)(&vars->shared_delay) += 1;
            if (moby->next_seq != 2)
                anim_start_blended_pal(moby, 2, 0, math_random_int_range(7, 12));
            moby_set_state(moby, 0, 6);
            vars->has_hit = 0;
        } else if (vars->rest_delay == 0) {
            if (moby->next_seq != 6)
                anim_start_blended_pal(moby, 6, 0, 0x14);
            moby->flags &= ~MOBY_IS_TARGET;
            moby_set_state(moby, 0, 2);
        }
        turn_dir_b = DEG(5.5f);
        if (vars->is_turned_right != 0)
            turn_dir_b = -DEG(5.5f);
        new_yaw_b = fast_subtract_rotations(moby->rot[2], turn_dir_b);
        moby->rot[2] = new_yaw_b;
        break;
    case 6:
        moby_pos_b = moby->position;
        arm_dist = moby_get_anim_value(moby);
        FastVecSub(vec_a, vars->goal, moby_pos_b);
        FastVecScale(vec_a, vec_a, PAL_SPEED(0.05f));
        clamp_vector_length(vec_a, vec_a, 0.060000002f);
        vec_a[2] = 0.0f;
        FastVecAdd(moby_pos_b, moby_pos_b, vec_a);
        if (arm_dist > 46.0f && arm_dist < 56.0f) {
            for (seg_a = 1; seg_a < 8; seg_a++) {
                moby_transform_joint_to_world(moby, seg_a, vec_b);
                moby_transform_joint_to_world(moby, seg_a + 1, vec_d);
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
        if (arm_dist >= 56.0f && vars->has_hit == 0) {
            PlayMobySound(2, 0, moby);
            vars->has_hit = 1;
        }
        level = level_get_difficulty_scaled(moby->mission);
        g_swamp_arm_anim_frame_limit = g_swamp_arm_frame_limit_table[level - 1];
        if (arm_dist < (f32)g_swamp_arm_anim_frame_limit &&
            (arm_dist < 20.0f || (g_hero.grounded_frames != 0 && g_hero.air_frames == 0 &&
                           g_hero.state.control_mode != HERO_MODE_JUMP))) {
            turn_dir_c = DEG(5.5f);
            if (vars->is_turned_right != 0)
                turn_dir_c = -DEG(5.5f);
            new_yaw_c = FastAddRotations(moby->rot[2], turn_dir_c);
            moby->rot[2] = new_yaw_c;
            hero_target_b = g_hero.moby;
            if (*(u8 **)(&vars->aim.moby) == hero_target_b) {
                FastVecScale(vec_b, g_hero.motion.displacement, 55.0f - arm_dist);
                FastVecAdd(vec_b, vec_b, *(u8 **)(&vars->aim.moby) + 0x10);
            } else {
                qcopy(vec_b, *(u8 **)(&vars->aim.moby) + 0x10);
            }
            face_angle_b = fast_arc_tan(vec_b[0] - moby->position[0], vec_b[1] - moby->position[1]);
            MobySpringTurn(moby, vars->turn, face_angle_b, PAL_ACCEL(DEG_PER_SEC(8)), 0.1f, 0.16755164f);
            turn_dir_d = DEG(5.5f);
            if (vars->is_turned_right != 0)
                turn_dir_d = -DEG(5.5f);
            new_yaw_d = fast_subtract_rotations(moby->rot[2], turn_dir_d);
            moby->rot[2] = new_yaw_d;
        }
        if (arm_dist > 55.0f && arm_dist < 58.0f) {
            if (arm_dist <= 56.0f) {
                g_camera_l01.shake[0].amplitude = 0.2f;
                g_camera_l01.shake[0].frames = 17;
                g_camera_l01.shake[0].frames_max = 0;
            }
            ground_z = moby->position[2];
            for (seg_b = 1; seg_b < 8; seg_b++) {
                moby_transform_joint_to_world(moby, seg_b, vec_b);
                ground_z = coll_probe_ground_height_below(vec_b, 2, 0.5f);
                ground_kind = GetCollHitMaterial();
                if (ground_kind != 3)
                    break;
            }
            vec_b[2] = ground_z;
            moby_transform_joint_to_world(moby, 8, vec_c);
            vec_c[2] = ground_z;
            FastVecSub(vec_c, vec_c, vec_b);
            qzero(vec_h);
            vec_h[3] = g_swamp_arm_vec_h_w;
            for (j = 0; j < g_swamp_arm_particle_count; j++) {
                blend = math_random_float_range(0.0f, 1.0f);
                FastVecScale(vec_d, vec_c, blend);
                vec_add_random_offset(vec_d, 0.1f);
                FastVecAdd(vec_d, vec_d, vec_b);
                spin_x = math_random_float_range(-(g_swamp_arm_spin_x_speed * PAL_SPEED(PER_SEC(1))), g_swamp_arm_spin_x_speed * PAL_SPEED(PER_SEC(1)));
                vec_scale_to_length(vec_f, moby->rot_rows[1], spin_x);
                spin_y = math_random_float_range(-(g_swamp_arm_spin_y_speed * PAL_SPEED(PER_SEC(1))), g_swamp_arm_spin_y_speed * PAL_SPEED(PER_SEC(1)));
                vec_scale_to_length(vec_g, moby->rot_rows, spin_y);
                FastVecAdd(vec_e, vec_f, vec_g);
                rise = math_random_float_range(0.0f, g_swamp_arm_rise_speed * PAL_SPEED(PER_SEC(1)));
                vec_e[2] = rise;
                vec_e[3] = g_swamp_arm_vec_e_w;
                rand_a = math_random_float_range(g_swamp_arm_random_min_a, g_swamp_arm_random_max_a);
                frames_a = FloatToInt((rand_a * 5.0f + 2.0f) * 0.16666667f);
                rand_b = math_random_float_range(g_swamp_arm_random_min_b, g_swamp_arm_random_max_b);
                frames_b = FloatToInt((rand_b * 5.0f + 2.0f) * 0.16666667f);
                rand_c = math_random_float_range(g_swamp_arm_random_min_c, g_swamp_arm_random_max_c);
                frames_c = FloatToInt((rand_c * 5.0f + 2.0f) * 0.16666667f);
                particle = part_spawn_trail(vec_d, vec_e, vec_h, g_swamp_arm_particle_type_a, g_swamp_arm_particle_type_b, frames_a, frames_b, frames_c, -1);
                if ((unsigned char *)particle != 0 && (rand() & 1))
                    particle->blend = 0x48;
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            swamp_monster_release_attack_slot(moby);
            vars->timer_C4 = 150;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, math_random_int_range(10, 15));
            anim_speed_b = math_random_float_range(0.8f, 1.2f);
            moby->anim_speed = anim_speed_b;
            moby_set_state(moby, 0, 5);
        }
        break;
    case 7:
        moby->hit_slot = MOBY_NO_HIT;
        moby_pos_c = moby->position;
        FastVecAdd(vec_a, moby_pos_c, vars->push);
        path_a = g_paths_l01[vars->path_index];
        on_path = point_in_path_xy(vec_a, path_a->points, path_a->count);
        if (on_path != 0) {
            qcopy(moby_pos_c, vec_a);
        } else {
            path_b = g_paths_l01[vars->path_index];
            math_closest_point_on_polygon_edge(moby_pos_c, vec_a, path_b->points, path_b->count);
            FastVecSub(vec_b, vars->home, moby_pos_c);
            vec_scale_to_length(vec_b, vec_b, PAL_SPEED(PER_SEC(2)));
            FastVecAdd(moby_pos_c, moby_pos_c, vec_b);
        }
        drag_speed = FastVecLength(vars->push) - 0.0044f;
        if (drag_speed < 0.0f) {
            drag_speed = 0.0f;
        }
        vec_scale_to_length(vars->push, vars->push, drag_speed);
        if (!(moby->anim_flags & MOBY_ANIM_ENDED))
            break;
        qzero_nc(vars->push);
        if (vars->info.health <= 0.0f) {
            if (moby->seq == 3) {
                if (moby->next_seq != 4)
                    anim_start_blended_pal(moby, 4, 0, 10);
            } else {
                moby_set_state(moby, 0, 9);
            }
        } else {
            moby->flags |= MOBY_IS_TARGET;
            vars->rest_delay = 200;
            vars->timer_C4 = 0;
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, math_random_int_range(10, 15));
            anim_speed_c = math_random_float_range(0.8f, 1.2f);
            moby->anim_speed = anim_speed_c;
            moby_set_state(moby, 0, 5);
        }
        break;
    case 8:
        splash_wait_d = math_random_int_below(4);
        if (splash_wait_d == 0)
            swamp_monster_spawn_splash_pal(moby, 3, 10, 1);
        if (!(moby->anim_flags & MOBY_ANIM_ENDED))
            break;
    case 9:
        SetDeathBits_pal(moby, 0x200, 3);
        if (vars->drop_index != -1 && !(g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80)) {
            moby_mark_table_entry_flagged(moby->mission);
            patrol_point = &g_cuboids_l01[vars->drop_index];
            level_capture_checkpoint_state(patrol_point->position, patrol_point->rotation);
        }
    done:
        DeleteMoby(moby);
        return;
    }
    swamp_monster_release_arm_timers(moby);
}
