#include "names.h"
/* func_L11_004580E8 (2,476 bytes, Joba level 11 only). Own unit:
 * -O2 -G8 -ffunction-sections -g -frac2-sched-call-addr-float -frac2-la-float-vars-last
 * (config/cflags.txt). Case 0 stores its floats in retail's order (0x4C gravity, then 0x20,
 * 0x28, 0x2C, 0x30, 0x50 limit, 0x54 0.1f). -frac2-sched-call-addr-float keeps a call's
 * address MEM from depending on pending FP stores (case 5's store order);
 * -frac2-la-float-vars-last allocates FP user variables after temporaries in local-alloc, so
 * 0.1 takes $f0 before gravity and limit (case 0), as retail (docs/build/compiler-notes.md).
 * Owner standard of 12 November 2026; forced on everywhere they change 136 and 436 functions.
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
/* Per-frame update of a flying shot (moby class 3616): it bounces off walls, fades its colour, explodes with damage when done, and drops out if it falls below the floor. */
void joba_shot_update(Moby *moby) {
 JobaShot2Vars *pvars=moby->pvars;
 char *center,*voice;
 union { struct { float a[4],b[4],c[4]; } v; char damage[48]; } scratch;
 float f; int i,n; unsigned int red,green,blue;
 /* States: 0 set up, 2 and 3 flying (3 is rising after a bounce), 4 color fade, 5 climbing and
    waiting for the target, 6 explode. */
 switch(moby->state) {
 case 0: {
  pvars->unk_148=FloatToInt(15);pvars->unk_14A=FloatToInt(4);
  {float speed, max, damping, turn, gravity, limit;
  pvars->unk_160=math_random_float_range(-pvars->unk_160,pvars->unk_160)*0.017453294f;
  moby->update_dist=128;pvars->unk_24=0;
  speed=0.3f;max=0.75f;damping=0.5f;turn=1.134464144706726f;gravity=0.0027777778450399637f;limit=0.523598849773407f;
  pvars->unk_128=3;pvars->unk_130=0;
  pvars->gravity=gravity;
  pvars->speed=speed;pvars->unk_28=max;pvars->damping=damping;pvars->turn=turn;pvars->unk_50=limit;pvars->unk_54=0.1f;
  pvars->unk_58|=0x14;moby->scale*=g_joba_shot_speed_scale;pvars->sound=-1;
  moby->flags=(moby->flags&~MOBY_IS_TARGET)|MOBY_HIDDEN | MOBY_NO_ANIM;moby->collision=0;
  }
  moby_set_state(moby,1,-1);return;
 }
 case 2:case 3:
  FastVecAdd(scratch.v.a,moby->position,pvars->unk_C0);
  pvars->unk_C0[2]-=pvars->gravity;
  if(moby->state==3 && pvars->unk_C0[2]<0) moby->state=2;
  FastDecTimer(&pvars->lifetime);
  if(pvars->lifetime) {
   Quad *axis=&g_identity_l11_matrix;
   for(i=0;i<3;i++) {
    *(Quad *)scratch.v.c=*(Quad *)moby->position;LerpVector4(scratch.v.b,scratch.v.c,scratch.v.a,(float)i*0.3333f);
    n=math_random_int_below(6);if(math_random_int_below(2))n=-n;
    f=IntToFloat(g_joba_shot_lifetime);
    {
    int life=120,mode=2,alpha=127;
    float scale=45000;
    Particle *particle=SpawnSpinningSparkParticle(scratch.v.b,n,0.025f,1,1,axis,0x80808080,0,
      ({float lifetime=(float)pvars->lifetime/f;
        lifetime*scale+5000;}));
    if(particle) {ParticleAttributes *attributes;particle->lifetime=life;attributes=&particle->attributes;attributes->mode=mode;attributes->alpha=alpha;attributes->duration=(u8)particle->lifetime;}
    }
   }
  }
  if(CollLine(moby->position,scratch.v.a,0,moby,0) && !func_IsOwnerClass(g_collision_l11_result.hit,pvars)) qcopy(moby->position,g_collision_l11_result.point);
  else qcopy(moby->position,scratch.v.a);
  if(!coll_test_point(moby->position,0,moby,g_joba_shot_probe_distance))break;
  if(moby->state!=2) {Collision *col=&g_collision_l11_result;if(!(moby->position[2]-col->point[2]<0))break;}
  {Collision *col=&g_collision_l11_result;
  if(func_IsOwnerClass(col->hit,pvars))break;}
  vec_scale_to_length(scratch.v.b,g_collision_l11_result.normal,g_joba_shot_probe_distance);
  FastVecAdd(moby->position,g_collision_l11_result.point,scratch.v.b);
  reflect_vector(pvars->unk_C0,pvars->unk_C0,g_collision_l11_result.normal);
  PlayMobySound(1,0,moby);
  if(moby->state==2) {float bounce;moby->state=3;bounce=g_joba_shot_bounce_scale;(pvars->unk_16E)++;FastVecScale(pvars->unk_C0,pvars->unk_C0,bounce);}
  if((s16)pvars->unk_16E>=g_joba_shot_max_bounces) moby->state=5;
  break;
 case 4: {
  float f;
  if(flag_set_first_pending(moby)){int duration=g_joba_shot_duration;pvars->duration=duration;pvars->unk_154=1/IntToFloat(duration);}
  *(FadeColor *)scratch.v.a=g_joba_shot_fade_color;
  f=(float)pvars->duration*pvars->unk_154;
  red=FloatToInt((scratch.v.a[0]-255)*f+255);green=FloatToInt(scratch.v.a[1]*f);blue=FloatToInt(scratch.v.a[2]*f);
  {unsigned int color=blue<<16;
  color|=0xFF000000;
  color|=green<<8;
  color|=red;
  moby->glow_color=color;}
  if(fast_dec_word_timer(&pvars->duration))moby_set_state(moby,6,-1);
  break;
 }
 case 5: {
  float f,t;
  if(flag_set_first_pending(moby)) {
   moby->unk_BC=0;f=math_random_float_range(15,40)*0.017453294f;if(math_random_int_below(2))f=-f;
   t=g_joba_shot_float_param;
   pvars->unk_160=f;moby_set_controller_speed_limits(moby,(t+t)*0.00027777778450399637f,t*0.01666666753590107f,0.0011635529808700085f,0.10471977293491364f);
  } else if(!moby->unk_BC) {
   center=arena_get_center_point(moby->parent);
   if(moby->position[2]<*(float *)(center+8)+g_joba_shot_height_offset) {
    float *height=&moby->position[2];
    center=arena_get_center_point(moby->parent);
    math_step_value_toward_target(height,&pvars->unk_C0[2],*(float *)(center+8)+g_joba_shot_height_offset,pvars->acceleration,pvars->acceleration,pvars->unk_48);
   }else moby->unk_BC=1;
  }else if(moby->unk_BC==1) {
   if(moby->in_view)moby_turn_toward_target_and_step(moby,((char *)pvars->unk_164)+16,pvars->unk_160);
   center=arena_get_center_point(moby->parent);moby->position[2]=*(float *)(center+8)+g_joba_shot_height_offset;
   if(moby->in_view) {f=vec_distance_squared_xy(moby->position,((char *)pvars->unk_164)+16);if(f<g_joba_shot_trigger_distance*g_joba_shot_trigger_distance)moby_set_state(moby,4,-1);}
  }
  if(!snd_is_voice_playing_for_owner(moby,pvars->sound)) pvars->sound=PlayMobySound(2,4,moby);
  break;
 }
 case 6:
  if(flag_set_first_pending(moby)) {
   SpawnExplosion(moby->position,1,10,10,2,20,60,1,g_joba_shot_explosion_size,0,1,1,0,0);
   PlayMobySound(0,0,moby);part_init_effect_record(scratch.damage,moby,0x810001,pvars->unk_158);
   scratch.damage[24]=2;scratch.damage[25]=1;*(u16 *)(scratch.damage+26)=(u16)moby->oclass;
   coll_process_hit(g_joba_shot_hit_damage,moby->position,16,moby,scratch.damage);
   moby->collision=0;moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;moby_set_state(moby,1,-1);
  if(snd_is_voice_playing_for_owner(moby,pvars->sound)) {
   int sound=pvars->sound;if(sound!=-1){voice=g_sound_state+sound*0x70;if(*(char **)(voice+0x88)==moby&&*(u8 *)(voice+0x74))snd_stop_voice(sound);}
   pvars->sound=-1;
  }return;
  }
  break;
 default: case 1: break;
 }
 {
  float f;
  float min,max;
  f=vec_length_xy(pvars->unk_C0);min=0.0033333336468786f;max=0.10000000894069672f;
  if(f<min)f=min;if(f>max)f=max;
  f=f-min;
  moby->rot[1]=FastAddRotations(
    ({float fraction=f/0.09666667878627777f;
      (fraction*7+1)*0.017453294f;}),moby->rot[1]);
 }
 if(moby->state>=2)gfx_add_draw_callback_third(joba_shot_spawn_smoke,moby);
 if(moby->parent) {center=arena_get_center_point(moby->parent);if(moby->position[2]<*(float *)(center+8)-1){moby->collision=0;moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;moby_set_state(moby,1,-1);}}
 if(moby_get_hit(moby,0x10000,0))moby_set_state(moby,6,-1);
 moby->hit_slot=MOBY_NO_HIT;if(moby->state_time<0xFFFF)(moby->state_time)++;
}
