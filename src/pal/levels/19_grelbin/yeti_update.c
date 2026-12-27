#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"
/* yeti_update_pal, the PAL copy of yeti_update: the same C, where rename yeti_init_stats becomes yeti_init_stats_pal; rename anim_start_blended becomes anim_start_blended_pal; rename SetDeathBits becomes SetDeathBits_pal; rename moby_turn_toward_target_l01 becomes moby_turn_toward_target_l01_pal; rename math_is_value_within_step becomes math_is_value_within_step_pal; rename moby_turn_toward_target_and_step becomes moby_turn_toward_target_and_step_pal; rename moby_move_to_target_temp_limits becomes moby_move_to_target_temp_limits_pal; scale timer; scale math_random_int_range(480,600). */
#include "pvars/yeti.h"
#include "structs/hero.h"



extern int g_active_yeti_count __attribute__((sda));
extern int g_max_active_yetis __attribute__((sda));
extern Moby *g_moby_pool_start_l19 __attribute__((sda));
extern void *g_moby_group_lists_l19[];
extern int yeti_init_stats_pal(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void SetDeathBits_pal(void *,int,int);
extern int moby_turn_toward_target_l01_pal(void *,void *);
extern int math_is_value_within_step_pal(void *,float);
extern int moby_turn_toward_target_and_step_pal(void *,void *,float);
extern int coll_test_hit_at_bone(float,float,float,void *,int,int,int,int,int);
extern int moby_move_to_target_temp_limits_pal(void *,void *,int,float,float,float);
extern void moby_update_timers_attachment(void *);

#define H(p) (((GrelbinObjectFlags *)(p))->flags)
#define SOLID() obj->flags=(obj->flags&0xFFBE)|0x1000; obj->collision=obj->pclass->collision
#define HIDE() { obj->in_view=1; obj->flags&=0xFFFE; obj->collision=obj->pclass->collision; obj->flags|=0x1000; }
/* Written out in both state 2 and state 3: jump2 cross-jumps the two copies, which is what
 * shares the animation 13 and 2 calls while leaving the animation 6 call alone. */
#define PICK_FLEE_TARGET() { \
    qcopy(data->walk_goal,data->range); \
    distance=math_random_float_range(6.0f,8.0f); \
    angle=math_random_angle(); \
    vec_build_spherical_offset(vec,distance,angle,0.0f); \
    FastVecAdd(data->walk_goal,data->walk_goal,vec); \
    { int timer=math_random_int_range(580,600); int active=g_active_yeti_count; \
      data->hit_delay=PAL_FRAMES(timer); g_active_yeti_count=active-1; } }
#define DISABLE_COLLISION() { obj->in_view=1; obj->flags&=0xFFFE; obj->collision=obj->pclass->collision; SOLID(); }

