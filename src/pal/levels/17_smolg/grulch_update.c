#include "names.h"
/* func_PAL_L17_003E79D8, the PAL copy of func_L17_003E31E8: the same C with the 50 Hz values. Tick counts
   and timer ranges scaled by (x * 5 + 2) / 6, per-tick rates by 6/5 and 1/60 becomes 0.02; the wander timer
   is scaled in floats, (t * 60 * 5 + 2) / 6. In its own unit because its declarations differ from
   L17_003E7938.c's and for its jump tables. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/grulch.h"


extern int g_grulch_disabled_flag[];
extern int g_spark_effect_state MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern char *g_moby_l17_pool[] __attribute__((sda));
extern float g_grulch_near_distance SDATA(D_L17_001B0CAC);
extern float g_grulch_approach_speed_a SDATA(D_L17_001B0CB0);
extern float g_grulch_approach_speed_b SDATA(D_L17_001B0CB4);
extern void grulch_init_state_check_hits_pal(char *);
extern void platform_set_path_index(char *,char *);
extern int ride_platform_can_start(char *);
extern void ride_platform_start(char *);
extern void grulch_activate_group_members_pal(char *);
extern void grulch_turn_and_fall_pal(char *);
extern void grulch_update_animation(char *);
extern int grulch_update_pulled_in_pal(char *);
extern int fast_dec_word_timer(int *);
extern int FastDecTimer(short *);
extern void moby_set_state(char *,int,int);
extern void anim_start_blended_pal(char *,int,int,int);
extern void anim_start_immediate(char *,int,int);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern float math_random_float_range(float,float);
extern int FloatToInt(float);
extern int flag_set_second_pending(char *);
extern int moby_dispatch_action_by_kind(char *,void *);
extern void SetDeathBits_pal(char *,int,int);
extern void part_queue_moby_for_glow(char *,int,int);
extern void DeleteMoby(char *);
extern f32 ApproachValue(float *,float,float);
extern void moby_wander_around_home_point_pal(char *,void *,float,float);
extern float fast_arc_tan(float,float);
extern void StepAngleTowardTarget(float *,int,float,float);
extern int flag_set_first_pending(char *);
extern float vec_distance_xy(void *,void *);
extern int math_is_value_within_step_pal(char *,float);
extern int PlayMobySound(int,int,char *);
extern int coll_sweep_from_object(char *,float,void *,int,float,float,int,int,int);
extern void moby_set_controller_speed_limits(char *,float,float,float,float);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int moby_move_to_target_temp_limits_pal(char *,void *,int,float,float,float);
extern float FastCos(float),FastSin(float);
extern void add_vectors(void *,void *,void *);
extern float FastAddRotations(float,float);
extern float MobySpringTurn(char *,float,float *,float,float,float);

/* Main update of the Grulch enemy (PAL: 50 Hz timings): reacts to the player, wanders, chases, attacks and handles its states. */
void grulch_update_pal(Moby *object)
{
    float movement[4], position[4];
    GrulchVars *vars;
    Moby *other;
    int flags;
    float angle;
    if (g_grulch_disabled_flag[0]) return;
    vars=object->pvars;
    if (g_spark_effect_state==2) {
        if (!object->in_view) return;
        vars->is_calm=1;
        object->collision=0;
        object->flags=(object->flags|0x41)&0xEFFF;
        return;
    }
    if (vars->is_calm) {
        object->flags=(object->flags&0xFFBE)|0x1000;
        object->collision=object->pclass->collision;
        vars->is_calm=0;
    }
    grulch_init_state_check_hits_pal(object);
    fast_dec_word_timer((int *)&vars->timer_440);
    if (vars->partner!=-1) {
        other=(char *)((vars->partner<<8)+(u32)g_moby_l17_pool[0]);
        if (other->oclass==0x929) platform_set_path_index(other,object);
    }
    switch(object->behavior) {
    case 0:
        if (vars->linked_moby==-1 || vars->linked_moby_2==-1 ||
            g_moby_l17_pool[0]+(vars->linked_moby_2<<8)==object ||
            !(g_moby_l17_pool[0]+(vars->linked_moby_2<<8)) ||
            *(u8 *)((u8 *)(g_moby_l17_pool[0]+(vars->linked_moby_2<<8)) + 0x20)==0xFE ||
            *(u8 *)((u8 *)(g_moby_l17_pool[0]+(vars->linked_moby_2<<8)) + 0x20)==0xFD ||
            !ride_platform_can_start(g_moby_l17_pool[0]+(vars->linked_moby<<8))) {
            fast_dec_word_timer((int *)(&vars->timer_41C));
            if(vars->idle_count==1 && vars->timer_440==0) {
                grulch_activate_group_members_pal(object);
                if(vars->linked_moby!=-1) {
                    if(!ride_platform_can_start(g_moby_l17_pool[0]+(vars->linked_moby<<8))) break;
                    ride_platform_start(g_moby_l17_pool[0]+(vars->linked_moby<<8));
                    { char *entity_base = g_moby_l17_pool[0];
                    object->flags&=0xFFBE;
                    object->collision=object->pclass->collision;
                    if(*(short *)((u8 *)((vars->linked_moby<<8)+(u32)entity_base) + 0xAA)==0x929) {
                        moby_set_state(object,8,3);
                        anim_start_immediate(object,9,0);
                        object->rot[2]=*(float *)((u8 *)((char *)((vars->linked_moby<<8)+(u32)g_moby_l17_pool[0])) + 0xF8);
                        vars->linked_moby=-1;
                    } else {
                        vars->linked_moby=-1;
                        moby_set_state(object,10,2);
                        if(object->next_seq!=2) anim_start_blended_pal(object,2,0,12);
                        goto restore_collision;
                    }
                    }
                } else {
                    moby_set_state(object,10,2);
                    if(object->next_seq!=2) anim_start_blended_pal(object,2,0,12);
restore_collision:
                    object->flags&=0xFFBE;
                    object->collision=object->pclass->collision;
                }
            } else if(vars->was_hit) {
                moby_set_state(object,2,1);
                vars->was_hit=0;
                vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
                vars->timer_400=0;
            }
        }
        break;
    case 1:
        if(vars->idle_count==1 && vars->timer_440==0) {
            grulch_activate_group_members_pal(object);
            moby_set_state(object,10,2);
            if(object->next_seq!=2) anim_start_blended_pal(object,2,0,12);
        } else if(vars->bark_delay==0) {
            moby_set_state(object,1,0);
            if(object->next_seq!=0) anim_start_blended_pal(object,0,0,10);
        }
        break;
    case 2:
        if(vars->idle_count!=1 && math_random_int_below(19)==0) {
            moby_set_state(object,2,1);
            vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
            vars->timer_400=0;
        }
        break;
    case 3:
        if(flag_set_second_pending(object) && object->anim_speed<0.0f) object->anim_speed=1.0f;
        if(object->state!=8) {
            flags=moby_dispatch_action_by_kind(object,&vars->reaction.fade.timer);
            if(flags&1) {
                vars->reaction.flags=0;
                SetDeathBits_pal(object,0,3);
                part_queue_moby_for_glow(object,0,0);
                return;
            }
            if(flags&2) {
                if(vars->idle_count==1 && vars->timer_440==0) {
                    grulch_activate_group_members_pal(object);
                    moby_set_state(object,4,2);
                    if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
                } else {
                    moby_set_state(object,2,1);
                    vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
                    vars->timer_400=math_random_int_range(100,583);
                }
            }
        }
        break;
    }
    if(object->position[2]-vars->hero_position[2]>10.0f || object->position[2]<10.0f) {
        vars->reaction.flags=0;
        qzero(object->rot);
        SetDeathBits_pal(object,0,3);
        DeleteMoby(object);
        return;
    }
    if(object->position[2]<75.0f && g_current_map_index==11) {
        vars->reaction.flags=0;
        qzero(object->rot);
        SetDeathBits_pal(object,0,3);
        DeleteMoby(object);
        return;
    }
    switch(object->state) {
    case 1:
        FastDecTimer((short *)&vars->timer_400);
        if(object->next_seq==0 && vars->timer_400!=0) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
        }
        if(vars->timer_400>17) ApproachValue((float *)(&vars->wander.speed),g_grulch_approach_speed_a*0.020000001f,0.0028000001f);
        else ApproachValue((float *)(&vars->wander.speed),0.0f,0.0028000001f);
        if(object->next_seq==9) {
            object->anim_speed=0.8f;
            if(vars->timer_400==0) {
                if(object->next_seq!=math_random_int_below(2)) anim_start_blended_pal(object,math_random_int_below(2),0,10);
            }
            moby_wander_around_home_point_pal(object,&vars->wander,0.35f,0.25f);
        } else if((object->next_seq==0 || object->next_seq==1) && (object->anim_flags&2)) {
            vars->timer_400=math_random_int_range(100,417);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
        }
        break;
    case 2:
        FastDecTimer((short *)&vars->timer_400);
        if(object->next_seq!=9 && object->next_seq!=5 && object->next_seq!=4) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
        }
        if(vars->timer_400>17) ApproachValue((float *)(&vars->wander.speed),g_grulch_approach_speed_b*0.020000001f,0.0028000001f);
        else ApproachValue((float *)(&vars->wander.speed),0.0f,0.0028000001f);
        if(object->next_seq==9) {
            if(vars->timer_400==0) {
                anim_start_blended_pal(object,5,0,10);
                if(math_random_int_below(2)==1 && object->next_seq!=4) anim_start_blended_pal(object,4,0,10);
            }
            moby_wander_around_home_point_pal(object,&vars->wander,0.35f,0.25f);
        } else if((object->next_seq==4 || object->next_seq==5) && (object->anim_flags&2)) {
            vars->timer_400=math_random_int_range(100,167);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
        }
        goto restore_animation_speed;
    case 10:
        if(object->anim_flags&2) {
            moby_set_state(object,4,-1);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
        }
        StepAngleTowardTarget(&object->rot[2],0,fast_arc_tan(g_hero.motion.pos[0]-object->position[0],g_hero.motion.pos[1]-object->position[1]),0.12566373f);
        break;
    case 4:
        if(flag_set_first_pending(object)) vars->timer_418=math_random_int_range(67,83);
        object->anim_speed=1.0f;
        if(vec_distance_xy(object->position,vars->target_408->position)<=g_grulch_near_distance) {
            moby_set_state(object,5,2);
            if(object->next_seq!=6) anim_start_blended_pal(object,6,2,5);
            vars->angle=0;
        } else if(fast_dec_word_timer((int *)&vars->timer_418)) {
            /* The separate magnitude lets angle avoid crossing the side call, so its store
               schedules after the arguments of the timer call below. */
            {
                float magnitude=math_random_float_range(0.26179942f,0.52359884f);
                int side=math_random_int_below(2);
                angle=magnitude;
                if(side==0) angle=-angle;
                vars->angle=angle;
            }
            vars->timer_418=math_random_int_range(125,167);
            moby_set_state(object,5,2);
            if(object->next_seq!=6) anim_start_blended_pal(object,6,2,5);
        }
        break;
    case 5:
        if(object->seq==6) {
            if(math_is_value_within_step_pal(object,8.0f)) PlayMobySound(3,0,object);
            if(object->seq==6) {
                if(math_is_value_within_step_pal(object,10.0f)) {
                    if(coll_sweep_from_object(object,1.0f,object->position,0x4000001,vars->damage,1.0f,0,1,0)>0) vars->has_hit=1;
                    else vars->has_hit=0;
                } else if(object->seq==6 && ((object->anim_flags&2) || math_is_value_within_step_pal(object,11.0f))) {
                    if(vec_distance_xy(object->position,vars->target_408->position)>g_grulch_near_distance) {
                        if((vec_distance_xy(object->position,vars->target_408->position)==0.0f ? 1.0f : 0.0f)>g_grulch_near_distance) {
                            if(math_random_int_range(0,7)>0) {
                                moby_set_state(object,11,2);
                                if(object->next_seq!=7) anim_start_blended_pal(object,7,0,12);
                            }
                        } else {
                            moby_set_state(object,6,2);
                            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
                        }
                    }
                }
            }
        }
        break;
    case 11:
        if(object->anim_flags&2) {
            moby_set_state(object,4,2);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,0);
        }
        break;
    case 6:
        moby_set_controller_speed_limits(object,0.0072000003f,0.120000005f,0.025132746f,1.2566373f);
        if(flag_set_first_pending(object)) {
            FastVecSub(vars->target_3E0,object->position,vars->target_408->position);
            vars->target_3E0[2]=0;
            vec_scale_to_length(vars->target_3E0,vars->target_3E0,10.0f);
            FastVecAdd(vars->target_3E0,vars->target_3E0,object->position);
            object->anim_speed=-1.0f;
        }
        moby_move_to_target_temp_limits_pal(object,vars->target_3E0,16,fast_arc_tan(vars->target_3E0[0]-object->position[0],vars->target_3E0[1]-object->position[1]),-1.0f,-1.0f);
        if(object->seq==2 && (object->anim_flags&2)) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,8);
            object->anim_speed=1.0f;
        }
        if(object->seq==9 && (object->anim_flags&2)) {
            if(vars->has_hit==0) {
                moby_set_state(object,4,2);
                if(object->next_seq!=9) anim_start_blended_pal(object,9,0,5);
            } else {
                moby_set_state(object,11,2);
                if(object->next_seq!=7) anim_start_blended_pal(object,7,0,12);
                vars->has_hit=0;
            }
restore_animation_speed:
            object->anim_speed=1.0f;
        }
        break;
    case 8:
        movement[0]=FastCos(object->rot[2])*0.020000001f*(vars->speed_bonus+vars->speed_bonus);
        movement[1]=FastSin(object->rot[2])*0.020000001f*(vars->speed_bonus+vars->speed_bonus);
        movement[2]=0;
        add_vectors(position,object->position,movement);
        if(vec_distance_xy(object->position,vars->hero_position)>6.0f) moby_set_state(object,4,2);
        break;
    case 3:
        angle=FastAddRotations(fast_arc_tan(vars->target_408->position[0]-object->position[0],vars->target_408->position[1]-object->position[1]),vars->angle);
        MobySpringTurn(object,angle,(float *)(&vars->turn_velocity),0.05f,0.3f,0.12566373f);
        if(object->anim_flags&2) {
            moby_set_state(object,4,-1);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
        }
        break;
    case 9:
        if(grulch_update_pulled_in_pal(object)) {
            SetDeathBits_pal(object,0,3);
            DeleteMoby(object);
            return;
        }
        break;
    }
    if(object->state!=8 && object->state!=9 && object->state!=6) grulch_turn_and_fall_pal(object);
    grulch_update_animation(object);
}
