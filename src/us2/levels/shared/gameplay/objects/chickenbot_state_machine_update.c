#include "include_asm.h"

#include "common.h"
#include "pvars/chickenbot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern int g_frame_l02_counter;
extern float g_chickenbot_wait_min __attribute__((sda));
extern float D_L02_001B00F8_abs MACRO_ADDR;
extern volatile float g_chickenbot_wait_max MACRO_ADDR;
extern void enemy_init(void *);
extern void moby_l02_explode_and_remove(void *);
extern void moby_reset_turn_place(void *);
extern void chickenbot_update_group_pulse_color(void *);
extern void turret_clamp_aim_yaw_pitch(void *);
extern void part_spawn_two_puffs(void *);
extern int flag_set_second_pending(void *);
extern int flag_set_first_pending(void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern int FastDecTimer(void *);
extern int moby_dispatch_action_by_kind(void *, void *);
extern int moby_run_entry_hook_by_mode(void *, void *, int);
extern int moby_count_group_side_from_object(void *, int, int);
extern int math_is_value_within_step_us2(void *, float);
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
extern void anim_start_blended(void *, int, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void path_clamp_move_to_area(void *, void *, void *, int, float);
extern int moby_start_effect_from_entry(void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, int, int, int, int, float, float, float);
extern int moby_check_target_point_from_offset(char *, void *);
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);

/* Per-frame update of a creature with a state machine. It picks animations, wanders, turns toward the hero and runs, then checks its own state to move or attack (USA v2.00). */
void chickenbot_state_machine_update_us2(Moby *moby)
{
    ChickenbotVars *vars = moby->pvars;
    float angle, speed;
    int anim_index;
    VecQuad path_pos;

    enemy_init(moby);
    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, 0.005f, 0.06666667f, 0.006981317885220051f,
                         0.41887909173965454f);
            vars->move.anim_base_speed = 0.06666667f;
            vars->move.braking = 0.006666666828095913f;
            vars->move.arrive_distance = 0.5f;
            vars->timer = math_random_int_range(0, 30);
        }
        if (vars->sees_target == 1) {
            if (FastDecTimer(&vars->timer)) {
                if (math_random_int_below(3))
                    moby_set_state(moby, 9, 2);
                else
                    moby_set_state(moby, 8, 2);
                break;
            }
        }
        if (vars->unk_316) {
            if (math_random_int_below(2))
                moby_set_state(moby, 7, 1);
            else
                moby_set_state(moby, 6, 1);
            vars->unk_316 = 0;
            if (vars->unk_310 < 300)
                vars->unk_310 = math_random_int_range(480, 600);
        }
        break;
    case 1:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, 0.005f, 0.06666667f, 0.01745329424738884f,
                         1.047197699546814f);
            vars->move.anim_base_speed = 0.06666667f;
            vars->move.arrive_distance = 0.05f;
        }
        if (vars->sees_target == 1) {
            moby_set_state(moby, 9, 2);
        } else if (vars->unk_310 == 0)
            moby_set_state(moby, 1, 0);
        break;
    case 2:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, 0.005f, 0.06666667f, 0.01745329424738884f,
                         1.047197699546814f);
            vars->move.anim_base_speed = 0.06666667f;
            vars->move.braking = 0.006666666828095913f;
            vars->move.arrive_distance = 0.05f;
            vars->timer = math_random_int_range(0, 30);
        }
        if (vars->sees_target != 1 && FastDecTimer(&vars->timer)) {
            moby_set_state(moby, 3, 1);
            vars->unk_310 = math_random_int_range(580, 600);
        }
        break;
    case 3: {
        unsigned int flags;
        flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
        if (flags & 1)
            moby_l02_explode_and_remove(moby);
        else if (flags & 2) {
            if (vars->sees_target == 1)
                moby_set_state(moby, 9, 2);
            else {
                moby_set_state(moby, 3, 1);
                vars->unk_310 = math_random_int_range(580, 600);
            }
        }
        break;
    }
    }
    switch (moby->state) {
    case 1:
        if (moby->in_view) {
            if (flag_set_first_pending(moby)) {
                anim_index = !math_random_int_below(4);
                if (moby->next_seq != anim_index)
                    anim_start_blended(moby, anim_index, 0, 10);
                vars->unk_312 = math_random_int_range(60, 120);
            }
            if (moby->next_seq == 1) {
                if (moby->anim_flags & 2)
                    anim_start_blended(moby, 0, 0, 20);
            } else if (!vars->unk_312 &&
                       (!vars->on_planet || FastVecDot(vars->up, g_hero.gravity_dir) > 0.8f))
                moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 20);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0;
            FastVecAdd(vars->target, vars->target, vars->path_pos);
            if (*(int *)((char *)vars + 0x218) != -1) {
                path_pos = *(VecQuad *)vars->path_pos;
                path_clamp_move_to_area(&path_pos, vars->target, vars->target, *(int *)((char *)vars + 0x218), 1.5f);
            }
        }
        moby_run_entry_hook_by_mode(moby, vars->target, 0);
        if (moby->state_time > 30 && (vars->move.target_distance <= 0.5f || moby->state_time > 180))
            moby_set_state(moby, 1, -1);
        break;
    case 3:
        if (flag_set_first_pending(moby) && moby->next_seq != math_random_int_below(2) + 4)
            anim_start_blended(moby, math_random_int_below(2) + 4, 0, 10);
        if (fast_vec_dist(moby->position, g_hero.motion.pos) < D_L02_001B00F8_abs)
            moby_set_state(moby, 4, -1);
        else if (moby->anim_flags & 2) {
            switch (math_random_int_below(3)) {
            case 0:
                moby_set_state(moby, 6, -1);
                break;
            case 1:
                moby_set_state(moby, 7, -1);
                break;
            case 2:
                moby_set_state(moby, 5, -1);
                break;
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(moby) && moby->next_seq != math_random_int_below(2) + 2)
            anim_start_blended(moby, math_random_int_below(2) + 2, 0, 10);
        moby_check_target_point_from_offset(moby, vars->aim.position);
        if (moby->anim_flags & 2)
            moby_set_state(moby, 3, -1);
        break;
    case 7:
        if (flag_set_first_pending(moby) && moby->next_seq != 12)
            anim_start_blended(moby, 12, 0, 10);
        moby_check_target_point_from_offset(moby, vars->aim.position);
        if (moby->anim_flags & 2)
            moby_set_state(moby, 3, -1);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            {
                float upper = g_chickenbot_wait_max;
                vars->unk_334 = math_random_float_range(g_chickenbot_wait_min, upper) + 0.5f;
            }
        }
        if ((moby_run_entry_hook_by_mode(moby, vars->path_pos, 0) & 0x80) ||
            vec_distance_xy(moby->position, g_hero.motion.pos) > vars->unk_334) {
            if (math_random_int_below(2))
                moby_set_state(moby, 6, -1);
            else
                moby_set_state(moby, 7, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 20);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0;
            FastVecAdd(vars->target, vars->target, vars->path_pos);
            if (vars->path != -1) {
                path_pos = *(VecQuad *)vars->path_pos;
                path_clamp_move_to_area(&path_pos, vars->target, vars->target, vars->path, 1.5f);
            }
        }
        moby_run_entry_hook_by_mode(moby, vars->target, 0);
        if (moby->state_time > 30 && (vars->move.target_distance <= 0.5f || moby->state_time > 180))
            moby_set_state(moby, 3, -1);
        break;
    case 8:
        if (flag_set_first_pending(moby) && moby->next_seq != math_random_int_below(2) + 2)
            anim_start_blended(moby, math_random_int_below(2) + 2, 0, 10);
        if (moby->anim_flags & 2)
            moby_set_state(moby, 9, -1);
        break;
    case 9:
        if (flag_set_first_pending(moby) && moby->next_seq != 6)
            anim_start_blended(moby, 6, 0, 5);
        if (!(moby->state_time & 3))
            vars->unk_31C = moby_count_group_side_from_object(moby, (int)g_hero.moby, -1) * 0.087266475f;
        moby_run_entry_hook_by_mode(moby, vars->aim.position, 1);
        turret_clamp_aim_yaw_pitch(moby);
        if (vars->move.target_distance <= 1.25f)
            moby_set_state(moby, 10, -1);
        break;
    case 10:
        if (flag_set_first_pending(moby)) {
            vars->unk_320 = fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                       vars->aim.position[1] - moby->position[1]);
            if (moby->next_seq != 8)
                anim_start_blended(moby, 8, 2, 10);
        }
        moby_start_effect_from_entry(moby, vars->unk_320);
        if (math_is_value_within_step_us2(moby, 13))
            coll_test_hit_at_bone(moby, 1, 0x4000001, 0, 1, 0, 0.75f, vars->info.damage, 1);
        if (moby->anim_flags & 2)
            moby_set_state(moby, 9, -1);
        break;
    case 14:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != 10)
                anim_start_blended(moby, 10, 0, 5);
            vars->move.last_frame = g_frame_l02_counter;
        }
        vec_scale_to_length(&path_pos, vars->move.velocity, 1);
        moby_run_entry_hook_by_mode(moby, &path_pos, 0);
        part_spawn_two_puffs(moby);
        coll_sweep_from_object(moby, 0.6f, (float *)moby->position, 0x4000000, 1, 1, 0, 1, 0);
        if (vars->move.ground_height >= moby->position[2]) {
            if (vars->sees_target == 1)
                moby_set_state(moby, 8, 2);
            else
                moby_set_state(moby, 2, 0);
            vars->move.flags &= -18;
        }
        break;
    case 12:
        moby_l02_explode_and_remove(moby);
        break;
    }
    moby_reset_turn_place(moby);
    if (moby->in_view)
        chickenbot_update_group_pulse_color(moby);
}
