#include "names.h"
/* func_L09_003FA080 (levels 09 and 20): the -G8 sibling of L09_003F9468.c, for the $gp
 * scalars; the moby table word D_L09_001B285C is a MACRO_ADDR scalar (tied lui/lw) and
 * the table index is summed shift-first, as retail. */
#include "common.h"

extern int g_trooper_debug_flag __attribute__((sda));
extern int g_trooper_spawn_delay_min __attribute__((sda));
extern int g_trooper_spawn_delay_max __attribute__((sda));
extern float g_trooper_move_speed __attribute__((sda));
extern int g_frame_l09_counter __attribute__((sda));
extern float g_trooper_attack_range __attribute__((sda));
extern int g_trooper_fire_chance __attribute__((sda));
extern int g_trooper_frame_min __attribute__((sda));
extern int g_trooper_frame_max __attribute__((sda));
extern u16 g_trooper_anim_period __attribute__((sda));
extern int g_trooper_timer_min __attribute__((sda));
extern int g_trooper_timer_max __attribute__((sda));
extern s32 g_moby_record_table MACRO_ADDR;
extern char *g_path_l09_table[];
extern char g_str_trooper_debug_anim[];
extern char g_str_trooper_debug_msg[];

extern void STUB_printf(const char *, ...);
extern int FastDecTimer(void *);
extern float vec_distance_xy(void *, void *);
extern float math_fast_sin_or_cos_b(float);
extern float mat_fast_helper_a(float, float);
extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern float IntToFloat(int);
extern void moby_mark_spawned(void *);
extern void SetDeathBits(void *, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_wrap_angle_to_pi(float);
extern int moby_is_in_selected_zone(void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int part_spawn_damage_debris(void *, void *, void *);
extern int flag_set_first_pending(void *);
extern int moby_step_at_own_position_factor(void *, float);
extern int PlayMobySound(int, int, void *);
extern int func_001163B0(void);
extern void part_spawn_small_burst(void *, float);
extern void shared_counter_release(void *);
extern void shared_counter_acquire(void *);
extern void trooper_clear_value_self_torso(void *);
extern void trooper_copy_owner_value_self_torso(void *);
extern void enemy_set_animation_state(void *, int, int, int);
extern void moby_destroy_linked(void *);
extern int enemy_walk_to_next_path_point(void *, int);
extern s32 enemy_select_path(void *, int, int);
extern void TransferStateToNearestEligibleObject(void *);
extern void trooper_rearm_spawn_timers(void *);
extern void trooper_legs_update_frame(void *);
extern void trooper_torso_update_attachment(void *);
extern void trooper_attach_arm_parts(void *);
extern int enemy_check_line_of_sight(void *, int, int, int);
extern void trooper_fire_arm_shot(void *);
extern void enemy_move_along_path(void *);
extern void enemy_choose_next_action(void *);
extern int enemy_process_activation(void *);

/* Update for the Megacorp Trooper Legs (moby class 3343). It picks what the trooper does next: walk, aim, shoot or die. */
void trooper_legs_update(char *moby)
{
    char *pvars;
    int anim_id;

    if (g_trooper_debug_flag != 0)
        return;
    if (moby_is_in_selected_zone(moby + 0x10) == 0)
        return;
    pvars = *(char **)(moby + 0x68);
    if (enemy_process_activation(moby) != 0)
        return;
    trooper_clear_value_self_torso(moby);
    anim_id = *(u8 *)(moby + 0x95);
    trooper_legs_update_frame(moby);
    if (moby == 0 || *(u8 *)(moby + 0x20) == 0xFE || *(u8 *)(moby + 0x20) == 0xFD || anim_id == 0)
        return;

    /* This first switch goes by the byte at +0x95; the second, further down, goes by the state
       at +0x20. */
    switch (*(u8 *)(moby + 0x95)) {
    case 0:
        STUB_printf(g_str_trooper_debug_anim, *(s16 *)(moby + 0xB2), *(s16 *)(moby + 0xAA));
        break;
    case 1: {
        int linked_index;
        *(float *)(pvars + 0x2EC) = *(float *)(moby + 0xF8);
        linked_index = *(int *)(pvars + 0x4B0);
        if (linked_index == -1 || ((u8 *)((linked_index << 8) + g_moby_record_table))[0x20] == 0xFE
            || ((u8 *)((linked_index << 8) + g_moby_record_table))[0x20] == 0xFD) {
            if (*(int *)(pvars + 0x204) == 1 || *(s16 *)(pvars + 0x2E0) != 0) {
                *(int *)(pvars + 0x2D8) = *(int *)(pvars + 0x2D4);
                if ((*(u8 *)(pvars + 0x302) ^ 1) & 1) {
                    *(s16 *)(pvars + 0x2E0) = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
                    moby_set_state(moby, *(u8 *)(moby + 0x20), 2);
                } else {
                    enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
                    moby_set_state(moby, 8, 5);
                }
            }
        }
        break;
    }
    case 2:
        if (FastDecTimer(pvars + 0x300) != 0) {
            *(int *)(pvars + 0x2D8) = *(int *)(pvars + 0x2D4);
            if (*(int *)(pvars + 0x2B0) != -1) {
                enemy_select_path(moby, *(int *)(pvars + 0x2B0), -1);
                if (*(u8 *)(moby + 0x42) != 2)
                    enemy_set_animation_state(moby, 2, 0, 0);
                moby_set_state(moby, 2, 3);
            } else {
                enemy_select_path(moby, *(int *)(pvars + 0x2B8), -1);
                enemy_set_animation_state(moby, 2, 0, 0xA);
                *(float *)(moby + 0x48) = g_trooper_move_speed;
                moby_set_state(moby, 4, 3);
            }
            if (*(u8 *)(pvars + 0x302) & 2) {
                enemy_select_path(moby, *(int *)(pvars + 0x2C0), -1);
                *(u8 *)(pvars + 0x302) = 0;
            }
        }
    case 3:
        *(float *)(pvars + 0x2EC) = mat_fast_helper_a(*(float *)(*(char **)(pvars + 0x200) + 0x10) - *(float *)(moby + 0x10),
                                                 *(float *)(*(char **)(pvars + 0x200) + 0x14) - *(float *)(moby + 0x14));
        if (*(int *)(pvars + 0x204) == 1)
            *(s16 *)(pvars + 0x2E0) = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
        break;
    case 4:
        *(float *)(pvars + 0x2EC) = *(float *)(moby + 0xF8);
        if (*(int *)(pvars + 0x204) == 1 || *(s16 *)(pvars + 0x2E0) != 0) {
            enemy_select_path(moby, *(int *)(pvars + 0x2B8), -1);
            *(s16 *)(pvars + 0x2E0) = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            enemy_set_animation_state(moby, 2, 0, 0xA);
            *(float *)(moby + 0x48) = g_trooper_move_speed;
            moby_set_state(moby, 4, 3);
        }
        break;
    case 5:
        *(float *)(pvars + 0x2EC) = mat_fast_helper_a(*(float *)(*(char **)(pvars + 0x200) + 0x10) - *(float *)(moby + 0x10),
                                                 *(float *)(*(char **)(pvars + 0x200) + 0x14) - *(float *)(moby + 0x14));
        if (*(u8 *)(pvars + 0x302) & 2) {
            enemy_set_animation_state(moby, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            shared_counter_release(moby);
            *(s16 *)(pvars + 0x2E0) = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            *(s16 *)(pvars + 0x300) = 1;
            moby_set_state(moby, *(u8 *)(moby + 0x20), 2);
        }
        if (*(int *)(pvars + 0x204) != 1 && *(s16 *)(pvars + 0x2E0) == 0) {
            shared_counter_release(moby);
            enemy_set_animation_state(moby, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            moby_set_state(moby, 5, 6);
        }
        break;
    case 6:
        *(float *)(pvars + 0x2EC) = *(float *)(moby + 0xF8);
        if (*(int *)(pvars + 0x204) == 1 || *(s16 *)(pvars + 0x2E0) != 0) {
            shared_counter_release(moby);
            *(s16 *)(pvars + 0x2E0) = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            enemy_set_animation_state(moby, 3, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, 5, 5);
        } else if (*(s16 *)(pvars + 0x2E8) == 0) {
            shared_counter_release(moby);
            enemy_select_path(moby, *(int *)(pvars + 0x2B8), 0);
            enemy_set_animation_state(moby, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            moby_set_state(moby, 4, 4);
        }
        break;
    case 7:
        *(float *)(pvars + 0x2EC) = mat_fast_helper_a(*(float *)(*(char **)(pvars + 0x200) + 0x10) - *(float *)(moby + 0x10),
                                                 *(float *)(*(char **)(pvars + 0x200) + 0x14) - *(float *)(moby + 0x14));
        break;
    case 8:
        *(float *)(pvars + 0x2EC) = FastAddRotations(*(float *)(pvars + 0x2EC),
            (math_fast_sin_or_cos_b(math_wrap_angle_to_pi(IntToFloat(g_frame_l09_counter) * 0.02f)) + 2.0f) * 0.023271061f);
        break;
    case 9: {
        int action_flags;
        *(float *)(pvars + 0x2EC) = *(float *)(moby + 0xF8);
        action_flags = moby_dispatch_action_by_kind(moby, pvars + 0x50);
        if (*(float *)(pvars + 0x20) <= 0.0f
            && (*(u8 *)(moby + 0x42) == 0xF || *(u8 *)(moby + 0x43) == 0xF
                || (*(int *)(pvars + 0x2DC) != -1 && *(int *)(pvars + 0x2DC) == *(int *)(pvars + 0x2B0))))
            moby_set_state(moby, 0xF, -1);
        if (action_flags & 1) {
            if (*(float *)(pvars + 0x20) > 0.0f)
                TransferStateToNearestEligibleObject(moby);
            shared_counter_release(moby);
            moby_set_state(moby, 0xF, -1);
        } else if (action_flags & 2) {
            shared_counter_release(moby);
            *(s16 *)(pvars + 0x2E0) = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            if (*(u8 *)(moby + 0x42) == 0xF || *(u8 *)(moby + 0x43) == 0xF
                || (*(int *)(pvars + 0x2DC) != -1 && *(int *)(pvars + 0x2DC) == *(int *)(pvars + 0x2B0))
                || *(int *)(pvars + 0x428) != 0) {
                if (*(int *)(pvars + 0x428) != 2) {
                    enemy_select_path(moby, *(int *)(pvars + 0x2B0), -1);
                    moby_set_state(moby, 3, 3);
                } else {
                    moby_set_state(moby, 0x10, 3);
                }
                enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
            } else {
                if (*(int *)(pvars + 0x2DC) != -1)
                    enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                else
                    enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
                if (*(u8 *)(pvars + 0x30F) != 0)
                    moby_set_state(moby, 0xD, 8);
                else
                    moby_set_state(moby, 6, 5);
            }
        }
        break;
    }
    }

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        break;
    case 1:
        if (*(u8 *)(moby + 0x60) & 2)
            enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
        break;
    case 2:
        if ((*(char **)(pvars + 0x2F8) != 0 && (*(u8 *)(*(char **)(pvars + 0x2F8) + 0x60) & 2))
            || (*(u8 *)(moby + 0x60) & 2)) {
            enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, 3, -1);
        }
        break;
    case 4:
        if (*(int *)(pvars + 0x2DC) != -1) {
            char *path_point = g_path_l09_table[*(int *)(pvars + 0x2DC)] + *(s16 *)(pvars + 0x1C8) * 0x10;
            moby_step_at_own_position_factor(moby, mat_fast_helper_a(*(float *)(path_point + 0x10) - *(float *)(moby + 0x10),
                                              *(float *)(path_point + 0x14) - *(float *)(moby + 0x14)));
        }
        if (*(u8 *)(moby + 0x60) & 2) {
            if (*(int *)(pvars + 0x2DC) != -1)
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
            else
                enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, 6, -1);
        }
        break;
    case 5:
        if (*(u8 *)(moby + 0x60) & 2) {
            if (*(u8 *)(moby + 0x95) == 5) {
                if (*(int *)(pvars + 0x2DC) != -1)
                    enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                else
                    enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, 6, -1);
            } else if (*(int *)(pvars + 0x2DC) != -1) {
                enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 3:
        if (*(u8 *)(moby + 0x60) & 2)
            enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
        if (enemy_walk_to_next_path_point(moby, *(int *)(pvars + 0x2DC)) != 0) {
            if (*(int *)(pvars + 0x428) == 0) {
                *(int *)(pvars + 0x138) &= ~4;
                enemy_select_path(moby, *(int *)(pvars + 0x2BC), -1);
                enemy_set_animation_state(moby, 0x10, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, 7, 5);
            } else {
                moby_set_state(moby, 0x10, 5);
            }
        }
        break;
    case 6:
        enemy_choose_next_action(moby);
        break;
    case 16: {
        int in_leash_range;
        int in_attack_range;
        int under_limit;
        int has_sight;
        int checked_sight;
        float target_distance;
        in_leash_range = 1;
        target_distance = vec_distance_xy(moby + 0x10, *(char **)(pvars + 0x200) + 0x10);
        if (!(target_distance <= *(float *)(pvars + 0x4BC)))
            in_leash_range = 0;
        in_attack_range = 1;
        under_limit = **(int **)(pvars + 0x304) < *(int *)(pvars + 0x2CC);
        if (!(target_distance < g_trooper_attack_range))
            in_attack_range = 0;
        has_sight = 0;
        checked_sight = 0;
        if (flag_set_first_pending(moby) != 0) {
            *(int *)(pvars + 0x428) = 2;
            *(int *)(pvars + 0x4B4) = 0;
            *(int *)(pvars + 0x138) |= 0x10;
        }
        if (!in_attack_range && in_leash_range && under_limit && math_random_int_below(g_trooper_fire_chance - 1) == 0 && *(s16 *)(pvars + 0x2E6) == 0) {
            checked_sight = 1;
            has_sight = enemy_check_line_of_sight(moby, 0, *(u8 *)(pvars + 0x30C) != 0, 0);
        }
        if ((in_attack_range || has_sight) && under_limit) {
            if (enemy_check_line_of_sight(moby, 0, *(u8 *)(pvars + 0x30C) != 0, 1) != 0)
                *(u8 *)(pvars + 0x30D) = 1;
            *(int *)(pvars + 0x138) &= ~0x10;
            shared_counter_acquire(moby);
            enemy_set_animation_state(moby, 8, 0, 7);
            STUB_printf(g_str_trooper_debug_msg);
            moby_set_state(moby, 0xA, -1);
        }
        if (checked_sight && !has_sight)
            *(u8 *)(pvars + 0x30C) = ~*(u8 *)(pvars + 0x30C);
        enemy_move_along_path(moby);
        break;
    }
    case 7:
        if (*(u8 *)(moby + 0x60) & 2) {
            if (*(u8 *)(pvars + 0x30E) != 0) {
                enemy_set_animation_state(moby, 4, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, 4, 5);
            } else {
                enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, 8, 5);
            }
        }
        break;
    case 8: {
        float target_heading = mat_fast_helper_a(*(float *)(pvars + 0x1F0) - *(float *)(moby + 0x10),
                                *(float *)(pvars + 0x1F4) - *(float *)(moby + 0x14));
        moby_step_at_own_position_factor(moby, target_heading);
        if (FastDiffRots(target_heading, *(float *)(moby + 0xF8)) < 0.17453295f) {
            enemy_set_animation_state(moby, 5, 0, math_random_int_range(7, 0xC));
            *(u8 *)(pvars + 0x30C) = 0;
            *(u8 *)(pvars + 0x30D) = 0;
            moby_set_state(moby, 9, -1);
        }
        break;
    }
    case 9: {
        int in_leash_range;
        int in_attack_range;
        int under_limit;
        float target_distance;
        in_leash_range = 1;
        target_distance = vec_distance_xy(moby + 0x10, *(char **)(pvars + 0x200) + 0x10);
        if (!(target_distance <= *(float *)(pvars + 0x4BC)))
            in_leash_range = 0;
        in_attack_range = 1;
        under_limit = **(int **)(pvars + 0x304) < *(int *)(pvars + 0x2CC);
        if (!(target_distance < g_trooper_attack_range))
            in_attack_range = 0;
        if (*(u8 *)(pvars + 0x303) == 0) {
            int has_sight = 0;
            int checked_sight = 0;
            if (!in_attack_range && in_leash_range && under_limit && math_random_int_below(g_trooper_fire_chance - 1) == 0 && *(s16 *)(pvars + 0x2E6) == 0) {
                checked_sight = 1;
                has_sight = enemy_check_line_of_sight(moby, 0, *(u8 *)(pvars + 0x30C) != 0, 0);
            }
            if (*(u8 *)(pvars + 0x30C) != 0 && has_sight && !in_attack_range) {
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, 6, -1);
            } else if (in_attack_range || has_sight) {
                if (enemy_check_line_of_sight(moby, 0, *(u8 *)(pvars + 0x30C) != 0, 1) != 0)
                    *(u8 *)(pvars + 0x30D) = 1;
                shared_counter_acquire(moby);
                enemy_set_animation_state(moby, 8, 0, 7);
                moby_set_state(moby, 0xA, -1);
            } else if (*(u8 *)(moby + 0x60) & 2) {
                enemy_set_animation_state(moby, 6, 0, math_random_int_range(7, 0xC));
            }
            if (checked_sight && !has_sight)
                *(u8 *)(pvars + 0x30C) = ~*(u8 *)(pvars + 0x30C);
        } else {
            if (*(u8 *)(moby + 0x60) & 2)
                enemy_set_animation_state(moby, 6, 0, math_random_int_range(7, 0xC));
            if (in_attack_range || (*(s16 *)(pvars + 0x2E6) == 0 && in_leash_range && under_limit)) {
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    }
    case 10:
        if (*(u8 *)(moby + 0x60) & 2) {
            if (*(u8 *)(pvars + 0x30D) != 0)
                enemy_set_animation_state(moby, 0xA, 0, 0xA);
            else
                enemy_set_animation_state(moby, 0x13, 0, 0xC);
            *(u16 *)(pvars + 0x2E4) = g_trooper_anim_period;
            moby_set_state(moby, 0xB, -1);
        }
        break;
    case 11:
        if (g_trooper_frame_max < *(u16 *)(moby + 0x96))
            trooper_fire_arm_shot(moby);
        if ((g_trooper_frame_min < *(u16 *)(moby + 0x96)
             && g_trooper_attack_range < vec_distance_xy(moby + 0x10, *(char **)(pvars + 0x200) + 0x10))
            || *(char **)(pvars + 0x2F8) == 0) {
            *(s16 *)(pvars + 0x2E6) = math_random_int_range(g_trooper_timer_min, g_trooper_timer_max);
            shared_counter_release(moby);
            enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
            if (*(int *)(pvars + 0x428) != 0)
                moby_set_state(moby, 0x10, 5);
            else if (*(int *)(pvars + 0x2DC) != -1 && *(int *)(pvars + 0x2DC) == *(int *)(pvars + 0x2B0))
                moby_set_state(moby, 3, 5);
            else
                moby_set_state(moby, 8, 5);
        }
        break;
    case 12:
        if (*(u8 *)(moby + 0x60) & 2) {
            if (*(int *)(pvars + 0x2DC) != -1)
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
            else
                enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, 6, 5);
        }
        break;
    case 13:
        if (*(u8 *)(moby + 0x60) & 2)
            enemy_set_animation_state(moby, (func_001163B0() & 1) ? 0xA : 0x13, 0, math_random_int_range(0x19, 0x2D));
        if (*(u8 *)(moby + 0x42) == 0xA || *(u8 *)(moby + 0x42) == 0x13)
            trooper_fire_arm_shot(moby);
        break;
    case 14:
        shared_counter_release(moby);
        break;
    case 15:
        *(float *)(pvars + 0x20) = 0.0f;
        part_spawn_damage_debris(moby, pvars + 0x290, pvars + 0x20);
        shared_counter_release(moby);
        moby_destroy_linked(moby);
        SetDeathBits(moby, 0, 3);
        part_spawn_small_burst(moby, 0.4f);
        PlayMobySound(3, 0, moby);
        moby_mark_spawned(moby);
        return;
    }
    trooper_torso_update_attachment(moby);
    trooper_attach_arm_parts(moby);
    trooper_rearm_spawn_timers(moby);
    trooper_copy_owner_value_self_torso(moby);
    if (*(int *)(pvars + 0x1D8) != -1 && *(u8 *)(moby + 0x20) != 0 && *(u8 *)(moby + 0x20) < 0xE) {
        TransferStateToNearestEligibleObject(moby);
        shared_counter_release(moby);
        moby_set_state(moby, 0xF, 0xA);
    }
}
