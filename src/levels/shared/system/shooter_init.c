#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
typedef int Vector128 __attribute__((mode(TI)));

typedef struct { float f0,f4,f8,fC,f10,f14,f18; } MotionDefaults;
extern MotionDefaults g_shooter_motion_defaults __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern unsigned char g_trigger_l18_flags[][0x464];
extern float math_random_float_range(float,float);
extern void moby_set_controller_speed_limits(unsigned char *,float,float,float,float);
extern int math_random_int_range(int,int);
extern float path_get_entry_length(int);
extern int moby_set_path(unsigned char *,int,int);
extern void moby_apply_pending_speed_limits(unsigned char *);
extern void moby_release_shared_resource(unsigned char *);
extern int func_001163B0(void);
extern void moby_start_or_forward_anim(unsigned char *,int,int,float);
extern void moby_set_state(unsigned char *,int,int);
/* Sets up a new shooter enemy: speeds, turn rates, sight angles and starting state (idle, hidden or active). */
int shooter_init(unsigned char *object)
{
    ReceiverBotVars *state;
    float randomAngle;
    unsigned int ownerClass;
    if(object[0xb0]!=0xff) {
        if((g_moby_group_flags[object[0xb0]+g_current_map_index*16]&0x80)!=0) {
            if(g_trigger_l18_flags[1][*(short *)(object+0xb2)]!=0) return 1;
        }
    }
    state=*(unsigned char **)(object+0x68);
    ownerClass=object[0x30];
    state->reaction.behavior=9;
    state->reaction.small_anim=7; state->reaction.big_anim=8;
    state->reaction.tumble_anim=0xff;
    state->reaction.radius=0.4f;
    state->reaction.height=0.4f;
    state->reaction.gravity=0.004166666884f;
    state->reaction.big_top_time=5; state->reaction.big_land_time=11; state->info.morph=1;
    state->reaction.state=10;
    state->reaction.speed=0.1833333373f;
    state->reaction.rise_speed=0.08333333582f;
    state->reaction.fall_gravity=0.008333333768f;
    state->reaction.bounce=0.4f;
    state->update_dist=ownerClass;
    state->reaction.small_land_time=6;
    state->reaction.death_anim=8; state->reaction.air_anim=9;
    state->reaction.drag=0.004166666884f;
    state->reaction.small_top_time=3; state->reaction.death_top_time=5; state->reaction.death_land_time=11;
    state->info.weight=1;
    state->info.aim_height=0.75f;
    state->info.unk_0F=0xff;
    state->info.radius=4; state->info.look_height=7;
    state->move.radius=0.7f;
    state->info.unk_2D=0;
    state->move.clearance=0.5f;
    state->move.max_step_up=0.5f;
    state->move.max_step_down=0.5f;
    state->move.max_slope=1.22173059f;
    randomAngle=math_random_float_range(20.0f,25.0f);
    { float turn_speed=g_shooter_motion_defaults.f18;
    state->move.arrive_distance=0.5f;
    state->move.walk_anim=0; state->move.run_anim=0;
    state->move.walk_angle=randomAngle*0.017453294f;
    state->move.gravity=turn_speed*0.0002777777845f; }
    if(*(short *)(object+0xaa)==0xed4 /* moby class 3796 */) state->move.radius=1.0f;
    if(*(short *)(object+0xaa)==MOBY_CLASS_RECEIVER_BOT) state->move.radius=1.1f;
    if(state->accel==0.0f && state->speed==0.0f && state->attack_accel==0.0f && state->attack_speed==0.0f) {
        float walk_speed=g_shooter_motion_defaults.f0,run_speed=g_shooter_motion_defaults.f4;
        float strafe_speed=g_shooter_motion_defaults.f8,back_speed=g_shooter_motion_defaults.fC;
        float turn_rate=g_shooter_motion_defaults.f10,aim_rate=g_shooter_motion_defaults.f14;
        state->accel=walk_speed;
        state->speed=run_speed;
        state->attack_accel=strafe_speed;
        state->attack_speed=back_speed;
        state->turn_accel=turn_rate;
        state->turn_speed=aim_rate;
        state->attack_turn_accel=turn_rate;
        state->attack_turn_speed=aim_rate;
    }
    moby_set_controller_speed_limits(object,state->accel*0.0002777777845f,state->speed*0.016666668f,state->turn_accel*0.000004848137451f,state->turn_speed*0.0002908882452f);
    randomAngle=math_random_float_range(20.0f,40.0f);
    state->move.weave_max_frames=120; state->move.weave_min_frames=180;
    state->move.weave_angle=randomAngle*0.017453294f;
    {
        void *initialPosition=&state->wander;
        void *position=object+0x10;
        qcopy(initialPosition,position);
    }
    state->wander.height=state->move.radius;
    state->wander.home_radius=5.0f;
    state->wander.hero_radius=5.0f;
    state->sight_area_now=state->sight_area;
    state->state_timer=math_random_int_range(0,45);
    path_get_entry_length(state->jump_points);
    path_get_entry_length(state->move.area_path);
    path_get_entry_length(state->reaction.area_path);
    path_get_entry_length(state->walk_area);
    path_get_entry_length(state->alert_walk_area);
    state->move.area_path=state->walk_area;
    moby_set_path(object,state->start_path,-1);
    if(state->wake_flags!=0) state->wake_flags=1;
    moby_apply_pending_speed_limits(object);
    moby_release_shared_resource(object);
    switch(*(short *)(object+0xaa)) {
    case 0xec0 /* moby class 3776 */: state->unk_39B=0; *(int *)&state->blocks.parts=0; break;
    case 0xed4 /* moby class 3796 */:
    case MOBY_CLASS_RECEIVER_BOT: state->unk_39B=2; break;
    }
    moby_start_or_forward_anim(object,func_001163B0()&1,0,1.0f);
    if(state->waits_asleep!=0) {
        moby_set_state(object,0,1);
        *(int *)(object+0x48)=0;
    } else if(state->unk_39C!=0) {
        object[0x31]=0;
        *(unsigned short *)(object+0x34)|=1;
        moby_set_state(object,0,2);
    } else moby_set_state(object,2,2);
    return 0;
}
