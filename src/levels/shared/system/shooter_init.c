#include "common.h"
#include "missions.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "globals/shooter_motion_defaults.h"

extern CheckpointState g_level_checkpoint_l18;

extern ShooterMotionDefaults g_shooter_motion_defaults __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_saved_mission_flags[];
/* Sets up a new shooter enemy: speeds, turn rates, sight angles and starting state (idle, hidden or active). */
int shooter_init(Moby *object)
{
    ReceiverBotVars *state;
    float randomAngle;
    unsigned int ownerClass;
    if(object->mission != MISSION_NONE) {
        if(MISSION_IS_DONE(object->mission)!=0) {
            if(g_level_checkpoint_l18.mobys.gone[object->uid]!=0) return 1;
        }
    }
    state=object->pvars;
    ownerClass=object->update_dist;
    state->reaction.behavior=9;
    state->reaction.small_anim=7; state->reaction.big_anim=8;
    state->reaction.tumble_anim=0xff;
    state->reaction.radius=0.4f;
    state->reaction.height=0.4f;
    state->reaction.gravity=PER_SEC_SQ(15);
    state->reaction.big_top_time=5; state->reaction.big_land_time=11; state->info.morph=1;
    state->reaction.state=10;
    state->reaction.speed=PER_SEC(11);
    state->reaction.rise_speed=PER_SEC(5);
    state->reaction.fall_gravity=PER_SEC_SQ(30);
    state->reaction.bounce=0.4f;
    state->update_dist=ownerClass;
    state->reaction.small_land_time=6;
    state->reaction.death_anim=8; state->reaction.air_anim=9;
    state->reaction.drag=PER_SEC_SQ(15);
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
    state->move.max_slope=DEG(70);
    randomAngle=math_random_float_range(20.0f,25.0f);
    { float turn_speed=g_shooter_motion_defaults.turn_speed;
    state->move.arrive_distance=0.5f;
    state->move.walk_anim=0; state->move.run_anim=0;
    state->move.walk_angle=randomAngle*DEG(1);
    state->move.gravity=turn_speed*PER_SEC_SQ(1); }
    if(object->oclass==MOBY_CLASS_RECEIVER_BOT_3) state->move.radius=1.0f;
    if(object->oclass==MOBY_CLASS_RECEIVER_BOT) state->move.radius=1.1f;
    if(state->accel==0.0f && state->speed==0.0f && state->attack_accel==0.0f && state->attack_speed==0.0f) {
        float walk_speed=g_shooter_motion_defaults.walk_speed,run_speed=g_shooter_motion_defaults.run_speed;
        float strafe_speed=g_shooter_motion_defaults.strafe_speed,back_speed=g_shooter_motion_defaults.back_speed;
        float turn_rate=g_shooter_motion_defaults.turn_rate,aim_rate=g_shooter_motion_defaults.aim_rate;
        state->accel=walk_speed;
        state->speed=run_speed;
        state->attack_accel=strafe_speed;
        state->attack_speed=back_speed;
        state->turn_accel=turn_rate;
        state->turn_speed=aim_rate;
        state->attack_turn_accel=turn_rate;
        state->attack_turn_speed=aim_rate;
    }
    moby_set_controller_speed_limits(object,state->accel*PER_SEC_SQ(1),state->speed*PER_SEC(1),state->turn_accel*DEG_PER_SEC_SQ(1),state->turn_speed*DEG_PER_SEC(1));
    randomAngle=math_random_float_range(20.0f,40.0f);
    state->move.weave_max_frames=120; state->move.weave_min_frames=180;
    state->move.weave_angle=randomAngle*DEG(1);
    {
        WanderState *initialPosition=&state->wander;
        void *position=(unsigned char *)object->position;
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
    switch(object->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2: state->part_kind=0; state->blocks.parts=0; break;
    case 0xed4 /* moby class 3796 */:
    case MOBY_CLASS_RECEIVER_BOT: state->part_kind=2; break;
    }
    moby_start_or_forward_anim(object,rand()&1,0,1.0f);
    if(state->waits_asleep!=0) {
        moby_set_state(object,0,RECEIVER_BOT_LIES);
        object->anim_speed=0;
    } else if(state->is_linked!=0) {
        object->in_view=0;
        object->flags|=MOBY_HIDDEN;
        moby_set_state(object,0,RECEIVER_BOT_SLEEPS);
    } else moby_set_state(object,RECEIVER_BOT_STANDS,RECEIVER_BOT_SLEEPS);
    return 0;
}
