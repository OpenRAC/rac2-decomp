#include "common.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/audio.h"
/* grulch_update_pal, the PAL copy of grulch_update: the same C with the 50 Hz values. Tick counts
   and timer ranges scaled by PAL_FRAMES(x), per-tick rates by 6/5 and 1/60 becomes 0.02; the wander timer
   is scaled in floats, (t * 60 * 5 + 2) / 6. In its own unit because its declarations differ from
   grulch_activate_group_members.c's and for its jump tables. */
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/grulch.h"

extern LevelChunks g_level_chunks_l17;
extern int g_current_game_mode_l17 MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern Moby *g_moby_pool_start_l17[] __attribute__((sda));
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
extern void anim_start_blended_pal(char *,int,int,int);
extern void SetDeathBits_pal(char *,int,int);
extern void moby_wander_around_home_point_pal(char *,void *,float,float);
extern int math_is_value_within_step_pal(char *,float);
extern int coll_sweep_from_object(char *,float,void *,int,float,float,int,int,int);
extern int moby_move_to_target_temp_limits_pal(char *,void *,int,float,float,float);
extern float MobySpringTurn(char *,float,float *,float,float,float);

/* Main update of the Grulch enemy (PAL: 50 Hz timings): reacts to the player, wanders, chases, attacks and handles its states. */
void grulch_update_pal(Moby *object)
{
    float movement[4], position[4];
    GrulchVars *vars;
    Moby *other;
    int flags;
    float angle;
    if (g_level_chunks_l17.current) return;
    vars=object->pvars;
    if (g_current_game_mode_l17==2) {
        if (!object->in_view) return;
        vars->is_calm=1;
        object->collision=0;
        object->flags=(object->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        return;
    }
    if (vars->is_calm) {
        object->flags=(object->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
        object->collision=object->pclass->collision;
        vars->is_calm=0;
    }
    grulch_init_state_check_hits_pal(object);
    fast_dec_word_timer((int *)&vars->timer_440);
    if (vars->partner!=-1) {
        other=(char *)((vars->partner<<8)+(u32)g_moby_pool_start_l17[0]);
        if (other->oclass==MOBY_CLASS_FALLING_OBJECT) platform_set_path_index(other,object);
    }
    switch(object->behavior) {
    case GRULCH_IS_CALM:
        if (vars->linked_moby==-1 || vars->linked_moby_2==-1 ||
            &g_moby_pool_start_l17[0][vars->linked_moby_2]==object ||
            !&g_moby_pool_start_l17[0][vars->linked_moby_2] ||
            g_moby_pool_start_l17[0][vars->linked_moby_2].state==0xFE ||
            g_moby_pool_start_l17[0][vars->linked_moby_2].state==0xFD ||
            !ride_platform_can_start(&g_moby_pool_start_l17[0][vars->linked_moby])) {
            fast_dec_word_timer((int *)(&vars->timer_41C));
            if(vars->idle_count==1 && vars->timer_440==0) {
                grulch_activate_group_members_pal(object);
                if(vars->linked_moby!=-1) {
                    if(!ride_platform_can_start(&g_moby_pool_start_l17[0][vars->linked_moby])) break;
                    ride_platform_start(&g_moby_pool_start_l17[0][vars->linked_moby]);
                    { Moby *entity_base = g_moby_pool_start_l17[0];
                    object->flags&=0xFFBE;
                    object->collision=object->pclass->collision;
                    if(*(short *)((u8 *)entity_base + 0xAA + (vars->linked_moby) * 256)==0x929) {
                        moby_set_state(object,GRULCH_RIDES,GRULCH_WAS_HIT);
                        anim_start_immediate(object,9,0);
                        object->rot[2]=g_moby_pool_start_l17[0][vars->linked_moby].rot[2];
                        vars->linked_moby=-1;
                    } else {
                        vars->linked_moby=-1;
                        moby_set_state(object,GRULCH_NOTICES,GRULCH_FIGHTS);
                        if(object->next_seq!=2) anim_start_blended_pal(object,2,0,12);
                        goto restore_collision;
                    }
                    }
                } else {
                    moby_set_state(object,GRULCH_NOTICES,GRULCH_FIGHTS);
                    if(object->next_seq!=2) anim_start_blended_pal(object,2,0,12);
restore_collision:
                    object->flags&=0xFFBE;
                    object->collision=object->pclass->collision;
                }
            } else if(vars->was_hit) {
                moby_set_state(object,GRULCH_ROAMS,GRULCH_IS_ALERT);
                vars->was_hit=0;
                vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
                vars->timer_400=0;
            }
        }
        break;
    case GRULCH_IS_ALERT:
        if(vars->idle_count==1 && vars->timer_440==0) {
            grulch_activate_group_members_pal(object);
            moby_set_state(object,GRULCH_NOTICES,GRULCH_FIGHTS);
            if(object->next_seq!=2) anim_start_blended_pal(object,2,0,PAL_FRAMES(14));
        } else if(vars->bark_delay==0) {
            moby_set_state(object,GRULCH_STANDS,GRULCH_IS_CALM);
            if(object->next_seq!=0) anim_start_blended_pal(object,0,0,PAL_FRAMES(12));
        }
        break;
    case GRULCH_FIGHTS:
        if(vars->idle_count!=1 && math_random_int_below(19)==0) {
            moby_set_state(object,GRULCH_ROAMS,GRULCH_IS_ALERT);
            vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
            vars->timer_400=0;
        }
        break;
    case GRULCH_WAS_HIT:
        if(flag_set_second_pending(object) && object->anim_speed<0.0f) object->anim_speed=1.0f;
        if(object->state!=GRULCH_RIDES) {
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
                    moby_set_state(object,GRULCH_WATCHES,GRULCH_FIGHTS);
                    if(object->next_seq!=9) anim_start_blended_pal(object,9,0,PAL_FRAMES(14));
                } else {
                    moby_set_state(object,GRULCH_ROAMS,GRULCH_IS_ALERT);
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
    if(object->position[2]<75.0f && g_current_map_index==LEVEL_JOBA) {
        vars->reaction.flags=0;
        qzero(object->rot);
        SetDeathBits_pal(object,0,3);
        DeleteMoby(object);
        return;
    }
    switch(object->state) {
    case GRULCH_STANDS:
        FastDecTimer((short *)&vars->timer_400);
        if(object->next_seq==0 && vars->timer_400!=0) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,PAL_FRAMES(14));
        }
        if(vars->timer_400>17) ApproachValue((float *)(&vars->wander.speed),g_grulch_approach_speed_a*0.020000001f,PAL_ACCEL(PER_SEC_SQ(7)));
        else ApproachValue((float *)(&vars->wander.speed),0.0f,PAL_ACCEL(PER_SEC_SQ(7)));
        if(object->next_seq==9) {
            object->anim_speed=0.8f;
            if(vars->timer_400==0) {
                if(object->next_seq!=math_random_int_below(2)) anim_start_blended_pal(object,math_random_int_below(2),0,PAL_FRAMES(12));
            }
            moby_wander_around_home_point_pal(object,&vars->wander,0.35f,0.25f);
        } else if((object->next_seq==0 || object->next_seq==1) && (object->anim_flags&MOBY_ANIM_ENDED)) {
            vars->timer_400=math_random_int_range(100,417);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
        }
        break;
    case GRULCH_ROAMS:
        FastDecTimer((short *)&vars->timer_400);
        if(object->next_seq!=9 && object->next_seq!=5 && object->next_seq!=4) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
        }
        if(vars->timer_400>17) ApproachValue((float *)(&vars->wander.speed),g_grulch_approach_speed_b*0.020000001f,PAL_ACCEL(PER_SEC_SQ(7)));
        else ApproachValue((float *)(&vars->wander.speed),0.0f,PAL_ACCEL(PER_SEC_SQ(7)));
        if(object->next_seq==9) {
            if(vars->timer_400==0) {
                anim_start_blended_pal(object,5,0,10);
                if(math_random_int_below(2)==1 && object->next_seq!=4) anim_start_blended_pal(object,4,0,10);
            }
            moby_wander_around_home_point_pal(object,&vars->wander,0.35f,0.25f);
        } else if((object->next_seq==4 || object->next_seq==5) && (object->anim_flags&MOBY_ANIM_ENDED)) {
            vars->timer_400=math_random_int_range(100,167);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
        }
        goto restore_animation_speed;
    case GRULCH_NOTICES:
        if(object->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(object,GRULCH_WATCHES,-1);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,12);
        }
        StepAngleTowardTarget(&object->rot[2],0,fast_arc_tan(g_hero.motion.pos[0]-object->position[0],g_hero.motion.pos[1]-object->position[1]),PAL_SPEED(PER_SEC(DEG(360))));
        break;
    case GRULCH_WATCHES:
        if(flag_set_first_pending(object)) vars->timer_418=math_random_int_range(PAL_FRAMES(80),PAL_FRAMES(100));
        object->anim_speed=1.0f;
        if(vec_distance_xy(object->position,vars->target_408->position)<=g_grulch_near_distance) {
            moby_set_state(object,GRULCH_RUSHES,GRULCH_FIGHTS);
            if(object->next_seq!=6) anim_start_blended_pal(object,6,2,5);
            vars->angle=0;
        } else if(fast_dec_word_timer((int *)&vars->timer_418)) {
            /* The separate magnitude lets angle avoid crossing the side call, so its store
               schedules after the arguments of the timer call below. */
            {
                float magnitude=math_random_float_range(DEG_PER_SEC(900),DEG(30));
                int side=math_random_int_below(2);
                angle=magnitude;
                if(side==0) angle=-angle;
                vars->angle=angle;
            }
            vars->timer_418=math_random_int_range(PAL_FRAMES(150),PAL_FRAMES(200));
            moby_set_state(object,GRULCH_RUSHES,GRULCH_FIGHTS);
            if(object->next_seq!=6) anim_start_blended_pal(object,6,2,5);
        }
        break;
    case GRULCH_RUSHES:
        if(object->seq==6) {
            if(math_is_value_within_step_pal(object,8.0f)) PlayMobySound(3,0,object);
            if(object->seq==6) {
                if(math_is_value_within_step_pal(object,10.0f)) {
                    if(coll_sweep_from_object(object,1.0f,object->position,0x4000001,vars->damage,1.0f,0,1,0)>0) vars->has_hit=1;
                    else vars->has_hit=0;
                } else if(object->seq==6 && ((object->anim_flags&MOBY_ANIM_ENDED) || math_is_value_within_step_pal(object,11.0f))) {
                    if(vec_distance_xy(object->position,vars->target_408->position)>g_grulch_near_distance) {
                        if((vec_distance_xy(object->position,vars->target_408->position)==0.0f ? 1.0f : 0.0f)>g_grulch_near_distance) {
                            if(math_random_int_range(0,7)>0) {
                                moby_set_state(object,GRULCH_CELEBRATES,GRULCH_FIGHTS);
                                if(object->next_seq!=7) anim_start_blended_pal(object,7,0,PAL_FRAMES(14));
                            }
                        } else {
                            moby_set_state(object,GRULCH_BACKS_AWAY,GRULCH_FIGHTS);
                            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,PAL_FRAMES(14));
                        }
                    }
                }
            }
        }
        break;
    case GRULCH_CELEBRATES:
        if(object->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(object,GRULCH_WATCHES,GRULCH_FIGHTS);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,0);
        }
        break;
    case GRULCH_BACKS_AWAY:
        moby_set_controller_speed_limits(object,PAL_ACCEL(0.005f),0.120000005f,PAL_ACCEL(DEG(1)),PAL_SPEED(DEG(60)));
        if(flag_set_first_pending(object)) {
            FastVecSub(vars->target_3E0,object->position,vars->target_408->position);
            vars->target_3E0[2]=0;
            vec_scale_to_length(vars->target_3E0,vars->target_3E0,10.0f);
            FastVecAdd(vars->target_3E0,vars->target_3E0,object->position);
            object->anim_speed=-1.0f;
        }
        moby_move_to_target_temp_limits_pal(object,vars->target_3E0,16,fast_arc_tan(vars->target_3E0[0]-object->position[0],vars->target_3E0[1]-object->position[1]),-1.0f,-1.0f);
        if(object->seq==2 && (object->anim_flags&MOBY_ANIM_ENDED)) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,8);
            object->anim_speed=1.0f;
        }
        if(object->seq==9 && (object->anim_flags&MOBY_ANIM_ENDED)) {
            if(vars->has_hit==0) {
                moby_set_state(object,GRULCH_WATCHES,GRULCH_FIGHTS);
                if(object->next_seq!=9) anim_start_blended_pal(object,9,0,5);
            } else {
                moby_set_state(object,GRULCH_CELEBRATES,GRULCH_FIGHTS);
                if(object->next_seq!=7) anim_start_blended_pal(object,7,0,PAL_FRAMES(14));
                vars->has_hit=0;
            }
restore_animation_speed:
            object->anim_speed=1.0f;
        }
        break;
    case GRULCH_RIDES:
        movement[0]=FastCos(object->rot[2])*0.020000001f*(vars->speed_bonus+vars->speed_bonus);
        movement[1]=FastSin(object->rot[2])*0.020000001f*(vars->speed_bonus+vars->speed_bonus);
        movement[2]=0;
        add_vectors(position,object->position,movement);
        if(vec_distance_xy(object->position,vars->hero_position)>6.0f) moby_set_state(object,GRULCH_WATCHES,GRULCH_FIGHTS);
        break;
    case GRULCH_IS_THROWN:
        angle=FastAddRotations(fast_arc_tan(vars->target_408->position[0]-object->position[0],vars->target_408->position[1]-object->position[1]),vars->angle);
        MobySpringTurn(object,angle,(float *)(&vars->turn_velocity),0.05f,0.3f,PAL_SPEED(PER_SEC(DEG(360))));
        if(object->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(object,GRULCH_WATCHES,-1);
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,PAL_FRAMES(15));
        }
        break;
    case GRULCH_IS_PULLED_IN:
        if(grulch_update_pulled_in_pal(object)) {
            SetDeathBits_pal(object,0,3);
            DeleteMoby(object);
            return;
        }
        break;
    }
    if(object->state!=GRULCH_RIDES && object->state!=GRULCH_IS_PULLED_IN && object->state!=GRULCH_BACKS_AWAY) grulch_turn_and_fall_pal(object);
    grulch_update_animation(object);
}
