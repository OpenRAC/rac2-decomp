#include "include_asm.h"

#include "common.h"
#include "pvars/coin_gated.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern char g_request_l06_queue[];
extern char g_str_coin_door_message[];
extern unsigned char g_door_destroy_flag, g_challenge_mode_flag, g_unlocked_item_flags;
extern unsigned char g_coin_door_flag NOT_SDA;
extern int g_object_state_flags_c NOT_SDA, g_pad_held_flags NOT_SDA, g_coin_door_state;
extern int g_player_bolts MACRO_ADDR;
extern struct { int pad; int flag; } g_coin_door_flags MACRO_ADDR;
extern struct { int normal, challenge; } g_coin_door_costs NOT_SDA;
extern char *g_moby_l06_table;
extern int IsPointInCuboid(char *,int);
extern void moby_reset_vars_defaults(char *), level_apply_index_for_key(char *);
extern s32 req_launch_queued(char *);
extern s32 req_push_queue(char *,int);
extern void moby_set_state(char *,int,int), module_call_table_handler(int), text_print_localized_formatted(int,int,int);
extern int game_is_either_mode_two(void), hero_is_reachable_for_count(char *,int,float);
extern void hero_reset_position_and_direction(void *,void *,int,int), moby_set_byte_on_group(int,int), STUB_printf(char *);
extern void moby_mark_flag_and_append_to_list(int), snd_play_indexed_us2(int), DeleteMoby(char *);
extern int MemcardSave(int,int);
extern int FastDecTimer(char *),fast_dec_word_timer(char *),math_random_int_range(int,int),FloatToInt(float);
extern float math_random_float_range(float,float),vec_distance_xy(char *,char *),fast_arc_tan(float,float),FastDiffRots(float,float),FastVecLength(char *),FastAddRotations(float,float),fast_subtract_rotations(float,float),vec_length_xy(char *);
extern void anim_start_blended(char *,int,int,int),vec_build_spherical_offset(char *,float,float,float),FastVecAdd(char *,char *,char *),FastVecSub(char *,char *,char *),moby_update_eased_node(char *,char *,int,float,float);
static __inline__ void joint_step(char *obj,char *joint,int index,float speed,float limit)
{
    moby_update_eased_node(obj,joint,index,speed,limit);
}

