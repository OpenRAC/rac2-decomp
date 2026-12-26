/* func_PAL_L06_004347BC, the PAL copy of func_L06_00430318: the same C, with 50 Hz timers and PAL message ids. */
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
/* Only +4 is accessed; the object's real base is not known. */
extern struct { int pad; int flag; } g_coin_door_flags MACRO_ADDR;
extern struct { int normal, challenge; } g_coin_door_costs NOT_SDA;
extern char *g_moby_l06_table;
extern int func_360F58(char *,int);
extern void func_35C8F8(char *), func_36F678(char *), func_3335E0(char *,int), func_333728(char *);
extern void func_35A550(char *,int,int), func_34BC10(int), func_36F4F8(int,int,int);
extern int func_3B1C70(void), func_36F588(char *,int,float);
extern void hero_reset_position_and_direction_pal(void *,void *,int,int), func_35B810(int,int), func_2E3EF0(char *);
extern void func_3623D0(int), snd_play_indexed_pal(int), func_34B958(int,int), func_350388(char *);
extern int func_32D268(char *),func_32D238(char *),func_35A660(int,int),func_32E728(float);
extern float func_35A6B8(float,float),func_32D7C0(char *,char *),func_32DC80(float,float),func_32E6B8(float,float),func_32D710(char *),func_32E5D0(float,float),func_32E618(float,float),func_32D740(char *);
extern void anim_start_blended_pal(char *,int,int,int),func_364090(char *,float,float,float),func_32D5C8(char *,char *,char *),func_32D5F8(char *,char *,char *),func_363CD8(char *,char *,int,float,float);
static __inline__ void joint_step(char *obj,char *joint,int index,float speed,float limit)
{
    func_363CD8(obj,joint,index,speed,limit);
}

