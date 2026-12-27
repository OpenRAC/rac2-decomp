#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/particle.h"

#define COLOR_ALPHA(particle) (((s8 *)&(particle)->color)[3]) /* signed */

extern void euler_to_matrix(void *, void *);

extern char *part_spawn_orbit_spark(int,void *,float,float,int,int,int,void *);
void part_kill(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
} PartUpdateAttachedSparkEmitterQ;

/* Updates an attached spark and emits children; mode 1 orbits its owner.
 * The interleaved prototype preserves each EE argument register bank. */
void part_update_attached_spark_emitter_pal(Particle *p) {
 PartUpdateAttachedSparkEmitterQ *q=p->data; float v[4], w[4], rot[4], mat[16]; char *child;
 if(q->unk_1C==0) {
  if(color_decrease_alpha(&p->color,q->unk_1A)) {part_kill(p);return;}
  if(q->unk_0C) {
   v[0]=*(float *)(p->data);v[1]=q->unk_04;v[2]=q->unk_08;
   FastVecScale(v,v,IntToFloat(q->unk_18));
   FastVecAdd(p->position,q->unk_0C+16,v);
  }
  return;
 }
 if(FastDecTimer(&p->timer) || (p->timer<8 && color_decrease_alpha(&p->color,16))) {part_kill(p);return;}
 if(q->unk_1C==1)part_spawn_orbit_spark(0,p->position,0,0,8,0,*(signed char *)((u8 *)p+7),0);
 else {
  v[0]=*(float *)q;v[1]=q->unk_04;v[2]=q->unk_08;
  child=part_spawn_orbit_spark(*(int *)&q->unk_0C,p->position,0,0,8,0,*(signed char *)((u8 *)p+7),v);
  if(child) *(short *)(child+0x38)=q->unk_18;
 }
 if(q->unk_1C==1) {
  qcopy(p->position,q->unk_0C+16);
  v[0]=FastCos(q->unk_10)*2.25f;
  v[1]=FastSin(q->unk_10)*2.25f;
  v[2]=v[0]; v[0]=0;
  w[0]=FastCos(q->unk_14)*0.28f;
  w[1]=FastSin(q->unk_14)*0.28f;
  w[2]=w[0]; w[0]=0;
  vec_clear_128(rot);rot[1]=q->unk_10;
  euler_to_matrix(mat,rot);transform_vector(w,w,mat);
  FastVecAdd(v,v,w);
  matrix_mul_vec3(v,v,q->unk_0C+192);
  FastVecAdd(p->position,p->position,v);
  q->unk_10=FastAddRotations(q->unk_10,0.019198624f);
  q->unk_14=FastAddRotations(q->unk_14,0.08726648f);
 }
}
