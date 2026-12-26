#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/collision.h"
#include "globals/guard_zone.h"
#include "pvars/trooper.h"

/* todano_guard_update_pal, the PAL copy of todano_guard_update: the same C, with its eleven
   timers and thresholds scaled to 50 Hz (f300 < 5 becomes < 4), the sweep step at 6/5 and
   g_guard_attack_sequence_value read as a word. */

typedef struct {
    char pad00[0x10];
    s32 f10;                /* 0x10 */
} GuardClass;

extern GuardZone g_guard_zone;
extern s32 g_hero_l12_control_mode __attribute__((sda));
extern s32 g_guard_low_timer_threshold __attribute__((sda));
extern f32 g_guard_near_distance __attribute__((sda));
extern f32 g_guard_close_distance __attribute__((sda));
extern s32 g_guard_random_attack_chance __attribute__((sda));
extern s32 g_guard_attack_timer_threshold __attribute__((sda));
extern s32 g_guard_alert_timer_threshold __attribute__((sda));
extern s32 g_guard_attack_sequence_value __attribute__((sda));
extern s32 g_guard_wait_min __attribute__((sda));
extern s32 g_guard_wait_max __attribute__((sda));
extern s32 g_guard_cooldown_min __attribute__((sda));
extern s32 g_guard_cooldown_max __attribute__((sda));
extern s32 g_frame_l12_counter MACRO_ADDR;
extern s32 g_guard_color_red MACRO_ADDR;
extern s32 g_guard_color_green MACRO_ADDR;
extern s32 g_guard_color_blue MACRO_ADDR;
extern char *g_path_zone_table[];
extern char g_str_guard_debug_a[];
extern char g_str_guard_alarm_debug[];
extern char g_str_guard_debug_b[];

extern void STUB_printf(const char *, ...);
extern void shared_counter_acquire(void *);
extern int enemy_walk_to_next_path_point(void *, int);
extern void guard_clear_hit_value(void *);
extern void guard_restore_hit_value(void *);
extern void guard_switch_animation(void *, int, int, int);
extern void path_hand_state_to_nearest(void *);
extern void slot_timers_update(void *);
extern void guard_handle_hit_handover(void *);
extern void guard_aim_partner_hands(void *);
extern void guard_reattach_helpers(void *);
extern int guard_is_line_of_sight_blocked(void *, int, int, int);
extern void guard_aim_hand_helper_at_target(void *);
extern void guard_update_attack_sequence(void *);

/* The guard's per-frame driver: the zone gate, the alarm and release of its
   two bound helpers, then the behaviour switch and the animation switch on its state
   (PAL: 50 Hz timings). */
