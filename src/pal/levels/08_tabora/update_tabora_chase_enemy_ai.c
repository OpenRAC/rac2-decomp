/* func_PAL_L08_003DE160, the PAL copy of func_L08_003D9F68: the same C, where nine func_002A7820 results take the 50 Hz
   scale, 0.0027222f becomes 0.00392f, 600 becomes 500 and the 360 limit becomes 300. */
#include "common.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/moby.h"
extern void crawler_update_hits_aim_pal(void *), herd_animal_init_pal(void *), crawler_choose_goal(void *), crawler_tick_timers_pal(void *), crawler_spawn_spit_effect_pal(void *);
extern int math_random_int_below(int),math_random_int_range(int,int),func_001163B0(void);
extern int moby_l08_is_linked_running(int),moby_l08_is_linked_gone_2(int),moby_l08_is_linked_gone(int),moby_l08_is_linked_running_or_gone(int);
extern void STUB_printf(void *,int,int),anim_start_blended_pal(void *,int,int,int),moby_set_state(void *,int,int);
extern int SelectNearestListedMoby(void *,void *,float,float,int,int,int,int);
extern int fast_dec_word_timer(void *);
extern int moby_step_at_own_position_pal(void *);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void part_spawn_radial_dust_puffs_pal(void *,void *,int,float,float,float,float,float,float);
extern int crawler_move_toward_goal_pal(void *,float,float,float,float,float,float,float);
extern int coll_check_object_inside_polygon(void *),moby_dispatch_action_by_kind(void *,void *);
extern int moby_l01_turn_toward_target_pal(void *,void *);
extern int moby_step_at_own_position_factor_pal(void *,float);
extern void FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *),vec_scale_to_length(void *,void *,float);
extern int CollLine(void *,void *,int,void *,int),coll_test_point(void *,int,void *,float);
extern void reflect_vector(void *,void *,void *),FastVecScale(void *,void *,float);
extern float vec_distance_xy(void *,void *),fast_arc_tan(float,float),FastDiffRots(float,float);
extern s32 math_closest_point_on_polygon_edge(void *,void *,void *,int);
extern u8 g_str_debug_object_ids[];
extern CollisionHit g_collision_l08_result;
extern u8 *g_path_list_table[];
extern void part_spawn_sparks_around(void *),part_spawn_yellow_spark_burst_pal(void *,void *);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void SetDeathBits_pal(void *,int,int);
extern u8 g_str_effect_name[] MACRO_ADDR;
typedef struct { u8 pad[0x464]; u8 flags[0]; } MobyFlags;
extern MobyFlags g_moby_spawn_state_flags_a, g_moby_spawn_state_flags_b;
extern u8 g_moby_state_flags[] MACRO_ADDR;
extern u8 g_moby_group_flags[],g_moby_nibble_table[];
extern int g_current_map_index MACRO_ADDR;
/* Per-frame state machine of the Spitting Dune Crawler (moby class 2502): waits for its trigger, pops up, walks and chases the hero, spits, gets hurt and dies (PAL: 50 Hz timings). */
void update_tabora_chase_enemy_ai_pal(Moby *object)
{
    u8 *state=object->pvars;
    float old[4], delta[4];
    int ready, result;
    crawler_update_hits_aim_pal(object);
    switch(object->state) {
    case 0:
        herd_animal_init_pal(object);
        if(!object || object->state==0xFE || object->state==0xFD) return;
        break;
    case 1: {
        int trigger;
        ready=0;
        switch(*(u8 *)((u8 *)state + 0x40D)) {
        case 0:
            if(!math_random_int_below(7))
                {trigger=SelectNearestListedMoby(object,state+0x210,(float)*(s16 *)((u8 *)state + 0x408),0,*(int *)((u8 *)state + 0x410),*(int *)((u8 *)state + 0x418),*(int *)((u8 *)state + 0x414),-1)^2; goto trigger_test;}
            break;
        case 1:
            if(*(int *)((u8 *)state + 0x400)!=-1) ready=moby_l08_is_linked_running(*(int *)((u8 *)state + 0x400))!=0;
            else {STUB_printf(g_str_debug_object_ids,object->oclass,object->uid); *(u8 *)((u8 *)state + 0x40D)=0;}
            break;
        case 2: trigger=object->unk_BC;goto trigger_test;
        case 3: ready=moby_l08_is_linked_gone_2(*(int *)((u8 *)state + 0x468))!=0;break;
        case 4: ready=moby_l08_is_linked_gone(*(int *)((u8 *)state + 0x400))!=0;break;
        case 5: trigger=moby_l08_is_linked_running_or_gone(*(int *)((u8 *)state + 0x404));
        trigger_test: ready=trigger!=0;break;
        }
        if(object->unk_BC&2) ready=1;
        if(ready) {
            *(int *)((u8 *)state + 0x15C)=*(int *)((u8 *)state + 0x428); object->collision=*(int *)((u8 *)(u8 *)object->pclass + 0x10);
            object->update_dist=*(u8 *)((u8 *)state + 0x408); qzero_nc(state+0x1C0);
            *(int *)((u8 *)state + 0x440)=math_random_int_range(0,180); moby_set_state(object,3,-1);
        }
        break;
    }
    case 3:
        if(fast_dec_word_timer(state+0x440)) {
            if(object->next_seq!=4) anim_start_blended_pal(object,4,0,10);
            object->in_view=1; object->flags&=0xFFFE;moby_set_state(object,2,0);
        }
        break;
    case 2:
        if(moby_get_anim_value(object)<12.0f) {
            qcopy_nc(old,object->position); old[2]=*(float *)((u8 *)state + 0x434);
            part_spawn_radial_dust_puffs_pal(object,old,3,1,1.5f,0.5f,0,0.1f,0.8f);
        }
        if(object->anim_flags&2) {
            switch(object->behavior) { case 0: {
                object->flags&=0xFFFE; object->in_view=1; object->flags|=0x1000;
                *(int *)((u8 *)state + 0x440)=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;crawler_choose_goal(object);
                if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
                moby_set_state(object,6,1);
            break; } case 1: {
                object->flags&=0xEFFF;
                if(object->next_seq!=11) anim_start_blended_pal(object,11,0,10);
                *(int *)((u8 *)state + 0x440)=0; object->in_view=0; object->flags|=1;
                moby_set_state(object,1,-1);
            break; } }
        }
        break;
    case 4: {
        u8 *collision_moby;
        Moby *ground=(Moby *)object;
        qcopy_nc(old,object->position);FastVecAdd(object->position,object->position,state+0xD0);
        *(float *)((u8 *)state + 0xD8)-=0.00392f;object->position[2]+=1.5f;
        if(CollLine(old,object->position,0,object,0)) {
            u8 *hit_moby=(u8 *)g_collision_l08_result.moby;
            if(hit_moby) {
                if(*(s16 *)((u8 *)hit_moby + 0xAA)==0x945 || *(s16 *)((u8 *)hit_moby + 0xAA)==0x9C6) goto no_ray_response;
            }
            FastVecSub(delta,old,g_collision_l08_result.point.f);
            vec_scale_to_length(delta,delta,1.5f);FastVecAdd(object->position,object->position,delta);
        }
        no_ray_response:
        if(coll_test_point(object->position,0,object,1.5f)) {
            collision_moby=(u8 *)g_collision_l08_result.moby;
            if(collision_moby) {
                if(*(s16 *)((u8 *)collision_moby + 0xAA)==0x945 || *(s16 *)((u8 *)collision_moby + 0xAA)==0x9C6) goto no_overlap_response;
            } else {
                if(object->position[2]<=*(float *)((u8 *)state + 0x434)+1.5f+0.1f && *(float *)((u8 *)state + 0xD8)<0) {
                    ground->flags|=0x1000;
                    ground->collision=*(int *)((u8 *)((u8 *)ground->pclass) + 0x10);ground->in_view=1;ground->flags&=0xFFFE;
                    *(int *)((u8 *)state + 0x440)=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;crawler_choose_goal(object);
                    if(object->next_seq!=15) anim_start_blended_pal(object,15,0,5);
                    moby_set_state(object,5,-1);
                    goto no_overlap_response;
                }
            }
            qcopy_nc(object->position,g_collision_l08_result.pushed.f);
            reflect_vector(state+0xD0,state+0xD0,g_collision_l08_result.normal.f);
            FastVecScale(state+0xD0,state+0xD0,0.8f);
        }
        no_overlap_response:
        object->position[2]-=1.5f; *(float *)((u8 *)state + 0xD8)-=0.00392f;
        if(object->position[2]<*(float *)((u8 *)state + 0x434)) object->position[2]=*(float *)((u8 *)state + 0x434);
        break;
    }
    case 5:
        moby_step_at_own_position_pal(object);
        if(object->anim_flags&2) {
            if(object->next_seq!=9) anim_start_blended_pal(object,9,0,2);
            moby_set_state(object,6,1);
        }
        break;
    case 6:
        switch(object->behavior) {
        case 0:
            moby_step_at_own_position_pal(object);
            if(object->anim_flags&2) {
                if(!*(int *)((u8 *)state + 0x440)) {
                    *(int *)((u8 *)state + 0x440)=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;crawler_choose_goal(object);
                    if(object->next_seq!=9) anim_start_blended_pal(object,9,0,10);
                    moby_set_state(object,6,1);
                } else if(object->next_seq!=(func_001163B0()&1)) anim_start_blended_pal(object,func_001163B0()&1,0,10);
            }
            break;
        case 1:
            if((crawler_move_toward_goal_pal(object,120,360,90,8,0,2,1)&0x80)||!*(int *)((u8 *)state + 0x440)) {
                *(int *)((u8 *)state + 0x440)=((s32)(math_random_int_range(30,90)) * 5 + 2) / 6;
                if(object->next_seq!=(func_001163B0()&1)) anim_start_blended_pal(object,func_001163B0()&1,0,10);
                moby_set_state(object,6,0);
            }
            break;
        case 2:
            qcopy_nc(state+0x3F0,state+0x3E0);
            if(crawler_move_toward_goal_pal(object,120,360,90,8,0,2,1)&0x80) {
                if(object->next_seq!=5) anim_start_blended_pal(object,5,0,10);
                moby_set_state(object,2,1);
            }
            break;
        }
        if(math_random_int_below(7)) break;
        if(*(int *)((u8 *)state + 0x448) || SelectNearestListedMoby(object,state+0x210,(float)object->draw_dist,(float)*(s16 *)((u8 *)state + 0x40E),*(int *)((u8 *)state + 0x41C),*(int *)((u8 *)state + 0x424),*(int *)((u8 *)state + 0x420),-1)!=2) {
            if(*(int *)((u8 *)state + 0x428)!=-1) {u8 *e=g_path_list_table[*(int *)((u8 *)state + 0x428)];math_closest_point_on_polygon_edge(state+0x210,state+0x210,e+0x10,*(int *)((u8 *)e + 0));}
            if(*(u8 *)((u8 *)state + 0x40C)==3) {
                *(int *)((u8 *)state + 0x48C)=500;*(int *)((u8 *)state + 0x15C)=*(int *)((u8 *)state + 0x428);*(u8 *)((u8 *)state + 0x40C)=1;
                qcopy_nc(state+0x3F0,state+0x230);
                if(object->next_seq!=9)anim_start_blended_pal(object,9,0,math_random_int_range(3,6));
                moby_set_state(object,8,0);*(int *)((u8 *)state + 0x480)=0;
                break;
            }
            if(!math_random_int_below(9)) {
                *(int *)((u8 *)state + 0x15C)=*(int *)((u8 *)state + 0x428);*(int *)((u8 *)state + 0x448)=(((s32)(math_random_int_range(300,360)) * 5 + 2) / 6)*2;
                if(object->next_seq!=((func_001163B0()&1)+2))anim_start_blended_pal(object,(func_001163B0()&1)|2,0,10);
                moby_set_state(object,7,0);
            }
        } else if(object->state==6 && *(u8 *)((u8 *)state + 0x40C)==0 && object->behavior!=2) {
            if(object->next_seq!=9)anim_start_blended_pal(object,9,0,10);
            moby_set_state(object,6,2);
        }
        break;
    case 7:
        switch(object->behavior) { case 0: {
            moby_step_at_own_position_pal(object);
            if((object->anim_flags&2) && (unsigned)(object->seq-2)<2)*(int *)((u8 *)state + 0x440)=0;
            if(!*(int *)((u8 *)state + 0x440)) {
                *(int *)((u8 *)state + 0x440)=((s32)(math_random_int_range(180,360)) * 5 + 2) / 6;
                if(object->next_seq!=9)anim_start_blended_pal(object,9,0,10);
                moby_set_state(object,7,1);
            }
        break; } case 1: {
            int moved;
            if(*(int *)((u8 *)state + 0x44C)) moved=crawler_move_toward_goal_pal(object,720,180,720,12,0.1f,4,1);
            else moved=crawler_move_toward_goal_pal(object,180,180,180,12,0.1f,4,1);
            if(moved&0x80) *(int *)((u8 *)state + 0x440)=0;
            if(!*(int *)((u8 *)state + 0x440)) {
                crawler_choose_goal(object);*(int *)((u8 *)state + 0x440)=((s32)(math_random_int_range(20,60)) * 5 + 2) / 6;
                if(object->next_seq!=(func_001163B0()&1))anim_start_blended_pal(object,func_001163B0()&1,0,10);
                moby_set_state(object,7,0);
            }
        break; } }
        if(math_random_int_below(7))break;
        if(!*(int *)((u8 *)state + 0x48C)) {
            result=SelectNearestListedMoby(object,state+0x210,(float)object->draw_dist,(float)*(s16 *)((u8 *)state + 0x40E),*(int *)((u8 *)state + 0x41C),*(int *)((u8 *)state + 0x424),*(int *)((u8 *)state + 0x420),-1);
            if(result==2 || g_hero.state.current==HERO_STATE_RIDE) {
                *(int *)((u8 *)state + 0x254)=2;
                if(!math_random_int_below(4)) {
                    if(object->next_seq!=6)anim_start_blended_pal(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,8,1);
                }
                if(!*(int *)((u8 *)state + 0x448)) {
                    if(object->next_seq!=(func_001163B0()&1))anim_start_blended_pal(object,func_001163B0()&1,0,10);
                    moby_set_state(object,6,0);
                }
                break;
            }
        }
        if(!*(int *)((u8 *)state + 0x44C) && (vec_distance_xy(object->position,state+0x230)<12 || *(int *)((u8 *)state + 0x48C))) {
            qcopy_nc(state+0x3F0,state+0x230);
            if(object->next_seq!=9)anim_start_blended_pal(object,9,0,math_random_int_range(3,6));
            moby_set_state(object,8,0);*(int *)((u8 *)state + 0x480)=0;
        }
        break;
    case 8: {
        int blocked=0;
        qcopy_nc(state+0x3F0,state+0x230);
        switch(object->behavior) {
        case 0:
            if(crawler_move_toward_goal_pal(object,360,180,180,16,0.2f,4,0.5f))(*(int *)((u8 *)state + 0x480))++;
            if(*(int *)((u8 *)state + 0x480)>60) {
                if(vec_distance_xy(object->position,state+0x230)<6 && FastDiffRots(object->rot[2],fast_arc_tan(*(float *)((u8 *)state + 0x230)-object->position[0],*(float *)((u8 *)state + 0x234)-object->position[1]))<1.5707964897155762f) {
                    if(object->next_seq!=6)anim_start_blended_pal(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,8,1);
                } else { *(int *)((u8 *)state + 0x480)=0; blocked=1; }
            }
            if(vec_distance_xy(object->position,state+0x230)<4.2f) {
                if(FastDiffRots(object->rot[2],fast_arc_tan(*(float *)((u8 *)state + 0x230)-object->position[0],*(float *)((u8 *)state + 0x234)-object->position[1]))<1.5707964897155762f) {
                    if(object->next_seq!=6)anim_start_blended_pal(object,6,0,math_random_int_range(3,6));
                    moby_set_state(object,8,1);
                }
            }
            if(!*(int *)((u8 *)state + 0x48C)) {
                if(blocked || SelectNearestListedMoby(object,state+0x210,(float)object->draw_dist,(float)*(s16 *)((u8 *)state + 0x40E),*(int *)((u8 *)state + 0x41C),*(int *)((u8 *)state + 0x424),*(int *)((u8 *)state + 0x420),-1)==2) {
                    if(!*(int *)((u8 *)state + 0x448)) {
                        *(int *)((u8 *)state + 0x440)=0;
                        if(object->next_seq!=(func_001163B0()&1))anim_start_blended_pal(object,func_001163B0()&1,0,10);
                        moby_set_state(object,6,0);
                    } else {
                        crawler_move_toward_goal_pal(object,360,180,180,16,0.2f,4,0.5f);
                        *(int *)((u8 *)state + 0x440)=0;*(int *)((u8 *)state + 0x44C)=((s32)(math_random_int_range(90,180)) * 5 + 2) / 6;
                        crawler_choose_goal(object);moby_set_state(object,7,0);
                    }
                    goto update_timers;
                }
            }
            if(*(int *)((u8 *)state + 0x48C)>0) {qcopy_nc(state+0x210,g_hero.motion.pos);qcopy_nc(state+0x230,g_hero.motion.pos);*(float *)((u8 *)state + 0x238)+=0.4f;}
            break;
        case 1:
            moby_step_at_own_position_pal(object);
            if(object->seq==6 && (object->anim_flags&2)) {
                if(object->next_seq!=7)anim_start_blended_pal(object,7,0,5);
                moby_set_state(object,8,2);
            }
            break;
        case 2:
            {u8 *hit=*(u8 **)((u8 *)state + 0x250);
            if(hit)moby_step_at_own_position_factor_pal(object,fast_arc_tan(*(float *)((u8 *)hit + 0x10)-object->position[0],*(float *)((u8 *)hit + 0x14)-object->position[1]));
            else moby_step_at_own_position_factor_pal(object,fast_arc_tan(*(float *)((u8 *)state + 0x210)-object->position[0],*(float *)((u8 *)state + 0x214)-object->position[1]));}
            if(object->seq==7 && moby_get_anim_value(object)>24) {
                crawler_spawn_spit_effect_pal(object);
                if(object->anim_flags&2) {
                    if(object->next_seq!=8)anim_start_blended_pal(object,8,0,10);
                    moby_set_state(object,8,3);
                }
            }
            break;
        case 3:
            moby_step_at_own_position_pal(object);
            if(object->anim_flags&2) {
                *(int *)((u8 *)state + 0x48C)=0;*(int *)((u8 *)state + 0x440)=0;*(int *)((u8 *)state + 0x448)=0;*(int *)((u8 *)state + 0x480)=0;
                *(int *)((u8 *)state + 0x44C)=((s32)(math_random_int_range(90,180)) * 5 + 2) / 6;moby_set_state(object,7,0);crawler_choose_goal(object);
            }
            break;
        }
        break;
    }
    case 9:
        (*(int *)((u8 *)state + 0x430))++; result=moby_dispatch_action_by_kind(object,state+0x50);
        if(result&1)moby_set_state(object,11,-1);
        else if((result&2) || *(int *)((u8 *)state + 0x430)>300) {
            *(int *)((u8 *)state + 0x430)=0;*(u8 *)((u8 *)state + 0x6A)=2;qzero_nc(state+0x1C0);*(int *)((u8 *)state + 0x440)=0;
            if(*(float *)((u8 *)state + 0x20)<=0)moby_set_state(object,11,-1);
            else if(!coll_check_object_inside_polygon(object)) {
                if(object->next_seq!=9)anim_start_blended_pal(object,9,0,10);
                moby_set_state(object,10,-1);
            } else {
                if(object->next_seq)anim_start_blended_pal(object,0,0,10);
                moby_set_state(object,7,0);
            }
        }
        break;
    case 10:
        *(float *)((u8 *)state + 0x154)=0.1f;moby_l01_turn_toward_target_pal(object,state+0x3E0);
        if(!(*(int *)((u8 *)state + 0x1B4)&0x100))moby_set_state(object,7,0);
        break;
    case 11: {
        int index;
        u8 idx;
        part_spawn_sparks_around(object);part_spawn_yellow_spark_burst_pal(object,g_str_effect_name);
        SpawnExplosionEffects_pal(object,g_str_effect_name,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,1,0x810001);
        SetDeathBits_pal(object,0,3);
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
    crawler_tick_timers_pal(object);
    if(object->position[0]<30 || object->position[0]>993 || object->position[1]<30 || object->position[1]>993 || object->position[2]<30 || object->position[2]>993)DeleteMoby(object);
}
