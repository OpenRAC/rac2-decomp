/* func_PAL_L02_003D18D8, the PAL copy of func_L02_003CD970: the same C at 50 Hz, with the speeds and
 * turn rates scaled by 6/5 or 36/25, the random timers by 5/6 and the frame counts rescaled. */
#include "common.h"
#include "pvars/chickenbot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"



extern int g_frame_l02_counter;

/* The distance bound is read absolutely in state 3 and through GP in state 4.
 * Both symbols resolve to the same word in each of the three programs. */
extern float g_chickenbot_wait_min[] __attribute__((sda));
extern float D_L02_001B00F8_abs MACRO_ADDR;

extern void enemy_init_pal(void *);
extern void moby_l02_explode_and_remove_pal(void *);
extern void moby_reset_turn_place_pal(void *);
extern void chickenbot_update_group_pulse_color_pal(void *);
extern void turret_clamp_aim_yaw_pitch(void *);
extern void part_spawn_two_puffs_pal(void *);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int FastDecTimer(void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int moby_run_entry_hook_by_mode_pal(void *, void *, int);
extern int moby_count_group_side_from_object(void *, int, int);
extern int math_is_value_within_step_pal(void *, float);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void path_clamp_move_to_area(void *, void *, void *, int, float);
extern int moby_start_effect_from_entry(void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, int, int, int, int, float, float, float);
extern int moby_check_target_point_from_offset(char *, void *);
/* The integer and floating argument banks retain their independent order. */
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);

