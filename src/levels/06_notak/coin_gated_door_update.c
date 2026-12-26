#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CoinGatedVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 pitch;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x74];
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ u8 pad_EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 unk_11E;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
} CoinGatedVars;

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
extern void func_2F94E0(void *,void *,int,int), func_35B810(int,int), func_2E3EF0(char *);
extern void func_3623D0(int), func_364178(int), func_34B958(int,int), func_350388(char *);
extern int func_32D268(char *),func_32D238(char *),func_35A660(int,int),func_32E728(float);
extern float func_35A6B8(float,float),func_32D7C0(char *,char *),func_32DC80(float,float),func_32E6B8(float,float),func_32D710(char *),func_32E5D0(float,float),func_32E618(float,float),func_32D740(char *);
extern void func_35A270(char *,int,int,int),func_364090(char *,float,float,float),func_32D5C8(char *,char *,char *),func_32D5F8(char *,char *,char *),func_363CD8(char *,char *,int,float,float);
/* Forwards to func_363CD8 to step one of the moby's turning joints, probably toward the angles
   held in joint, at the given speed and limit. */
static __inline__ void joint_step(char *obj,CoinGatedVars *joint,int index,float speed,float limit)
{
    func_363CD8(obj,joint,index,speed,limit);
}

/* Updates a coin-gated door: waits for the hero, asks for payment, takes the coins and opens. */
void coin_gated_door_update(Moby *moby)
{
    float target[4], origin[4], delta[4];
    CoinGatedVars *vars=moby->pvars;
    float speed, yaw, pitch, angle;
    int active;
    switch(moby->state) {
    case 0:
        if(g_door_destroy_flag) goto destroy;
        func_35C8F8(moby);
        if(vars->unk_124) func_35A550(moby,6,-1);
        else if(g_object_state_flags_c&0x400) func_35A550(moby,2,-1);
        else func_35A550(moby,1,-1);
        break;
    case 1:
        if(func_360F58(((char *)&g_hero.motion),vars->unk_128)) {
            func_36F678(moby);
            func_3335E0(g_request_l06_queue,0x4a);
            func_333728(g_request_l06_queue);
            func_35A550(moby,2,-1);
        }
        break;
    case 2: {
        g_coin_door_flags.flag=1;
        if(g_coin_door_state==2) {moby->in_view=0;moby->flags|=MOBY_HIDDEN;}
        if(func_3B1C70()) break;
        g_coin_door_flags.flag=0;
        moby->flags&=~MOBY_HIDDEN; moby->in_view=1;
        target[0]=456.0800f;target[1]=251.2400f;target[2]=68.9200f;
        origin[2]=-2.094395399093628f;
        func_2F94E0(target,origin,0,1);
        {
            int challenge = g_challenge_mode_flag;
            int coins = g_player_bolts;
            if(challenge) {
                if(coins>=g_coin_door_costs.challenge) {func_35A550(moby,4,-1);break;}
            } else if(coins>=g_coin_door_costs.normal) goto state4;
            func_35A550(moby,3,-1);
            break;
        state4:
            func_35A550(moby,4,-1);break;
        }
    }
    case 3: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? g_coin_door_costs.challenge<coins : g_coin_door_costs.normal<coins) {
            func_35A550(moby,4,-1); break;
        }
        if(func_36F588(moby,10,2.5f)) {
            func_34BC10(180);
            func_36F4F8(0x27ce,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            func_36F678(moby);
        }
        break;
    }
    case 4: {
        int challenge = g_challenge_mode_flag;
        int coins = g_player_bolts;
        if(challenge ? coins<g_coin_door_costs.challenge : coins<g_coin_door_costs.normal) {
            func_34BC10(180);func_35A550(moby,3,-1);break;
        }
        if(func_36F588(moby,10,2.5f)) {
            func_34BC10(180);
            func_36F4F8(0x27cf,g_challenge_mode_flag ? g_coin_door_costs.challenge : g_coin_door_costs.normal,-1);
            func_36F678(moby);
            if(g_pad_held_flags&0x10) {
                func_3335E0(g_request_l06_queue,0x4b);func_3335E0(g_request_l06_queue,7);func_3335E0(g_request_l06_queue,0x4c);func_333728(g_request_l06_queue);func_35A550(moby,5,-1);
            }
        }
        break;
    }
    case 5:
        g_coin_door_flags.flag=1;
        if(g_coin_door_state==2) {moby->in_view=0;moby->flags|=MOBY_HIDDEN;}
        if(func_3B1C70()) break;
        g_coin_door_flags.flag=0;moby->in_view=1;moby->flags&=~MOBY_HIDDEN;
        if(moby->group!=MOBY_NO_GROUP) func_35B810(moby->group,1);
        func_2E3EF0(g_str_coin_door_message);
        g_coin_door_flag=1;
        if(!g_door_destroy_flag) {
            func_3623D0(7);func_364178(7);
            {
                int challenge = g_challenge_mode_flag;
                int coins = g_player_bolts;
                int left;
                if(challenge) left=coins-g_coin_door_costs.challenge;
                else left=coins-g_coin_door_costs.normal;
                g_player_bolts=left;
            }
            func_34BC10(180);
        }
        if(vars->unk_120!=-1) *(unsigned char *)(g_moby_l06_table + ((vars->unk_120<<8)+0xbc))=1;
        func_34B958(0,-1);
        goto destroy;
    case 6:
        if(g_coin_door_state==2) {moby->in_view=0;moby->flags|=MOBY_HIDDEN;}
        else {moby->in_view=1;moby->flags&=~MOBY_HIDDEN;}
        if(g_door_destroy_flag) {destroy:func_350388(moby);return;}
        break;
    }
    if(moby->state) {
        if(moby->next_seq==2 && func_32D268(&vars->unk_11E)) {
            vars->unk_11E=func_32E728(func_35A6B8(1200,2400));
            if(moby->next_seq!=3) func_35A270(moby,3,0,func_35A660(10,20));
        } else if(moby->anim_flags&MOBY_ANIM_ENDED) {
            if(moby->next_seq!=2) func_35A270(moby,2,0,func_35A660(10,20));
            moby->anim_speed=func_35A6B8(0.9f,1.1f);
        }
    }
    speed=0.02f;
    active=0;
    if(moby->next_seq==2) {
        active=1;
        if(func_32D7C0(moby->position,((char *)&g_hero.motion))<8.0f && func_32E6B8(moby->rot[2],func_32DC80(g_hero.motion.body_center[0]-moby->position[0],g_hero.motion.body_center[1]-moby->position[1]))<1.5707964897155762f) {
            if(func_32D710(((char *)&g_hero.motion)+0x90)>0.01f) vars->unk_114=120;
            else func_32D238(&vars->unk_114);
        } else if(vars->unk_114) {vars->unk_114=0;qcopy(vars->unk_100,g_hero.motion.body_center);}
        if(func_32D238(&vars->unk_118)) {
            vars->unk_118=func_32E728(func_35A6B8(180,300));
            angle=func_32E5D0(moby->rot[2],func_35A6B8(-90,90)*0.01745329424738884f);
            func_364090(vars->unk_100,6,angle,func_35A6B8(0,30)*0.01745329424738884f);
            func_32D5C8(vars->unk_100,vars->unk_100,moby->position);
        }
        if(vars->unk_114) {qcopy(target,g_hero.motion.body_center);speed=0.04f;}
        else qcopy(target,vars->unk_100);
    }
    if(active) {
        qcopy(origin,moby->position);origin[2]+=2;
        func_32D5F8((char *)delta,(char *)target,(char *)origin);
        yaw=func_32E618(func_32DC80(delta[0],delta[1]),moby->rot[2]);
        pitch=-func_32DC80(func_32D740((char *)delta),delta[2]);
        if(yaw>1.5707964897155762f) yaw=1.5707964897155762f;
        else if(yaw< -1.5707964897155762f) yaw= -1.5707964897155762f;
        if(pitch>0.523598849773407f) pitch=0.523598849773407f;
        else if(pitch< -0.523598849773407f) pitch= -0.523598849773407f;
        vars->pitch=pitch;vars->unk_68=yaw*0.6f;vars->unk_E8=yaw*0.4f;
    }
    if(g_unlocked_item_flags) vars->unk_70=2.75f;
    joint_step(moby,vars,0,speed,0.3f);joint_step(moby,(char *)vars+0x80,1,speed,0.3f);
}
