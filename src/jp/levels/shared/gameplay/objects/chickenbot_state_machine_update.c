#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"

#include "pvars/chickenbot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int moby_anim_passes_jp(struct Moby *moby, float mark);
extern int g_level_frame_count_l02;
extern float g_chickenbot_wait_min __attribute__((sda));
extern float D_L02_001B00F8_abs MACRO_ADDR;
extern volatile float g_chickenbot_wait_max MACRO_ADDR;
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern int coll_sweep_from_object(void *, float *, float, int, float, float, int, int, int);

/* Per-frame update of a creature with a state machine. It picks animations, wanders, turns toward the hero and runs, then checks its own state to move or attack. */
void chickenbot_state_machine_update_jp(Moby *moby)
{
    ChickenbotVars *vars = (ChickenbotVars *)moby->pvars;
    float angle, speed;
    int anim_index;
    VecQuad path_pos;

    enemy_init(moby);
    switch (moby->behavior) {
    case CHICKENBOT_IS_CALM:
        if (moby_enters_behavior(moby)) {
            moby_set_controller_speed_limits(moby, 0.005f, PER_SEC(4), DEG(0.4f),
                         PER_SEC(DEG(1440)));
            vars->move.anim_base_speed = PER_SEC(4);
            vars->move.braking = 0.006666667f;
            vars->move.arrive_distance = 0.5f;
            vars->timer = math_random_int_range(0, 30);
        }
        if (vars->sees_target == 1) {
            if (FastDecTimer(&vars->timer)) {
                if (math_random_int_below(3))
                    moby_set_state(moby, CHICKENBOT_CHASES, CHICKENBOT_FIGHTS);
                else
                    moby_set_state(moby, CHICKENBOT_NOTICES, CHICKENBOT_FIGHTS);
                break;
            }
        }
        if (vars->is_alerted) {
            if (math_random_int_below(2))
                moby_set_state(moby, CHICKENBOT_TURNS_AROUND, CHICKENBOT_IS_ALERT);
            else
                moby_set_state(moby, CHICKENBOT_LOOKS_AROUND, CHICKENBOT_IS_ALERT);
            vars->is_alerted = 0;
            if (vars->alert_time < 300)
                vars->alert_time = math_random_int_range(480, 600);
        }
        break;
    case CHICKENBOT_IS_ALERT:
        if (moby_enters_behavior(moby)) {
            moby_set_controller_speed_limits(moby, 0.005f, PER_SEC(4), DEG(1),
                         DEG(60));
            vars->move.anim_base_speed = PER_SEC(4);
            vars->move.arrive_distance = 0.05f;
        }
        if (vars->sees_target == 1) {
            moby_set_state(moby, CHICKENBOT_CHASES, CHICKENBOT_FIGHTS);
        } else if (vars->alert_time == 0)
            moby_set_state(moby, CHICKENBOT_STANDS, CHICKENBOT_IS_CALM);
        break;
    case CHICKENBOT_FIGHTS:
        if (moby_enters_behavior(moby)) {
            moby_set_controller_speed_limits(moby, 0.005f, PER_SEC(4), DEG(1),
                         DEG(60));
            vars->move.anim_base_speed = PER_SEC(4);
            vars->move.braking = 0.006666667f;
            vars->move.arrive_distance = 0.05f;
            vars->timer = math_random_int_range(0, 30);
        }
        if (vars->sees_target != 1 && FastDecTimer(&vars->timer)) {
            moby_set_state(moby, CHICKENBOT_PICKS_NEXT, CHICKENBOT_IS_ALERT);
            vars->alert_time = math_random_int_range(580, 600);
        }
        break;
    case CHICKENBOT_WAS_HIT: {
        unsigned int flags;
        flags = moby_update_hit_reaction(moby, &vars->reaction.fade.timer);
        if (flags & 1)
            moby_explode_and_remove_l02(moby);
        else if (flags & 2) {
            if (vars->sees_target == 1)
                moby_set_state(moby, CHICKENBOT_CHASES, CHICKENBOT_FIGHTS);
            else {
                moby_set_state(moby, CHICKENBOT_PICKS_NEXT, CHICKENBOT_IS_ALERT);
                vars->alert_time = math_random_int_range(580, 600);
            }
        }
        break;
    }
    }
    switch (moby->state) {
    case CHICKENBOT_STANDS:
        if (moby->in_view) {
            if (moby_enters_state(moby)) {
                anim_index = !math_random_int_below(4);
                if (moby->next_seq != anim_index)
                    anim_start_blended(moby, anim_index, 0, 10);
                vars->stand_time = math_random_int_range(60, 120);
            }
            if (moby->next_seq == 1) {
                if (moby->anim_flags & MOBY_ANIM_ENDED)
                    anim_start_blended(moby, 0, 0, 20);
            } else if (!vars->stand_time &&
                       (!vars->on_planet || FastVecDot(vars->up, g_hero.gravity_dir) > 0.8f))
                moby_set_state(moby, CHICKENBOT_WANDERS, -1);
        }
        break;
    case CHICKENBOT_WANDERS:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 20);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0.0f;
            FastVecAdd(vars->target, vars->target, vars->path_pos);
            if (*(int *)&vars->path != -1) {
                path_pos = *(VecQuad *)vars->path_pos;
                path_clamp_move_to_area(&path_pos, vars->target, vars->target, *(int *)&vars->path, 1.5f);
            }
        }
        moby_run_entry_hook_by_mode(moby, vars->target, 0);
        if (moby->state_time > 30 && (vars->move.target_distance <= 0.5f || moby->state_time > 180))
            moby_set_state(moby, CHICKENBOT_STANDS, -1);
        break;
    case CHICKENBOT_PICKS_NEXT:
        if (moby_enters_state(moby) && moby->next_seq != math_random_int_below(2) + 4)
            anim_start_blended(moby, math_random_int_below(2) + 4, 0, 10);
        if (fast_vec_dist(moby->position, g_hero.motion.pos) < D_L02_001B00F8_abs)
            moby_set_state(moby, CHICKENBOT_BACKS_AWAY, -1);
        else if (moby->anim_flags & MOBY_ANIM_ENDED) {
            switch (math_random_int_below(3)) {
            case 0:
                moby_set_state(moby, CHICKENBOT_LOOKS_AROUND, -1);
                break;
            case 1:
                moby_set_state(moby, CHICKENBOT_TURNS_AROUND, -1);
                break;
            case 2:
                moby_set_state(moby, CHICKENBOT_WANDERS_ALERT, -1);
                break;
            }
        }
        break;
    case CHICKENBOT_LOOKS_AROUND:
        if (moby_enters_state(moby) && moby->next_seq != math_random_int_below(2) + 2)
            anim_start_blended(moby, math_random_int_below(2) + 2, 0, 10);
        moby_check_target_point_from_offset(moby, vars->aim.position);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(moby, CHICKENBOT_PICKS_NEXT, -1);
        break;
    case CHICKENBOT_TURNS_AROUND:
        if (moby_enters_state(moby) && moby->next_seq != 12)
            anim_start_blended(moby, 12, 0, 10);
        moby_check_target_point_from_offset(moby, vars->aim.position);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(moby, CHICKENBOT_PICKS_NEXT, -1);
        break;
    case CHICKENBOT_BACKS_AWAY:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            {
                float upper = g_chickenbot_wait_max;
                vars->wait_distance = math_random_float_range(g_chickenbot_wait_min, upper) + 0.5f;
            }
        }
        if ((moby_run_entry_hook_by_mode(moby, vars->path_pos, 0) & 0x80) ||
            vec_distance_xy(moby->position, g_hero.motion.pos) > vars->wait_distance) {
            if (math_random_int_below(2))
                moby_set_state(moby, CHICKENBOT_LOOKS_AROUND, -1);
            else
                moby_set_state(moby, CHICKENBOT_TURNS_AROUND, -1);
        }
        break;
    case CHICKENBOT_WANDERS_ALERT:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 20);
            angle = math_random_angle();
            speed = math_random_float_range(2, 5);
            vars->target[0] = FastCos(angle) * speed;
            vars->target[1] = FastSin(angle) * speed;
            vars->target[2] = 0.0f;
            FastVecAdd(vars->target, vars->target, vars->path_pos);
            if (vars->path != -1) {
                path_pos = *(VecQuad *)vars->path_pos;
                path_clamp_move_to_area(&path_pos, vars->target, vars->target, vars->path, 1.5f);
            }
        }
        moby_run_entry_hook_by_mode(moby, vars->target, 0);
        if (moby->state_time > 30 && (vars->move.target_distance <= 0.5f || moby->state_time > 180))
            moby_set_state(moby, CHICKENBOT_PICKS_NEXT, -1);
        break;
    case CHICKENBOT_NOTICES:
        if (moby_enters_state(moby) && moby->next_seq != math_random_int_below(2) + 2)
            anim_start_blended(moby, math_random_int_below(2) + 2, 0, 10);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(moby, CHICKENBOT_CHASES, -1);
        break;
    case CHICKENBOT_CHASES:
        if (moby_enters_state(moby) && moby->next_seq != 6)
            anim_start_blended(moby, 6, 0, 5);
        if (!(moby->state_time & 3))
            vars->weave_angle = moby_count_group_side_from_object(moby, g_hero.moby, -1) * DEG(5);
        moby_run_entry_hook_by_mode(moby, vars->aim.position, 1);
        turret_clamp_aim_yaw_pitch(moby);
        if (vars->move.target_distance <= 1.25f)
            moby_set_state(moby, CHICKENBOT_HITS, -1);
        break;
    case CHICKENBOT_HITS:
        if (moby_enters_state(moby)) {
            vars->goal_yaw = fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                       vars->aim.position[1] - moby->position[1]);
            if (moby->next_seq != 8)
                anim_start_blended(moby, 8, 2, 10);
        }
        moby_turn_to_yaw(moby, vars->goal_yaw);
        if (moby_anim_passes_jp(moby, 13))
            coll_test_hit_at_bone(moby, 1, 0.75f, vars->info.damage, 0x4000001, 1, 0, 1, 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(moby, CHICKENBOT_CHASES, -1);
        break;
    case 14:
        if (moby_enters_state(moby)) {
            if (moby->next_seq != 10)
                anim_start_blended(moby, 10, 0, 5);
            vars->move.last_frame = g_level_frame_count_l02;
        }
        vec_scale_to_length(&path_pos, vars->move.velocity, 1);
        moby_run_entry_hook_by_mode(moby, &path_pos, 0);
        part_spawn_two_puffs(moby);
        coll_sweep_from_object(moby, (float *)moby->position, 0.6f, 0x4000000, 1, 1, 0, 1, 0);
        if (vars->move.ground_height >= moby->position[2]) {
            if (vars->sees_target == 1)
                moby_set_state(moby, CHICKENBOT_NOTICES, CHICKENBOT_FIGHTS);
            else
                moby_set_state(moby, CHICKENBOT_WANDERS, CHICKENBOT_IS_CALM);
            vars->move.flags &= -18;
        }
        break;
    case 12:
        moby_explode_and_remove_l02(moby);
        break;
    }
    moby_reset_turn_place(moby);
    if (moby->in_view)
        chickenbot_update_group_pulse_color(moby);
}
