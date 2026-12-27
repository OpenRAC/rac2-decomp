#include "names.h"
#include "kill_counts.h"
#include "missions.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"

/* update_tabora_chase_enemy_ai_pal, the PAL copy of UpdateTaboraChaseEnemyAI: the same C, where nine math_random_int_range results take the 50 Hz
   scale, 0.0027222f becomes 0.00392f, 600 becomes 500 and the 360 limit becomes 300. */
#include "common.h"
#include "structs/path.h"
#include "structs/vector.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "game/math.h"
#include "structs/checkpoint.h"
#include "pvars/crawler.h"

extern CheckpointState g_level_state_l08;
extern CheckpointState g_level_checkpoint_l08;
extern void crawler_update_hits_aim_pal(void *), herd_animal_init_pal(void *), crawler_choose_goal(void *), crawler_tick_timers_pal(void *), crawler_spawn_spit_effect_pal(void *);
extern int moby_is_linked_running_l08(int),moby_is_linked_gone_2_l08(int),moby_is_linked_gone_l08(int),moby_is_linked_running_or_gone_l08(int);
extern void STUB_printf(void *,int,int),anim_start_blended_pal(void *,int,int,int);
extern int SelectNearestListedMoby(void *,void *,float,float,int,int,int,int);
extern int moby_step_at_own_position_pal(void *);
extern void part_spawn_radial_dust_puffs_pal(void *,void *,int,float,float,float,float,float,float);
extern int crawler_move_toward_goal_pal(void *,float,float,float,float,float,float,float);
extern int moby_turn_toward_target_l01_pal(void *,void *);
extern int moby_step_at_own_position_factor_pal(void *,float);
extern float FastDiffRots(float,float);
extern u8 g_str_debug_object_ids[];
extern CollisionHit g_collision_hit_l08;
extern LevelPath *g_paths_l08[];
extern void part_spawn_sparks_around(void *),part_spawn_yellow_spark_burst_pal(void *,void *);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void SetDeathBits_pal(void *,int,int);
extern Vec4 g_zero_vector_l08 MACRO_ADDR;
extern u8 g_mission_flags_l08[] MACRO_ADDR;
extern u8 g_saved_mission_flags[],g_moby_kill_counts[];
extern int g_current_map_index MACRO_ADDR;
/* Per-frame state machine of the Spitting Dune Crawler (moby class 2502): waits for its trigger, pops up, walks and chases the hero, spits, gets hurt and dies (PAL: 50 Hz timings). */
void update_tabora_chase_enemy_ai_pal(Moby *object)
{
    CrawlerVars *state=object->pvars;
    float old[4], delta[4];
    int ready, result;
    crawler_update_hits_aim_pal(object);
    switch(object->state) {
    case CRAWLER_STARTS:
        herd_animal_init_pal(object);
        if(!object || object->state==MOBY_FREE || object->state==MOBY_DELETED) return;
        break;
    case CRAWLER_WAITS: {
        int trigger;
        ready=0;
        switch(state->attack_kind) {
        case 0:
            if(!math_random_int_below(7))
                {trigger=SelectNearestListedMoby(object,state->search_center,(float)state->near_range,0,state->face_box_index_410,state->edge_box_index_418,state->near_group,-1)^2; goto trigger_test;}
            break;
        case 1:
            if(state->moby_index_400!=-1) ready=moby_is_linked_running_l08(state->moby_index_400)!=0;
            else {STUB_printf(g_str_debug_object_ids,object->oclass,object->uid); state->attack_kind=0;}
            break;
        case 2: trigger=object->command;goto trigger_test;
        case 3: ready=moby_is_linked_gone_2_l08(state->moby_index_468)!=0;break;
        case 4: ready=moby_is_linked_gone_l08(state->moby_index_400)!=0;break;
        case 5: trigger=moby_is_linked_running_or_gone_l08(state->handle);
        trigger_test: ready=trigger!=0;break;
        }
        if(object->command&2) ready=1;
        if(ready) {
            state->move.area_path=state->shape_index; object->collision=object->pclass->collision;
            object->update_dist=*(u8 *)((u8 *)state + 0x408); qzero_nc(state->move.velocity);
            state->delay=math_random_int_range(0,180); moby_set_state(object,CRAWLER_WAITS_TO_RISE,-1);
        }
        break;
    }
    case CRAWLER_WAITS_TO_RISE:
        if(fast_dec_word_timer(&state->delay)) {
            if(object->next_seq!=4) anim_start_blended_pal(object,4,0,10);
            object->in_view=1; object->flags&=~MOBY_HIDDEN;moby_set_state(object,CRAWLER_DIGS,0);
        }
        break;
    case CRAWLER_DIGS:
        if(moby_get_anim_value(object)<12.0f) {
            qcopy_nc(old,object->position); old[2]=state->ground_z;
            part_spawn_radial_dust_puffs_pal(object,old,3,1,1.5f,0.5f,0,0.1f,0.8f);
        }
        if(object->anim_flags&2) {
            switch(object->behavior) { case 0: {
                object->flags&=~MOBY_HIDDEN; object->in_view=1; object->flags|=MOBY_IS_TARGET;
                state->delay=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;crawler_choose_goal(object);
                if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
                moby_set_state(object,CRAWLER_WANDERS,1);
            break; } case 1: {
                object->flags&=0xEFFF;
                if(object->next_seq!=11) anim_start_blended_pal(object,11,0,10);
                state->delay=0; object->in_view=0; object->flags|=MOBY_HIDDEN;
                moby_set_state(object,CRAWLER_WAITS,-1);
            break; } }
        }
        break;
    case CRAWLER_LEAPS: {
        Moby *collision_moby;
        Moby *ground=(Moby *)object;
        qcopy_nc(old,object->position);FastVecAdd(object->position,object->position,state->reaction.velocity);
        state->reaction.velocity[2]-=0.00392f;object->position[2]+=1.5f;
        if(CollLine(old,object->position,0,object,0)) {
            Moby *hit_moby=(u8 *)g_collision_hit_l08.moby;
            if(hit_moby) {
                if(hit_moby->oclass==0x945 || hit_moby->oclass==MOBY_CLASS_SPITTING_DUNE_CRAWLER) goto no_ray_response;
            }
            FastVecSub(delta,old,g_collision_hit_l08.point.f);
            vec_scale_to_length(delta,delta,1.5f);FastVecAdd(object->position,object->position,delta);
        }
        no_ray_response:
        if(coll_test_point(object->position,0,object,1.5f)) {
            collision_moby=(u8 *)g_collision_hit_l08.moby;
            if(collision_moby) {
                if(collision_moby->oclass==0x945 || collision_moby->oclass==MOBY_CLASS_SPITTING_DUNE_CRAWLER) goto no_overlap_response;
            } else {
                if(object->position[2]<=state->ground_z+1.5f+0.1f && state->reaction.velocity[2]<0) {
                    ground->flags|=MOBY_IS_TARGET;
                    ground->collision=ground->pclass->collision;ground->in_view=1;ground->flags&=~MOBY_HIDDEN;
                    state->delay=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;crawler_choose_goal(object);
                    if(object->next_seq!=15) anim_start_blended_pal(object,15,0,5);
                    moby_set_state(object,CRAWLER_LANDS,-1);
                    goto no_overlap_response;
                }
            }
            qcopy_nc(object->position,g_collision_hit_l08.pushed.f);
            reflect_vector(state->reaction.velocity,state->reaction.velocity,g_collision_hit_l08.normal.f);
            FastVecScale(state->reaction.velocity,state->reaction.velocity,0.8f);
        }
        no_overlap_response:
        object->position[2]-=1.5f; state->reaction.velocity[2]-=0.00392f;
        if(object->position[2]<state->ground_z) object->position[2]=state->ground_z;
        break;
    }
    case CRAWLER_LANDS:
        moby_step_at_own_position_pal(object);
        if(object->anim_flags&2) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,2);
            moby_set_state(object,CRAWLER_WANDERS,1);
        }
        break;
    case CRAWLER_WANDERS:
        switch(object->behavior) {
        case 0:
            moby_step_at_own_position_pal(object);
            if(object->anim_flags&2) {
                if(!state->delay) {
                    state->delay=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;crawler_choose_goal(object);
                    if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
                    moby_set_state(object,CRAWLER_WANDERS,1);
                } else if(object->next_seq!=(rand()&1)) anim_start_blended_pal(object,rand()&1,0,10);
            }
            break;
        case 1:
            if((crawler_move_toward_goal_pal(object,120,360,90,8,0,2,1)&0x80)||!state->delay) {
                state->delay=((s32)(math_random_int_range(30,90)) * 5 + 2) / 6;
                if(object->next_seq!=(rand()&1)) anim_start_blended_pal(object,rand()&1,0,10);
                moby_set_state(object,CRAWLER_WANDERS,0);
            }
            break;
        case 2:
            qcopy_nc(state->point,state->target_position);
            if(crawler_move_toward_goal_pal(object,120,360,90,8,0,2,1)&0x80) {
                if(object->next_seq!=5) anim_start_blended_pal(object,5,0,10);
                moby_set_state(object,CRAWLER_DIGS,1);
            }
            break;
        }
        if(math_random_int_below(7)) break;
        if(state->chase_frames || SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1)!=2) {
            if(state->shape_index!=-1) {LevelPath *waypoint_list=g_paths_l08[state->shape_index];math_closest_point_on_polygon_edge(state->search_center,state->search_center,waypoint_list->points,waypoint_list->count);}
            if(state->wake_mode==3) {
                state->alert_frames=500;state->move.area_path=state->shape_index;state->wake_mode=1;
                qcopy_nc(state->point,state->goal);
                if(object->next_seq!=9)anim_start_blended_pal(object,9,0,math_random_int_range(3,6));
                moby_set_state(object,CRAWLER_ATTACKS,0);state->stuck_count=0;
                break;
            }
            if(!math_random_int_below(9)) {
                state->move.area_path=state->shape_index;state->chase_frames=(((s32)(math_random_int_range(300,360)) * 5 + 2) / 6)*2;
                if(object->next_seq!=((rand()&1)+2))anim_start_blended_pal(object,(rand()&1)|2,0,10);
                moby_set_state(object,CRAWLER_HUNTS,0);
            }
        } else if(object->state==CRAWLER_WANDERS && state->wake_mode==0 && object->behavior!=2) {
            if(object->next_seq!=9)anim_start_blended_pal(object,9,0,10);
            moby_set_state(object,CRAWLER_WANDERS,2);
        }
        break;
    case CRAWLER_HUNTS:
        switch(object->behavior) { case 0: {
            moby_step_at_own_position_pal(object);
            if((object->anim_flags&2) && (unsigned)(object->seq-2)<2)state->delay=0;
            if(!state->delay) {
                state->delay=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;
                if(object->next_seq!=9)anim_start_blended_pal(object,9,0,10);
                moby_set_state(object,CRAWLER_HUNTS,1);
            }
        break; } case 1: {
            int moved;
            if(state->wander_frames) moved=crawler_move_toward_goal_pal(object,720,180,720,12,0.1f,4,1);
            else moved=crawler_move_toward_goal_pal(object,180,180,180,12,0.1f,4,1);
            if(moved&0x80) state->delay=0;
            if(!state->delay) {
                crawler_choose_goal(object);state->delay=PAL_FRAMES(math_random_int_range(20,60));
                if(object->next_seq!=(rand()&1))anim_start_blended_pal(object,rand()&1,0,10);
                moby_set_state(object,CRAWLER_HUNTS,0);
            }
        break; } }
        if(math_random_int_below(7))break;
        if(!state->alert_frames) {
            result=SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1);
            if(result==2 || g_hero.state.current==HERO_STATE_RIDE) {
                state->mood=2;
                if(!math_random_int_below(4)) {
                    if(object->next_seq!=6)anim_start_blended_pal(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,CRAWLER_ATTACKS,1);
                }
                if(!state->chase_frames) {
                    if(object->next_seq!=(rand()&1))anim_start_blended_pal(object,rand()&1,0,10);
                    moby_set_state(object,CRAWLER_WANDERS,0);
                }
                break;
            }
        }
        if(!state->wander_frames && (vec_distance_xy(object->position,state->goal)<12 || state->alert_frames)) {
            qcopy_nc(state->point,state->goal);
            if(object->next_seq!=9)anim_start_blended_pal(object,9,0,math_random_int_range(3,6));
            moby_set_state(object,CRAWLER_ATTACKS,0);state->stuck_count=0;
        }
        break;
    case CRAWLER_ATTACKS: {
        int blocked=0;
        qcopy_nc(state->point,state->goal);
        switch(object->behavior) {
        case 0:
            if(crawler_move_toward_goal_pal(object,360,180,180,16,0.2f,4,0.5f))(state->stuck_count)++;
            if(state->stuck_count>60) {
                if(vec_distance_xy(object->position,state->goal)<6 && FastDiffRots(object->rot[2],fast_arc_tan(state->goal[0]-object->position[0],state->goal[1]-object->position[1]))<1.5707965f) {
                    if(object->next_seq!=6)anim_start_blended_pal(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,CRAWLER_ATTACKS,1);
                } else { state->stuck_count=0; blocked=1; }
            }
            if(vec_distance_xy(object->position,state->goal)<4.2f) {
                if(FastDiffRots(object->rot[2],fast_arc_tan(state->goal[0]-object->position[0],state->goal[1]-object->position[1]))<1.5707965f) {
                    if(object->next_seq!=6)anim_start_blended_pal(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,CRAWLER_ATTACKS,1);
                }
            }
            if(!state->alert_frames) {
                if(blocked || SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1)==2) {
                    if(!state->chase_frames) {
                        state->delay=0;
                        if(object->next_seq!=(rand()&1))anim_start_blended_pal(object,rand()&1,0,10);
                        moby_set_state(object,CRAWLER_WANDERS,0);
                    } else {
                        crawler_move_toward_goal_pal(object,360,180,180,16,0.2f,4,0.5f);
                        state->delay=0;state->wander_frames=((s32)(math_random_int_range(90,180)) * 5 + 2) / 6;
                        crawler_choose_goal(object);moby_set_state(object,CRAWLER_HUNTS,0);
                    }
                    break;
                }
            }
            if(state->alert_frames>0) {qcopy_nc(state->search_center,g_hero.motion.pos);qcopy_nc(state->goal,g_hero.motion.pos);state->goal[2]+=0.4f;}
            break;
        case 1:
            moby_step_at_own_position_pal(object);
            if(object->seq==6 && (object->anim_flags&2)) {
                if(object->next_seq!=7)anim_start_blended_pal(object,7,0,5);
                moby_set_state(object,CRAWLER_ATTACKS,2);
            }
            break;
        case 2:
            {u8 *hit=*(u8 * *)&state->hit;
            if(hit)moby_step_at_own_position_factor_pal(object,fast_arc_tan(*(float *)((u8 *)hit + 0x10)-object->position[0],*(float *)((u8 *)hit + 0x14)-object->position[1]));
            else moby_step_at_own_position_factor_pal(object,fast_arc_tan(state->search_center[0]-object->position[0],state->search_center[1]-object->position[1]));}
            if(object->seq==7 && moby_get_anim_value(object)>24) {
                crawler_spawn_spit_effect_pal(object);
                if(object->anim_flags&2) {
                    if(object->next_seq!=8)anim_start_blended_pal(object,8,0,10);
                    moby_set_state(object,CRAWLER_ATTACKS,3);
                }
            }
            break;
        case 3:
            moby_step_at_own_position_pal(object);
            if(object->anim_flags&2) {
                state->alert_frames=0;state->delay=0;state->chase_frames=0;state->stuck_count=0;
                state->wander_frames=((s32)(math_random_int_range(90,180)) * 5 + 2) / 6;moby_set_state(object,CRAWLER_HUNTS,0);crawler_choose_goal(object);
            }
            break;
        }
        break;
    }
    case CRAWLER_IS_HIT:
        (state->hit_frames)++; result=moby_update_hit_reaction(object,(u8 *)state+0x50);
        if(result&1)moby_set_state(object,CRAWLER_DIES,-1);
        else if((result&2) || state->hit_frames>300) {
            state->hit_frames=0;state->reaction.phase=2;qzero_nc(state->move.velocity);state->delay=0;
            if(state->info.health<=0)moby_set_state(object,CRAWLER_DIES,-1);
            else if(!coll_check_object_inside_polygon(object)) {
                if(object->next_seq!=9)anim_start_blended_pal(object,9,0,10);
                moby_set_state(object,CRAWLER_TURNS_BACK,-1);
            } else {
                if(object->next_seq)anim_start_blended_pal(object,0,0,10);
                moby_set_state(object,CRAWLER_HUNTS,0);
            }
        }
        break;
    case CRAWLER_TURNS_BACK:
        state->move.arrive_distance=0.1f;moby_turn_toward_target_l01_pal(object,state->target_position);
        if(!(state->move.result&0x100))moby_set_state(object,CRAWLER_HUNTS,0);
        break;
    case CRAWLER_DIES: {
        int index;
        u8 idx;
        part_spawn_sparks_around(object);part_spawn_yellow_spark_burst_pal(object,&g_zero_vector_l08);
        SpawnExplosionEffects_pal(object,&g_zero_vector_l08,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,1,0x810001);
        SetDeathBits_pal(object,0,3);
        g_level_state_l08.mobys.gone[object->uid]=object->mission+2;
        index=object->mission;
        if(index==0xFF || (idx=index, !(g_mission_flags_l08[idx]&0x80) && MISSION_IS_DONE(idx)))
            g_level_checkpoint_l08.mobys.gone[object->uid]=object->mission+2;
        if((u16)object->uid&1) {
            u8 *flag=&KILL_COUNT_BYTE(object->uid);
            if(((*flag>>4)&7)!=7)*flag+=0x10;
        } else {
            u8 *flag=&KILL_COUNT_BYTE(object->uid);
            if((*flag&7)!=7)++*flag;
        }
        DeleteMoby(object);
        return;
    }
    }
    crawler_tick_timers_pal(object);
    if(object->position[0]<30 || object->position[0]>993 || object->position[1]<30 || object->position[1]>993 || object->position[2]<30 || object->position[2]>993)DeleteMoby(object);
}
