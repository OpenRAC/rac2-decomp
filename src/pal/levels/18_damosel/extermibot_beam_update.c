#include "common.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/moby.h"
#include "structs/collision.h"

#include "pvars/extermibot.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern void part_spawn_large_spark_smoke_pal(char *,int);
extern CollisionHit g_collision_hit_l18;
extern int g_level_frame_count_l18 __attribute__((sda));

/* Runs the Extermibot's electric beam: it charges, shoots out to the target, sticks to what it hits, and then pulls back. It also throws sparks where the beam lands. (PAL: 50 Hz timings) */
void extermibot_beam_update_pal(Moby *obj) {
 float start_point[4] __attribute__((aligned(16))),end_point[4] __attribute__((aligned(16))),delta[4] __attribute__((aligned(16)));
 struct { float direction[4] __attribute__((aligned(16))); int owner,mode; u8 type,flags;u16 id; float distance;int enabled; } hit;
 ExtermibotVars *vars=obj->pvars;
 u8 *stuck_moby;float frac;
 moby_transform_joint_to_world(vars->child_7C8,0,start_point);moby_transform_joint_to_world(vars->child_7C8,1,end_point);vars->cable_progress=0;
 switch(vars->cable_phase) {
 case 0:
  qcopy(vars->cable_start,start_point);qcopy(vars->cable_end,end_point);qcopy(vars->cable_target,end_point);qcopy(vars->cable_origin,start_point);
  if(vars->voice_slot!=-1) {
   VoicePoolRow *entry = VOICE_ROW(vars->voice_slot);
   if((u8 *)entry->voice.moby==obj && entry->voice.state)snd_stop_voice(vars->voice_slot);
  }
  vars->voice_slot=-1;break;
 case 1:
  qcopy(vars->cable_start,start_point);qcopy(vars->cable_end,end_point);qcopy(vars->cable_target,end_point);qcopy(vars->cable_origin,start_point);
  coll_sweep_from_object(obj,start_point,0x10001,0,1,0,0.2f,(float)vars->info.damage,1);
  if(vars->cable_frames>=6) {
   u8 *target=vars->cable_goal;
   u8 *amplitudes_b=vars->swing_sizes_b,*amplitudes_a=vars->swing_sizes_a,*angle_speeds_b=vars->swing_speeds_b,*angle_speeds_a=vars->swing_speeds_a;
   int i;
   for(i=1;i>=0;i--) {
    vec_random_direction(angle_speeds_a,0.2792527f,0.34906593f);
    vec_random_direction(angle_speeds_b,0.2792527f,0.34906593f);
    vec_random_direction(amplitudes_a,2,5);vec_random_direction(amplitudes_b,2,5);
    angle_speeds_a+=0xa0;angle_speeds_b+=0xa0;amplitudes_a+=0xa0;amplitudes_b+=0xa0;
   }
   vars->cable_frames=0;vars->cable_phase=2;
   if(!snd_is_voice_playing_for_owner(obj,vars->voice_slot))vars->voice_slot=PlayMobySound(1,4,obj);
   if(vars->target_7BC)qcopy(target,vars->target_7BC->position);else qcopy(target,vars->aim.position);
  } else vars->cable_progress=IntToFloat(vars->cable_frames)/IntToFloat(5);
  break;
 case 2:
  qcopy(vars->cable_start,start_point);qcopy(vars->cable_target,end_point);
  coll_sweep_from_object(obj,start_point,0x10001,0,1,0,0.2f,(float)vars->info.damage,1);
  if(vars->cable_frames<5) {
   frac=IntToFloat(vars->cable_frames)/IntToFloat(4);
   vars->cable_end[0]=start_point[0]+(vars->cable_goal[0]-start_point[0])*frac;
   vars->cable_end[1]=start_point[1]+(vars->cable_goal[1]-start_point[1])*frac;
   vars->cable_end[2]=start_point[2]+(vars->cable_goal[2]-start_point[2])*frac;
   qcopy(vars->cable_origin,vars->cable_end);
   FastVecSub(delta,vars->cable_end,vars->cable_start);vec_scale_to_length(delta,delta,0.040000003f);
   make_hit_descriptor(&hit,obj,0x210001,delta,(float)vars->info.damage);
   hit.type=5;hit.flags=3;hit.id=(u16)obj->oclass;
   if(CollLine(vars->cable_start,vars->cable_end,0,obj,&hit)) {
    part_spawn_large_spark_smoke_pal(vars->cable_end,15);qcopy(vars->cable_goal,vars->cable_end);vars->cable_frames=0;
    if(g_collision_hit_l18.moby) {
     float *point=g_collision_hit_l18.point.f;
     Moby *attached;
     vars->cable_phase=3;attached=g_collision_hit_l18.moby;vars->attached=(unsigned char *)attached;
     qcopy(vars->cable_end,point);qcopy(vars->attached_position,attached->position);
    } else vars->cable_phase=4;
   }
  } else {vars->cable_phase=4;part_spawn_large_spark_smoke_pal(vars->cable_end,10);}
  break;
 case 3:
  qcopy(vars->cable_start,start_point);qcopy(vars->cable_target,end_point);
  if(vars->cable_frames<43 && (stuck_moby=vars->attached) && stuck_moby[0x20]!=254 && stuck_moby[0x20]!=253) {
   FastVecSub(delta,stuck_moby+0x10,vars->attached_position);FastVecAdd(vars->cable_end,vars->cable_end,delta);
   qcopy(vars->cable_origin,vars->cable_end);qcopy(vars->attached_position,(vars->attached)+0x10);
   if((g_level_frame_count_l18&15)==(((int)obj>>8)&15))part_spawn_large_spark_smoke_pal(vars->cable_end,1);
  } else {
   ExtermibotVars *state=vars;
   state->attached=0;state->cable_phase=4;state->cable_frames=0;
  }
  break;
 case 4:
  qcopy(vars->cable_start,start_point);qcopy(vars->cable_target,end_point);
  if(vars->cable_frames<4) {
   frac=IntToFloat(vars->cable_frames)/IntToFloat(4);
   vars->cable_end[0]=vars->cable_goal[0]+(start_point[0]-vars->cable_goal[0])*frac;
   vars->cable_end[1]=vars->cable_goal[1]+(start_point[1]-vars->cable_goal[1])*frac;
   vars->cable_end[2]=vars->cable_goal[2]+(start_point[2]-vars->cable_goal[2])*frac;
   vars->cable_origin[0]=vars->cable_goal[0]+(end_point[0]-vars->cable_goal[0])*frac;
   vars->cable_origin[1]=vars->cable_goal[1]+(end_point[1]-vars->cable_goal[1])*frac;
   vars->cable_origin[2]=vars->cable_goal[2]+(end_point[2]-vars->cable_goal[2])*frac;
  } else {
   vars->cable_frames=0;vars->cable_phase=0;
   { u8 *amplitudes_b=vars->swing_sizes_b,*amplitudes_a=vars->swing_sizes_a,*angle_speeds_b=vars->swing_speeds_b,*angle_speeds_a=vars->swing_speeds_a;
   int i;
   for(i=1;i>=0;i--) {
    vec_random_direction(angle_speeds_a,0.2792527f,0.34906593f);
    vec_random_direction(angle_speeds_b,0.2792527f,0.34906593f);
    vec_random_direction(amplitudes_a,1,1.7f);vec_random_direction(amplitudes_b,1,1.7f);
    angle_speeds_a+=0xa0;angle_speeds_b+=0xa0;amplitudes_a+=0xa0;amplitudes_b+=0xa0;
   } }
  }
 }
 extermibot_update_arc_offsets(obj);
}
