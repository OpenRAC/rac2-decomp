#include "common.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/particle.h"

#define FIRE_PICTURES 8
extern char *part_spawn_debris_pal(void *, int, int, int, int, int, int, float, float);
extern u8 *g_part_tex_burst_ember_table;
extern char *g_particle_pool[] __attribute__((sda));
extern int rand(void);
void part_kill(void *);
extern int rand(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 pad_17[0x1];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
} PartUpdateBurstEffectQ;

/* Updates a burst effect in three modes: 0 fades in, then becomes a debris emitter or dies;
   1 spawns debris each frame and pushes the hero when close; 2 is flying debris that fades
   its colour and size. */
void part_update_burst_effect_pal(Particle *p) {
 PartUpdateBurstEffectQ *q=p->data; Vec4 v; int i; float f, a, speed;
 switch(q->unk_14) {
 case 0: {
  float duration=IntToFloat(q->unk_11);
  p->color=FastTweenColor(0xff4080ff,0,(duration-IntToFloat(p->timer))/duration);
  if(FastDecTimer(&p->timer)) {
   if(q->unk_10==1)part_kill(p);
   else {q->unk_14=1;p->timer=q->unk_12;}
  }
  break; }
 case 1:
  for(i=0;i<q->unk_13;i++) {
   qcopy(&v,p->position);
   vec_add_random_offset(&v,0.05f);
   speed=1.0f;
   if(p->timer<8)speed=IntToFloat(p->timer)*0.125f;
   part_spawn_debris_pal(&v,2,q->unk_11,q->unk_12,q->unk_13,q->unk_15,q->unk_18,q->unk_1C,speed);
  }
  if(FastDecTimer(&p->timer))part_kill(p);
  { char *pos=&g_hero.motion; Hero *hero;
  if(vec_distance_xy(p->position,pos)<0.3f) {
   hero=(Hero *)(pos-128);
   if(hero->motion.pos[2]<p->position[2]+1.2f) {
   FastVecSub(&v,pos,p->position);
   vec_scale_to_length(&v,&v,1.0f);v.f[2]=1.0f;
   moby_queue_hit(hero->moby,q->unk_18,1,p->position,&v,q->unk_1C);
  }}
  }
  break;
 case 2:
  FastVecAdd(p->position,p->position,q);
  a=IntToFloat(q->unk_15);
  f=(a-IntToFloat(p->timer))/a;
  p->color=FastTweenColor((q->unk_16<<24)|0x4060,0x8fafff,f);
  if(f<0.6f)p->size+=10836.001f;else p->size-=20160.0f;
  p->texture=g_part_tex_burst_ember_table[rand()&7];
  if(((((char *)p-g_particle_pool[0])>>6)&1))p->spin++;else p->spin--;
  if(FastDecTimer(&p->timer))part_kill(p);
  break;
 }
}