/* Updates a Y.E.T.I. every frame. It waits in hiding, runs toward the player, and attacks up close or with a leap. It runs away to a new spot when it is hurt. (PAL: 50 Hz timings) */
void yeti_update_pal(Moby *obj)
{
    YetiVars *data;
    Moby *entity;
    float vec[4] __attribute__((aligned(16)));
    float distance, angle;
    int ai_mode, path_result;
    if (!moby_is_in_selected_zone(obj->position) || g_hero.state.current==HERO_STATE_STAND_STILL) return;
    data=obj->pvars;
    if (yeti_init_stats_pal(obj)) { DeleteMoby(obj); return; }
    if(obj->state==YETI_STANDS) obj->flags&=0xEFFF;
    ai_mode=obj->behavior;
    switch(ai_mode) {
    case 0:
        if(data->sees_target==1 && data->unk_26C==0 && g_active_yeti_count<g_max_active_yetis) {
            if(data->unk_264==-1) {
                if(data->unk_250==255 || !g_moby_group_lists_l19[data->unk_250]) {
                    HIDE(); moby_set_state(obj,YETI_COMES_UP,YETI_FIGHTS); if(obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8); g_active_yeti_count++;
                } else if(!moby_count_group_not_in_state(data->unk_250,-1)) {
                    HIDE(); moby_set_state(obj,YETI_COMES_UP,YETI_FIGHTS); if(obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8); g_active_yeti_count++;
                }
            } else {
                entity=&g_moby_pool_start_l19[data->unk_264];
                if(!entity || *(u8 *)(((char *)entity)+0x20)==254 || *(u8 *)(((char *)entity)+0x20)==253) {
                    HIDE(); moby_set_state(obj,YETI_COMES_UP,YETI_FIGHTS); if(obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8); g_active_yeti_count++;
                }
            }
        } else if(data->unk_240 && fast_dec_word_timer(&data->pad_234[4])) {
            data->unk_240=0;
            if(data->hit_delay<250) data->hit_delay=PAL_FRAMES(math_random_int_range(480,600));
        }
        break;
    case 1:
        if ((data->sees_target==1 || data->sees_target_2==1) && g_active_yeti_count<g_max_active_yetis) {
            if(obj->next_seq!=3) anim_start_blended_pal(obj,3,0,8); moby_set_state(obj,YETI_CHASES,YETI_FIGHTS); g_active_yeti_count++;
        }
        break;
    case 2:
        if(flag_set_second_pending(obj)) {
            DISABLE_COLLISION();
        }
        if(data->sees_target!=1 && data->sees_target_2!=1 && obj->state!=YETI_POUNCES && obj->state!=YETI_HITS) {
            moby_set_state(obj,YETI_LANDS,YETI_IS_CALM); if(obj->next_seq!=7) anim_start_blended_pal(obj,7,0,PAL_FRAMES(10));
            if(!math_random_int_below(3)) { if(obj->next_seq!=6) anim_start_blended_pal(obj,6,0,PAL_FRAMES(10)); }
            else if(math_random_int_below(2)) {
                if(obj->next_seq!=13) anim_start_blended_pal(obj,13,0,8);
            }
            PICK_FLEE_TARGET();
        } else { DISABLE_COLLISION(); }
        break;
    case 3:
        path_result=moby_dispatch_action_by_kind(obj,&data->reaction.fade.timer);
        if(path_result&1) {
            SetDeathBits_pal(obj,0,3); part_queue_moby_for_glow(obj,0,0); g_active_yeti_count--;
        } else if(path_result&2) {
            if(data->aim.found==1 && g_active_yeti_count<=g_max_active_yetis) {
                if(obj->next_seq!=3) anim_start_blended_pal(obj,3,0,8); moby_set_state(obj,YETI_CHASES,YETI_FIGHTS);
            } else {
                moby_set_state(obj,YETI_WALKS_BACK,YETI_IS_CALM);
                if(obj->next_seq!=2) anim_start_blended_pal(obj,2,0,PAL_FRAMES(10));
                PICK_FLEE_TARGET();
            }
        }
        break;
    }
    switch(obj->state) {
    case YETI_STANDS:
    case 2:
        break;
    case YETI_LANDS:
        if(obj->anim_flags&2) {moby_set_state(obj,YETI_WALKS_BACK,-1); if(obj->next_seq!=2) anim_start_blended_pal(obj,2,0,PAL_FRAMES(13));}
        break;
    case YETI_WALKS_BACK:
        if(flag_set_first_pending(obj)) moby_set_controller_speed_limits(obj,PAL_ACCEL(PER_SEC_SQ(6)),0.060000002f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        moby_turn_toward_target_l01_pal(obj,data->walk_goal);
        if(vec_distance_xy(obj->position,data->walk_goal)<0.5f) {moby_set_state(obj,YETI_ENDS_WALK,-1); if(obj->next_seq!=1) anim_start_blended_pal(obj,1,0,PAL_FRAMES(10));}
        break;
    case YETI_ENDS_WALK:
        if(obj->anim_flags&2) {
            if(obj->next_seq!=12) anim_start_blended_pal(obj,12,0,8);moby_set_state(obj,YETI_STANDS,YETI_IS_HIDDEN);
            obj->in_view=0; obj->collision=0;obj->flags=(obj->flags|1)&0xEFFF;
        }
        break;
    case YETI_COMES_UP:
        entity=(char *)data->aim.moby;
        moby_start_effect_from_entry(obj,fast_arc_tan((entity->position[0])-(obj->position[0]),(entity->position[1])-(obj->position[1])));
        if(math_is_value_within_step_pal(obj,23.0f)) {
            if(obj->next_seq!=7) anim_start_blended_pal(obj,7,1,2);
            if(math_random_int_below(2)) {if(obj->next_seq!=6) anim_start_blended_pal(obj,6,0,2);}
            moby_set_state(obj,YETI_SHAKES_OFF_SNOW,-1);
            if(data->unk_274 || !math_random_int_below(2)) { if(obj->next_seq!=3) anim_start_blended_pal(obj,3,0,5);moby_set_state(obj,YETI_CHASES,-1); }
        }
        break;
    case YETI_SHAKES_OFF_SNOW:
        entity=(char *)data->aim.moby;
        moby_start_effect_from_entry(obj,fast_arc_tan((entity->position[0])-(obj->position[0]),(entity->position[1])-(obj->position[1])));
        if(obj->anim_flags&2) { if(obj->next_seq!=3) anim_start_blended_pal(obj,3,0,8);moby_set_state(obj,YETI_CHASES,-1); }
        break;
    case YETI_CHASES:
        if(flag_set_first_pending(obj)) {
            moby_set_controller_speed_limits(obj,PAL_ACCEL(0.0033333334f),0.120000005f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880)))); SOLID();
        }
        if(vec_distance_xy(obj->position,(data->aim.moby)->position)<7.0f && vec_distance_xy(obj->position,(data->aim.moby)->position)>4.0f &&
            FastDiffRots(obj->rot[2],fast_arc_tan((data->aim.position[0])-(obj->position[0]),(data->aim.position[1])-(obj->position[1])))<DEG(30)) {
            moby_set_controller_speed_limits(obj,PAL_ACCEL(0.02f),0.72f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));if(obj->next_seq!=4) anim_start_blended_pal(obj,4,0,8);moby_set_state(obj,YETI_POUNCES,-1);
        } else if(vec_distance_xy(obj->position,(data->aim.moby)->position)<=3.0f &&
            FastDiffRots(obj->rot[2],fast_arc_tan((data->aim.position[0])-(obj->position[0]),(data->aim.position[1])-(obj->position[1])))<DEG(30)) {
            if(obj->next_seq!=10) anim_start_blended_pal(obj,10,0,8);moby_set_state(obj,YETI_HITS,-1);
        } else moby_turn_toward_target_and_step_pal(obj,data->aim.position,(data->turn_speed));
        break;
    case YETI_POUNCES: {
        float attackDistance;
        if(flag_set_first_pending(obj)) { SOLID(); }
        attackDistance=moby_get_anim_value(obj);
        if(attackDistance>4.0f && attackDistance<15.0f) moby_turn_toward_target_l01_pal(obj,data->aim.position);
        if(math_is_value_within_step_pal(obj,30.0f)) {
            if(obj->next_seq!=7) anim_start_blended_pal(obj,7,0,8);moby_set_state(obj,YETI_PAUSES,-1);
            if(math_random_int_below(3)) {if(obj->next_seq!=6) anim_start_blended_pal(obj,6,0,8);} else if(math_random_int_below(2)) {if(obj->next_seq!=13) anim_start_blended_pal(obj,13,41,8);}
            if(math_random_int_below(5)) { if(obj->next_seq!=5) anim_start_blended_pal(obj,5,0,8);moby_set_state(obj,YETI_FOLLOWS_THROUGH,-1); }
        }
        if(attackDistance<19.0f) {
            coll_test_hit_at_bone(0.75f,(float)data->info.damage,1.0f,obj,0,1,0,1,0);
        }
        break;
    }
    case YETI_HITS:
        if(flag_set_first_pending(obj)) {SOLID();}
        if(math_is_value_within_step_pal(obj,25.0f)) {
            if(obj->next_seq!=7) anim_start_blended_pal(obj,7,0,8);moby_set_state(obj,YETI_PAUSES,-1);
            if(math_random_int_below(3)) {if(obj->next_seq!=6) anim_start_blended_pal(obj,6,0,8);} else if(math_random_int_below(2)) {if(obj->next_seq!=13) anim_start_blended_pal(obj,13,41,8);}
            if(math_random_int_below(3)) {if(obj->next_seq!=5) anim_start_blended_pal(obj,5,0,8);moby_set_state(obj,YETI_FOLLOWS_THROUGH,-1);}
        }
        if(moby_get_anim_value(obj)<14.0f) {
            coll_test_hit_at_bone(0.75f,(float)data->info.damage,1.0f,obj,0,1,0,1,0);
        }
        break;
    case YETI_FOLLOWS_THROUGH: {
        char *target;
        if(flag_set_first_pending(obj)) {
            vec[0]=FastCos(FastAddRotations(obj->rot[2],DEG(180)))*18.0f;
            vec[1]=FastSin(FastAddRotations(obj->rot[2],DEG(180)))*18.0f;
            vec[2]=0.0f;
            FastVecAdd(data->look_goal,vec,obj->position);
            moby_set_controller_speed_limits(obj,PAL_ACCEL(PER_SEC_SQ(84)),0.96000004f,PAL_ACCEL(DEG(0.4f)),PAL_SPEED(PER_SEC(DEG(2880))));
        }
        { float range=moby_get_anim_value(obj);
        if(range>4.0f && range<14.0f) {
            target=((char *)data->look_goal);
            { float dx=(data->look_goal[0])-(obj->position[0]); float dy=(data->look_goal[1])-(obj->position[1]);
            angle=fast_arc_tan(dx,dy); }
            moby_move_to_target_temp_limits_pal(obj,target,16,angle,-1.0f,-1.0f);
        }}
        if(math_is_value_within_step_pal(obj,21.0f)) {
            if(obj->next_seq!=7) anim_start_blended_pal(obj,7,0,8);moby_set_state(obj,YETI_PAUSES,-1);
            if(math_random_int_below(3)) {if(obj->next_seq!=6) anim_start_blended_pal(obj,6,0,8);} else if(math_random_int_below(2)) {if(obj->next_seq!=13) anim_start_blended_pal(obj,13,41,8);}
        }
        break;
    }
    case YETI_PAUSES:
        if(obj->anim_flags&2) {if(obj->next_seq!=3) anim_start_blended_pal(obj,3,0,8);moby_set_state(obj,YETI_CHASES,-1);}
        break;
    }
    moby_update_timers_attachment(obj);
}
