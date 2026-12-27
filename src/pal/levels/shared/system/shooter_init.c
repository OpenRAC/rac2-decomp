#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/shooter_motion_defaults.h"

extern CheckpointState g_level_l18_checkpoint;
/* shooter_init_pal, the PAL copy of shooter_init: the same C, where rename moby_apply_pending_speed_limits becomes moby_apply_pending_speed_limits_pal; rename moby_start_or_forward_anim becomes moby_start_or_forward_anim_pal. */
#include "pvars/receiver_bot.h"
#include "structs/moby.h"
extern ShooterMotionDefaults g_shooter_motion_defaults __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern float path_get_entry_length(int);
extern void moby_apply_pending_speed_limits_pal(unsigned char *);
extern void moby_release_shared_resource(unsigned char *);
extern void moby_start_or_forward_anim_pal(unsigned char *,int,int,float);
/* Sets up a new shooter enemy: speeds, turn rates, sight angles and starting state (idle, hidden or active) (PAL). */
int shooter_init_pal(Moby *moby)
{
    ReceiverBotVars *vars;
    float random_angle;
    unsigned int owner_class;
    if(moby->mission!=0xff) {
        if((g_moby_group_flags[moby->mission+g_current_map_index*16]&0x80)!=0) {
            if(g_level_l18_checkpoint.mobys.gone[moby->uid]!=0) return 1;
        }
    }
    vars=moby->pvars;
    owner_class=moby->update_dist;
    vars->reaction.behavior=9;
    vars->reaction.small_anim=7; vars->reaction.big_anim=8;
    vars->reaction.tumble_anim=0xff;
    vars->reaction.radius=0.4f;
    vars->reaction.height=0.4f;
    vars->reaction.gravity=0.006f;
    vars->reaction.big_top_time=5; vars->reaction.big_land_time=11; vars->info.morph=1;
    vars->reaction.state=10;
    vars->reaction.speed=PAL_SPEED(PER_SEC(11));
    vars->reaction.rise_speed=PAL_SPEED(PER_SEC(5));
    vars->reaction.fall_gravity=0.012f;
    vars->reaction.bounce=0.4f;
    vars->update_dist=owner_class;
    vars->reaction.small_land_time=6;
    vars->reaction.death_anim=8; vars->reaction.air_anim=9;
    vars->reaction.drag=0.006f;
    vars->reaction.small_top_time=3; vars->reaction.death_top_time=5; vars->reaction.death_land_time=11;
    vars->info.weight=1;
    vars->info.aim_height=0.75f;
    vars->info.unk_0F=0xff;
    vars->info.radius=4; vars->info.look_height=7;
    vars->move.radius=0.7f;
    vars->info.unk_2D=0;
    vars->move.clearance=0.5f;
    vars->move.max_step_up=0.5f;
    vars->move.max_step_down=0.5f;
    vars->move.max_slope=DEG(70);
    random_angle=math_random_float_range(20.0f,25.0f);
    { float speed=g_shooter_motion_defaults.turn_speed;
    vars->move.arrive_distance=0.5f;
    vars->move.walk_anim=0; vars->move.run_anim=0;
    vars->move.walk_angle=random_angle*DEG(1);
    vars->move.gravity=speed*PAL_ACCEL(PER_SEC_SQ(1)); }
    if(moby->oclass==0xed4) vars->move.radius=1.0f;
    if(moby->oclass==MOBY_CLASS_RECEIVER_BOT) vars->move.radius=1.1f;
    if(vars->accel==0.0f && vars->speed==0.0f && vars->attack_accel==0.0f && vars->attack_speed==0.0f) {
        float a=g_shooter_motion_defaults.walk_speed,b=g_shooter_motion_defaults.run_speed;
        float c=g_shooter_motion_defaults.strafe_speed,d=g_shooter_motion_defaults.back_speed;
        float e=g_shooter_motion_defaults.turn_rate,f=g_shooter_motion_defaults.aim_rate;
        vars->accel=a;
        vars->speed=b;
        vars->attack_accel=c;
        vars->attack_speed=d;
        vars->turn_accel=e;
        vars->turn_speed=f;
        vars->attack_turn_accel=e;
        vars->attack_turn_speed=f;
    }
    moby_set_controller_speed_limits(moby,vars->accel*PAL_ACCEL(PER_SEC_SQ(1)),vars->speed*PAL_SPEED(PER_SEC(1)),vars->turn_accel*PAL_ACCEL(DEG_PER_SEC_SQ(1)),vars->turn_speed*PAL_SPEED(DEG_PER_SEC(1)));
    random_angle=math_random_float_range(20.0f,40.0f);
    vars->move.weave_max_frames=120; vars->move.weave_min_frames=180;
    vars->move.weave_angle=random_angle*DEG(1);
    {
        void *initial_position=(unsigned char *)vars->wander.home;
        void *position=(unsigned char *)moby->position;
        qcopy(initial_position,position);
    }
    vars->wander.height=vars->move.radius;
    vars->wander.home_radius=5.0f;
    vars->wander.hero_radius=5.0f;
    vars->sight_area_now=vars->sight_area;
    vars->state_timer=math_random_int_range(0,45);
    path_get_entry_length(vars->jump_points);
    path_get_entry_length(vars->move.area_path);
    path_get_entry_length(vars->reaction.area_path);
    path_get_entry_length(vars->walk_area);
    path_get_entry_length(vars->alert_walk_area);
    vars->move.area_path=vars->walk_area;
    moby_set_path(moby,vars->start_path,-1);
    if(vars->wake_flags!=0) vars->wake_flags=1;
    moby_apply_pending_speed_limits_pal(moby);
    moby_release_shared_resource(moby);
    switch(moby->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2: vars->part_kind=0; vars->blocks.parts=0; break;
    case 0xed4:
    case MOBY_CLASS_RECEIVER_BOT: vars->part_kind=2; break;
    }
    moby_start_or_forward_anim_pal(moby,rand()&1,0,1.0f);
    if(vars->waits_asleep!=0) {
        moby_set_state(moby,0,1);
        moby->anim_speed=0;
    } else if(vars->is_linked!=0) {
        moby->in_view=0;
        moby->flags|=1;
        moby_set_state(moby,0,2);
    } else moby_set_state(moby,2,2);
    return 0;
}
