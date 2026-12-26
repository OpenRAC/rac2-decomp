#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ExtermibotBeamVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ u8 pad_200[0x410];
    /* 0x610 */ f32 unk_610[4];
    /* 0x620 */ f32 unk_620[4];
    /* 0x630 */ u8 pad_630[0x80];
    /* 0x6B0 */ f32 unk_6B0[4];
    /* 0x6C0 */ f32 unk_6C0[4];
    /* 0x6D0 */ u8 pad_6D0[0x90];
    /* 0x760 */ f32 unk_760[4];
    /* 0x770 */ f32 unk_770[4];
    /* 0x780 */ u8 pad_780[0x3C];
    /* 0x7BC */ void *unk_7BC;
    /* 0x7C0 */ u8 pad_7C0[0x8];
    /* 0x7C8 */ void *unk_7C8;
    /* 0x7CC */ u8 pad_7CC[0x14];
    /* 0x7E0 */ f32 unk_7E0;
    /* 0x7E4 */ void *attached;
    /* 0x7E8 */ u8 pad_7E8[0x8];
    /* 0x7F0 */ s32 sound;
    /* 0x7F4 */ u8 pad_7F4[0x10];
    /* 0x804 */ s16 unk_804;
    /* 0x806 */ s16 unk_806;
} ExtermibotBeamVars;

extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern s32 snd_is_voice_playing_for_owner(void *, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void snd_stop_voice(int);
extern char g_sound_state[];
extern u8 *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);
extern void FastVecSub(float *, const float *, const float *);
extern void FastVecAdd(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern char g_sound_state[];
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
extern char g_sound_state[];
extern void snd_stop_voice(int);

/* Runs the Extermibot's electric beam: it charges, shoots out to the target, sticks to what it hits, and then pulls back. It also throws sparks where the beam lands. (PAL: 50 Hz timings) */
void extermibot_beam_update_pal(Moby *obj) {
 float beam_start[4] __attribute__((aligned(16))),beam_end[4] __attribute__((aligned(16))),dir[4] __attribute__((aligned(16)));
 struct { float direction[4] __attribute__((aligned(16))); int owner,mode; u8 type,flags;u16 id; float distance;int enabled; } hit;
 ExtermibotBeamVars *vars=obj->pvars;
 u8 *other;float frac;
 moby_transform_joint_to_world(vars->unk_7C8,0,beam_start);moby_transform_joint_to_world(vars->unk_7C8,1,beam_end);vars->unk_7E0=0;
 switch(vars->unk_806) {
 case 0:
  qcopy(vars->unk_610,beam_start);qcopy(vars->unk_620,beam_end);qcopy(vars->unk_6B0,beam_end);qcopy(vars->unk_6C0,beam_start);
  if(vars->sound!=-1) {
   u8 *entry=g_sound_state+vars->sound*0x70;
   if(*(u8 **)((u8 *)entry + 0x88)==obj && entry[0x74])snd_stop_voice(vars->sound);
  }
  vars->sound=-1;break;
 case 1:
  qcopy(vars->unk_610,beam_start);qcopy(vars->unk_620,beam_end);qcopy(vars->unk_6B0,beam_end);qcopy(vars->unk_6C0,beam_start);
  coll_sweep_from_object(obj,beam_start,0x10001,0,1,0,0.2f,(float)((u8 *)vars)[0x34],1);
  if(vars->unk_804>=6) {
   u8 *target=vars->unk_760;
   u8 *p3=(u8 *)vars+0x6a0,*p2=(u8 *)vars+0x690,*p1=(u8 *)vars+0x680,*p0=(u8 *)vars+0x670;
   int i;
   for(i=1;i>=0;i--) {
    vec_random_direction(p0,0.2792527f,0.34906593f);
    vec_random_direction(p1,0.2792527f,0.34906593f);
    vec_random_direction(p2,2,5);vec_random_direction(p3,2,5);
    p0+=0xa0;p1+=0xa0;p2+=0xa0;p3+=0xa0;
   }
   vars->unk_804=0;vars->unk_806=2;
   if(!snd_is_voice_playing_for_owner(obj,vars->sound))vars->sound=PlayMobySound(1,4,obj);
   if(vars->unk_7BC)qcopy(target,((u8 *)vars->unk_7BC)+0x10);else qcopy(target,vars->unk_1F0);
  } else vars->unk_7E0=IntToFloat(vars->unk_804)/IntToFloat(5);
  break;
 case 2:
  qcopy(vars->unk_610,beam_start);qcopy(vars->unk_6B0,beam_end);
  coll_sweep_from_object(obj,beam_start,0x10001,0,1,0,0.2f,(float)((u8 *)vars)[0x34],1);
  if(vars->unk_804<5) {
   frac=IntToFloat(vars->unk_804)/IntToFloat(4);
   vars->unk_620[0]=beam_start[0]+(vars->unk_760[0]-beam_start[0])*frac;
   vars->unk_620[1]=beam_start[1]+(vars->unk_760[1]-beam_start[1])*frac;
   vars->unk_620[2]=beam_start[2]+(vars->unk_760[2]-beam_start[2])*frac;
   qcopy(vars->unk_6C0,vars->unk_620);
   FastVecSub(dir,vars->unk_620,vars->unk_610);vec_scale_to_length(dir,dir,0.040000003f);
   make_hit_descriptor(&hit,obj,0x210001,dir,(float)((u8 *)vars)[0x34]);
   hit.type=5;hit.flags=3;hit.id=(u16)obj->oclass;
   if(CollLine(vars->unk_610,vars->unk_620,0,obj,&hit)) {
    part_spawn_large_spark_smoke_pal(vars->unk_620,15);qcopy(vars->unk_760,vars->unk_620);vars->unk_804=0;
    if(g_hero_ground_hit.object) {
     float *point=g_hero_ground_hit.position;
     u8 *attached;
     vars->unk_806=3;attached=g_hero_ground_hit.object;vars->attached=attached;
     qcopy(vars->unk_620,point);qcopy(vars->unk_770,attached+0x10);
    } else vars->unk_806=4;
   }
  } else {vars->unk_806=4;part_spawn_large_spark_smoke_pal(vars->unk_620,10);}
  break;
 case 3:
  qcopy(vars->unk_610,beam_start);qcopy(vars->unk_6B0,beam_end);
  if(vars->unk_804<43 && (other=vars->attached) && other[0x20]!=254 && other[0x20]!=253) {
   FastVecSub(dir,other+0x10,vars->unk_770);FastVecAdd(vars->unk_620,vars->unk_620,dir);
   qcopy(vars->unk_6C0,vars->unk_620);qcopy(vars->unk_770,((u8 *)vars->attached)+0x10);
   if((g_frame_l18_counter&15)==(((int)obj>>8)&15))part_spawn_large_spark_smoke_pal(vars->unk_620,1);
  } else {
   DamoselBeamState *state=(DamoselBeamState *)vars;
   state->attached=0;state->mode=4;state->timer=0;
  }
  break;
 case 4:
  qcopy(vars->unk_610,beam_start);qcopy(vars->unk_6B0,beam_end);
  if(vars->unk_804<4) {
   frac=IntToFloat(vars->unk_804)/IntToFloat(4);
   vars->unk_620[0]=vars->unk_760[0]+(beam_start[0]-vars->unk_760[0])*frac;
   vars->unk_620[1]=vars->unk_760[1]+(beam_start[1]-vars->unk_760[1])*frac;
   vars->unk_620[2]=vars->unk_760[2]+(beam_start[2]-vars->unk_760[2])*frac;
   vars->unk_6C0[0]=vars->unk_760[0]+(beam_end[0]-vars->unk_760[0])*frac;
   vars->unk_6C0[1]=vars->unk_760[1]+(beam_end[1]-vars->unk_760[1])*frac;
   vars->unk_6C0[2]=vars->unk_760[2]+(beam_end[2]-vars->unk_760[2])*frac;
  } else {
   vars->unk_804=0;vars->unk_806=0;
   { u8 *p3=(u8 *)vars+0x6a0,*p2=(u8 *)vars+0x690,*p1=(u8 *)vars+0x680,*p0=(u8 *)vars+0x670;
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
