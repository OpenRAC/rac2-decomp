#include "common.h"
#include "structs/hero.h"
#include "units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "vector_math.h"

#include "pvars/wandering.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern int g_dobbo_wander_disabled __attribute__((sda));
extern float g_dobbo_slow_move_speed __attribute__((sda));
extern float g_dobbo_wander_range __attribute__((sda));
extern float D_L09_001B13F8_1[] __attribute__((sda));
extern void dobbo_update_release_record(char *);
extern void dobbo_destroy_with_debris(char *);
extern void dobbo_start_fast_move_anim(char *, int);
extern void dobbo_start_slow_move_anim(char *, int);
extern int dobbo_move_toward_point(char *, void *, int);
extern void moby_turn_toward_target_limited(char *);
extern int math_is_value_within_step_us2(char *, float);
extern int coll_test_hit_at_bone(char *, int, int, int, int, int, float, float, float);
extern void dobbo_tick_timers_effects(char *);
extern void dobbo_update_pulsing_tint(char *);

/* Per-frame update of the wandering Dobbo creature (moby class 3472): it walks about, turns to the hero, spits and bursts when hit. (USA v2.00) */
void dobbo_wandering_update_us2(Moby *obj)
{
    VecQuad position;
    WanderingVars *data;
    Moby *target;
    int flags;
    int animation;
    float angle, speed;
    if (g_dobbo_wander_disabled) return;
    data = obj->pvars;
    dobbo_update_release_record(obj);
    if (!obj || obj->state == MOBY_FREE || obj->state == MOBY_DELETED) return;
    switch (obj->behavior) {
    case WANDERING_IS_CALM:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,PER_SEC_SQ(4),PER_SEC(2),DEG(0.4f),PER_SEC(DEG(1440)));
            data->move.braking=0.006666667f;
            data->move.arrive_distance=0.5f;
        }
        if (data->sees_target==1 && fast_dec_word_timer(&data->timer)) {
            if (!math_random_int_below(4)) moby_set_state(obj,WANDERING_CHASES,WANDERING_FIGHTS);
            else moby_set_state(obj,WANDERING_NOTICES,WANDERING_FIGHTS);
        } else if (data->was_hit) {
            if (!math_random_int_below(1)) moby_set_state(obj,WANDERING_TURNS_AROUND,WANDERING_IS_ALERT);
            else moby_set_state(obj,WANDERING_LOOKS_AROUND,WANDERING_IS_ALERT);
            data->was_hit=0;
            if (data->call_delay<300) data->call_delay=math_random_int_range(480,600);
        }
        break;
    case WANDERING_IS_ALERT:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,PER_SEC_SQ(8),PER_SEC(5),DEG(0.4f),PER_SEC(DEG(1440)));
            data->move.anim_base_speed=g_dobbo_slow_move_speed*PER_SEC(1);
            data->move.arrive_distance=0.05f;
        }
        if (data->sees_target==1) moby_set_state(obj,WANDERING_CHASES,WANDERING_FIGHTS);
        else if (!data->call_delay) moby_set_state(obj,WANDERING_STANDS,WANDERING_IS_CALM);
        break;
    case WANDERING_FIGHTS:
        if (flag_set_second_pending(obj)) {
            moby_set_controller_speed_limits(obj,0.0033333334f,PER_SEC(5),DEG(0.4f),PER_SEC(DEG(1440)));
            data->move.anim_base_speed=g_dobbo_slow_move_speed*PER_SEC(1);
            data->move.braking=0.006666667f;
            data->move.arrive_distance=0.05f;
            data->timer=math_random_int_range(0,30);
        }
        if (data->sees_target!=1 && fast_dec_word_timer(&data->timer)) {
            moby_set_state(obj,WANDERING_PICKS_NEXT,WANDERING_IS_ALERT);
            data->call_delay=math_random_int_range(580,600);
        }
        break;
    case WANDERING_WAS_HIT:
        flags=moby_dispatch_action_by_kind(obj,&data->reaction.fade.timer);
        if (flags&1) dobbo_destroy_with_debris(obj);
        else if (flags&2) {
            if (data->sees_target==1) moby_set_state(obj,WANDERING_CHASES,WANDERING_FIGHTS);
            else {
                moby_set_state(obj,WANDERING_PICKS_NEXT,WANDERING_IS_ALERT);
                data->call_delay=math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (obj->state) {
    case WANDERING_STANDS:
        if (!obj->in_view) break;
        if (flag_set_first_pending(obj)) {
            animation=!math_random_int_below(4);
            if (obj->next_seq!=animation) anim_start_blended(obj,animation,0,20);
            data->idle_frames=math_random_int_range(60,120);
        }
        if (obj->next_seq==1) {
            if (obj->anim_flags&2) anim_start_blended(obj,0,0,20);
        } else if (!data->idle_frames) moby_set_state(obj,WANDERING_WANDERS,-1);
        break;
    case WANDERING_WANDERS:
        if (flag_set_first_pending(obj)) {
            dobbo_start_fast_move_anim(obj,20);
            angle=math_random_angle(); speed=math_random_float_range(2.0f,5.0f);
            data->step_x=FastCos(angle)*speed;
            data->step_y=FastSin(angle)*speed;
            data->unk_318=0;
            FastVecAdd((((char *)&data->step_x)),(((char *)&data->step_x)),data->target);
            if (*(s32 *)((char *)data + 0x234)!=-1) {
                position=*(VecQuad *)data->target;
                path_clamp_move_to_area(&position,(((char *)&data->step_x)),(((char *)&data->step_x)),*(s32 *)((char *)data + 0x234),1.5f);
            }
        }
        dobbo_move_toward_point(obj,(((char *)&data->step_x)),0);
        if (obj->state_time>30 && (data->move.target_distance<=0.5f || obj->state_time>180)) moby_set_state(obj,WANDERING_STANDS,-1);
        break;
    case WANDERING_PICKS_NEXT:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=math_random_int_below(2)+4) anim_start_blended(obj,math_random_int_below(2)+4,0,10);
        }
        if (fast_vec_dist(obj->position,(char *)g_hero.motion.pos)<g_dobbo_wander_range) moby_set_state(obj,WANDERING_BACKS_AWAY,-1);
        else if (obj->anim_flags&2) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state(obj,WANDERING_LOOKS_AROUND,-1); break;
            case 1: moby_set_state(obj,WANDERING_TURNS_AROUND,-1); break;
            case 2: moby_set_state(obj,WANDERING_WANDERS_ALERT,-1); break;
            }
        }
        break;
    case WANDERING_LOOKS_AROUND:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=math_random_int_below(2)+2) anim_start_blended(obj,math_random_int_below(2)+2,0,10);
        }
        moby_check_target_point_from_offset(obj,data->aim.position);
        if (obj->anim_flags&2) moby_set_state(obj,WANDERING_PICKS_NEXT,-1);
        break;
    case WANDERING_TURNS_AROUND:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=12) anim_start_blended(obj,12,0,10);
        }
        moby_check_target_point_from_offset(obj,data->aim.position);
        if (obj->anim_flags&2) moby_set_state(obj,WANDERING_PICKS_NEXT,-1);
        break;
    case WANDERING_BACKS_AWAY:
        if (flag_set_first_pending(obj)) {
            dobbo_start_slow_move_anim(obj,10);
            data->max_distance=math_random_float_range(g_dobbo_wander_range,D_L09_001B13F8_1[1])+0.5f;
        }
        if ((dobbo_move_toward_point(obj,data->target,0)&0x80) || data->max_distance<vec_distance_xy(obj->position,(char *)g_hero.motion.pos)) {
            if (math_random_int_below(2)) moby_set_state(obj,WANDERING_LOOKS_AROUND,-1);
            else moby_set_state(obj,WANDERING_TURNS_AROUND,-1);
        }
        break;
    case WANDERING_WANDERS_ALERT:
        if (flag_set_first_pending(obj)) {
            dobbo_start_slow_move_anim(obj,20);
            angle=math_random_angle(); speed=math_random_float_range(2.0f,5.0f);
            data->step_x=FastCos(angle)*speed;
            data->step_y=FastSin(angle)*speed;
            data->unk_318=0;
            FastVecAdd((((char *)&data->step_x)),(((char *)&data->step_x)),data->target);
            if (data->path!=-1) {
                position=*(VecQuad *)data->target;
                path_clamp_move_to_area(&position,(((char *)&data->step_x)),(((char *)&data->step_x)),data->path,1.5f);
            }
        }
        dobbo_move_toward_point(obj,(((char *)&data->step_x)),0);
        if (obj->state_time>30 && (data->move.target_distance<=0.5f || obj->state_time>180)) moby_set_state(obj,WANDERING_PICKS_NEXT,-1);
        break;
    case WANDERING_NOTICES:
        if (flag_set_first_pending(obj)) {
            data->move.turn_accel=DEG_PER_SEC(61);
            data->move.max_turn_speed=DEG_PER_SEC(3660);
            if (obj->next_seq!=math_random_int_below(2)+2) anim_start_blended(obj,math_random_int_below(2)+2,0,10);
        }
        target=(char *)data->aim.moby;
        moby_step_at_own_position_factor(obj,fast_arc_tan(target->position[0]-obj->position[0],target->position[1]-obj->position[1]));
        flags = obj->anim_flags;
        flags &= 2;
        if (flags) {
            data->move.turn_accel=DEG(0.4f);
            data->move.max_turn_speed=PER_SEC(DEG(1440));
            moby_set_state(obj,WANDERING_CHASES,-1);
        }
        break;
    case WANDERING_CHASES:
        if (flag_set_first_pending(obj)) dobbo_start_slow_move_anim(obj,5);
        if (!(obj->state_time&3)) data->turn_speed=moby_count_group_side_from_object(obj,data->aim.moby,-1)*DEG(5);
        dobbo_move_toward_point(obj,data->aim.position,1);
        moby_turn_toward_target_limited(obj);
        if (data->move.target_distance<=1.25f) moby_set_state(obj,WANDERING_HITS,-1);
        break;
    case WANDERING_HITS:
        if (flag_set_first_pending(obj)) {
            data->hit_angle=fast_arc_tan(data->aim.position[0]-obj->position[0],data->aim.position[1]-obj->position[1]);
            if (obj->next_seq!=8) anim_start_blended(obj,8,2,10);
        }
        moby_start_effect_from_entry(obj,data->hit_angle);
        if (math_is_value_within_step_us2(obj,13.0f)) coll_test_hit_at_bone(obj,1,0x4000001,0,1,0,0.75f,(float)data->info.damage,1.0f);
        if (obj->anim_flags&2) moby_set_state(obj,WANDERING_CHASES,-1);
        break;
    }
    dobbo_tick_timers_effects(obj);
    if (obj->in_view) dobbo_update_pulsing_tint(obj);
}
