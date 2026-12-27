#include "names.h"
/* chickenbot_state_machine_update_pal, the PAL copy of chickenbot_state_machine_update: the same C at 50 Hz, with the speeds and
 * turn rates scaled by 6/5 or 36/25, the random timers by 5/6 and the frame counts rescaled. */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/chickenbot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

extern int g_level_frame_count_l02;

/* The distance bound is read absolutely in state 3 and through GP in state 4.
 * Both symbols resolve to the same word in each of the three programs. */
extern float g_chickenbot_wait_min[] __attribute__((sda));
extern float D_L02_001B00F8_abs MACRO_ADDR;

extern void enemy_init_pal(void *);
extern void moby_explode_and_remove_l02_pal(void *);
extern void moby_reset_turn_place_pal(void *);
extern void chickenbot_update_group_pulse_color_pal(void *);
extern void part_spawn_two_puffs_pal(void *);
extern int moby_run_entry_hook_by_mode_pal(void *, void *, int);
extern int moby_anim_passes_pal(void *, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_test_hit_at_bone(void *, int, int, int, int, int, float, float, float);
/* The integer and floating argument banks retain their independent order. */
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);

/* Runs the chickenbot's state machine: waits, turns toward the hero, walks, aims and attacks. */
void chickenbot_state_machine_update_pal(Moby *o)
{
    ChickenbotVars *vars = o->pvars;
    float angle, speed;
    int anim_index;
    VecQuad temp;

    enemy_init_pal(o);
    switch (o->behavior) {
    case CHICKENBOT_IS_CALM:
        if (moby_enters_behavior(o)) {
            moby_set_controller_speed_limits(o, PAL_ACCEL(0.005f), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.4f)),
                         PAL_SPEED(PER_SEC(DEG(1440))));
            vars->move.anim_base_speed = PAL_SPEED(PER_SEC(4));
            vars->move.braking = 0.0096f;
            vars->move.arrive_distance = 0.5f;
            vars->timer = PAL_FRAMES(math_random_int_range(0, 30));
        }
        if (vars->sees_target == 1) {
            if (FastDecTimer(&vars->timer)) {
                if (math_random_int_below(3))
                    moby_set_state(o, CHICKENBOT_CHASES, CHICKENBOT_FIGHTS);
                else
                    moby_set_state(o, CHICKENBOT_NOTICES, CHICKENBOT_FIGHTS);
                break;
            }
        }
        if (vars->is_alerted) {
            if (math_random_int_below(2))
                moby_set_state(o, CHICKENBOT_TURNS_AROUND, CHICKENBOT_IS_ALERT);
            else
                moby_set_state(o, CHICKENBOT_LOOKS_AROUND, CHICKENBOT_IS_ALERT);
            vars->is_alerted = 0;
            if (vars->alert_time < 250)
                vars->alert_time = PAL_FRAMES(math_random_int_range(480, 600));
        }
        break;
    case CHICKENBOT_IS_ALERT:
        if (moby_enters_behavior(o)) {
            moby_set_controller_speed_limits(o, PAL_ACCEL(0.005f), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(1)),
                         PAL_SPEED(DEG(60)));
            vars->move.anim_base_speed = PAL_SPEED(PER_SEC(4));
            vars->move.arrive_distance = 0.05f;
        }
        if (vars->sees_target == 1) {
            moby_set_state(o, CHICKENBOT_CHASES, CHICKENBOT_FIGHTS);
        } else if (vars->alert_time == 0)
            moby_set_state(o, CHICKENBOT_STANDS, CHICKENBOT_IS_CALM);
        break;
    case CHICKENBOT_FIGHTS:
        if (moby_enters_behavior(o)) {
            moby_set_controller_speed_limits(o, PAL_ACCEL(0.005f), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(1)),
                         PAL_SPEED(DEG(60)));
            vars->move.anim_base_speed = PAL_SPEED(PER_SEC(4));
            vars->move.braking = 0.0096f;
            vars->move.arrive_distance = 0.05f;
            vars->timer = PAL_FRAMES(math_random_int_range(0, 30));
        }
        if (vars->sees_target != 1 && FastDecTimer(&vars->timer)) {
            moby_set_state(o, CHICKENBOT_PICKS_NEXT, CHICKENBOT_IS_ALERT);
            vars->alert_time = PAL_FRAMES(math_random_int_range(580, 600));
        }
        break;
    case CHICKENBOT_WAS_HIT: {
        unsigned int flags;
        flags = moby_update_hit_reaction(o, &vars->reaction.fade.timer);
        if (flags & 1)
            moby_explode_and_remove_l02_pal(o);
        else if (flags & 2) {
            if (vars->sees_target == 1)
                moby_set_state(o, CHICKENBOT_CHASES, CHICKENBOT_FIGHTS);
            else {
                moby_set_state(o, CHICKENBOT_PICKS_NEXT, CHICKENBOT_IS_ALERT);
                vars->alert_time = PAL_FRAMES(math_random_int_range(580, 600));
            }
        }
        break;
    }
    }
    switch (o->state) {
    case CHICKENBOT_STANDS:
        if (o->in_view) {
            if (moby_enters_state(o)) {
                anim_index = !math_random_int_below(4);
                if (o->next_seq != anim_index)
                    anim_start_blended_pal(o, anim_index, 0, 8);
                vars->stand_time = PAL_FRAMES(math_random_int_range(60, 120));
            }
            if (o->next_seq == 1) {
                if (o->anim_flags & MOBY_ANIM_ENDED)
                    anim_start_blended_pal(o, 0, 0, 17);
            } else if (!vars->stand_time &&
                       (!vars->on_planet || FastVecDot(vars->up, g_hero.gravity_dir) > 0.8f))
                moby_set_state(o, CHICKENBOT_WANDERS, -1);
        }
        break;
    case CHICKENBOT_WANDERS:
        if (moby_enters_state(o)) {
            if (o->next_seq != 6)
                anim_start_blended_pal(o, 6, 0, 17);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0.0f;
            FastVecAdd(vars->target, vars->target, vars->path_pos);
            if (*(int *)((char *)vars + 0x218) != -1) {
                temp = *(VecQuad *)vars->path_pos;
                path_clamp_move_to_area(&temp, vars->target, vars->target, *(int *)((char *)vars + 0x218), 1.5f);
            }
        }
        moby_run_entry_hook_by_mode_pal(o, vars->target, 0);
        if (o->state_time > 25 && (vars->move.target_distance <= 0.5f || o->state_time > 150))
            moby_set_state(o, CHICKENBOT_STANDS, -1);
        break;
    case CHICKENBOT_PICKS_NEXT:
        if (moby_enters_state(o) && o->next_seq != math_random_int_below(2) + 4)
            anim_start_blended_pal(o, math_random_int_below(2) + 4, 0, 8);
        if (fast_vec_dist(o->position, g_hero.motion.pos) < D_L02_001B00F8_abs)
            moby_set_state(o, CHICKENBOT_BACKS_AWAY, -1);
        else if (o->anim_flags & MOBY_ANIM_ENDED) {
            switch (math_random_int_below(3)) {
            case 0:
                moby_set_state(o, CHICKENBOT_LOOKS_AROUND, -1);
                break;
            case 1:
                moby_set_state(o, CHICKENBOT_TURNS_AROUND, -1);
                break;
            case 2:
                moby_set_state(o, CHICKENBOT_WANDERS_ALERT, -1);
                break;
            }
        }
        break;
    case CHICKENBOT_LOOKS_AROUND:
        if (moby_enters_state(o) && o->next_seq != math_random_int_below(2) + 2)
            anim_start_blended_pal(o, math_random_int_below(2) + 2, 0, 8);
        moby_check_target_point_from_offset(o, vars->aim.position);
        if (o->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(o, CHICKENBOT_PICKS_NEXT, -1);
        break;
    case CHICKENBOT_TURNS_AROUND:
        if (moby_enters_state(o) && o->next_seq != 12)
            anim_start_blended_pal(o, 12, 0, 8);
        moby_check_target_point_from_offset(o, vars->aim.position);
        if (o->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(o, CHICKENBOT_PICKS_NEXT, -1);
        break;
    case CHICKENBOT_BACKS_AWAY:
        if (moby_enters_state(o)) {
            if (o->next_seq != 6)
                anim_start_blended_pal(o, 6, 0, 8);
            {
                float upper = g_chickenbot_wait_min[1];
                vars->wait_distance = math_random_float_range(g_chickenbot_wait_min[0], upper) + 0.5f;
            }
        }
        if ((moby_run_entry_hook_by_mode_pal(o, vars->path_pos, 0) & 0x80) ||
            vec_distance_xy(o->position, g_hero.motion.pos) > vars->wait_distance) {
            if (math_random_int_below(2))
                moby_set_state(o, CHICKENBOT_LOOKS_AROUND, -1);
            else
                moby_set_state(o, CHICKENBOT_TURNS_AROUND, -1);
        }
        break;
    case CHICKENBOT_WANDERS_ALERT:
        if (moby_enters_state(o)) {
            if (o->next_seq != 6)
                anim_start_blended_pal(o, 6, 0, 17);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0.0f;
            FastVecAdd(vars->target, vars->target, vars->path_pos);
            if (vars->path != -1) {
                temp = *(VecQuad *)vars->path_pos;
                path_clamp_move_to_area(&temp, vars->target, vars->target, vars->path, 1.5f);
            }
        }
        moby_run_entry_hook_by_mode_pal(o, vars->target, 0);
        if (o->state_time > 25 && (vars->move.target_distance <= 0.5f || o->state_time > 150))
            moby_set_state(o, CHICKENBOT_PICKS_NEXT, -1);
        break;
    case CHICKENBOT_NOTICES:
        if (moby_enters_state(o) && o->next_seq != math_random_int_below(2) + 2)
            anim_start_blended_pal(o, math_random_int_below(2) + 2, 0, 8);
        if (o->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(o, CHICKENBOT_CHASES, -1);
        break;
    case CHICKENBOT_CHASES:
        if (moby_enters_state(o) && o->next_seq != 6)
            anim_start_blended_pal(o, 6, 0, 4);
        if (!(o->state_time & 3))
            vars->weave_angle = moby_count_group_side_from_object(o, g_hero.moby, -1) * DEG(5);
        moby_run_entry_hook_by_mode_pal(o, vars->aim.position, 1);
        turret_clamp_aim_yaw_pitch(o);
        if (vars->move.target_distance <= 1.25f)
            moby_set_state(o, CHICKENBOT_HITS, -1);
        break;
    case CHICKENBOT_HITS:
        if (moby_enters_state(o)) {
            vars->goal_yaw = fast_arc_tan(vars->aim.position[0] - o->position[0],
                                       vars->aim.position[1] - o->position[1]);
            if (o->next_seq != 8)
                anim_start_blended_pal(o, 8, 2, 8);
        }
        moby_turn_to_yaw(o, vars->goal_yaw);
        if (moby_anim_passes_pal(o, 13))
            coll_test_hit_at_bone(o, 1, 0x4000001, 0, 1, 0, 0.75f, vars->info.damage, 1);
        if (o->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(o, CHICKENBOT_CHASES, -1);
        break;
    case 14:
        if (moby_enters_state(o)) {
            if (o->next_seq != 10)
                anim_start_blended_pal(o, 10, 0, 5);
            vars->move.last_frame = g_level_frame_count_l02;
        }
        vec_scale_to_length(&temp, vars->move.velocity, 1);
        moby_run_entry_hook_by_mode_pal(o, &temp, 0);
        part_spawn_two_puffs_pal(o);
        coll_sweep_from_object(o, 0.6f, (float *)o->position, 0x4000000, 1, 1, 0, 1, 0);
        if (vars->move.ground_height >= o->position[2]) {
            if (vars->sees_target == 1)
                moby_set_state(o, CHICKENBOT_NOTICES, CHICKENBOT_FIGHTS);
            else
                moby_set_state(o, CHICKENBOT_WANDERS, CHICKENBOT_IS_CALM);
            vars->move.flags &= -18;
        }
        break;
    case 12:
        moby_explode_and_remove_l02_pal(o);
        break;
    }
    moby_reset_turn_place_pal(o);
    if (o->in_view)
        chickenbot_update_group_pulse_color_pal(o);
}
