#include "names.h"
/* func_L09_003FA080 (levels 09 and 20): the -G8 sibling of L09_003F9468.c, for the $gp
 * scalars; the moby table word D_L09_001B285C is a MACRO_ADDR scalar (tied lui/lw) and
 * the table index is summed shift-first, as retail. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"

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
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern float IntToFloat(int);
extern void DeleteMoby(void *);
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
void trooper_legs_update(Moby *moby)
{
    TrooperVars *pvars;
    int anim_id;

    if (g_trooper_debug_flag != 0)
        return;
    if (moby_is_in_selected_zone(moby->position) == 0)
        return;
    pvars = moby->pvars;
    if (enemy_process_activation(moby) != 0)
        return;
    trooper_clear_value_self_torso(moby);
    anim_id = moby->behavior;
    trooper_legs_update_frame(moby);
    if (moby == 0 || moby->state == MOBY_FREE || moby->state == MOBY_DELETED || anim_id == 0)
        return;

    /* This first switch goes by the byte at +0x95; the second, further down, goes by the state
       at +0x20. */
    switch (moby->behavior) {
    case TROOPER_STARTS:
        STUB_printf(g_str_trooper_debug_anim, moby->uid, moby->oclass);
        break;
    case TROOPER_SLEEPS: {
        int linked_index;
        pvars->torso_yaw = moby->rot[2];
        linked_index = pvars->waits_for_moby;
        if (linked_index == -1 || ((u8 *)((linked_index << 8) + g_moby_record_table))[0x20] == 0xFE
            || ((u8 *)((linked_index << 8) + g_moby_record_table))[0x20] == 0xFD) {
            if (pvars->aim.found == 1 || pvars->alert_timer != 0) {
                pvars->area = pvars->awake_area;
                if ((pvars->wake_flags ^ 1) & 1) {
                    pvars->alert_timer = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
                    moby_set_state(moby, moby->state, 2);
                } else {
                    enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
                    moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
                }
            }
        }
        break;
    }
    case TROOPER_WAKES:
        if (FastDecTimer((u8 *)pvars + 0x300) != 0) {
            pvars->area = pvars->awake_area;
            if (pvars->entry_path != -1) {
                enemy_select_path(moby, pvars->entry_path, -1);
                if (moby->seq != 2)
                    enemy_set_animation_state(moby, 2, 0, 0);
                moby_set_state(moby, TROOPER_JUMPS, TROOPER_COMES);
            } else {
                enemy_select_path(moby, pvars->fight_path, -1);
                enemy_set_animation_state(moby, 2, 0, 0xA);
                moby->anim_speed = g_trooper_move_speed;
                moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_COMES);
            }
            if (pvars->wake_flags & 2) {
                enemy_select_path(moby, pvars->woken_path, -1);
                pvars->wake_flags = 0;
            }
        }
    case TROOPER_COMES:
        pvars->torso_yaw = fast_arc_tan(pvars->aim.moby->position[0] - moby->position[0],
                                                 pvars->aim.moby->position[1] - moby->position[1]);
        if (pvars->aim.found == 1)
            pvars->alert_timer = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
        break;
    case TROOPER_GOES_HOME:
        pvars->torso_yaw = moby->rot[2];
        if (pvars->aim.found == 1 || pvars->alert_timer != 0) {
            enemy_select_path(moby, pvars->fight_path, -1);
            pvars->alert_timer = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            enemy_set_animation_state(moby, 2, 0, 0xA);
            moby->anim_speed = g_trooper_move_speed;
            moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_COMES);
        }
        break;
    case TROOPER_FIGHTS:
        pvars->torso_yaw = fast_arc_tan(pvars->aim.moby->position[0] - moby->position[0],
                                                 pvars->aim.moby->position[1] - moby->position[1]);
        if (pvars->wake_flags & 2) {
            enemy_set_animation_state(moby, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            shared_counter_release(moby);
            pvars->alert_timer = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            pvars->wake_delay = 1;
            moby_set_state(moby, moby->state, 2);
        }
        if (pvars->aim.found != 1 && pvars->alert_timer == 0) {
            shared_counter_release(moby);
            enemy_set_animation_state(moby, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            moby_set_state(moby, TROOPER_STANDS, TROOPER_LOOKS_AROUND);
        }
        break;
    case TROOPER_LOOKS_AROUND:
        pvars->torso_yaw = moby->rot[2];
        if (pvars->aim.found == 1 || pvars->alert_timer != 0) {
            shared_counter_release(moby);
            pvars->alert_timer = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            enemy_set_animation_state(moby, 3, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_STANDS, TROOPER_FIGHTS);
        } else if (pvars->look_timer == 0) {
            shared_counter_release(moby);
            enemy_select_path(moby, pvars->fight_path, 0);
            enemy_set_animation_state(moby, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_GOES_HOME);
        }
        break;
    case TROOPER_BEHAVIOR_7:
        pvars->torso_yaw = fast_arc_tan(pvars->aim.moby->position[0] - moby->position[0],
                                                 pvars->aim.moby->position[1] - moby->position[1]);
        break;
    case TROOPER_IS_BLIND:
        pvars->torso_yaw = FastAddRotations(pvars->torso_yaw,
            (FastSin(math_wrap_angle_to_pi(IntToFloat(g_frame_l09_counter) * 0.02f)) + 2.0f) * 0.023271061f);
        break;
    case TROOPER_IS_HIT: {
        int action_flags;
        pvars->torso_yaw = moby->rot[2];
        action_flags = moby_dispatch_action_by_kind(moby, &pvars->reaction);
        if (pvars->info.health <= 0.0f
            && (moby->seq == 0xF || moby->next_seq == 0xF
                || (pvars->path != -1 && pvars->path == pvars->entry_path)))
            moby_set_state(moby, TROOPER_EXPLODES, -1);
        if (action_flags & 1) {
            if (pvars->info.health > 0.0f)
                TransferStateToNearestEligibleObject(moby);
            shared_counter_release(moby);
            moby_set_state(moby, TROOPER_EXPLODES, -1);
        } else if (action_flags & 2) {
            shared_counter_release(moby);
            pvars->alert_timer = math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max);
            if (moby->seq == 0xF || moby->next_seq == 0xF
                || (pvars->path != -1 && pvars->path == pvars->entry_path)
                || pvars->ride_state != 0) {
                if (pvars->ride_state != 2) {
                    enemy_select_path(moby, pvars->entry_path, -1);
                    moby_set_state(moby, TROOPER_FOLLOWS_PATH, TROOPER_COMES);
                } else {
                    moby_set_state(moby, TROOPER_RIDES, TROOPER_COMES);
                }
                enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
            } else {
                if (pvars->path != -1)
                    enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                else
                    enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
                if (pvars->is_blind != 0)
                    moby_set_state(moby, TROOPER_SHOOTS_WILDLY, TROOPER_IS_BLIND);
                else
                    moby_set_state(moby, TROOPER_CHOOSES, TROOPER_FIGHTS);
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
        break;
    case TROOPER_JUMPS:
        if ((pvars->torso != 0 && (pvars->torso->anim_flags & 2))
            || (moby->anim_flags & MOBY_ANIM_ENDED)) {
            enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_FOLLOWS_PATH, -1);
        }
        break;
    case TROOPER_TURNS_TO_PATH:
        if (pvars->path != -1) {
            char *path_point = g_path_l09_table[pvars->path] + pvars->move.path_point * 0x10;
            moby_step_at_own_position_factor(moby, fast_arc_tan(*(float *)(path_point + 0x10) - moby->position[0],
                                              *(float *)(path_point + 0x14) - moby->position[1]));
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->path != -1)
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
            else
                enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_CHOOSES, -1);
        }
        break;
    case TROOPER_STANDS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->behavior == TROOPER_FIGHTS) {
                if (pvars->path != -1)
                    enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                else
                    enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            } else if (pvars->path != -1) {
                enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            }
        }
        break;
    case TROOPER_FOLLOWS_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            enemy_set_animation_state(moby, 0xE, 0, math_random_int_range(7, 0xC));
        if (enemy_walk_to_next_path_point(moby, pvars->path) != 0) {
            if (pvars->ride_state == 0) {
                pvars->move.flags &= ~4;
                enemy_select_path(moby, pvars->after_entry_path, -1);
                enemy_set_animation_state(moby, 0x10, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_ENDS_PATH, TROOPER_FIGHTS);
            } else {
                moby_set_state(moby, TROOPER_RIDES, TROOPER_FIGHTS);
            }
        }
        break;
    case TROOPER_CHOOSES:
        enemy_choose_next_action(moby);
        break;
    case TROOPER_RIDES: {
        int in_leash_range;
        int in_attack_range;
        int under_limit;
        int has_sight;
        int checked_sight;
        float target_distance;
        in_leash_range = 1;
        target_distance = vec_distance_xy(moby->position, pvars->aim.moby->position);
        if (!(target_distance <= pvars->shoot_range))
            in_leash_range = 0;
        in_attack_range = 1;
        under_limit = *((int *)pvars->shooters) < pvars->max_shooters;
        if (!(target_distance < g_trooper_attack_range))
            in_attack_range = 0;
        has_sight = 0;
        checked_sight = 0;
        if (flag_set_first_pending(moby) != 0) {
            pvars->ride_state = 2;
            pvars->turn_velocity = 0;
            pvars->move.flags |= 0x10;
        }
        if (!in_attack_range && in_leash_range && under_limit && math_random_int_below(g_trooper_fire_chance - 1) == 0 && pvars->rest_timer == 0) {
            checked_sight = 1;
            has_sight = enemy_check_line_of_sight(moby, 0, pvars->checks_other_arm != 0, 0);
        }
        if ((in_attack_range || has_sight) && under_limit) {
            if (enemy_check_line_of_sight(moby, 0, pvars->checks_other_arm != 0, 1) != 0)
                pvars->shoots_up = 1;
            pvars->move.flags &= ~0x10;
            shared_counter_acquire(moby);
            enemy_set_animation_state(moby, 8, 0, 7);
            STUB_printf(g_str_trooper_debug_msg);
            moby_set_state(moby, TROOPER_AIMS, -1);
        }
        if (checked_sight && !has_sight)
            pvars->checks_other_arm = ~pvars->checks_other_arm;
        enemy_move_along_path(moby);
        break;
    }
    case TROOPER_ENDS_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->leaves_entry != 0) {
                enemy_set_animation_state(moby, 4, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_FIGHTS);
            } else {
                enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
        }
        break;
    case TROOPER_TURNS_TO_HERO: {
        float target_heading = fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                pvars->aim.position[1] - moby->position[1]);
        moby_step_at_own_position_factor(moby, target_heading);
        if (FastDiffRots(target_heading, moby->rot[2]) < 0.17453295f) {
            enemy_set_animation_state(moby, 5, 0, math_random_int_range(7, 0xC));
            pvars->checks_other_arm = 0;
            pvars->shoots_up = 0;
            moby_set_state(moby, TROOPER_WAITS_FOR_SHOT, -1);
        }
        break;
    }
    case TROOPER_WAITS_FOR_SHOT: {
        int in_leash_range;
        int in_attack_range;
        int under_limit;
        float target_distance;
        in_leash_range = 1;
        target_distance = vec_distance_xy(moby->position, pvars->aim.moby->position);
        if (!(target_distance <= pvars->shoot_range))
            in_leash_range = 0;
        in_attack_range = 1;
        under_limit = *((int *)pvars->shooters) < pvars->max_shooters;
        if (!(target_distance < g_trooper_attack_range))
            in_attack_range = 0;
        if (pvars->keeps_moving == 0) {
            int has_sight = 0;
            int checked_sight = 0;
            if (!in_attack_range && in_leash_range && under_limit && math_random_int_below(g_trooper_fire_chance - 1) == 0 && pvars->rest_timer == 0) {
                checked_sight = 1;
                has_sight = enemy_check_line_of_sight(moby, 0, pvars->checks_other_arm != 0, 0);
            }
            if (pvars->checks_other_arm != 0 && has_sight && !in_attack_range) {
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            } else if (in_attack_range || has_sight) {
                if (enemy_check_line_of_sight(moby, 0, pvars->checks_other_arm != 0, 1) != 0)
                    pvars->shoots_up = 1;
                shared_counter_acquire(moby);
                enemy_set_animation_state(moby, 8, 0, 7);
                moby_set_state(moby, TROOPER_AIMS, -1);
            } else if (moby->anim_flags & MOBY_ANIM_ENDED) {
                enemy_set_animation_state(moby, 6, 0, math_random_int_range(7, 0xC));
            }
            if (checked_sight && !has_sight)
                pvars->checks_other_arm = ~pvars->checks_other_arm;
        } else {
            if (moby->anim_flags & MOBY_ANIM_ENDED)
                enemy_set_animation_state(moby, 6, 0, math_random_int_range(7, 0xC));
            if (in_attack_range || (pvars->rest_timer == 0 && in_leash_range && under_limit)) {
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            }
        }
        break;
    }
    case TROOPER_AIMS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->shoots_up != 0)
                enemy_set_animation_state(moby, 0xA, 0, 0xA);
            else
                enemy_set_animation_state(moby, 0x13, 0, 0xC);
            pvars->shot_timer = g_trooper_anim_period;
            moby_set_state(moby, TROOPER_SHOOTS, -1);
        }
        break;
    case TROOPER_SHOOTS:
        if (g_trooper_frame_max < moby->state_time)
            trooper_fire_arm_shot(moby);
        if ((g_trooper_frame_min < moby->state_time
             && g_trooper_attack_range < vec_distance_xy(moby->position, pvars->aim.moby->position))
            || pvars->torso == 0) {
            pvars->rest_timer = math_random_int_range(g_trooper_timer_min, g_trooper_timer_max);
            shared_counter_release(moby);
            enemy_set_animation_state(moby, 0xC, 0, math_random_int_range(7, 0xC));
            if (pvars->ride_state != 0)
                moby_set_state(moby, TROOPER_RIDES, TROOPER_FIGHTS);
            else if (pvars->path != -1 && pvars->path == pvars->entry_path)
                moby_set_state(moby, TROOPER_FOLLOWS_PATH, TROOPER_FIGHTS);
            else
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
        }
        break;
    case TROOPER_REACTS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->path != -1)
                enemy_set_animation_state(moby, 0xB, 0, math_random_int_range(7, 0xC));
            else
                enemy_set_animation_state(moby, 0, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_CHOOSES, TROOPER_FIGHTS);
        }
        break;
    case TROOPER_SHOOTS_WILDLY:
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            enemy_set_animation_state(moby, (func_001163B0() & 1) ? 0xA : 0x13, 0, math_random_int_range(0x19, 0x2D));
        if (moby->seq == 0xA || moby->seq == 0x13)
            trooper_fire_arm_shot(moby);
        break;
    case TROOPER_KNOCKED:
        shared_counter_release(moby);
        break;
    case TROOPER_EXPLODES:
        pvars->info.health = 0.0f;
        part_spawn_damage_debris(moby, &pvars->parts, &pvars->info);
        shared_counter_release(moby);
        moby_destroy_linked(moby);
        SetDeathBits(moby, 0, 3);
        part_spawn_small_burst(moby, 0.4f);
        PlayMobySound(3, 0, moby);
        DeleteMoby(moby);
        return;
    }
    trooper_torso_update_attachment(moby);
    trooper_attach_arm_parts(moby);
    trooper_rearm_spawn_timers(moby);
    trooper_copy_owner_value_self_torso(moby);
    if (pvars->move.ground_material != -1 && moby->state != 0 && moby->state < TROOPER_KNOCKED) {
        TransferStateToNearestEligibleObject(moby);
        shared_counter_release(moby);
        moby_set_state(moby, TROOPER_EXPLODES, 0xA);
    }
}
