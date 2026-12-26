#include "common.h"
#include "pvars/notak_wandering_creature.h"
#include "structs/moby.h"

extern float g_creature_wander_time_a __attribute__((sda));
extern float g_creature_wander_time_b __attribute__((sda));
extern int g_game_l06_frame_counter;
extern void notak_enemy_update(char *);
extern int flag_set_second_pending(char *);
extern int flag_set_first_pending(char *);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void moby_l06_explode_and_remove(char *);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(char *, char *, char *);
extern int actor_set_glow_effect(char *, char *, int);
extern int moby_count_group_side_from_object(char *, int, int);
extern void actor_aim_head_at_hero(char *);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(char *, float);
extern int math_is_value_within_step(char *, float);
extern int coll_test_hit_at_bone(char *, int, int, int, int, int, float, float, float);
extern void vec_scale_to_length(char *, char *, float);
extern void actor_tick_timers_effects(char *);
extern void marker_update_pulse(char *);

/* Updates a walking creature: it picks animations, wanders, turns toward its target and switches between its states. */
void wandering_l06_creature_update(Moby *obj)
{
    NotakWanderingCreatureVars *vars = obj->pvars;
    char aim_vec[16];
    float angle, speed;
    int flags, anim;
    notak_enemy_update(obj);
    if (!obj || obj->state == MOBY_FREE || obj->state == MOBY_DELETED) return;
    switch (obj->behavior) {
    case 0:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, 0.005f, 0.06666667f, 0.0034906589f, 0.41887909f);
            vars->move.braking = 0.006666667f;
            vars->move.arrive_distance = 0.5f;
        }
        vars->move.anim_base_speed = g_creature_wander_time_b * 0.016666667f;
        if (vars->mood == 1) {
            if (math_random_int_below(5) == 0) {
                moby_set_state(obj,5,2);
            } else {
                moby_set_state(obj,6,2);
            }
        } else if (vars->was_hit) {
            moby_set_state(obj,3,1);
            vars->was_hit = 0;
            if (vars->call_delay < 300) vars->call_delay = math_random_int_range(480,600);
        }
        break;
    case 1:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, 0.005f, 0.06666667f, 0.0034906589f, 0.41887909f);
            vars->move.arrive_distance = 0.05f;
        }
        vars->move.anim_base_speed = g_creature_wander_time_a * 0.016666667f;
        if (vars->mood == 1) moby_set_state(obj,6,2);
        else if (!vars->call_delay) moby_set_state(obj,1,0);
        break;
    case 2:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, 0.005f, 0.06666667f, 0.0034906589f, 0.41887909f);
            vars->move.braking = 0.006666667f;
            vars->move.arrive_distance = 0.05f;
        }
        vars->move.anim_base_speed = g_creature_wander_time_a * 0.016666667f;
        if (vars->mood == 1) break;
        else {
            moby_set_state(obj,3,1);
            vars->call_delay = math_random_int_range(580,600);
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(obj,&vars->reaction.fade.timer);
        if (flags & 1) moby_l06_explode_and_remove(obj);
        else if (flags & 2) {
            if (vars->mood == 1) {
                moby_set_state(obj,6,2);
            } else {
                moby_set_state(obj,3,1);
                vars->call_delay = math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (obj->state) {
    case 1:
        if (flag_set_first_pending(obj)) {
            anim = math_random_int_below(4) == 0;
            if (obj->next_seq != anim) anim_start_blended(obj,anim,0,10);
            vars->idle_frames = math_random_int_range(60,120);
        }
        if (obj->next_seq == 1) {
            if (obj->anim_flags & MOBY_ANIM_ENDED) anim_start_blended(obj,0,0,20);
        } else if (!vars->idle_frames) moby_set_state(obj,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != 6) anim_start_blended(obj,6,0,20);
            angle = math_random_angle();
            speed = math_random_float_range(2.0f,5.0f);
            vars->step[0] = FastCos(angle)*speed;
            vars->step[1] = FastSin(angle)*speed;
            vars->step[2] = 0;
            FastVecAdd(vars->step,vars->step,vars->velocity_step);
        }
        actor_set_glow_effect(obj,vars->step,0);
        if (obj->state_time>30 && (vars->move.target_distance<=0.5f || obj->state_time>180)) moby_set_state(obj,1,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != math_random_int_below(2)+4) anim_start_blended(obj,math_random_int_below(2)+4,0,10);
        }
        break;
    case 4:
        if (flag_set_first_pending(obj) && obj->next_seq!=6) anim_start_blended(obj,6,0,10);
        if (actor_set_glow_effect(obj,vars->velocity_step,0)&0x80) moby_set_state(obj,3,-1);
        break;
    case 5:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != math_random_int_below(2)+2) anim_start_blended(obj,math_random_int_below(2)+2,0,10);
        }
        if (obj->anim_flags&MOBY_ANIM_ENDED) moby_set_state(obj,6,-1);
        break;
    case 6:
        if (flag_set_first_pending(obj) && obj->next_seq!=6) anim_start_blended(obj,6,0,5);
        if (!(obj->state_time&3)) vars->group_side = (float)moby_count_group_side_from_object(obj,(s32)vars->aim.moby,-1)*0.087266475f;
        actor_set_glow_effect(obj,vars->aim.position,1);
        actor_aim_head_at_hero(obj);
        if (vars->move.target_distance<=1.25f) moby_set_state(obj,7,-1);
        break;
    case 7:
        if (flag_set_first_pending(obj)) {
            vars->hit_angle = fast_arc_tan(vars->aim.position[0]-obj->position[0],vars->aim.position[1]-obj->position[1]);
            if (obj->next_seq!=8) anim_start_blended(obj,8,3,6);
        }
        moby_start_effect_from_entry(obj,vars->hit_angle);
        if (math_is_value_within_step(obj,13.0f)) coll_test_hit_at_bone(obj,1,0x4000001,0,1,0,0.75f,(float)vars->info.damage,1.0f);
        if (obj->anim_flags&MOBY_ANIM_ENDED) moby_set_state(obj,6,-1);
        break;
    case 10:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=10) anim_start_blended(obj,10,0,5);
            vars->move.last_frame = g_game_l06_frame_counter;
        }
        vec_scale_to_length(aim_vec,vars->move.velocity,1.0f);
        actor_set_glow_effect(obj,aim_vec,0);
        if (vars->move.ground_height>=obj->position[2]) {
            moby_set_state(obj,5,2);
            vars->move.flags &= ~0x11;
        }
        break;
    }
    actor_tick_timers_effects(obj);
    if (obj->in_view) marker_update_pulse(obj);
}
