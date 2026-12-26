#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void vec_add_random_offset(void *, float);
extern float vec_distance_xy(void *, void *);
extern void moby_queue_hit(void *, int, int, void *, void *, float);
extern char *part_spawn_debris_pal(void *, int, int, int, int, int, int, float, float);
extern unsigned char *g_part_tex_burst_ember_table;
extern char *g_particle_pool_base[] __attribute__((sda));
extern int FastTweenColor(int,int,float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int func_001163B0(void);
void part_kill(void *);
int FastDecTimer(short *);
extern float IntToFloat(int v);
extern void FastVecAdd(char *, char *, char *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int func_001163B0(void);
extern void FastVecAdd(char *, char *, char *);
extern int FastTweenColor(int, int, float);
extern void FastVecAdd(char *, char *, char *);
extern float IntToFloat(int v);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

/* func_PAL_002C3798 uses the quadword-copy profile in 002C2A88-qcopy.c. */

/* Updates a burst effect in three modes: 0 fades in, then becomes a debris emitter or dies;
   1 spawns debris each frame and pushes the hero when close; 2 is flying debris that fades
   its colour and size. */
void part_update_burst_effect_pal(char *p) {
 char *q=p+32; Vec4 v; int i; float f, a, speed;
 switch(*(unsigned char *)(q+0x14)) {
 case 0: {
  float duration=IntToFloat(*(unsigned char *)(q+0x11));
  *(int *)(p+4)=FastTweenColor(0xff4080ff,0,(duration-IntToFloat(*(short *)(p+0xA)))/duration);
  if(FastDecTimer((short *)(p+10))) {
   if(*(unsigned char *)(q+0x10)==1)part_kill(p);
   else {*(unsigned char *)(q+0x14)=1;*(short *)(p+0xA)=*(unsigned char *)(q+0x12);}
  }
  break; }
 case 1:
  for(i=0;i<*(unsigned char *)(q+0x13);i++) {
   qcopy(&v,p+16);
   vec_add_random_offset(&v,0.05f);
   speed=1.0f;
   if(*(short *)(p+0xA)<8)speed=IntToFloat(*(short *)(p+0xA))*0.125f;
   part_spawn_debris_pal(&v,2,*(unsigned char *)(q+0x11),*(unsigned char *)(q+0x12),*(unsigned char *)(q+0x13),*(unsigned char *)(q+0x15),*(int *)(q+0x18),*(float *)(q+0x1C),speed);
  }
  if(FastDecTimer((short *)(p+10)))part_kill(p);
  { char *pos=&g_hero.motion; Hero *hero;
  if(vec_distance_xy(p+16,pos)<0.3f) {
   hero=(Hero *)(pos-128);
   if(hero->motion.pos[2]<*(float *)(p+0x18)+1.2f) {
   FastVecSub(&v,pos,p+16);
   vec_scale_to_length(&v,&v,1.0f);v.f[2]=1.0f;
   moby_queue_hit(hero->moby,*(int *)(q+0x18),1,p+16,&v,*(float *)(q+0x1C));
  }}
  }
  break;
 case 2:
  FastVecAdd(p+16,p+16,q);
  a=IntToFloat(*(unsigned char *)(q+0x15));
  f=(a-IntToFloat(*(short *)(p+0xA)))/a;
  *(int *)(p+4)=FastTweenColor((*(unsigned char *)(q+0x16)<<24)|0x4060,0x8fafff,f);
  if(f<0.6f)*(float *)(p+0xC)+=10836.001f;else *(float *)(p+0xC)-=2.016e+04f;
  p[2]=g_part_tex_burst_ember_table[func_001163B0()&7];
  if((((p-g_particle_pool_base[0])>>6)&1))p[8]++;else p[8]--;
  if(FastDecTimer((short *)(p+10)))part_kill(p);
  break;
 }
}
