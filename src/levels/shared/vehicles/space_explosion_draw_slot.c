#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpaceExplosionVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
} SpaceExplosionVars;

typedef int BurstQuad __attribute__((mode(TI)));
typedef union { BurstQuad q; float f[4]; } BurstVector;
extern void part_reset_emitter_slot_effect(char *);
extern float func_003067D8(void *,void *);
extern void func_003719A8(int,int,void *,int);
extern int func_003062A0(void *);
extern void func_003068F8(void *,void *,float),func_00306630(void *,void *,void *);
extern float func_00332B50(float,float),func_00332C18(void);
extern int func_00332AF8(int,int),func_00332AB8(int);
extern char *func_00347040(void *,int,float,void *,int,int,float,float,float);
extern char *func_00346748(void *,void *);
extern void func_0033B330(void *,float,float,float);
extern int func_00336380(int,int);
extern char *func_00345D48(void *,void *,int,int,int,int,int,int,int,float);
extern void func_002FF698(void *,void *),DrawAnimatedMeshAndGlowEffect(void);
extern int g_effect_timers[] __attribute__((sda));
extern char g_camera_l05_position[],g_unit_dir_vec[],g_emitter_group_positions[];
extern float g_effect_scale_base __attribute__((sda));
/* On its first frame picks a particle speed scale from its distance to g_camera_l05_position and plays a
   sound. Until the slot's 5-frame timer runs out it then bursts out sparks, debris and smoke,
   and every frame it queues its mesh and glow for drawing. */
void space_explosion_draw_slot(Moby *moby)
{
 BurstVector point,small,offset,particle_position,particle_velocity;
 SpaceExplosionVars *pvars=moby->pvars;
 int *timers=g_effect_timers;
 int color1,color2,duration;
 float scale,angle_a,angle_b;
 if (moby->state==0) {
  part_reset_emitter_slot_effect(moby);moby->state=1;
  timers[*(int *)pvars]=5;
  if(func_003067D8(moby->position,g_camera_l05_position)>200.0f) pvars->unk_04=4;
  else if(func_003067D8(moby->position,g_camera_l05_position)>100.0f) pvars->unk_04=2;
  else if(func_003067D8(moby->position,g_camera_l05_position)>25.0f) pvars->unk_04=1;
  else if(func_003067D8(moby->position,g_camera_l05_position)>0.0f) pvars->unk_04=0.5f;
  func_003719A8(10,0,moby,0xFBF);
 }
 if(!func_003062A0(&g_effect_timers[*(int *)pvars]) && !pvars->unk_08) {
  int i;
  void *small_ptr=&small,*position_ptr=&particle_position;
  for(i=0;i<4;i++) {
   int j;
   char *particle,*particle_data;
   float lim;
   scale=g_effect_scale_base*8.0f;
   qcopy(&point,g_emitter_group_positions+*(int *)pvars*64+i*16);
   point.f[0]+=0.1f;
   func_003068F8(small_ptr,g_unit_dir_vec,0.20000002f);
   func_003068F8(&offset,g_unit_dir_vec,0.5f);
   func_00306630(&point,&point,&offset);
   scale*=3.0f;
   lim=10.0f;
   for(j=0;(float)j<(lim=10.0f);j++) {
    particle_position.f[0]=point.f[0];particle_position.f[1]=point.f[1];particle_position.f[2]=point.f[2];
    particle_velocity.f[0]=(func_00332B50(0,0.1f)+ -0.05f)*pvars->unk_04;
    particle_velocity.f[1]=(func_00332B50(0,0.1f)+ -0.05f)*pvars->unk_04;
    particle_velocity.f[2]=(func_00332B50(0,0.1f)+ -0.05f)*pvars->unk_04;
    duration=func_00332AF8(-3,3);
    particle=func_00347040(position_ptr,duration,0,&particle_velocity,0x7F204080,0,1,1.02f,scale*210000.0f);
    if(particle) {
     particle_data=particle+0x20;
     *(unsigned short *)(particle+0xA)=100;
     *(unsigned char *)(particle+8)=func_00332AB8(255);
     *(unsigned char *)(particle+3)=0x48;
     *(int *)(particle_data+4)=2;*(unsigned char *)(particle_data+0xA)=127;
     *(unsigned char *)(particle_data+0xB)=*(unsigned char *)(particle+0xA);
    }
   }
  }
  if(!pvars->unk_08) {
   int k;
   for(k=0;k<10;k++) {
    char *particle,*particle_data;
    float lim;
    point.f[0]=func_00332B50(-0.3f,0.3f)*pvars->unk_04;
    point.f[1]=func_00332B50(-0.3f,0.3f)*pvars->unk_04;
    point.f[2]=func_00332B50(-0.3f,0.3f)*pvars->unk_04;point.f[3]=0;
    particle=func_00346748(moby->position,&point);
    if(particle) {
     particle_data=particle+0x30;
     func_003068F8(&point,&point,1.0f);func_00306630(particle+0x10,moby->position,&point);
     qcopy(particle+0x20,moby->position);
     *(float *)(particle_data+0xC)=1;*(float *)(particle+0x1C)=0.05f;*(float *)(particle+0x2C)=0.25f;
    }
   }
   for(k=0;k<10;k++) {
    char *particle;
    angle_a=func_00332C18();angle_b=func_00332C18();
    func_0033B330(&point,func_00332B50(7,10.5f)*(pvars->unk_04*0.016666668f),angle_b,angle_a);
    point.f[2]+=0.050000004f;
    color1=func_00336380(0x4F007FFF,0);color2=func_00336380(0x1F00007F,0);
    duration=func_00332AF8(60,120);
    particle=func_00345D48(moby->position,&point,color1,color2,duration,1,-1,-1,0,40000.0f);
    if(particle) *(int *)(particle+0x2C)=0;
   }
  }
 }
 func_002FF698(DrawAnimatedMeshAndGlowEffect,moby);
}
