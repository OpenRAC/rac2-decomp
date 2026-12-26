#include "names.h"
/* func_PAL_L09_003FEAF0 (levels 09 and 20), the PAL copy of func_L09_003FA080: the same C, with
 * the frame timers scaled 5/6 for 50 Hz and the turn rate scaled 6/5.  D_L09_001B0F40 is read as
 * a word here, and the timer tests of case 11 are written with the frame count first. */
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
extern int g_trooper_anim_period __attribute__((sda));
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
extern void part_spawn_small_burst_pal(void *, float);
extern void shared_counter_release(void *);
extern void shared_counter_acquire(void *);
extern void trooper_clear_value_self_torso(void *);
extern void trooper_copy_owner_value_self_torso(void *);
extern void enemy_set_animation_state_pal(void *, int, int, int);
extern void moby_destroy_linked(void *);
extern int enemy_walk_to_next_path_point(void *, int);
extern s32 enemy_select_path(void *, int, int);
extern void transfer_state_to_nearest_eligible_object_pal(void *);
extern void trooper_rearm_spawn_timers_pal(void *);
extern void trooper_legs_update_frame_pal(void *);
extern void trooper_torso_update_attachment_pal(void *);
extern void trooper_attach_arm_parts(void *);
extern int enemy_check_line_of_sight(void *, int, int, int);
extern void trooper_fire_arm_shot_pal(void *);
extern void enemy_move_along_path(void *);
extern void enemy_choose_next_action_pal(void *);
extern int enemy_process_activation(void *);