void todano_guard_update_pal(Moby *moby)
{
    TrooperVars *vars;
    Moby *list[3];
    s32 sx, sy, sz;
    s32 helper_count;
    s8 alarm;

    if (g_guard_zone.kind != 0) {
        f32 z = moby->position[2];
        if (z < g_guard_zone.low && g_guard_zone.mode == 1)
            return;
        if (g_guard_zone.low < z && g_guard_zone.mode == 0)
            return;
        if (g_guard_zone.kind == 2) {
            if (g_guard_zone.high < z && g_guard_zone.mode == 1)
                return;
            if (z < g_guard_zone.high && g_guard_zone.mode == 2)
                return;
        }
    }

    vars = moby->pvars;
    if (vars->info.morph == 2) {
        path_hand_state_to_nearest(moby);
        part_spawn_damage_debris(moby, &vars->parts, &vars->info);
        shared_counter_release(moby);
        moby_destroy_linked(moby);
        SpawnExplosionEffects(moby, vars->reaction.velocity, 0, 0.0f, 0.0f, 4, 0, 0,
                      2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        DeleteMoby(moby);
        return;
    }
    if (g_hero_l12_control_mode == 2)
        return;

    if (vars->update_dist != 0 && moby->update_dist == 0xFF)
        moby->update_dist = vars->update_dist;

    if (vars->show_area != -1 && moby->behavior == TROOPER_STARTS) {
        if (coll_point_inside_region(g_hero.motion.pos, vars->show_area) == 0) {
            if (vars->hidden == 0)
                vars->command = TROOPER_HIDE;
            else
                vars->command = 0;
        } else if (vars->command == 0) {
            vars->command = TROOPER_SHOW;
        }
    }

    if (vars->wake_flags & TROOPER_WAITS_FOR_WAKE) {
        vars->command = TROOPER_HIDE;
        vars->starts_unseen = 1;
    } else if (vars->hidden != 0) {
        if (vars->starts_unseen == 1) {
            vars->starts_unseen = 0;
            moby->state_time = 0;
            return;
        }
        if (moby->state_time < g_guard_low_timer_threshold) {
            moby->state_time = moby->state_time + 1;
            return;
        }
        vars->command = TROOPER_SHOW;
        guard_handle_hit_handover(moby);
        *(VecQuad *)moby->position = *(VecQuad *)(g_path_zone_table[vars->woken_path] + 0x10);
        helper_count = 0;
        if (vars->torso != 0) {
            list[0] = vars->torso;
            helper_count = 1;
        }
        if (vars->arms[0] != 0)
            list[helper_count++] = vars->arms[0];
        if (vars->arms[1] != 0)
            list[helper_count++] = vars->arms[1];
        moby_fuse_linked_objects(moby, moby->position, moby->rot, list, helper_count);
    }

    if (vars->more.todano.tinter != 0) {
        if (vars->more.todano.tinter->state == MOBY_FREE)
            goto release;
        if (vars->more.todano.tinter->state == MOBY_DELETED) {
        release:
            get_moby_color(moby, &sx, &sy, &sz);
        if (sx != g_guard_color_red || sy != g_guard_color_green || sz != g_guard_color_blue)
            STUB_printf(g_str_guard_debug_a);
        set_moby_color(moby, g_guard_color_red, g_guard_color_green, g_guard_color_blue);
        vars->more.todano.tinter = 0;
        }
    }

    alarm = vars->command;
    if (alarm < 0) {
        if (vars->hidden == 0) {
            Moby *head;
            int i;

            moby->collision = 0;
            moby->in_view = 0;
            moby->flags = moby->flags | 1;
            head = vars->torso;
            if (head != 0 && head->oclass == 0x114B /* moby class 4427 */ && head->state != MOBY_FREE && head->state != MOBY_DELETED) {
                head->flags = head->flags | 1;
                vars->torso->in_view = 0;
                vars->torso->collision = 0;
            }
            for (i = 0; i < 2; i++) {
                Moby *helper = vars->arms[i];
                if (helper != 0 && helper->oclass == 0xD66 /* moby class 3430 */ && helper->state != MOBY_FREE && helper->state != MOBY_DELETED) {
                    helper->flags = helper->flags | 1;
                    vars->arms[i]->in_view = 0;
                }
            }
        }
        vars->command = 0;
        vars->hidden = 1;
        return;
    }
    if (alarm > 0) {
        if (vars->hidden != 0) {
            Moby *head;
            int i;

            STUB_printf(g_str_guard_alarm_debug, g_frame_l12_counter, moby->uid, alarm);
            moby->in_view = 1;
            moby->flags = moby->flags & 0xFFFE;
            moby->collision = ((GuardClass *)moby->pclass)->f10;
            set_moby_color(moby, g_guard_color_red, g_guard_color_green, g_guard_color_blue);
            head = vars->torso;
            if (head != 0 && head->oclass == 0x114B /* moby class 4427 */ && head->state != MOBY_FREE && head->state != MOBY_DELETED) {
                head->flags = head->flags & 0xFFFE;
                vars->torso->in_view = 1;
                vars->torso->collision = ((GuardClass *)vars->torso->pclass)->f10;
            }
            for (i = 0; i < 2; i++) {
                Moby *helper = vars->arms[i];
                if (helper != 0 && helper->oclass == 0xD66 /* moby class 3430 */ && helper->state != MOBY_FREE && helper->state != MOBY_DELETED) {
                    helper->flags = helper->flags & 0xFFFE;
                    vars->arms[i]->in_view = 1;
                }
            }
            vars->hidden = 0;
        }
    } else if (vars->hidden != 0) {
        vars->command = 0;
        return;
    }
    vars->command = 0;

    guard_clear_hit_value(moby);
    moby->in_view = 1;
    moby->flags = moby->flags & 0xFFFE;
    guard_handle_hit_handover(moby);

    switch (moby->behavior) {
    case TROOPER_STARTS:
        STUB_printf(g_str_guard_debug_b, moby->uid, moby->oclass);
        break;
    case TROOPER_SLEEPS:
        vars->torso_yaw = moby->rot[2];
        if (vars->aim.found == 1 || vars->alert_timer != 0) {
            vars->area = vars->awake_area;
            if (!(vars->wake_flags & TROOPER_WAITS_FOR_WAKE)) {
                vars->alert_timer = ((s32)math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max) * 5 + 2) / 6;
                moby_set_state(moby, moby->state, TROOPER_WAKES);
            } else {
                guard_switch_animation(moby, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
        }
        break;
    case TROOPER_WAKES:
        if (flag_set_second_pending(moby) != 0 && vars->wake_delay < 4 && !(vars->wake_flags & TROOPER_WOKEN))
            vars->wake_delay = ((s32)math_random_int_range(0, 0x78) * 5 + 2) / 6;
        if (FastDecTimer(&vars->wake_delay) != 0) {
            vars->area = vars->awake_area;
            if (vars->entry_path != -1) {
                enemy_select_path(moby, vars->entry_path, -1);
                moby_set_state(moby, TROOPER_JUMPS, TROOPER_COMES);
            } else {
                enemy_select_path(moby, vars->fight_path, -1);
                guard_switch_animation(moby, 2, 0, 0xA);
                moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_COMES);
            }
            if (vars->wake_flags & TROOPER_WOKEN)
                enemy_select_path(moby, vars->woken_path, -1);
        }
        /* fall through */
    case TROOPER_COMES:
        vars->torso_yaw = moby->rot[2];
        if (vars->aim.found == 1)
            vars->alert_timer = ((s32)math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max) * 5 + 2) / 6;
        break;
    case TROOPER_GOES_HOME:
        vars->torso_yaw = moby->rot[2];
        if (vars->aim.found == 1 || vars->alert_timer != 0) {
            enemy_select_path(moby, vars->fight_path, -1);
            vars->alert_timer = ((s32)math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max) * 5 + 2) / 6;
            guard_switch_animation(moby, 2, 0, 0xA);
            moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_COMES);
        }
        break;
    case TROOPER_FIGHTS:
        vars->torso_yaw = fast_arc_tan(vars->aim.moby->position[0] - moby->position[0], vars->aim.moby->position[1] - moby->position[1]);
        if (vars->wake_flags & TROOPER_WOKEN) {
            int side = rand() & 1;
            guard_switch_animation(moby, side, 0, math_random_int_range(0xA, 0x14));
            shared_counter_release(moby);
            vars->alert_timer = ((s32)math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max) * 5 + 2) / 6;
            vars->wake_delay = 1;
            moby_set_state(moby, moby->state, TROOPER_WAKES);
        }
        if (vars->aim.found != 1 && vars->alert_timer == 0) {
            int side;
            shared_counter_release(moby);
            side = rand() & 1;
            guard_switch_animation(moby, side, 0, math_random_int_range(0xA, 0x14));
            moby_set_state(moby, TROOPER_STANDS, TROOPER_LOOKS_AROUND);
        }
        break;
    case TROOPER_LOOKS_AROUND:
        vars->torso_yaw = moby->rot[2];
        if (vars->aim.found == 1 || vars->alert_timer != 0) {
            shared_counter_release(moby);
            vars->alert_timer = ((s32)math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max) * 5 + 2) / 6;
            guard_switch_animation(moby, 3, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_STANDS, TROOPER_FIGHTS);
        } else if (vars->look_timer == 0) {
            int side;
            shared_counter_release(moby);
            enemy_select_path(moby, vars->fight_path, 0);
            side = rand() & 1;
            guard_switch_animation(moby, side, 0, math_random_int_range(0xA, 0x14));
            moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_GOES_HOME);
        }
        break;
    case TROOPER_BEHAVIOR_7:
        vars->torso_yaw = fast_arc_tan(vars->aim.moby->position[0] - moby->position[0], vars->aim.moby->position[1] - moby->position[1]);
        break;
    case TROOPER_IS_BLIND:
        vars->torso_yaw = FastAddRotations(vars->torso_yaw,
            (FastSin(math_wrap_angle_to_pi(IntToFloat(g_frame_l12_counter) * 0.02f)) + 2.0f) * 0.027925273f);
        break;
    case TROOPER_IS_HIT: {
        s32 hit;

        vars->torso_yaw = moby->rot[2];
        hit = moby_dispatch_action_by_kind(moby, &vars->reaction);
        if (vars->info.health <= 0.0f && (moby->seq == 0xF || moby->next_seq == 0xF))
            moby_set_state(moby, TROOPER_EXPLODES, -1);
        if (hit & 1) {
            if (vars->info.health > 0.0f)
                path_hand_state_to_nearest(moby);
            shared_counter_release(moby);
            moby_set_state(moby, TROOPER_EXPLODES, -1);
        } else if (hit & 2) {
            shared_counter_release(moby);
            vars->alert_timer = ((s32)math_random_int_range(g_guard_cooldown_min, g_guard_cooldown_max) * 5 + 2) / 6;
            if (moby->seq == 0xF || moby->next_seq == 0xF) {
                enemy_select_path(moby, vars->entry_path, -1);
                moby_set_state(moby, TROOPER_FOLLOWS_PATH, TROOPER_COMES);
                guard_switch_animation(moby, 0xE, 0, math_random_int_range(7, 0xC));
            } else {
                guard_switch_animation(moby, 0xB, 0, math_random_int_range(7, 0xC));
                if (vars->is_blind != 0)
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
        if (moby->anim_flags & 2)
            guard_switch_animation(moby, 0xE, 0, math_random_int_range(7, 0xC));
        break;
    case TROOPER_JUMPS:
        if (moby->anim_flags & 2) {
            guard_switch_animation(moby, 0xE, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_FOLLOWS_PATH, -1);
        }
        break;
    case TROOPER_TURNS_TO_PATH:
        if (moby->anim_flags & 2) {
            guard_switch_animation(moby, 0xB, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_CHOOSES, -1);
        }
        break;
    case TROOPER_STANDS:
        if (moby->anim_flags & 2) {
            if (moby->behavior == TROOPER_FIGHTS) {
                guard_switch_animation(moby, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            } else {
                guard_switch_animation(moby, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            }
        }
        break;
    case TROOPER_FOLLOWS_PATH:
        if (moby->anim_flags & 2)
            guard_switch_animation(moby, 0xE, 0, math_random_int_range(7, 0xC));
        if (enemy_walk_to_next_path_point(moby, vars->path) != 0) {
            vars->move.flags = vars->move.flags & ~4;
            enemy_select_path(moby, vars->after_entry_path, -1);
            guard_switch_animation(moby, 0x10, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_ENDS_PATH, TROOPER_FIGHTS);
        }
        break;
    case TROOPER_CHOOSES:
        guard_update_attack_sequence(moby);
        break;
    case TROOPER_ENDS_PATH:
        if (moby->anim_flags & 2) {
            if (vars->leaves_entry != 0) {
                guard_switch_animation(moby, 4, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_TURNS_TO_PATH, TROOPER_FIGHTS);
            } else {
                guard_switch_animation(moby, 0xC, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
            }
        }
        break;
    case TROOPER_TURNS_TO_HERO: {
        f32 yaw = fast_arc_tan(vars->aim.position[0] - moby->position[0], vars->aim.position[1] - moby->position[1]);

        moby_step_at_own_position_factor(moby, yaw);
        if (FastDiffRots(yaw, moby->rot[2]) < 0.17453295f) {
            guard_switch_animation(moby, 5, 0, math_random_int_range(7, 0xC));
            vars->checks_other_arm = 0;
            vars->shoots_up = 0;
            moby_set_state(moby, TROOPER_WAITS_FOR_SHOT, -1);
        }
        break;
    }
    case TROOPER_WAITS_FOR_SHOT: {
        f32 distance;
        s32 near, close, ahead, picked, tried;

        near = 1;
        distance = vec_distance_xy(moby->position, vars->aim.moby->position);
        if (!(distance <= g_guard_close_distance))
            near = 0;
        close = 1;
        ahead = *vars->shooters < vars->max_shooters;
        if (!(distance < g_guard_near_distance))
            close = 0;
        if (vars->keeps_moving == 0) {
            picked = 0;
            tried = 0;
            if (close == 0 && near != 0 && ahead != 0 && math_random_int_below(g_guard_random_attack_chance - 1) == 0
                && vars->rest_timer == 0) {
                tried = 1;
                picked = guard_is_line_of_sight_blocked(moby, 0, vars->checks_other_arm != 0, 0);
            }
            if (vars->checks_other_arm != 0 && picked != 0 && close == 0) {
                guard_switch_animation(moby, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            } else if (close != 0 || picked != 0) {
                if (guard_is_line_of_sight_blocked(moby, 0, (u8)(s8)vars->checks_other_arm != 0, 1) != 0)
                    vars->shoots_up = 1;
                shared_counter_acquire(moby);
                guard_switch_animation(moby, 8, 0, 7);
                moby_set_state(moby, TROOPER_AIMS, -1);
            } else if (moby->anim_flags & 2) {
                guard_switch_animation(moby, 6, 0, math_random_int_range(7, 0xC));
            }
            if (tried != 0 && picked == 0)
                vars->checks_other_arm = ~vars->checks_other_arm;
        } else {
            if (moby->anim_flags & 2)
                guard_switch_animation(moby, 6, 0, math_random_int_range(7, 0xC));
            if (close != 0 || (vars->rest_timer == 0 && near != 0 && ahead != 0)) {
                guard_switch_animation(moby, 0xB, 0, math_random_int_range(7, 0xC));
                moby_set_state(moby, TROOPER_CHOOSES, -1);
            }
        }
        break;
    }
    case TROOPER_AIMS:
        if (moby->anim_flags & 2) {
            if (vars->shoots_up != 0)
                guard_switch_animation(moby, 0xA, 0, 1);
            else
                guard_switch_animation(moby, 0x13, 0, 1);
            vars->shot_timer = ((s32)g_guard_attack_sequence_value * 5 + 2) / 6;
            moby_set_state(moby, TROOPER_SHOOTS, -1);
        }
        break;
    case TROOPER_SHOOTS:
        if (moby->state_time > ((s32)g_guard_alert_timer_threshold * 5 + 2) / 6)
            guard_aim_hand_helper_at_target(moby);
        if ((moby->state_time > ((s32)g_guard_attack_timer_threshold * 5 + 2) / 6 && g_guard_near_distance < vec_distance_xy(moby->position, vars->aim.moby->position))
            || vars->torso == 0) {
            vars->rest_timer = ((s32)math_random_int_range(g_guard_wait_min, g_guard_wait_max) * 5 + 2) / 6;
            shared_counter_release(moby);
            guard_switch_animation(moby, 0xC, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_TURNS_TO_HERO, TROOPER_FIGHTS);
        }
        break;
    case TROOPER_REACTS:
        if (moby->anim_flags & 2) {
            guard_switch_animation(moby, 0xB, 0, math_random_int_range(7, 0xC));
            moby_set_state(moby, TROOPER_CHOOSES, TROOPER_FIGHTS);
        }
        break;
    case TROOPER_SHOOTS_WILDLY:
        if (moby->anim_flags & 2) {
            int anim = (rand() & 1) ? 0xA : 0x13;
            guard_switch_animation(moby, anim, 0, math_random_int_range(0x19, 0x2D));
        }
        if (moby->seq == 0xA || moby->seq == 0x13)
            guard_aim_hand_helper_at_target(moby);
        break;
    case TROOPER_KNOCKED:
        shared_counter_release(moby);
        break;
    case TROOPER_EXPLODES:
        vars->info.health = 0.0f;
        part_spawn_damage_debris(moby, &vars->parts, &vars->info);
        shared_counter_release(moby);
        moby_destroy_linked(moby);
        SetDeathBits(moby, 0, 3);
        SpawnExplosionEffects(moby, vars->reaction.velocity, 0, 0.0f, 0.0f, 4, 0, 0,
                      2.0f, 1.0f, 9.0f, 1.0f, -1, 0.0f, 0, 0, -1, 0, 0x810001);
        DeleteMoby(moby);
        return;
    }
    guard_aim_partner_hands(moby);
    guard_reattach_helpers(moby);
    slot_timers_update(moby);
    guard_restore_hit_value(moby);
}
