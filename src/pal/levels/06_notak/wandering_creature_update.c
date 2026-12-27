#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* wandering_creature_update_l06_pal, the PAL copy of wandering_creature_update_l06: the same C at 50 Hz, with the
   timers from math_random_int_range scaled by 5/6, frame counts and rates converted, and PAL callees. */
#include "pvars/notak_wandering_creature.h"
#include "structs/moby.h"

extern float g_creature_wander_time_a __attribute__((sda));
extern float g_creature_wander_time_b __attribute__((sda));
extern int g_level_frame_count_l06;
extern void notak_enemy_update_pal(char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern void moby_explode_and_remove_l06_pal(char *);
extern int actor_set_glow_effect_pal(char *, char *, int);
extern void actor_aim_head_at_hero(char *);
extern int math_is_value_within_step_pal(char *, float);
extern int coll_test_hit_at_bone(char *, int, int, int, int, int, float, float, float);
extern void actor_tick_timers_effects(char *);
extern void marker_update_pulse_pal(char *);


/* Updates a wandering Notak creature: picks its state, wander target and head turns, then pulses its marker (PAL: 50 Hz timings). */
void wandering_creature_update_l06_pal(Moby *obj)
{
    NotakWanderingCreatureVars *vars = obj->pvars;
    char aim_vec[16];
    float angle, speed;
    int flags, anim;
    notak_enemy_update_pal(obj);
    if (!obj || obj->state == MOBY_FREE || obj->state == MOBY_DELETED) return;
    switch (obj->behavior) {
    case NOTAK_CREATURE_IS_CALM:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, PAL_ACCEL(0.005f), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
            vars->move.braking = PAL_ACCEL(0.006666667f);
            vars->move.arrive_distance = 0.5f;
        }
        vars->move.anim_base_speed = g_creature_wander_time_b * PAL_SPEED(PER_SEC(1));
        if (vars->mood == 1) {
            if (math_random_int_below(5) == 0) {
                moby_set_state(obj,NOTAK_CREATURE_NOTICES,NOTAK_CREATURE_FIGHTS);
            } else {
                moby_set_state(obj,NOTAK_CREATURE_CHASES,NOTAK_CREATURE_FIGHTS);
            }
        } else if (vars->was_hit) {
            moby_set_state(obj,NOTAK_CREATURE_GESTURES,NOTAK_CREATURE_IS_ALERT);
            vars->was_hit = 0;
            if (vars->call_delay < 250) vars->call_delay = PAL_FRAMES(math_random_int_range(480,600));
        }
        break;
    case NOTAK_CREATURE_IS_ALERT:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, PAL_ACCEL(0.005f), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
            vars->move.arrive_distance = 0.05f;
        }
        vars->move.anim_base_speed = g_creature_wander_time_a * PAL_SPEED(PER_SEC(1));
        if (vars->mood == 1) moby_set_state(obj,NOTAK_CREATURE_CHASES,NOTAK_CREATURE_FIGHTS);
        else if (!vars->call_delay) moby_set_state(obj,NOTAK_CREATURE_STANDS,NOTAK_CREATURE_IS_CALM);
        break;
    case NOTAK_CREATURE_FIGHTS:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj, PAL_ACCEL(0.005f), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
            vars->move.braking = PAL_ACCEL(0.006666667f);
            vars->move.arrive_distance = 0.05f;
        }
        vars->move.anim_base_speed = g_creature_wander_time_a * PAL_SPEED(PER_SEC(1));
        if (vars->mood == 1) break;
        else {
            moby_set_state(obj,NOTAK_CREATURE_GESTURES,NOTAK_CREATURE_IS_ALERT);
            vars->call_delay = PAL_FRAMES(math_random_int_range(580,600));
        }
        break;
    case NOTAK_CREATURE_WAS_HIT:
        flags = moby_dispatch_action_by_kind(obj,&vars->reaction.fade.timer);
        if (flags & 1) moby_explode_and_remove_l06_pal(obj);
        else if (flags & 2) {
            if (vars->mood == 1) {
                moby_set_state(obj,NOTAK_CREATURE_CHASES,NOTAK_CREATURE_FIGHTS);
            } else {
                moby_set_state(obj,NOTAK_CREATURE_GESTURES,NOTAK_CREATURE_IS_ALERT);
                vars->call_delay = PAL_FRAMES(math_random_int_range(580,600));
            }
        }
        break;
    }
    switch (obj->state) {
    case NOTAK_CREATURE_STANDS:
        if (flag_set_first_pending(obj)) {
            anim = math_random_int_below(4) == 0;
            if (obj->next_seq != anim) anim_start_blended_pal(obj,anim,0,8);
            vars->idle_frames = PAL_FRAMES(math_random_int_range(60,120));
        }
        if (obj->next_seq == 1) {
            if (obj->anim_flags & MOBY_ANIM_ENDED) anim_start_blended_pal(obj,0,0,17);
        } else if (!vars->idle_frames) moby_set_state(obj,NOTAK_CREATURE_WANDERS,-1);
        break;
    case NOTAK_CREATURE_WANDERS:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != 6) anim_start_blended_pal(obj,6,0,17);
            angle = math_random_angle();
            speed = math_random_float_range(2.0f,5.0f);
            vars->step[0] = FastCos(angle)*speed;
            vars->step[1] = FastSin(angle)*speed;
            vars->step[2] = 0;
            FastVecAdd(vars->step,vars->step,vars->velocity_step);
        }
        actor_set_glow_effect_pal(obj,vars->step,0);
        if (obj->state_time>25 && (vars->move.target_distance<=0.5f || obj->state_time>150)) moby_set_state(obj,NOTAK_CREATURE_STANDS,-1);
        break;
    case NOTAK_CREATURE_GESTURES:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != math_random_int_below(2)+4) anim_start_blended_pal(obj,math_random_int_below(2)+4,0,8);
        }
        break;
    case NOTAK_CREATURE_WALKS_ALERT:
        if (flag_set_first_pending(obj) && obj->next_seq!=6) anim_start_blended_pal(obj,6,0,8);
        if (actor_set_glow_effect_pal(obj,vars->velocity_step,0)&0x80) moby_set_state(obj,NOTAK_CREATURE_GESTURES,-1);
        break;
    case NOTAK_CREATURE_NOTICES:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq != math_random_int_below(2)+2) anim_start_blended_pal(obj,math_random_int_below(2)+2,0,8);
        }
        if (obj->anim_flags&MOBY_ANIM_ENDED) moby_set_state(obj,NOTAK_CREATURE_CHASES,-1);
        break;
    case NOTAK_CREATURE_CHASES:
        if (flag_set_first_pending(obj) && obj->next_seq!=6) anim_start_blended_pal(obj,6,0,4);
        if (!(obj->state_time&3)) vars->group_side = (float)moby_count_group_side_from_object(obj,vars->aim.moby,-1)*DEG(5);
        actor_set_glow_effect_pal(obj,vars->aim.position,1);
        actor_aim_head_at_hero(obj);
        if (vars->move.target_distance<=1.25f) moby_set_state(obj,NOTAK_CREATURE_HITS,-1);
        break;
    case NOTAK_CREATURE_HITS:
        if (flag_set_first_pending(obj)) {
            vars->hit_angle = fast_arc_tan(vars->aim.position[0]-obj->position[0],vars->aim.position[1]-obj->position[1]);
            if (obj->next_seq!=8) anim_start_blended_pal(obj,8,3,5);
        }
        moby_start_effect_from_entry(obj,vars->hit_angle);
        if (math_is_value_within_step_pal(obj,13.0f)) coll_test_hit_at_bone(obj,1,0x4000001,0,1,0,0.75f,(float)vars->info.damage,1.0f);
        if (obj->anim_flags&MOBY_ANIM_ENDED) moby_set_state(obj,NOTAK_CREATURE_CHASES,-1);
        break;
    case NOTAK_CREATURE_IS_THROWN:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=10) anim_start_blended_pal(obj,10,0,5);
            vars->move.last_frame = g_level_frame_count_l06;
        }
        vec_scale_to_length(aim_vec,vars->move.velocity,1.0f);
        actor_set_glow_effect_pal(obj,aim_vec,0);
        if (vars->move.ground_height>=obj->position[2]) {
            moby_set_state(obj,NOTAK_CREATURE_NOTICES,NOTAK_CREATURE_FIGHTS);
            vars->move.flags &= ~0x11;
        }
        break;
    }
    actor_tick_timers_effects(obj);
    if (obj->in_view) marker_update_pulse_pal(obj);
}
