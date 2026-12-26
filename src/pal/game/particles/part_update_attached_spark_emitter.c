#include "include_asm.h"

#include "common.h"
extern char *part_spawn_owned_spark(int,void *,float,float,int,int,int,void *);
extern void euler_to_matrix(void *,void *);
extern void transform_vector(void *,void *,void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void vec_clear_128(void *);
extern int color_decrease_alpha(void *, int);
void part_kill(void *);
int FastDecTimer(short *);
extern float IntToFloat(int v);
extern void FastVecAdd(char *, char *, char *);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecScale(void *, void *, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(char *, char *, char *);
extern void FastVecAdd(char *, char *, char *);
extern float IntToFloat(int v);
extern float FastSin(float);
extern int color_decrease_alpha(void *, int);

/* func_002C3F88 uses the quadword-copy profile in 002C3F88-qcopy.c. */

/* Updates an attached spark and emits children; mode 1 orbits its owner.
 * The interleaved prototype preserves each EE argument register bank. */
void part_update_attached_spark_emitter_pal(char *p) {
 char *q=p+32; float v[4], w[4], rot[4], mat[16]; char *child;
 if(*(short *)(q+0x1C)==0) {
  if(color_decrease_alpha(p+4,*(short *)(q+0x1A))) {part_kill(p);return;}
  if(*(char **)(q+0xC)) {
   v[0]=*(float *)(p+0x20);v[1]=*(float *)(q+4);v[2]=*(float *)(q+8);
   FastVecScale(v,v,IntToFloat(*(short *)(q+0x18)));
   FastVecAdd(p+16,*(char **)(q+0xC)+16,(char *)v);
  }
  return;
 }
 if(FastDecTimer((short *)(p+10)) || (*(short *)(p+0xA)<8 && color_decrease_alpha(p+4,16))) {part_kill(p);return;}
 if(*(short *)(q+0x1C)==1)part_spawn_owned_spark(0,p+16,0,0,8,0,*(signed char *)(p+7),0);
 else {
  v[0]=*(float *)(q);v[1]=*(float *)(q+4);v[2]=*(float *)(q+8);
  child=part_spawn_owned_spark(*(int *)(q+0xC),p+16,0,0,8,0,*(signed char *)(p+7),v);
  if(child) *(short *)(child+0x38)=*(short *)(q+0x18);
 }
 if(*(short *)(q+0x1C)==1) {
  qcopy(p+16,*(char **)(q+0xC)+16);
  v[0]=FastCos(*(float *)(q+0x10))*2.25f;
  v[1]=FastSin(*(float *)(q+0x10))*2.25f;
  v[2]=v[0]; v[0]=0;
  w[0]=FastCos(*(float *)(q+0x14))*0.28f;
  w[1]=FastSin(*(float *)(q+0x14))*0.28f;
  w[2]=w[0]; w[0]=0;
  vec_clear_128(rot);rot[1]=*(float *)(q+0x10);
  euler_to_matrix(mat,rot);transform_vector(w,w,mat);
  FastVecAdd((char *)v,(char *)v,(char *)w);
  matrix_mul_vec3(v,v,*(char **)(q+0xC)+192);
  FastVecAdd(p+16,p+16,(char *)v);
  *(float *)(q+0x10)=FastAddRotations(*(float *)(q+0x10),0.019198624f);
  *(float *)(q+0x14)=FastAddRotations(*(float *)(q+0x14),0.08726648f);
 }
}