/* Updates a coin-gated door: waits for the hero, asks for payment, takes the coins and opens (USA v2.00). */
void coin_gated_door_update_us2(Moby *obj)
{
    float target[4], origin[4], delta[4];
    CoinGatedVars *s=obj->pvars;
    float speed, yaw, pitch, angle;
    int active;
    switch(obj->state) {
    case 0:
        if(g_door_destroy_flag) goto destroy;
        moby_reset_vars_defaults(obj);
        if(s->is_open) moby_set_state(obj,6,-1);
        else if(g_object_state_flags_c&0x400) moby_set_state(obj,2,-1);
        else moby_set_state(obj,1,-1);
        break;
    case 1:
        if(IsPointInCuboid(((char *)&g_hero.motion),s->cuboid_index)) {
            level_apply_index_for_key(obj);
            req_push_queue(g_request_l06_queue,0x4a);
            req_launch_queued(g_request_l06_queue);
            moby_set_state(obj,2,-1);
        }
        break;
    case 2: {
        g_coin_door_flags.flag=1;
        if(g_coin_door_state==2) {obj->in_view=0;obj->flags|=1;}
        if(game_is_either_mode_two()) break;
        g_coin_door_flags.flag=0;
        obj->flags&=0xfffe; obj->in_view=1;
        target[0]=456.0800f;target[1]=251.2400f;target[2]=68.9200f;
        origin[2]=-2.094395399093628f;
        hero_reset_position_and_direction(target,origin,0,1);
        {
            int challenge = g_challenge_mode_flag;
            int coins = g_player_bolts;
            if(challenge) {
                if(coins>=g_coin_door_costs.challenge) {moby_set_state(obj,4,-1);break;}
            } else if(coins>=g_coin_door_costs.normal) goto state4;
            moby_set_state(obj,3,-1);
            break;
        state4:
            moby_set_state(obj,4,-1);break;
        }
    }
    case 3: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? g_coin_door_costs.challenge<coins : g_coin_door_costs.normal<coins) {
            moby_set_state(obj,4,-1); break;
        }
        if(hero_is_reachable_for_count(obj,10,2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x1320,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            level_apply_index_for_key(obj);
        }
        break;
    }
    case 4: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? coins<g_coin_door_costs.challenge : coins<g_coin_door_costs.normal) {
            module_call_table_handler(180);moby_set_state(obj,3,-1);break;
        }
        if(hero_is_reachable_for_count(obj,10,2.5f)) {
            module_call_table_handler(180);
            text_print_localized_formatted(0x1321,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            level_apply_index_for_key(obj);
            if(g_pad_held_flags&0x10) {
                req_push_queue(g_request_l06_queue,0x4b);req_push_queue(g_request_l06_queue,7);req_push_queue(g_request_l06_queue,0x4c);req_launch_queued(g_request_l06_queue);moby_set_state(obj,5,-1);
            }
        }
        break;
    }
    case 5:
        g_coin_door_flags.flag=1;
        if(g_coin_door_state==2) {obj->in_view=0;obj->flags|=1;}
        if(game_is_either_mode_two()) break;
        g_coin_door_flags.flag=0;obj->in_view=1;obj->flags&=0xfffe;
        if(obj->group!=255) moby_set_byte_on_group(obj->group,1);
        STUB_printf(g_str_coin_door_message);
        g_coin_door_flag=1;
        if(!g_door_destroy_flag) {
            moby_mark_flag_and_append_to_list(7);snd_play_indexed_us2(7);
            {
                int challenge = g_challenge_mode_flag;
                int coins = g_player_bolts;
                int left;
                if(challenge) left=coins-g_coin_door_costs.challenge;
                else left=coins-g_coin_door_costs.normal;
                g_player_bolts=left;
            }
            module_call_table_handler(180);
        }
        if(s->linked_moby!=-1) *(unsigned char *)(g_moby_l06_table + ((s->linked_moby<<8)+0xbc))=1;
        MemcardSave(0,-1);
        DeleteMoby(obj);
        return;
    case 6:
        if(g_coin_door_state==2) {obj->in_view=0;obj->flags|=1;}
        else {obj->in_view=1;obj->flags&=0xfffe;}
        if(g_door_destroy_flag) {destroy:DeleteMoby(obj);return;}
        break;
    }
    if(obj->state) {
        if(obj->next_seq==2 && FastDecTimer(&s->idle_delay)) {
            s->idle_delay=FloatToInt(math_random_float_range(1200,2400));
            if(obj->next_seq!=3) anim_start_blended(obj,3,0,math_random_int_range(10,20));
        } else if(obj->anim_flags&2) {
            if(obj->next_seq!=2) anim_start_blended(obj,2,0,math_random_int_range(10,20));
            obj->anim_speed=math_random_float_range(0.9f,1.1f);
        }
    }
    speed=0.02f;
    active=0;
    if(obj->next_seq==2) {
        active=1;
        if(vec_distance_xy(obj->position,((char *)&g_hero.motion))<8.0f && FastDiffRots(obj->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-obj->position[0],g_hero.motion.body_center[1]-obj->position[1]))<1.5707964897155762f) {
            if(FastVecLength(g_hero.motion.displacement)>0.01f) s->look_frames=120;
            else fast_dec_word_timer(&s->look_frames);
        } else if(s->look_frames) {s->look_frames=0;qcopy(s->look_target,g_hero.motion.body_center);}
        if(fast_dec_word_timer(&s->look_delay)) {
            s->look_delay=FloatToInt(math_random_float_range(180,300));
            angle=FastAddRotations(obj->rot[2],math_random_float_range(-90,90)*0.01745329424738884f);
            vec_build_spherical_offset(s->look_target,6,angle,math_random_float_range(0,30)*0.01745329424738884f);
            FastVecAdd(s->look_target,s->look_target,obj->position);
        }
        if(s->look_frames) {qcopy(target,g_hero.motion.body_center);speed=0.04f;}
        else qcopy(target,s->look_target);
    }
    if(active) {
        qcopy(origin,obj->position);origin[2]+=2;
        FastVecSub((char *)delta,(char *)target,(char *)origin);
        yaw=fast_subtract_rotations(fast_arc_tan(delta[0],delta[1]),obj->rot[2]);
        pitch=-fast_arc_tan(vec_length_xy((char *)delta),delta[2]);
        if(yaw>1.5707964897155762f) yaw=1.5707964897155762f;
        else if(yaw< -1.5707964897155762f) yaw= -1.5707964897155762f;
        if(pitch>0.523598849773407f) pitch=0.523598849773407f;
        else if(pitch< -0.523598849773407f) pitch= -0.523598849773407f;
        s->pitch=pitch;s->head_yaw=yaw*0.6f;s->head_turn.goal[2]=yaw*0.4f;
    }
    if(g_unlocked_item_flags) s->talk_distance=2.75f;
    joint_step(obj,s,0,speed,0.3f);joint_step(obj,&s->head_turn,1,speed,0.3f);
}
