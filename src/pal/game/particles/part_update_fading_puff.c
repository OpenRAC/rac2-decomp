#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"
/* part_update_fading_puff_pal, the PAL copy of part_update_fading_puff: the same C, where wrap (*(float *)(q+12)-1.0f) (({e}) * 1.2f). */
static __inline__ float ParticleLifetimeFraction(float remaining, float lifetime)
{
 return remaining / lifetime;
}

void part_update_fading_puff_pal(Particle *p)
{
 char *q=p->data, *pos=p->position;
 float f,denom;
 int color, rgb, alpha;
 p->spin=(unsigned char)p->spin+(unsigned char)q[8];
 FastVecAdd(pos,pos,&p->data[16]);
 if (p->position[3]!=0.0f) {
  if (p->position[3]==2.0f) vec_transform_or_copy(pos,pos);
  p->position[3]=2.0f;
 }
 p->size *= 1.0f+(((*(float *)(q+0xC)-1.0f)) * 1.2f);
 if (*(int *)(q+4)==0) {
  if (FastDecTimer((u8 *)p+10)) {
   *(int *)(q+4)=1; p->timer=17;
   color=*(int *)q|0x7f000000;
  } else {
   alpha=FloatToInt((float)(8-p->timer)*12.0f);
   rgb=*(int *)q;
   color=((alpha+32)<<24)|rgb;
  }
 } else if (*(int *)(q+4)==2) {
  if (FastDecTimer((u8 *)p+10)) { part_kill(p); return; }
  else {
   denom=IntToFloat((unsigned char)q[11]);
   color=(FloatToInt((float)(unsigned char)q[10] * ParticleLifetimeFraction((float)p->timer,denom))<<24)|(*(int *)q&0xffffff);
  }
 } else if (*(int *)(q+4)==3) {
  FastDecTimer((u8 *)p+10);
  f=IntToFloat((unsigned char)q[11]-p->timer)/ *(float *)(q+0x1C);
  if (f>1.0f) f=1.0f;
  p->color=(FloatToInt((float)(unsigned char)q[10]*f)<<24)|(*(int *)q&0xffffff);
  if ((unsigned char)q[11]-p->timer>=FloatToInt(*(float *)(q+0x1C))) {
   alpha=FloatToInt(*(float *)(q+0x1C));
   *(int *)(q+4)=2; q[11]=(unsigned char)q[11]-alpha;
  }
  return;
 } else {
  if (FastDecTimer((u8 *)p+10)) { part_kill(p); return; }
  else color=(FloatToInt((float)p->timer*7.470588f)<<24)|*(int *)q;
 }
 p->color=color;
}