/* Update for the Megacorp Trooper Legs (moby class 3343). It picks what the trooper does next: walk, aim, shoot or die (PAL: 50 Hz timings). */
void trooper_legs_update_pal(Moby *self)
{
    TrooperVars *vars;
    int state;

    if (g_trooper_debug_flag != 0)
        return;
    if (moby_is_in_selected_zone(self->position) == 0)
        return;
    vars = self->pvars;
    if (enemy_process_activation(self) != 0)
        return;
    trooper_clear_value_self_torso(self);
    state = self->behavior;
    trooper_legs_update_frame_pal(self);
    if (self == 0 || self->state == MOBY_FREE || self->state == MOBY_DELETED || state == 0)
        return;

    switch (self->behavior) {
    case TROOPER_STARTS:
        STUB_printf(g_str_trooper_debug_anim, self->uid, self->oclass);
        break;
    case TROOPER_SLEEPS: {
        int k;
        vars->torso_yaw = self->rot[2];
        k = vars->waits_for_moby;
        if (k == -1 || ((u8 *)((k << 8) + g_moby_record_table))[0x20] == 0xFE
            || ((u8 *)((k << 8) + g_moby_record_table))[0x20] == 0xFD) {
            if (vars->aim.found == 1 || vars->alert_timer != 0) {
                vars->area = vars->awake_area;
                if ((vars->wake_flags ^ 1) & 1) {
                    vars->alert_timer = ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
                    moby_set_state(self, self->state, 2);
                } else {
                    enemy_set_animation_state_pal(self, 0xC, 0, math_random_int_range(7, 0xC));
                    moby_set_state(self, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
                }
            }
        }
        break;
    }
    case TROOPER_WAKES:
        if (FastDecTimer((u8 *)vars + 0x300) != 0) {
            vars->area = vars->awake_area;
            if (vars->entry_path != -1) {
                enemy_select_path(self, vars->entry_path, -1);
                if (self->seq != 2)
                    enemy_set_animation_state_pal(self, 2, 0, 0);
                moby_set_state(self, TROOPER_JUMPS, TROOPER_COMES);
            } else {
                enemy_select_path(self, vars->fight_path, -1);
                enemy_set_animation_state_pal(self, 2, 0, 0xA);
                self->anim_speed = g_trooper_move_speed;
                moby_set_state(self, TROOPER_TURNS_TO_PATH, TROOPER_COMES);
            }
            if (vars->wake_flags & 2) {
                enemy_select_path(self, vars->woken_path, -1);
                vars->wake_flags = 0;
            }
        }
    case TROOPER_COMES:
        vars->torso_yaw = fast_arc_tan(vars->aim.moby->position[0] - self->position[0],
                                                 vars->aim.moby->position[1] - self->position[1]);
        if (vars->aim.found == 1)
            vars->alert_timer = ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
        break;
    case TROOPER_GOES_HOME:
        vars->torso_yaw = self->rot[2];
        if (vars->aim.found == 1 || vars->alert_timer != 0) {
            enemy_select_path(self, vars->fight_path, -1);
            vars->alert_timer = ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
            enemy_set_animation_state_pal(self, 2, 0, 0xA);
            self->anim_speed = g_trooper_move_speed;
            moby_set_state(self, TROOPER_TURNS_TO_PATH, TROOPER_COMES);
        }
        break;
    case TROOPER_FIGHTS:
        vars->torso_yaw = fast_arc_tan(vars->aim.moby->position[0] - self->position[0],
                                                 vars->aim.moby->position[1] - self->position[1]);
        if (vars->wake_flags & 2) {
            enemy_set_animation_state_pal(self, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            shared_counter_release(self);
            vars->alert_timer = ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
            vars->wake_delay = 1;
            moby_set_state(self, self->state, 2);
        }
        if (vars->aim.found != 1 && vars->alert_timer == 0) {
            shared_counter_release(self);
            enemy_set_animation_state_pal(self, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            moby_set_state(self, TROOPER_STANDS, TROOPER_LOOKS_AROUND);
        }
        break;
    case TROOPER_LOOKS_AROUND:
        vars->torso_yaw = self->rot[2];
        if (vars->aim.found == 1 || vars->alert_timer != 0) {
            shared_counter_release(self);
            vars->alert_timer = ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
            enemy_set_animation_state_pal(self, 3, 0, math_random_int_range(7, 0xC));
            moby_set_state(self, TROOPER_STANDS, TROOPER_FIGHTS);
        } else if (vars->look_timer == 0) {
            shared_counter_release(self);
            enemy_select_path(self, vars->fight_path, 0);
            enemy_set_animation_state_pal(self, func_001163B0() & 1, 0, math_random_int_range(10, 20));
            moby_set_state(self, TROOPER_TURNS_TO_PATH, TROOPER_GOES_HOME);
        }
        break;
    case TROOPER_BEHAVIOR_7:
        vars->torso_yaw = fast_arc_tan(vars->aim.moby->position[0] - self->position[0],
                                                 vars->aim.moby->position[1] - self->position[1]);
        break;
    case TROOPER_IS_BLIND:
        vars->torso_yaw = FastAddRotations(vars->torso_yaw,
            (FastSin(math_wrap_angle_to_pi(IntToFloat(g_frame_l09_counter) * 0.02f)) + 2.0f) * 0.027925273f);
        break;
    case TROOPER_IS_HIT: {
        int flags;
        vars->torso_yaw = self->rot[2];
        flags = moby_dispatch_action_by_kind(self, &vars->reaction);
        if (vars->info.health <= 0.0f
            && (self->seq == 0xF || self->next_seq == 0xF
                || (vars->path != -1 && vars->path == vars->entry_path)))
            moby_set_state(self, TROOPER_EXPLODES, -1);
        if (flags & 1) {
            if (vars->info.health > 0.0f)
                transfer_state_to_nearest_eligible_object_pal(self);
            shared_counter_release(self);
            moby_set_state(self, TROOPER_EXPLODES, -1);
        } else if (flags & 2) {
            shared_counter_release(self);
            vars->alert_timer = ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
            if (self->seq == 0xF || self->next_seq == 0xF
                || (vars->path != -1 && vars->path == vars->entry_path)
                || vars->ride_state != 0) {
                if (vars->ride_state != 2) {
                    enemy_select_path(self, vars->entry_path, -1);
                    moby_set_state(self, TROOPER_FOLLOWS_PATH, TROOPER_COMES);
                } else {
                    moby_set_state(self, TROOPER_RIDES, TROOPER_COMES);
                }
                enemy_set_animation_state_pal(self, 0xE, 0, math_random_int_range(7, 0xC));
            } else {
                if (vars->path != -1)
                    enemy_set_animation_state_pal(self, 0xB, 0, math_random_int_range(7, 0xC));
                else
                    enemy_set_animation_state_pal(self, 0, 0, math_random_int_range(7, 0xC));
                if (vars->is_blind != 0)
                    moby_set_state(self, TROOPER_SHOOTS_WILDLY, TROOPER_IS_BLIND);
                else
                    moby_set_state(self, TROOPER_CHOOSES, TROOPER_FIGHTS);
            }
        }
        break;
    }
    }

    switch (self->state) {
    case 0:
        break;
    case 1:
        if (self->anim_flags & MOBY_ANIM_ENDED)
            enemy_set_animation_state_pal(self, 0xE, 0, math_random_int_range(7, 0xC));
        break;
    case TROOPER_JUMPS:
        if ((vars->torso != 0 && (vars->torso->anim_flags & 2))
            || (self->anim_flags & MOBY_ANIM_ENDED)) {
            enemy_set_animation_state_pal(self, 0xE, 0, math_random_int_range(7, 0xC));
            moby_set_state(self, TROOPER_FOLLOWS_PATH, -1);
        }
        break;
    case TROOPER_TURNS_TO_PATH:
        if (vars->path != -1) {
            char *p = g_path_l09_table[vars->path] + vars->move.path_point * 0x10;
            moby_step_at_own_position_factor(self, fast_arc_tan(*(float *)(p + 0x10) - self->position[0],
                                              *(float *)(p + 0x14) - self->position[1]));
        }
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->path != -1)
                enemy_set_animation_state_pal(self, 0xB, 0, math_random_int_range(7, 0xC));
            else
                enemy_set_animation_state_pal(self, 0, 0, math_random_int_range(7, 0xC));
            moby_set_state(self, TROOPER_CHOOSES, -1);
        }
        break;
    case TROOPER_STANDS:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (self->behavior == TROOPER_FIGHTS) {
                if (vars->path != -1)
                    enemy_set_animation_state_pal(self, 0xB, 0, math_random_int_range(7, 0xC));
                else
                    enemy_set_animation_state_pal(self, 0, 0, math_random_int_range(7, 0xC));
                moby_set_state(self, TROOPER_CHOOSES, -1);
            } else if (vars->path != -1) {
                enemy_set_animation_state_pal(self, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(self, TROOPER_CHOOSES, -1);
            }
        }
        break;
    case TROOPER_FOLLOWS_PATH:
        if (self->anim_flags & MOBY_ANIM_ENDED)
            enemy_set_animation_state_pal(self, 0xE, 0, math_random_int_range(7, 0xC));
        if (enemy_walk_to_next_path_point(self, vars->path) != 0) {
            if (vars->ride_state == 0) {
                vars->move.flags &= ~4;
                enemy_select_path(self, vars->after_entry_path, -1);
                enemy_set_animation_state_pal(self, 0x10, 0, math_random_int_range(7, 0xC));
                moby_set_state(self, TROOPER_ENDS_PATH, TROOPER_FIGHTS);
            } else {
                moby_set_state(self, TROOPER_RIDES, TROOPER_FIGHTS);
            }
        }
        break;
    case TROOPER_CHOOSES:
        enemy_choose_next_action_pal(self);
        break;
    case TROOPER_RIDES: {
        int near;
        int close;
        int lt;
        int got;
        int tried;
        float d;
        near = 1;
        d = vec_distance_xy(self->position, vars->aim.moby->position);
        if (!(d <= vars->shoot_range))
            near = 0;
        close = 1;
        lt = *((int *)vars->shooters) < vars->max_shooters;
        if (!(d < g_trooper_attack_range))
            close = 0;
        got = 0;
        tried = 0;
        if (flag_set_first_pending(self) != 0) {
            vars->ride_state = 2;
            vars->turn_velocity = 0;
            vars->move.flags |= 0x10;
        }
        if (!close && near && lt && math_random_int_below(g_trooper_fire_chance - 1) == 0 && vars->rest_timer == 0) {
            tried = 1;
            got = enemy_check_line_of_sight(self, 0, vars->checks_other_arm != 0, 0);
        }
        if ((close || got) && lt) {
            if (enemy_check_line_of_sight(self, 0, vars->checks_other_arm != 0, 1) != 0)
                vars->shoots_up = 1;
            vars->move.flags &= ~0x10;
            shared_counter_acquire(self);
            enemy_set_animation_state_pal(self, 8, 0, 7);
            STUB_printf(g_str_trooper_debug_msg);
            moby_set_state(self, TROOPER_AIMS, -1);
        }
        if (tried && !got)
            vars->checks_other_arm = ~vars->checks_other_arm;
        enemy_move_along_path(self);
        break;
    }
    case TROOPER_ENDS_PATH:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->leaves_entry != 0) {
                enemy_set_animation_state_pal(self, 4, 0, math_random_int_range(7, 0xC));
                moby_set_state(self, TROOPER_TURNS_TO_PATH, TROOPER_FIGHTS);
            } else {
                enemy_set_animation_state_pal(self, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(self, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
        }
        break;
    case TROOPER_TURNS_TO_HERO: {
        float a = fast_arc_tan(vars->aim.position[0] - self->position[0],
                                vars->aim.position[1] - self->position[1]);
        moby_step_at_own_position_factor(self, a);
        if (FastDiffRots(a, self->rot[2]) < 0.17453295f) {
            enemy_set_animation_state_pal(self, 5, 0, math_random_int_range(7, 0xC));
            vars->checks_other_arm = 0;
            vars->shoots_up = 0;
            moby_set_state(self, TROOPER_WAITS_FOR_SHOT, -1);
        }
        break;
    }
    case TROOPER_WAITS_FOR_SHOT: {
        int near;
        int close;
        int lt;
        float d;
        near = 1;
        d = vec_distance_xy(self->position, vars->aim.moby->position);
        if (!(d <= vars->shoot_range))
            near = 0;
        close = 1;
        lt = *((int *)vars->shooters) < vars->max_shooters;
        if (!(d < g_trooper_attack_range))
            close = 0;
        if (vars->keeps_moving == 0) {
            int got = 0;
            int tried = 0;
            if (!close && near && lt && math_random_int_below(g_trooper_fire_chance - 1) == 0 && vars->rest_timer == 0) {
                tried = 1;
                got = enemy_check_line_of_sight(self, 0, vars->checks_other_arm != 0, 0);
            }
            if (vars->checks_other_arm != 0 && got && !close) {
                enemy_set_animation_state_pal(self, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(self, TROOPER_CHOOSES, -1);
            } else if (close || got) {
                if (enemy_check_line_of_sight(self, 0, vars->checks_other_arm != 0, 1) != 0)
                    vars->shoots_up = 1;
                shared_counter_acquire(self);
                enemy_set_animation_state_pal(self, 8, 0, 7);
                moby_set_state(self, TROOPER_AIMS, -1);
            } else if (self->anim_flags & MOBY_ANIM_ENDED) {
                enemy_set_animation_state_pal(self, 6, 0, math_random_int_range(7, 0xC));
            }
            if (tried && !got)
                vars->checks_other_arm = ~vars->checks_other_arm;
        } else {
            if (self->anim_flags & MOBY_ANIM_ENDED)
                enemy_set_animation_state_pal(self, 6, 0, math_random_int_range(7, 0xC));
            if (close || (vars->rest_timer == 0 && near && lt)) {
                enemy_set_animation_state_pal(self, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(self, TROOPER_CHOOSES, -1);
            }
        }
        break;
    }
    case TROOPER_AIMS:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->shoots_up != 0)
                enemy_set_animation_state_pal(self, 0xA, 0, 0xA);
            else
                enemy_set_animation_state_pal(self, 0x13, 0, 0xC);
            vars->shot_timer = ((s32)(g_trooper_anim_period) * 5 + 2) / 6;
            moby_set_state(self, TROOPER_SHOOTS, -1);
        }
        break;
    case TROOPER_SHOOTS:
        if (self->state_time > ((s32)(g_trooper_frame_max) * 5 + 2) / 6)
            trooper_fire_arm_shot_pal(self);
        if ((self->state_time > ((s32)(g_trooper_frame_min) * 5 + 2) / 6
             && g_trooper_attack_range < vec_distance_xy(self->position, vars->aim.moby->position))
            || vars->torso == 0) {
            vars->rest_timer = ((s32)(math_random_int_range(g_trooper_timer_min, g_trooper_timer_max)) * 5 + 2) / 6;
            shared_counter_release(self);
            enemy_set_animation_state_pal(self, 0xC, 0, math_random_int_range(7, 0xC));
            if (vars->ride_state != 0)
                moby_set_state(self, TROOPER_RIDES, TROOPER_FIGHTS);
            else if (vars->path != -1 && vars->path == vars->entry_path)
                moby_set_state(self, TROOPER_FOLLOWS_PATH, TROOPER_FIGHTS);
            else
                moby_set_state(self, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
        }
        break;
    case TROOPER_REACTS:
        if (self->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->path != -1)
                enemy_set_animation_state_pal(self, 0xB, 0, math_random_int_range(7, 0xC));
            else
                enemy_set_animation_state_pal(self, 0, 0, math_random_int_range(7, 0xC));
            moby_set_state(self, TROOPER_CHOOSES, TROOPER_FIGHTS);
        }
        break;
    case TROOPER_SHOOTS_WILDLY:
        if (self->anim_flags & MOBY_ANIM_ENDED)
            enemy_set_animation_state_pal(self, (func_001163B0() & 1) ? 0xA : 0x13, 0, math_random_int_range(0x19, 0x2D));
        if (self->seq == 0xA || self->seq == 0x13)
            trooper_fire_arm_shot_pal(self);
        break;
    case TROOPER_KNOCKED:
        shared_counter_release(self);
        break;
    case TROOPER_EXPLODES:
        vars->info.health = 0.0f;
        part_spawn_damage_debris(self, &vars->parts, &vars->info);
        shared_counter_release(self);
        moby_destroy_linked(self);
        SetDeathBits(self, 0, 3);
        part_spawn_small_burst_pal(self, 0.4f);
        PlayMobySound(3, 0, self);
        DeleteMoby(self);
        return;
    }
    trooper_torso_update_attachment_pal(self);
    trooper_attach_arm_parts(self);
    trooper_rearm_spawn_timers_pal(self);
    trooper_copy_owner_value_self_torso(self);
    if (vars->move.ground_material != -1 && self->state != 0 && self->state < TROOPER_KNOCKED) {
        transfer_state_to_nearest_eligible_object_pal(self);
        shared_counter_release(self);
        moby_set_state(self, TROOPER_EXPLODES, 0xA);
    }
}