/* Updates a coin-gated door: waits for the hero, asks for payment, takes the coins and opens (PAL: 50 Hz timings). */
void coin_gated_door_update_pal(Moby *obj)
{
    float target[4], origin[4], delta[4];
    CoinGatedVars *state=obj->pvars;
    float speed, limit, yaw, pitch, angle;
    int active;
    switch(obj->state) {
    case 0:
        if(g_door_destroy_flag) goto destroy;
        func_35C8F8(obj);
        if(state->is_open) func_35A550(obj,6,-1);
        else if(g_object_state_flags_c&0x400) func_35A550(obj,2,-1);
        else func_35A550(obj,1,-1);
        break;
    case 1:
        if(func_360F58(((char *)&g_hero.motion),state->cuboid_index)) {
            func_36F678(obj);
            func_3335E0(g_request_l06_queue,0x4a);
            func_333728(g_request_l06_queue);
            func_35A550(obj,2,-1);
        }
        break;
    case 2: {
        g_coin_door_flags.flag=1;
        if(g_coin_door_state==2) {obj->in_view=0;obj->flags|=1;}
        if(func_3B1C70()) break;
        g_coin_door_flags.flag=0;
        obj->flags&=0xfffe; obj->in_view=1;
        target[0]=456.0800f;target[1]=251.2400f;target[2]=68.9200f;
        origin[2]=-2.094395399093628f;
        hero_reset_position_and_direction_pal(target,origin,0,1);
        {
            int challenge = g_challenge_mode_flag;
            int coins = g_player_bolts;
            if(challenge) {
                if(coins>=g_coin_door_costs.challenge) {func_35A550(obj,4,-1);break;}
            } else if(coins>=g_coin_door_costs.normal) goto state4;
            func_35A550(obj,3,-1);
            break;
        state4:
            func_35A550(obj,4,-1);break;
        }
    }
    case 3: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? g_coin_door_costs.challenge<coins : g_coin_door_costs.normal<coins) {
            func_35A550(obj,4,-1); break;
        }
        if(func_36F588(obj,10,2.5f)) {
            func_34BC10(150);
            func_36F4F8(0x1320,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            func_36F678(obj);
        }
        break;
    }
    case 4: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? coins<g_coin_door_costs.challenge : coins<g_coin_door_costs.normal) {
            func_34BC10(150);func_35A550(obj,3,-1);break;
        }
        if(func_36F588(obj,10,2.5f)) {
            func_34BC10(150);
            func_36F4F8(0x1321,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            func_36F678(obj);
            if(g_pad_held_flags&0x10) {
                func_3335E0(g_request_l06_queue,0x4b);func_3335E0(g_request_l06_queue,7);func_3335E0(g_request_l06_queue,0x4c);func_333728(g_request_l06_queue);func_35A550(obj,5,-1);
            }
        }
        break;
    }
    case 5:
        g_coin_door_flags.flag=1;
        if(g_coin_door_state==2) {obj->in_view=0;obj->flags|=1;}
        if(func_3B1C70()) break;
        g_coin_door_flags.flag=0;obj->in_view=1;obj->flags&=0xfffe;
        if(obj->group!=255) func_35B810(obj->group,1);
        func_2E3EF0(g_str_coin_door_message);
        g_coin_door_flag=1;
        if(!g_door_destroy_flag) {
            func_3623D0(7);snd_play_indexed_pal(7);
            {
                int challenge = g_challenge_mode_flag;
                int coins = g_player_bolts;
                int left;
                if(challenge) left=coins-g_coin_door_costs.challenge;
                else left=coins-g_coin_door_costs.normal;
                g_player_bolts=left;
            }
            func_34BC10(150);
        }
        if(state->linked_moby!=-1) *(unsigned char *)(g_moby_l06_table + ((state->linked_moby<<8)+0xbc))=1;
        func_34B958(0,-1);
        func_350388(obj);
        return;
    case 6:
        if(g_coin_door_state==2) {obj->in_view=0;obj->flags|=1;}
        else {obj->in_view=1;obj->flags&=0xfffe;}
        if(g_door_destroy_flag) {destroy:func_350388(obj);return;}
        break;
    }
    if(obj->state) {
        if(obj->next_seq==2 && func_32D268(&state->idle_delay)) {
            state->idle_delay=func_32E728((func_35A6B8(1200,2400)*5.0f+2.0f)*0.16666667f);
            if(obj->next_seq!=3) anim_start_blended_pal(obj,3,0,(func_35A660(10,20)*5+2)/6);
        } else if(obj->anim_flags&2) {
            if(obj->next_seq!=2) anim_start_blended_pal(obj,2,0,(func_35A660(10,20)*5+2)/6);
            obj->anim_speed=func_35A6B8(0.9f,1.1f);
        }
    }
    speed=0.02f;
    limit=0.3f;
    active=0;
    if(obj->next_seq==2) {
        active=1;
        if(func_32D7C0(obj->position,((char *)&g_hero.motion))<8.0f && func_32E6B8(obj->rot[2],func_32DC80(g_hero.motion.body_center[0]-obj->position[0],g_hero.motion.body_center[1]-obj->position[1]))<1.5707964897155762f) {
            if(func_32D710(g_hero.motion.displacement)>0.01f) state->look_frames=100;
            else func_32D238(&state->look_frames);
        } else if(state->look_frames) {state->look_frames=0;qcopy(state->look_target,g_hero.motion.body_center);}
        if(func_32D238(&state->look_delay)) {
            state->look_delay=func_32E728((func_35A6B8(180,300)*5.0f+2.0f)*0.16666667f);
            angle=func_32E5D0(obj->rot[2],func_35A6B8(-90,90)*0.01745329424738884f);
            func_364090(state->look_target,6,angle,func_35A6B8(0,30)*0.01745329424738884f);
            func_32D5C8(state->look_target,state->look_target,obj->position);
        }
        if(state->look_frames) {qcopy(target,g_hero.motion.body_center);speed=0.04f;limit=0.3f;}
        else qcopy(target,state->look_target);
    }
    if(active) {
        qcopy(origin,obj->position);origin[2]+=2;
        func_32D5F8((char *)delta,(char *)target,(char *)origin);
        yaw=func_32E618(func_32DC80(delta[0],delta[1]),obj->rot[2]);
        pitch=-func_32DC80(func_32D740((char *)delta),delta[2]);
        if(yaw>1.5707964897155762f) yaw=1.5707964897155762f;
        else if(yaw< -1.5707964897155762f) yaw= -1.5707964897155762f;
        if(pitch>0.523598849773407f) pitch=0.523598849773407f;
        else if(pitch< -0.523598849773407f) pitch= -0.523598849773407f;
        state->pitch=pitch;state->head_yaw=yaw*0.6f;state->head_turn.goal[2]=yaw*0.4f;
    }
    if(g_unlocked_item_flags) state->talk_distance=2.75f;
    joint_step(obj,state,0,speed*1.44f,limit*1.44f);joint_step(obj,&state->head_turn,1,speed*1.44f,limit*1.44f);
}
