#include "common.h"
#include "vector_math.h"
#include "game/moby.h"


#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/particle.h"
extern char *part_spawn_debris_pal(void *, int, int, int, int, int, int, float, float);
extern unsigned char *g_part_tex_burst_ember_table;
extern char *g_particle_pool[] __attribute__((sda));
extern int rand(void);
void part_kill(void *);
extern int rand(void);

/* Updates a burst effect in three modes: 0 fades in, then becomes a debris emitter or dies;
   1 spawns debris each frame and pushes the hero when close; 2 is flying debris that fades
   its colour and size. */
void part_update_burst_effect_pal(Particle *p) {
 char *q=p->data; Vec4 v; int i; float f, a, speed;
 switch(*(unsigned char *)(q+0x14)) {
 case 0: {
  float duration=IntToFloat(*(unsigned char *)(q+0x11));
  p->color=FastTweenColor(0xff4080ff,0,(duration-IntToFloat(p->timer))/duration);
  if(FastDecTimer(&p->timer)) {
   if(*(unsigned char *)(q+0x10)==1)part_kill(p);
   else {*(unsigned char *)(q+0x14)=1;p->timer=*(unsigned char *)(q+0x12);}
  }
  break; }
 case 1:
  for(i=0;i<*(unsigned char *)(q+0x13);i++) {
   qcopy(&v,p->position);
   vec_add_random_offset(&v,0.05f);
   speed=1.0f;
   if(p->timer<8)speed=IntToFloat(p->timer)*0.125f;
   part_spawn_debris_pal(&v,2,*(unsigned char *)(q+0x11),*(unsigned char *)(q+0x12),*(unsigned char *)(q+0x13),*(unsigned char *)(q+0x15),*(int *)(q+0x18),*(float *)(q+0x1C),speed);
  }
  if(FastDecTimer(&p->timer))part_kill(p);
  { char *pos=&g_hero.motion; Hero *hero;
  if(vec_distance_xy(p->position,pos)<0.3f) {
   hero=(Hero *)(pos-128);
   if(hero->motion.pos[2]<p->position[2]+1.2f) {
   FastVecSub(&v,pos,p->position);
   vec_scale_to_length(&v,&v,1.0f);v.f[2]=1.0f;
   moby_queue_hit(hero->moby,*(int *)(q+0x18),1,p->position,&v,*(float *)(q+0x1C));
  }}
  }
  break;
 case 2:
  FastVecAdd(p->position,p->position,q);
  a=IntToFloat(*(unsigned char *)(q+0x15));
  f=(a-IntToFloat(p->timer))/a;
  p->color=FastTweenColor((*(unsigned char *)(q+0x16)<<24)|0x4060,0x8fafff,f);
  if(f<0.6f)p->size+=10836.001f;else p->size-=20160.0f;
  p->texture=g_part_tex_burst_ember_table[rand()&7];
  if(((((char *)p-g_particle_pool[0])>>6)&1))p->spin++;else p->spin--;
  if(FastDecTimer(&p->timer))part_kill(p);
  break;
 }
}
