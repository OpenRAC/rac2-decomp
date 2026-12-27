#include "common.h"
#include "kill_counts.h"
#include "missions.h"
#include "pvars/crawler.h"
#include "structs/path.h"
#include "structs/vector.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/animation.h"

extern CheckpointState g_level_state_l08;
extern CheckpointState g_level_checkpoint_l08;
/* UpdateTaboraChaseEnemyAI_us2, the USA v2.00 copy of UpdateTaboraChaseEnemyAI: the same C, where case 11 passes
   B(state,0x40C)==2?0x1000:0 instead of 0 as the second argument of the call, and that callee is
   this release's own SetDeathBits_us2 (v1.01 SetDeathBits, 1856 -> 1880 bytes). */
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} UpdateTaboraChaseEnemyAIHit;

extern void crawler_update_hits_aim(void *), herd_animal_init(void *), crawler_choose_goal(void *), crawler_tick_timers(void *), crawler_spawn_spit_effect(void *);
extern int moby_is_linked_running_l08(int),moby_is_linked_gone_2_l08(int),moby_is_linked_gone_l08(int),moby_is_linked_running_or_gone_l08(int);
extern void STUB_printf(void *,int,int);
extern int SelectNearestListedMoby(void *,void *,float,float,int,int,int,int);
extern int crawler_move_toward_goal(void *,float,float,float,float,float,float,float);
extern float FastDiffRots(float,float);
extern u8 g_str_debug_object_ids[];
extern CollisionHit g_collision_hit_l08;
extern LevelPath *g_paths_l08[];
extern void part_spawn_sparks_around(void *),part_spawn_yellow_spark_burst(void *,void *);
extern void SetDeathBits_us2(void *,int,int);
extern Vec4 g_zero_vector_l08 MACRO_ADDR;
extern u8 g_mission_flags_l08[] MACRO_ADDR;
extern u8 g_saved_mission_flags[],g_moby_kill_counts[];
extern int g_current_map_index MACRO_ADDR;
/* Per-frame state machine of the Spitting Dune Crawler (moby class 2502): waits for its trigger, pops up, walks and chases the hero, spits, gets hurt and dies (USA v2.00). */
void UpdateTaboraChaseEnemyAI_us2(Moby *object)
{
    CrawlerVars *state=object->pvars;
    float old[4], delta[4];
    int ready, result;
    crawler_update_hits_aim(object);
    switch(object->state) {
    case CRAWLER_STARTS:
        herd_animal_init(object);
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
            object->update_dist=state->near_range; qzero_nc(state->move.velocity);
            state->delay=math_random_int_range(0,180); moby_set_state(object,CRAWLER_WAITS_TO_RISE,-1);
        }
        break;
    }
    case CRAWLER_WAITS_TO_RISE:
        if(fast_dec_word_timer(&state->delay)) {
            if(object->next_seq!=4) anim_start_blended(object,4,0,10);
            object->in_view=1; object->flags&=~MOBY_HIDDEN;moby_set_state(object,CRAWLER_DIGS,0);
        }
        break;
    case CRAWLER_DIGS:
        if(moby_get_anim_value(object)<12.0f) {
            qcopy_nc(old,object->position); old[2]=state->ground_z;
            part_spawn_radial_dust_puffs(object,old,3,1,1.5f,0.5f,0,0.1f,0.8f);
        }
        if(object->anim_flags&2) {
            switch(object->behavior) { case 0: {
                object->flags&=~MOBY_HIDDEN; object->in_view=1; object->flags|=MOBY_IS_TARGET;
                state->delay=math_random_int_range(180,360);crawler_choose_goal(object);
                if(object->next_seq!=9) anim_start_blended(object,9,0,10);
                moby_set_state(object,CRAWLER_WANDERS,1);
            break; } case 1: {
                object->flags&=~MOBY_IS_TARGET;
                if(object->next_seq!=11) anim_start_blended(object,11,0,10);
                state->delay=0; object->in_view=0; object->flags|=MOBY_HIDDEN;
                moby_set_state(object,CRAWLER_WAITS,-1);
            break; } }
        }
        break;
    case CRAWLER_LEAPS: {
        Moby *collisionMoby;
        Moby *ground=(Moby *)object;
        qcopy_nc(old,object->position);FastVecAdd(object->position,object->position,state->reaction.velocity);
        state->reaction.velocity[2]-=PER_SEC_SQ(9.8f);object->position[2]+=1.5f;
        if(CollLine(old,object->position,0,object,0)) {
            Moby *hitMoby=(u8 *)g_collision_hit_l08.moby;
            if(hitMoby) {
                if(hitMoby->oclass==0x945 /* moby class 2373 */ || hitMoby->oclass==MOBY_CLASS_SPITTING_DUNE_CRAWLER) goto no_ray_response;
            }
            FastVecSub(delta,old,g_collision_hit_l08.point.f);
            vec_scale_to_length(delta,delta,1.5f);FastVecAdd(object->position,object->position,delta);
        }
        no_ray_response:
        if(coll_test_point(object->position,0,object,1.5f)) {
            collisionMoby=(u8 *)g_collision_hit_l08.moby;
            if(collisionMoby) {
                if(collisionMoby->oclass==0x945 /* moby class 2373 */ || collisionMoby->oclass==MOBY_CLASS_SPITTING_DUNE_CRAWLER) goto no_overlap_response;
            } else {
                if(object->position[2]<=state->ground_z+1.5f+0.1f && state->reaction.velocity[2]<0) {
                    ground->flags|=MOBY_IS_TARGET;
                    ground->collision=ground->pclass->collision;ground->in_view=1;ground->flags&=~MOBY_HIDDEN;
                    state->delay=math_random_int_range(180,360);crawler_choose_goal(object);
                    if(object->next_seq!=15) anim_start_blended(object,15,0,5);
                    moby_set_state(object,CRAWLER_LANDS,-1);
                    goto no_overlap_response;
                }
            }
            qcopy_nc(object->position,g_collision_hit_l08.pushed.f);
            reflect_vector(state->reaction.velocity,state->reaction.velocity,g_collision_hit_l08.normal.f);
            FastVecScale(state->reaction.velocity,state->reaction.velocity,0.8f);
        }
        no_overlap_response:
        object->position[2]-=1.5f; state->reaction.velocity[2]-=PER_SEC_SQ(9.8f);
        if(object->position[2]<state->ground_z) object->position[2]=state->ground_z;
        break;
    }
    case CRAWLER_LANDS:
        moby_step_at_own_position(object);
        if(object->anim_flags&2) {
            if(object->next_seq!=9) anim_start_blended(object,9,0,2);
            moby_set_state(object,CRAWLER_WANDERS,1);
        }
        break;
    case CRAWLER_WANDERS:
        switch(object->behavior) {
        case 0:
            moby_step_at_own_position(object);
            if(object->anim_flags&2) {
                if(!state->delay) {
                    state->delay=math_random_int_range(180,360);crawler_choose_goal(object);
                    if(object->next_seq!=9) anim_start_blended(object,9,0,10);
                    moby_set_state(object,CRAWLER_WANDERS,1);
                } else if(object->next_seq!=(rand()&1)) anim_start_blended(object,rand()&1,0,10);
            }
            break;
        case 1:
            if((crawler_move_toward_goal(object,120,360,90,8,0,2,1)&0x80)||!state->delay) {
                state->delay=math_random_int_range(30,90);
                if(object->next_seq!=(rand()&1)) anim_start_blended(object,rand()&1,0,10);
                moby_set_state(object,CRAWLER_WANDERS,0);
            }
            break;
        case 2:
            qcopy_nc(state->point,state->target_position);
            if(crawler_move_toward_goal(object,120,360,90,8,0,2,1)&0x80) {
                if(object->next_seq!=5) anim_start_blended(object,5,0,10);
                moby_set_state(object,CRAWLER_DIGS,1);
            }
            break;
        }
        if(math_random_int_below(7)) break;
        if(state->chase_frames || SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1)!=2) {
            if(state->shape_index!=-1) {LevelPath *waypoint_list=g_paths_l08[state->shape_index];math_closest_point_on_polygon_edge(state->search_center,state->search_center,waypoint_list->points,waypoint_list->count);}
            if(state->wake_mode==3) {
                state->alert_frames=600;state->move.area_path=state->shape_index;state->wake_mode=1;
                qcopy_nc(state->point,state->goal);
                if(object->next_seq!=9)anim_start_blended(object,9,0,math_random_int_range(3,6));
                moby_set_state(object,CRAWLER_ATTACKS,0);state->stuck_count=0;
                break;
            }
            if(!math_random_int_below(9)) {
                state->move.area_path=state->shape_index;state->chase_frames=math_random_int_range(300,360)*2;
                if(object->next_seq!=((rand()&1)+2))anim_start_blended(object,(rand()&1)|2,0,10);
                moby_set_state(object,CRAWLER_HUNTS,0);
            }
        } else if(object->state==CRAWLER_WANDERS && state->wake_mode==0 && object->behavior!=2) {
            if(object->next_seq!=9)anim_start_blended(object,9,0,10);
            moby_set_state(object,CRAWLER_WANDERS,2);
        }
        break;
    case CRAWLER_HUNTS:
        switch(object->behavior) { case 0: {
            moby_step_at_own_position(object);
            if((object->anim_flags&2) && (unsigned)(object->seq-2)<2)state->delay=0;
            if(!state->delay) {
                state->delay=math_random_int_range(180,360);
                if(object->next_seq!=9)anim_start_blended(object,9,0,10);
                moby_set_state(object,CRAWLER_HUNTS,1);
            }
        break; } case 1: {
            int moved;
            if(state->wander_frames) moved=crawler_move_toward_goal(object,720,180,720,12,0.1f,4,1);
            else moved=crawler_move_toward_goal(object,180,180,180,12,0.1f,4,1);
            if(moved&0x80) state->delay=0;
            if(!state->delay) {
                crawler_choose_goal(object);state->delay=math_random_int_range(20,60);
                if(object->next_seq!=(rand()&1))anim_start_blended(object,rand()&1,0,10);
                moby_set_state(object,CRAWLER_HUNTS,0);
            }
        break; } }
        if(math_random_int_below(7))break;
        if(!state->alert_frames) {
            result=SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1);
            if(result==2 || g_hero.state.current==HERO_STATE_RIDE) {
                state->mood=2;
                if(!math_random_int_below(4)) {
                    if(object->next_seq!=6)anim_start_blended(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,CRAWLER_ATTACKS,1);
                }
                if(!state->chase_frames) {
                    if(object->next_seq!=(rand()&1))anim_start_blended(object,rand()&1,0,10);
                    moby_set_state(object,CRAWLER_WANDERS,0);
                }
                break;
            }
        }
        if(!state->wander_frames && (vec_distance_xy(object->position,state->goal)<12 || state->alert_frames)) {
            qcopy_nc(state->point,state->goal);
            if(object->next_seq!=9)anim_start_blended(object,9,0,math_random_int_range(3,6));
            moby_set_state(object,CRAWLER_ATTACKS,0);state->stuck_count=0;
        }
        break;
    case CRAWLER_ATTACKS: {
        int blocked=0;
        qcopy_nc(state->point,state->goal);
        switch(object->behavior) {
        case 0:
            if(crawler_move_toward_goal(object,360,180,180,16,0.2f,4,0.5f))state->stuck_count++;
            if(state->stuck_count>60) {
                if(vec_distance_xy(object->position,state->goal)<6 && FastDiffRots(object->rot[2],fast_arc_tan(state->goal[0]-object->position[0],state->goal[1]-object->position[1]))<DEG(90)) {
                    if(object->next_seq!=6)anim_start_blended(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,CRAWLER_ATTACKS,1);
                } else { state->stuck_count=0; blocked=1; }
            }
            if(vec_distance_xy(object->position,state->goal)<4.2f) {
                if(FastDiffRots(object->rot[2],fast_arc_tan(state->goal[0]-object->position[0],state->goal[1]-object->position[1]))<DEG(90)) {
                    if(object->next_seq!=6)anim_start_blended(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,CRAWLER_ATTACKS,1);
                }
            }
            if(!state->alert_frames) {
                if(blocked || SelectNearestListedMoby(object,state->search_center,(float)object->draw_dist,(float)state->far_range,state->face_box_index_41C,state->edge_box_index_424,state->far_group,-1)==2) {
                    if(!state->chase_frames) {
                        state->delay=0;
                        if(object->next_seq!=(rand()&1))anim_start_blended(object,rand()&1,0,10);
                        moby_set_state(object,CRAWLER_WANDERS,0);
                    } else {
                        crawler_move_toward_goal(object,360,180,180,16,0.2f,4,0.5f);
                        state->delay=0;state->wander_frames=math_random_int_range(90,180);
                        crawler_choose_goal(object);moby_set_state(object,CRAWLER_HUNTS,0);
                    }
                    break;
                }
            }
            if(state->alert_frames>0) {qcopy_nc(state->search_center,g_hero.motion.pos);qcopy_nc(state->goal,g_hero.motion.pos);state->goal[2]+=0.4f;}
            break;
        case 1:
            moby_step_at_own_position(object);
            if(object->seq==6 && (object->anim_flags&2)) {
                if(object->next_seq!=7)anim_start_blended(object,7,0,5);
                moby_set_state(object,CRAWLER_ATTACKS,2);
            }
            break;
        case 2:
            {UpdateTaboraChaseEnemyAIHit *hit=(u8 *)state->hit;
            if(hit)moby_step_at_own_position_factor(object,fast_arc_tan(hit->unk_10-object->position[0],hit->unk_14-object->position[1]));
            else moby_step_at_own_position_factor(object,fast_arc_tan(state->search_center[0]-object->position[0],state->search_center[1]-object->position[1]));}
            if(object->seq==7 && moby_get_anim_value(object)>24) {
                crawler_spawn_spit_effect(object);
                if(object->anim_flags&2) {
                    if(object->next_seq!=8)anim_start_blended(object,8,0,10);
                    moby_set_state(object,CRAWLER_ATTACKS,3);
                }
            }
            break;
        case 3:
            moby_step_at_own_position(object);
            if(object->anim_flags&2) {
                state->alert_frames=0;state->delay=0;state->chase_frames=0;state->stuck_count=0;
                state->wander_frames=math_random_int_range(90,180);moby_set_state(object,CRAWLER_HUNTS,0);crawler_choose_goal(object);
            }
            break;
        }
        break;
    }
    case CRAWLER_IS_HIT:
        state->hit_frames++; result=moby_update_hit_reaction(object,&state->reaction.fade.timer);
        if(result&1)moby_set_state(object,CRAWLER_DIES,-1);
        else if((result&2) || state->hit_frames>360) {
            state->hit_frames=0;state->reaction.phase=2;qzero_nc(state->move.velocity);state->delay=0;
            if(state->info.health<=0)moby_set_state(object,CRAWLER_DIES,-1);
            else if(!coll_check_object_inside_polygon(object)) {
                if(object->next_seq!=9)anim_start_blended(object,9,0,10);
                moby_set_state(object,CRAWLER_TURNS_BACK,-1);
            } else {
                if(object->next_seq)anim_start_blended(object,0,0,10);
                moby_set_state(object,CRAWLER_HUNTS,0);
            }
        }
        break;
    case CRAWLER_TURNS_BACK:
        state->move.arrive_distance=0.1f;moby_turn_toward_target_l01(object,state->target_position);
        if(!(state->move.result&0x100))moby_set_state(object,CRAWLER_HUNTS,0);
        break;
    case CRAWLER_DIES: {
        int index;
        u8 idx;
        part_spawn_sparks_around(object);part_spawn_yellow_spark_burst(object,&g_zero_vector_l08);
        SpawnExplosionEffects(object,&g_zero_vector_l08,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,1,0x810001);
        SetDeathBits_us2(object,state->wake_mode==2?0x1000:0,3);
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
    crawler_tick_timers(object);
    if(object->position[0]<30 || object->position[0]>993 || object->position[1]<30 || object->position[1]>993 || object->position[2]<30 || object->position[2]>993)DeleteMoby(object);
}
