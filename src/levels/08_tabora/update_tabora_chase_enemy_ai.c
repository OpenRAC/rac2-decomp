#include "common.h"
#include "pvars/crawler.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/collision.h"
extern void crawler_update_hits_aim(void *), herd_animal_init(void *), crawler_choose_goal(void *), crawler_tick_timers(void *), crawler_spawn_spit_effect(void *);
extern int math_random_int_below(int),math_random_int_range(int,int),func_001163B0(void);
extern int moby_l08_is_linked_running(int),moby_l08_is_linked_gone_2(int),moby_l08_is_linked_gone(int),moby_l08_is_linked_running_or_gone(int);
extern void STUB_printf(void *,int,int),anim_start_blended(void *,int,int,int),moby_set_state(void *,int,int);
extern int SelectNearestListedMoby(void *,void *,float,float,int,int,int,int);
extern int fast_dec_word_timer(void *);
extern int moby_step_at_own_position(void *);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void part_spawn_radial_dust_puffs(void *,void *,int,float,float,float,float,float,float);
extern int crawler_move_toward_goal(void *,float,float,float,float,float,float,float);
extern int coll_check_object_inside_polygon(void *),moby_dispatch_action_by_kind(void *,void *);
extern int moby_l01_turn_toward_target(void *,void *);
extern int moby_step_at_own_position_factor(void *,float);
extern void FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *),vec_scale_to_length(void *,void *,float);
extern int CollLine(void *,void *,int,void *,int),coll_test_point(void *,int,void *,float);
extern void reflect_vector(void *,void *,void *),FastVecScale(void *,void *,float);
extern float vec_distance_xy(void *,void *),fast_arc_tan(float,float),FastDiffRots(float,float);
extern s32 math_closest_point_on_polygon_edge(void *,void *,void *,int);
extern u8 g_str_debug_object_ids[];
extern CollisionHit g_collision_l08_result;
extern u8 *g_path_list_table[];
extern void part_spawn_sparks_around(void *),part_spawn_yellow_spark_burst(void *,void *);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void SetDeathBits(void *,int,int);
extern u8 g_str_effect_name[] MACRO_ADDR;
typedef struct { u8 pad[0x464]; u8 flags[0]; } MobyFlags;
extern MobyFlags g_moby_spawn_state_flags_a, g_moby_spawn_state_flags_b;
extern u8 g_moby_state_flags[] MACRO_ADDR;
extern u8 g_moby_group_flags[],g_moby_nibble_table[];
extern int g_current_map_index MACRO_ADDR;
/* Per-frame state machine of the Spitting Dune Crawler (moby class 2502): waits for its trigger, pops up, walks and chases the hero, spits, gets hurt and dies. */
void UpdateTaboraChaseEnemyAI(Moby *object)
{
    CrawlerVars *state=object->pvars;
    float old[4], delta[4];
    int ready, result;
    crawler_update_hits_aim(object);
    switch(object->state) {
    case 0:
        herd_animal_init(object);
        if(!object || object->state==0xFE || object->state==0xFD) return;
        break;
    case 1: {
        int trigger;
        ready=0;
        switch(state->attack_kind) {
        case 0:
            if(!math_random_int_below(7))
                {trigger=SelectNearestListedMoby(object,state->search_center,(float)state->near_range,0,state->face_box_index_410,state->edge_box_index_418,state->near_group,-1)^2; goto trigger_test;}
            break;
        case 1:
            if(state->moby_index_400!=-1) ready=moby_l08_is_linked_running(state->moby_index_400)!=0;
            else {STUB_printf(g_str_debug_object_ids,object->oclass,object->uid); state->attack_kind=0;}
            break;
        case 2: trigger=object->command;goto trigger_test;
        case 3: ready=moby_l08_is_linked_gone_2(state->moby_index_468)!=0;break;
        case 4: ready=moby_l08_is_linked_gone(state->moby_index_400)!=0;break;
        case 5: trigger=moby_l08_is_linked_running_or_gone(state->handle);
        trigger_test: ready=trigger!=0;break;
        }
        if(object->command&2) ready=1;
        if(ready) {
            state->move.area_path=state->shape_index; object->collision=object->pclass->collision;
            object->update_dist=*(u8 *)&state->near_range; qzero_nc(state->move.velocity);
            state->delay=math_random_int_range(0,180); moby_set_state(object,3,-1);
        }
        break;
    }
    case 3:
        if(fast_dec_word_timer(&state->delay)) {
            if(object->next_seq!=4) anim_start_blended(object,4,0,10);
            object->in_view=1; object->flags&=0xFFFE;moby_set_state(object,2,0);
        }
        break;
    case 2:
        if(moby_get_anim_value(object)<12.0f) {
            qcopy_nc(old,object->position); old[2]=state->ground_z;
            part_spawn_radial_dust_puffs(object,old,3,1,1.5f,0.5f,0,0.1f,0.8f);
        }
        if(object->anim_flags&2) {
            switch(object->behavior) { case 0: {
                object->flags&=0xFFFE; object->in_view=1; object->flags|=0x1000;
                state->delay=math_random_int_range(180,360);crawler_choose_goal(object);
                if(object->next_seq!=9) anim_start_blended(object,9,0,10);
                moby_set_state(object,6,1);
            break; } case 1: {
                object->flags&=0xEFFF;
                if(object->next_seq!=11) anim_start_blended(object,11,0,10);
                state->delay=0; object->in_view=0; object->flags|=1;
                moby_set_state(object,1,-1);
            break; } }
        }
        break;
    case 4: {
        u8 *collisionMoby;
        Moby *ground=(Moby *)object;
        qcopy_nc(old,object->position);FastVecAdd(object->position,object->position,state->reaction.velocity);
        state->reaction.velocity[2]-=0.0027222223579883575f;object->position[2]+=1.5f;
        if(CollLine(old,object->position,0,object,0)) {
            u8 *hitMoby=(u8 *)g_collision_l08_result.moby;
            if(hitMoby) {
                if(*(s16 *)((u8 *)hitMoby + 0xAA)==0x945 /* moby class 2373 */ || *(s16 *)((u8 *)hitMoby + 0xAA)==MOBY_CLASS_SPITTING_DUNE_CRAWLER) goto no_ray_response;
            }
            FastVecSub(delta,old,g_collision_l08_result.point.f);
            vec_scale_to_length(delta,delta,1.5f);FastVecAdd(object->position,object->position,delta);
        }
        no_ray_response:
        if(coll_test_point(object->position,0,object,1.5f)) {
            collisionMoby=(u8 *)g_collision_l08_result.moby;
            if(collisionMoby) {
                if(*(s16 *)((u8 *)collisionMoby + 0xAA)==0x945 /* moby class 2373 */ || *(s16 *)((u8 *)collisionMoby + 0xAA)==MOBY_CLASS_SPITTING_DUNE_CRAWLER) goto no_overlap_response;
            } else {
                if(object->position[2]<=state->ground_z+1.5f+0.1f && state->reaction.velocity[2]<0) {
                    ground->flags|=0x1000;
                    ground->collision=ground->pclass->collision;ground->in_view=1;ground->flags&=0xFFFE;
                    state->delay=math_random_int_range(180,360);crawler_choose_goal(object);
                    if(object->next_seq!=15) anim_start_blended(object,15,0,5);
                    moby_set_state(object,5,-1);
                    goto no_overlap_response;
                }
            }
            qcopy_nc(object->position,g_collision_l08_result.pushed.f);
            reflect_vector(state->reaction.velocity,state->reaction.velocity,g_collision_l08_result.normal.f);
            FastVecScale(state->reaction.velocity,state->reaction.velocity,0.8f);
        }
        no_overlap_response:
        object->position[2]-=1.5f; state->reaction.velocity[2]-=0.0027222223579883575f;
        if(object->position[2]<state->ground_z) object->position[2]=state->ground_z;
        break;
    }
    case 5:
        moby_step_at_own_position(object);
        if(object->anim_flags&2) {
            if(object->next_seq!=9) anim_start_blended(object,9,0,2);
            moby_set_state(object,6,1);
        }
        break;
    case 6:
        switch(object->behavior) {
        case 0:
            moby_step_at_own_position(object);
            if(object->anim_flags&2) {
                if(!state->delay) {
                    state->delay=math_random_int_range(180,360);crawler_choose_goal(object);
                    if(object->next_seq!=9) anim_start_blended(object,9,0,10);
                    moby_set_state(object,6,1);
                } else if(object->next_seq!=(func_001163B0()&1)) anim_start_blended(object,func_001163B0()&1,0,10);
            }
            break;
        case 1:
            if((crawler_move_toward_goal(object,120,360,90,8,0,2,1)&0x80)||!state->delay) {
                state->delay=math_random_int_range(30,90);
                if(object->next_seq!=(func_001163B0()&1)) anim_start_blended(object,func_001163B0()&1,0,10);
                moby_set_state(object,6,0);
            }
            break;
        case 2:
            qcopy_nc(state->point,state->target_position);
            if(crawler_move_toward_goal(object,120,360,90,8,0,2,1)&0x80) {
                if(object->next_seq!=5) anim_start_blended(object,5,0,10);
                moby_set_state(object,2,1);
            }
            break;
        }
        if(math_random_int_below(7)) break;
        if(state->chase_frames || SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1)!=2) {
            if(state->shape_index!=-1) {u8 *waypoint_list=g_path_list_table[state->shape_index];math_closest_point_on_polygon_edge(state->search_center,state->search_center,waypoint_list+0x10,*(int *)((u8 *)waypoint_list + 0));}
            if(state->wake_mode==3) {
                state->alert_frames=600;state->move.area_path=state->shape_index;state->wake_mode=1;
                qcopy_nc(state->point,state->goal);
                if(object->next_seq!=9)anim_start_blended(object,9,0,math_random_int_range(3,6));
                moby_set_state(object,8,0);state->stuck_count=0;
                break;
            }
            if(!math_random_int_below(9)) {
                state->move.area_path=state->shape_index;state->chase_frames=math_random_int_range(300,360)*2;
                if(object->next_seq!=((func_001163B0()&1)+2))anim_start_blended(object,(func_001163B0()&1)|2,0,10);
                moby_set_state(object,7,0);
            }
        } else if(object->state==6 && state->wake_mode==0 && object->behavior!=2) {
            if(object->next_seq!=9)anim_start_blended(object,9,0,10);
            moby_set_state(object,6,2);
        }
        break;
    case 7:
        switch(object->behavior) { case 0: {
            moby_step_at_own_position(object);
            if((object->anim_flags&2) && (unsigned)(object->seq-2)<2)state->delay=0;
            if(!state->delay) {
                state->delay=math_random_int_range(180,360);
                if(object->next_seq!=9)anim_start_blended(object,9,0,10);
                moby_set_state(object,7,1);
            }
        break; } case 1: {
            int moved;
            if(state->wander_frames) moved=crawler_move_toward_goal(object,720,180,720,12,0.1f,4,1);
            else moved=crawler_move_toward_goal(object,180,180,180,12,0.1f,4,1);
            if(moved&0x80) state->delay=0;
            if(!state->delay) {
                crawler_choose_goal(object);state->delay=math_random_int_range(20,60);
                if(object->next_seq!=(func_001163B0()&1))anim_start_blended(object,func_001163B0()&1,0,10);
                moby_set_state(object,7,0);
            }
        break; } }
        if(math_random_int_below(7))break;
        if(!state->alert_frames) {
            result=SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1);
            if(result==2 || g_hero.state.current==HERO_STATE_RIDE) {
                state->mood=2;
                if(!math_random_int_below(4)) {
                    if(object->next_seq!=6)anim_start_blended(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,8,1);
                }
                if(!state->chase_frames) {
                    if(object->next_seq!=(func_001163B0()&1))anim_start_blended(object,func_001163B0()&1,0,10);
                    moby_set_state(object,6,0);
                }
                break;
            }
        }
        if(!state->wander_frames && (vec_distance_xy(object->position,state->goal)<12 || state->alert_frames)) {
            qcopy_nc(state->point,state->goal);
            if(object->next_seq!=9)anim_start_blended(object,9,0,math_random_int_range(3,6));
            moby_set_state(object,8,0);state->stuck_count=0;
        }
        break;
    case 8: {
        int blocked=0;
        qcopy_nc(state->point,state->goal);
        switch(object->behavior) {
        case 0:
            if(crawler_move_toward_goal(object,360,180,180,16,0.2f,4,0.5f))(state->stuck_count)++;
            if(state->stuck_count>60) {
                if(vec_distance_xy(object->position,state->goal)<6 && FastDiffRots(object->rot[2],fast_arc_tan(state->goal[0]-object->position[0],state->goal[1]-object->position[1]))<1.5707964897155762f) {
                    if(object->next_seq!=6)anim_start_blended(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,8,1);
                } else { state->stuck_count=0; blocked=1; }
            }
            if(vec_distance_xy(object->position,state->goal)<4.2f) {
                if(FastDiffRots(object->rot[2],fast_arc_tan(state->goal[0]-object->position[0],state->goal[1]-object->position[1]))<1.5707964897155762f) {
                    if(object->next_seq!=6)anim_start_blended(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,8,1);
                }
            }
            if(!state->alert_frames) {
                if(blocked || SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1)==2) {
                    if(!state->chase_frames) {
                        state->delay=0;
                        if(object->next_seq!=(func_001163B0()&1))anim_start_blended(object,func_001163B0()&1,0,10);
                        moby_set_state(object,6,0);
                    } else {
                        crawler_move_toward_goal(object,360,180,180,16,0.2f,4,0.5f);
                        state->delay=0;state->wander_frames=math_random_int_range(90,180);
                        crawler_choose_goal(object);moby_set_state(object,7,0);
                    }
                    goto update_timers;
                }
            }
            if(state->alert_frames>0) {qcopy_nc(state->search_center,g_hero.motion.pos);qcopy_nc(state->goal,g_hero.motion.pos);state->goal[2]+=0.4f;}
            break;
        case 1:
            moby_step_at_own_position(object);
            if(object->seq==6 && (object->anim_flags&2)) {
                if(object->next_seq!=7)anim_start_blended(object,7,0,5);
                moby_set_state(object,8,2);
            }
            break;
        case 2:
            {u8 *hit=(u8 *)state->hit;
            if(hit)moby_step_at_own_position_factor(object,fast_arc_tan(*(float *)((u8 *)hit + 0x10)-object->position[0],*(float *)((u8 *)hit + 0x14)-object->position[1]));
            else moby_step_at_own_position_factor(object,fast_arc_tan(state->search_center[0]-object->position[0],state->search_center[1]-object->position[1]));}
            if(object->seq==7 && moby_get_anim_value(object)>24) {
                crawler_spawn_spit_effect(object);
                if(object->anim_flags&2) {
                    if(object->next_seq!=8)anim_start_blended(object,8,0,10);
                    moby_set_state(object,8,3);
                }
            }
            break;
        case 3:
            moby_step_at_own_position(object);
            if(object->anim_flags&2) {
                state->alert_frames=0;state->delay=0;state->chase_frames=0;state->stuck_count=0;
                state->wander_frames=math_random_int_range(90,180);moby_set_state(object,7,0);crawler_choose_goal(object);
            }
            break;
        }
        break;
    }
    case 9:
        (state->hit_frames)++; result=moby_dispatch_action_by_kind(object,&state->reaction.fade.timer);
        if(result&1)moby_set_state(object,11,-1);
        else if((result&2) || state->hit_frames>360) {
            state->hit_frames=0;state->reaction.phase=2;qzero_nc(state->move.velocity);state->delay=0;
            if(state->info.health<=0)moby_set_state(object,11,-1);
            else if(!coll_check_object_inside_polygon(object)) {
                if(object->next_seq!=9)anim_start_blended(object,9,0,10);
                moby_set_state(object,10,-1);
            } else {
                if(object->next_seq)anim_start_blended(object,0,0,10);
                moby_set_state(object,7,0);
            }
        }
        break;
    case 10:
        state->move.arrive_distance=0.1f;moby_l01_turn_toward_target(object,state->target_position);
        if(!(state->move.result&0x100))moby_set_state(object,7,0);
        break;
    case 11: {
        int index;
        u8 idx;
        part_spawn_sparks_around(object);part_spawn_yellow_spark_burst(object,g_str_effect_name);
        SpawnExplosionEffects(object,g_str_effect_name,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,1,0x810001);
        SetDeathBits(object,0,3);
        g_moby_spawn_state_flags_a.flags[object->uid]=object->mission+2;
        index=object->mission;
        if(index==0xFF || (idx=index, !(g_moby_state_flags[idx]&0x80) && (g_moby_group_flags[idx+(g_current_map_index<<4)]&0x80)))
            g_moby_spawn_state_flags_b.flags[object->uid]=object->mission+2;
        if((u16)object->uid&1) {
            u8 *flag=g_moby_nibble_table+((object->uid>>1)+(g_current_map_index<<10));
            if(((*flag>>4)&7)!=7)*flag+=0x10;
        } else {
            u8 *flag=g_moby_nibble_table+((object->uid>>1)+(g_current_map_index<<10));
            if((*flag&7)!=7)++*flag;
        }
        DeleteMoby(object);
        return;
    }
    }
    update_timers:
    crawler_tick_timers(object);
    if(object->position[0]<30 || object->position[0]>993 || object->position[1]<30 || object->position[1]>993 || object->position[2]<30 || object->position[2]>993)DeleteMoby(object);
}
