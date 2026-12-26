#include "include_asm.h"

#include "common.h"
#include "pvars/extermibot.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern s32 snd_is_voice_playing_for_owner(void *, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void snd_stop_voice(int);
extern SoundVoices g_sound_state;
extern u8 *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);
extern void FastVecSub(float *, const float *, const float *);
extern void FastVecAdd(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern void vec_random_direction(void *,float,float);
extern float IntToFloat(int);
extern int snd_is_voice_playing_for_owner(void *,int),PlayMobySound(int,int,void *);
extern void snd_stop_voice(int);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern void make_hit_descriptor(void *,void *,int,void *,float);
extern int CollLine(void *,void *,int,void *,void *);
extern void part_spawn_large_spark_smoke_pal(char *,int);
extern struct { u8 pad[24];u8 *object;u8 pad1[4];float position[4] __attribute__((aligned(16))); } g_hero_ground_hit;
extern int g_frame_l18_counter __attribute__((sda));
typedef struct {
 u8 pad[0x7e4]; u8 *attached; u8 gap[0x1c]; s16 timer, mode;
} DamoselBeamState;
extern s32 snd_is_voice_playing_for_owner(void *, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void snd_stop_voice(int);

/* Runs the Extermibot's electric beam: it charges, shoots out to the target, sticks to what it hits, and then pulls back. It also throws sparks where the beam lands. (PAL: 50 Hz timings) */
void extermibot_beam_update_pal(Moby *obj) {
 float beam_start[4] __attribute__((aligned(16))),beam_end[4] __attribute__((aligned(16))),dir[4] __attribute__((aligned(16)));
 struct { float direction[4] __attribute__((aligned(16))); int owner,mode; u8 type,flags;u16 id; float distance;int enabled; } hit;
 ExtermibotVars *vars=obj->pvars;
 u8 *other;float frac;
 moby_transform_joint_to_world((void *)vars->child_7C8,0,beam_start);moby_transform_joint_to_world((void *)vars->child_7C8,1,beam_end);vars->cable_progress=0;
 switch(vars->cable_phase) {
 case 0:
  qcopy(vars->cable_start,beam_start);qcopy(vars->cable_end,beam_end);qcopy(vars->cable_target,beam_end);qcopy(vars->cable_origin,beam_start);
  if(vars->voice_slot!=-1) {
   VoicePoolRow *entry = VOICE_ROW(vars->voice_slot);
   if((u8 *)entry->voice.moby==obj && entry->voice.state)snd_stop_voice(vars->voice_slot);
  }
  vars->voice_slot=-1;break;
 case 1:
  qcopy(vars->cable_start,beam_start);qcopy(vars->cable_end,beam_end);qcopy(vars->cable_target,beam_end);qcopy(vars->cable_origin,beam_start);
  coll_sweep_from_object(obj,beam_start,0x10001,0,1,0,0.2f,(float)vars->info.damage,1);
  if(vars->cable_frames>=6) {
   u8 *target=vars->cable_goal;
   u8 *p3=vars->swing_sizes_b,*p2=vars->swing_sizes_a,*p1=vars->swing_speeds_b,*p0=vars->swing_speeds_a;
   int i;
   for(i=1;i>=0;i--) {
    vec_random_direction(p0,0.2792527f,0.34906593f);
    vec_random_direction(p1,0.2792527f,0.34906593f);
    vec_random_direction(p2,2,5);vec_random_direction(p3,2,5);
    p0+=0xa0;p1+=0xa0;p2+=0xa0;p3+=0xa0;
   }
   vars->cable_frames=0;vars->cable_phase=2;
   if(!snd_is_voice_playing_for_owner(obj,vars->voice_slot))vars->voice_slot=PlayMobySound(1,4,obj);
   if((void *)vars->target_7BC)qcopy(target,vars->target_7BC->position);else qcopy(target,vars->aim.position);
  } else vars->cable_progress=IntToFloat(vars->cable_frames)/IntToFloat(5);
  break;
 case 2:
  qcopy(vars->cable_start,beam_start);qcopy(vars->cable_target,beam_end);
  coll_sweep_from_object(obj,beam_start,0x10001,0,1,0,0.2f,(float)vars->info.damage,1);
  if(vars->cable_frames<5) {
   frac=IntToFloat(vars->cable_frames)/IntToFloat(4);
   vars->cable_end[0]=beam_start[0]+(vars->cable_goal[0]-beam_start[0])*frac;
   vars->cable_end[1]=beam_start[1]+(vars->cable_goal[1]-beam_start[1])*frac;
   vars->cable_end[2]=beam_start[2]+(vars->cable_goal[2]-beam_start[2])*frac;
   qcopy(vars->cable_origin,vars->cable_end);
   FastVecSub(dir,vars->cable_end,vars->cable_start);vec_scale_to_length(dir,dir,0.040000003f);
   make_hit_descriptor(&hit,obj,0x210001,dir,(float)vars->info.damage);
   hit.type=5;hit.flags=3;hit.id=(u16)obj->oclass;
   if(CollLine(vars->cable_start,vars->cable_end,0,obj,&hit)) {
    part_spawn_large_spark_smoke_pal(vars->cable_end,15);qcopy(vars->cable_goal,vars->cable_end);vars->cable_frames=0;
    if(g_hero_ground_hit.object) {
     float *point=g_hero_ground_hit.position;
     u8 *attached;
     vars->cable_phase=3;attached=g_hero_ground_hit.object;vars->attached=attached;
     qcopy(vars->cable_end,point);qcopy(vars->attached_position,attached+0x10);
    } else vars->cable_phase=4;
   }
  } else {vars->cable_phase=4;part_spawn_large_spark_smoke_pal(vars->cable_end,10);}
  break;
 case 3:
  qcopy(vars->cable_start,beam_start);qcopy(vars->cable_target,beam_end);
  if(vars->cable_frames<43 && (other=vars->attached) && other[0x20]!=254 && other[0x20]!=253) {
   FastVecSub(dir,other+0x10,vars->attached_position);FastVecAdd(vars->cable_end,vars->cable_end,dir);
   qcopy(vars->cable_origin,vars->cable_end);qcopy(vars->attached_position,((u8 *)vars->attached)+0x10);
   if((g_frame_l18_counter&15)==(((int)obj>>8)&15))part_spawn_large_spark_smoke_pal(vars->cable_end,1);
  } else {
   DamoselBeamState *state=(DamoselBeamState *)vars;
   state->attached=0;state->mode=4;state->timer=0;
  }
  break;
 case 4:
  qcopy(vars->cable_start,beam_start);qcopy(vars->cable_target,beam_end);
  if(vars->cable_frames<4) {
   frac=IntToFloat(vars->cable_frames)/IntToFloat(4);
   vars->cable_end[0]=vars->cable_goal[0]+(beam_start[0]-vars->cable_goal[0])*frac;
   vars->cable_end[1]=vars->cable_goal[1]+(beam_start[1]-vars->cable_goal[1])*frac;
   vars->cable_end[2]=vars->cable_goal[2]+(beam_start[2]-vars->cable_goal[2])*frac;
   vars->cable_origin[0]=vars->cable_goal[0]+(beam_end[0]-vars->cable_goal[0])*frac;
   vars->cable_origin[1]=vars->cable_goal[1]+(beam_end[1]-vars->cable_goal[1])*frac;
   vars->cable_origin[2]=vars->cable_goal[2]+(beam_end[2]-vars->cable_goal[2])*frac;
  } else {
   vars->cable_frames=0;vars->cable_phase=0;
   { u8 *p3=vars->swing_sizes_b,*p2=vars->swing_sizes_a,*p1=vars->swing_speeds_b,*p0=vars->swing_speeds_a;
   int i;
   for(i=1;i>=0;i--) {
    vec_random_direction(p0,0.2792527f,0.34906593f);
    vec_random_direction(p1,0.2792527f,0.34906593f);
    vec_random_direction(p2,1,1.7f);vec_random_direction(p3,1,1.7f);
    p0+=0xa0;p1+=0xa0;p2+=0xa0;p3+=0xa0;
   } }
  }
 }
 extermibot_update_arc_offsets(obj);
}
