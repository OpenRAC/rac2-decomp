#include "names.h"
/* func_PAL_L11_0045DCE0 (2,500 bytes): the PAL copy of func_L11_004580E8
 * (src/levels/11_joba/joba_shot_update.c). 50 Hz changes: gravity 1/360 -> 0.004, particle
 * life 120 -> 100, spark frame count spin -> (spin * 5 + 2) / 6, case 5 rates and the spin clamp
 * (0.004..0.12) rescaled. A `Quad *c` for scratch.v.c makes gcse PRE number sp+0x40 before sp+0x30.
 * -frac2-sched-fp-const-temp-first orders the particle-loop preheader constants (1.0 first);
 * -frac2-ga-addr-equiv-no-new-save keeps `axis` out of $fp so reload rematerialises it as `la`
 * at the call, as in the v1.01 copy.
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaShot2Vars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 speed;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 damping;
    /* 0x30 */ f32 turn;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ f32 acceleration;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 gravity;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad_5C[0x64];
    /* 0xC0 */ f32 unk_C0[4];
    /* 0xD0 */ u8 pad_D0[0x58];
    /* 0x128 */ u8 unk_128;
    /* 0x129 */ u8 pad_129[0x7];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ u8 pad_134[0x14];
    /* 0x148 */ u8 unk_148;
    /* 0x149 */ u8 pad_149[0x1];
    /* 0x14A */ u8 unk_14A;
    /* 0x14B */ u8 pad_14B[0x5];
    /* 0x150 */ s32 duration;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ void *unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ void *unk_164;
    /* 0x168 */ u8 pad_168[0x4];
    /* 0x16C */ s16 lifetime;
    /* 0x16E */ u16 unk_16E;
    /* 0x170 */ s32 sound;
} JobaShot2Vars;