/* Runs the chickenbot's state machine: waits, turns toward the hero, walks, aims and attacks. */
void chickenbot_state_machine_update_pal(Moby *o)
{
    ChickenbotVars *p = o->pvars;
    float angle, speed;
    int r;
    VecQuad temp;

    enemy_init_pal(o);
    switch (o->behavior) {
    case 0:
        if (flag_set_second_pending(o)) {
            moby_set_controller_speed_limits(o, 0.0072000003f, 0.080000006f, 0.010053098f,
                         0.5026549f);
            p->move.anim_base_speed = 0.080000006f;
            p->move.braking = 0.0096f;
            p->move.arrive_distance = 0.5f;
            p->timer = ((int)(math_random_int_range(0, 30)) * 5 + 2) / 6;
        }
        if (p->sees_target == 1) {
            if (FastDecTimer(&p->timer)) {
                if (math_random_int_below(3))
                    moby_set_state(o, 9, 2);
                else
                    moby_set_state(o, 8, 2);
                break;
            }
        }
        if (p->unk_316) {
            if (math_random_int_below(2))
                moby_set_state(o, 7, 1);
            else
                moby_set_state(o, 6, 1);
            p->unk_316 = 0;
            if (p->unk_310 < 250)
                p->unk_310 = ((int)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (flag_set_second_pending(o)) {
            moby_set_controller_speed_limits(o, 0.0072000003f, 0.080000006f, 0.025132746f,
                         1.2566373f);
            p->move.anim_base_speed = 0.080000006f;
            p->move.arrive_distance = 0.05f;
        }
        if (p->sees_target == 1) {
            moby_set_state(o, 9, 2);
        } else if (p->unk_310 == 0)
            moby_set_state(o, 1, 0);
        break;
    case 2:
        if (flag_set_second_pending(o)) {
            moby_set_controller_speed_limits(o, 0.0072000003f, 0.080000006f, 0.025132746f,
                         1.2566373f);
            p->move.anim_base_speed = 0.080000006f;
            p->move.braking = 0.0096f;
            p->move.arrive_distance = 0.05f;
            p->timer = ((int)(math_random_int_range(0, 30)) * 5 + 2) / 6;
        }
        if (p->sees_target != 1 && FastDecTimer(&p->timer)) {
            moby_set_state(o, 3, 1);
            p->unk_310 = ((int)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        }
        break;
    case 3: {
        unsigned int flags;
        flags = moby_dispatch_action_by_kind(o, &p->reaction.fade.timer);
        if (flags & 1)
            moby_l02_explode_and_remove_pal(o);
        else if (flags & 2) {
            if (p->sees_target == 1)
                moby_set_state(o, 9, 2);
            else {
                moby_set_state(o, 3, 1);
                p->unk_310 = ((int)(math_random_int_range(580, 600)) * 5 + 2) / 6;
            }
        }
        break;
    }
    }
    switch (o->state) {
    case 1:
        if (o->in_view) {
            if (flag_set_first_pending(o)) {
                r = !math_random_int_below(4);
                if (o->next_seq != r)
                    anim_start_blended_pal(o, r, 0, 8);
                p->unk_312 = ((int)(math_random_int_range(60, 120)) * 5 + 2) / 6;
            }
            if (o->next_seq == 1) {
                if (o->anim_flags & 2)
                    anim_start_blended_pal(o, 0, 0, 17);
            } else if (!p->unk_312 &&
                       (!p->on_planet || FastVecDot(p->up, g_hero.gravity_dir) > 0.8f))
                moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(o)) {
            if (o->next_seq != 6)
                anim_start_blended_pal(o, 6, 0, 17);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            p->target[0] = FastCos(angle) * speed;
            p->target[1] = FastSin(angle) * speed;
            p->target[2] = 0;
            FastVecAdd(p->target, p->target, p->path_pos);
            if (*(int *)((char *)p + 0x218) != -1) {
                temp = *(VecQuad *)p->path_pos;
                path_clamp_move_to_area(&temp, p->target, p->target, *(int *)((char *)p + 0x218), 1.5f);
            }
        }
        moby_run_entry_hook_by_mode_pal(o, p->target, 0);
        if (o->state_time > 25 && (p->move.target_distance <= 0.5f || o->state_time > 150))
            moby_set_state(o, 1, -1);
        break;
    case 3:
        if (flag_set_first_pending(o) && o->next_seq != math_random_int_below(2) + 4)
            anim_start_blended_pal(o, math_random_int_below(2) + 4, 0, 8);
        if (fast_vec_dist(o->position, g_hero.motion.pos) < D_L02_001B00F8_abs)
            moby_set_state(o, 4, -1);
        else if (o->anim_flags & 2) {
            switch (math_random_int_below(3)) {
            case 0:
                moby_set_state(o, 6, -1);
                break;
            case 1:
                moby_set_state(o, 7, -1);
                break;
            case 2:
                moby_set_state(o, 5, -1);
                break;
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(o) && o->next_seq != math_random_int_below(2) + 2)
            anim_start_blended_pal(o, math_random_int_below(2) + 2, 0, 8);
        moby_check_target_point_from_offset(o, p->aim.position);
        if (o->anim_flags & 2)
            moby_set_state(o, 3, -1);
        break;
    case 7:
        if (flag_set_first_pending(o) && o->next_seq != 12)
            anim_start_blended_pal(o, 12, 0, 8);
        moby_check_target_point_from_offset(o, p->aim.position);
        if (o->anim_flags & 2)
            moby_set_state(o, 3, -1);
        break;
    case 4:
        if (flag_set_first_pending(o)) {
            if (o->next_seq != 6)
                anim_start_blended_pal(o, 6, 0, 8);
            {
                float upper = g_chickenbot_wait_min[1];
                p->unk_334 = math_random_float_range(g_chickenbot_wait_min[0], upper) + 0.5f;
            }
        }
        if ((moby_run_entry_hook_by_mode_pal(o, p->path_pos, 0) & 0x80) ||
            vec_distance_xy(o->position, g_hero.motion.pos) > p->unk_334) {
            if (math_random_int_below(2))
                moby_set_state(o, 6, -1);
            else
                moby_set_state(o, 7, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(o)) {
            if (o->next_seq != 6)
                anim_start_blended_pal(o, 6, 0, 17);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            p->target[0] = FastCos(angle) * speed;
            p->target[1] = FastSin(angle) * speed;
            p->target[2] = 0;
            FastVecAdd(p->target, p->target, p->path_pos);
            if (p->path != -1) {
                temp = *(VecQuad *)p->path_pos;
                path_clamp_move_to_area(&temp, p->target, p->target, p->path, 1.5f);
            }
        }
        moby_run_entry_hook_by_mode_pal(o, p->target, 0);
        if (o->state_time > 25 && (p->move.target_distance <= 0.5f || o->state_time > 150))
            moby_set_state(o, 3, -1);
        break;
    case 8:
        if (flag_set_first_pending(o) && o->next_seq != math_random_int_below(2) + 2)
            anim_start_blended_pal(o, math_random_int_below(2) + 2, 0, 8);
        if (o->anim_flags & 2)
            moby_set_state(o, 9, -1);
        break;
    case 9:
        if (flag_set_first_pending(o) && o->next_seq != 6)
            anim_start_blended_pal(o, 6, 0, 4);
        if (!(o->state_time & 3))
            p->unk_31C = moby_count_group_side_from_object(o, (int)g_hero.moby, -1) * 0.087266475f;
        moby_run_entry_hook_by_mode_pal(o, p->aim.position, 1);
        turret_clamp_aim_yaw_pitch(o);
        if (p->move.target_distance <= 1.25f)
            moby_set_state(o, 10, -1);
        break;
    case 10:
        if (flag_set_first_pending(o)) {
            p->unk_320 = fast_arc_tan(p->aim.position[0] - o->position[0],
                                       p->aim.position[1] - o->position[1]);
            if (o->next_seq != 8)
                anim_start_blended_pal(o, 8, 2, 8);
        }
        moby_start_effect_from_entry(o, p->unk_320);
        if (math_is_value_within_step_pal(o, 13))
            coll_test_hit_at_bone(o, 1, 0x4000001, 0, 1, 0, 0.75f, p->info.damage, 1);
        if (o->anim_flags & 2)
            moby_set_state(o, 9, -1);
        break;
    case 14:
        if (flag_set_first_pending(o)) {
            if (o->next_seq != 10)
                anim_start_blended_pal(o, 10, 0, 5);
            p->move.last_frame = g_frame_l02_counter;
        }
        vec_scale_to_length(&temp, p->move.velocity, 1);
        moby_run_entry_hook_by_mode_pal(o, &temp, 0);
        part_spawn_two_puffs_pal(o);
        coll_sweep_from_object(o, 0.6f, (float *)o->position, 0x4000000, 1, 1, 0, 1, 0);
        if (p->move.ground_height >= o->position[2]) {
            if (p->sees_target == 1)
                moby_set_state(o, 8, 2);
            else
                moby_set_state(o, 2, 0);
            p->move.flags &= -18;
        }
        break;
    case 12:
        moby_l02_explode_and_remove_pal(o);
        break;
    }
    moby_reset_turn_place_pal(o);
    if (o->in_view)
        chickenbot_update_group_pulse_color_pal(o);
}