typedef int Quad __attribute__((mode(TI)));
extern int FloatToInt(float);
extern float IntToFloat(int),math_random_float_range(float,float),vec_length_xy(void *),FastAddRotations(float,float),vec_distance_squared_xy(void *,void *);
extern int math_random_int_below(int),CollLine(void *,void *,int,void *,int),coll_test_point(void *,int,void *,float),flag_set_first_pending(void *),fast_dec_word_timer(void *),snd_is_voice_playing_for_owner(void *,int),PlayMobySound(int,int,void *);
extern void *moby_get_hit(void *,unsigned int,int);
extern int moby_turn_toward_target_and_step(void *,void *,float);
extern float math_step_value_toward_target(void *,void *,float,float,float,float);
extern int FastDecTimer(void *);
extern void moby_set_state(void *,int,int),FastVecAdd(void *,void *,void *),vec_scale_to_length(void *,void *,float),FastVecScale(void *,void *,float),reflect_vector(void *,void *,void *),LerpVector4(void *,void *,void *,float),snd_stop_voice(int),part_init_effect_record(void *,void *,int,float);
extern void gfx_add_draw_callback_third(void (*)(void *),void *);
extern int coll_process_hit(float,void *,int,void *,void *);
typedef struct { int unused; int mode; short unused8; u8 alpha, duration; } ParticleAttributes;
typedef struct { char unused[10]; s16 lifetime; char unused12[20]; ParticleAttributes attributes; } Particle;
extern Particle *SpawnSpinningSparkParticle(void *,int,float,float,float,void *,unsigned,int,float);
extern char *arena_get_center_point(void *);
extern char *SpawnExplosion(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern void joba_shot_spawn_smoke(void *);
typedef struct { char pad0[0x18]; char *hit; int count; float point[4]; float pad30[4]; float normal[4]; } Collision;
extern Collision g_collision_l11_result;
extern char g_sound_state[];
/* Whether the moby hit belongs to the same class as this one's owner. */
static inline int func_IsOwnerClass(char *hit,JobaShot2Vars *vars) {
 int same=0;
 if(hit && vars->unk_15C)same=*(s16 *)(hit+0xAA)==*(s16 *)(((char *)vars->unk_15C)+0xAA);
 return same;
}
extern Quad g_identity_l11_matrix;
extern float g_joba_shot_probe_distance SDATA(D_L11_001B1F80);
extern float g_joba_shot_speed_scale SDATA(D_L11_001B1F88);
extern float g_joba_shot_bounce_scale SDATA(D_L11_001B1F8C);
extern float g_joba_shot_height_offset SDATA(D_L11_001B1F94);
extern float g_joba_shot_float_param SDATA(D_L11_001B1F98);
extern float g_joba_shot_explosion_size SDATA(D_L11_001B1FA8);
extern float g_joba_shot_hit_damage SDATA(D_L11_001B1FAC);
extern float g_joba_shot_trigger_distance SDATA(D_L11_001B1F9C);
extern int g_joba_shot_lifetime SDATA(D_L11_001B1F84);
extern int g_joba_shot_max_bounces SDATA(D_L11_001B1F90);
extern int g_joba_shot_duration SDATA(D_L11_001B1FA4);
typedef struct { float x,y,z; } FadeColor;
extern FadeColor g_joba_shot_fade_color;
/* Per-frame update of the Joba bouncing shot (moby class 3616): it flies and bounces with a spark trail, fades, then explodes (PAL: 50 Hz timings). */
void joba_shot_update_pal(Moby *p) {
 JobaShot2Vars *q=p->pvars;
 char *other,*entry;
 union { struct { float a[4],b[4],c[4]; } v; char damage[48]; } scratch;
 float f; int i,n; unsigned int r,g,blue;
 switch(p->state) {
 case 0: {
  q->unk_148=FloatToInt(15);q->unk_14A=FloatToInt(4);
  {float speed, max, damping, turn, gravity, limit;
  q->unk_160=math_random_float_range(-q->unk_160,q->unk_160)*0.017453294f;
  p->update_dist=128;q->unk_24=0;
  speed=0.3f;max=0.75f;damping=0.5f;turn=1.134464144706726f;gravity=0.004f;limit=0.523598849773407f;
  q->unk_128=3;q->unk_130=0;
  q->gravity=gravity;
  q->speed=speed;q->unk_28=max;q->damping=damping;q->turn=turn;q->unk_50=limit;q->unk_54=0.1f;
  q->unk_58|=0x14;p->scale*=g_joba_shot_speed_scale;q->sound=-1;
  p->flags=(p->flags&~MOBY_IS_TARGET)|MOBY_HIDDEN | MOBY_NO_ANIM;p->collision=0;
  }
  moby_set_state(p,1,-1);return;
 }
 case 2:case 3:
  FastVecAdd(scratch.v.a,p->position,q->unk_C0);
  q->unk_C0[2]-=q->gravity;
  if(p->state==3 && q->unk_C0[2]<0) p->state=2;
  FastDecTimer(&q->lifetime);
  if(q->lifetime) {
   Quad *axis=&g_identity_l11_matrix;
   for(i=0;i<3;i++) {float third=0.3333f,scale=45000; /* FAKEMATCH: set-once copies so loop pass 1 hoists both */
    {Quad *c=(Quad *)scratch.v.c;*c=*(Quad *)p->position;LerpVector4(scratch.v.b,c,scratch.v.a,(float)i*third);}
    n=math_random_int_below(6);if(math_random_int_below(2))n=-n;
    f=IntToFloat((g_joba_shot_lifetime*5+2)/6);
    {
    float t=(float)q->lifetime/f*scale+5000;
    Particle *particle;
    particle=SpawnSpinningSparkParticle(scratch.v.b,n,0.025f,1,1,axis,0x80808080,0,t);
    if(particle) {ParticleAttributes *attributes;particle->lifetime=100;attributes=&particle->attributes;attributes->mode=2;attributes->alpha=127;attributes->duration=(u8)particle->lifetime;}
    }
   }
  }
  if(CollLine(p->position,scratch.v.a,0,p,0) && !func_IsOwnerClass(g_collision_l11_result.hit,q)) qcopy(p->position,g_collision_l11_result.point);
  else qcopy(p->position,scratch.v.a);
  if(!coll_test_point(p->position,0,p,g_joba_shot_probe_distance))break;
  if(p->state!=2) {Collision *col=&g_collision_l11_result;if(!(p->position[2]-col->point[2]<0))break;}
  {Collision *col=&g_collision_l11_result;
  if(func_IsOwnerClass(col->hit,q))break;}
  vec_scale_to_length(scratch.v.b,g_collision_l11_result.normal,g_joba_shot_probe_distance);
  FastVecAdd(p->position,g_collision_l11_result.point,scratch.v.b);
  reflect_vector(q->unk_C0,q->unk_C0,g_collision_l11_result.normal);
  PlayMobySound(1,0,p);
  if(p->state==2) {float bounce;p->state=3;bounce=g_joba_shot_bounce_scale;(q->unk_16E)++;FastVecScale(q->unk_C0,q->unk_C0,bounce);}
  if((s16)q->unk_16E>=g_joba_shot_max_bounces) p->state=5;
  break;
 case 4: {
  float f;
  if(flag_set_first_pending(p)){int duration=g_joba_shot_duration;q->duration=duration;q->unk_154=1/IntToFloat(duration);}
  *(FadeColor *)scratch.v.a=g_joba_shot_fade_color;
  f=(float)q->duration*q->unk_154;
  r=FloatToInt((scratch.v.a[0]-255)*f+255);g=FloatToInt(scratch.v.a[1]*f);blue=FloatToInt(scratch.v.a[2]*f);
  {unsigned int color=blue<<16;
  color|=0xFF000000;
  color|=g<<8;
  color|=r;
  p->glow_color=color;}
  if(fast_dec_word_timer(&q->duration))moby_set_state(p,6,-1);
  break;
 }
 case 5: {
  float f,t;
  if(flag_set_first_pending(p)) {
   p->unk_BC=0;f=math_random_float_range(15,40)*0.017453294f;if(math_random_int_below(2))f=-f;
   t=g_joba_shot_float_param;
   q->unk_160=f;moby_set_controller_speed_limits(p,(t+t)*0.0004000000189989805f,t*0.020000001415610313f,0.0016755163669586182f,0.12566372752189636f);
  } else if(!p->unk_BC) {
   other=arena_get_center_point(p->parent);
   if(p->position[2]<*(float *)(other+8)+g_joba_shot_height_offset) {
    float *height=&p->position[2];
    other=arena_get_center_point(p->parent);
    math_step_value_toward_target(height,&q->unk_C0[2],*(float *)(other+8)+g_joba_shot_height_offset,q->acceleration,q->acceleration,q->unk_48);
   }else p->unk_BC=1;
  }else if(p->unk_BC==1) {
   if(p->in_view)moby_turn_toward_target_and_step(p,((char *)q->unk_164)+16,q->unk_160);
   other=arena_get_center_point(p->parent);p->position[2]=*(float *)(other+8)+g_joba_shot_height_offset;
   if(p->in_view) {f=vec_distance_squared_xy(p->position,((char *)q->unk_164)+16);if(f<g_joba_shot_trigger_distance*g_joba_shot_trigger_distance)moby_set_state(p,4,-1);}
  }
  if(!snd_is_voice_playing_for_owner(p,q->sound)) q->sound=PlayMobySound(2,4,p);
  break;
 }
 case 6:
  if(flag_set_first_pending(p)) {
   SpawnExplosion(p->position,1,10,10,2,20,60,1,g_joba_shot_explosion_size,0,1,1,0,0);
   PlayMobySound(0,0,p);part_init_effect_record(scratch.damage,p,0x810001,q->unk_158);
   scratch.damage[24]=2;scratch.damage[25]=1;*(u16 *)(scratch.damage+26)=(u16)p->oclass;
   coll_process_hit(g_joba_shot_hit_damage,p->position,16,p,scratch.damage);
   p->collision=0;p->flags=(p->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;moby_set_state(p,1,-1);
  if(snd_is_voice_playing_for_owner(p,q->sound)) {
   int sound=q->sound;if(sound!=-1){entry=g_sound_state+sound*0x70;if(*(char **)(entry+0x88)==p&&*(u8 *)(entry+0x74))snd_stop_voice(sound);}
   q->sound=-1;
  }return;
  }
  break;
 default: case 1: break;
 }
 {
  float f;
  float min,max;
  f=vec_length_xy(q->unk_C0);min=0.004000000189989805f;max=0.12000000476837158f;
  if(f<min)f=min;if(f>max)f=max;
  f=f-min;
  p->rot[1]=FastAddRotations(
    ({float fraction=f/0.11600000411272049f;
      (fraction*7+1)*0.017453294f;}),p->rot[1]);
 }
 if(p->state>=2)gfx_add_draw_callback_third(joba_shot_spawn_smoke,p);
 if(p->parent) {other=arena_get_center_point(p->parent);if(p->position[2]<*(float *)(other+8)-1){p->collision=0;p->flags=(p->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;moby_set_state(p,1,-1);}}
 if(moby_get_hit(p,0x10000,0))moby_set_state(p,6,-1);
 p->hit_slot=MOBY_NO_HIT;if(p->state_time<0xFFFF)(p->state_time)++;
}
