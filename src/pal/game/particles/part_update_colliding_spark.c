#include "include_asm.h"

#include "common.h"
#include "structs/vector.h"
extern int CollLine(void *, void *, int, void *, void *);
extern void vec_clear_128(void *);
extern int gfx_pack_color_floats(float, float, float, float);
void part_kill(void *);
int FastDecTimer(short *);
extern void FastVecAdd(char *, char *, char *);
extern int CollLine(void *, void *, int, void *, void *);
extern char g_coll_hit_position[];
extern void FastVecAdd(char *, char *, char *);
extern int gfx_pack_color_floats(float, float, float, float);
extern void FastVecAdd(char *, char *, char *);

/* func_002C38E0 is in the -G8 sibling. */

/* Advances a spark, stops it on collision, and decays its RGBA channels. */
void part_update_colliding_spark_pal(char *p) {
 float v[4];char *q;
 if(!p)return;
 q=p+32;*(float *)(p+0xC)+=-120.00001f;
 FastVecAdd((char *)v,p+16,q);
 if(*(float *)q!=0 || *(float *)(q+4)!=0 || *(float *)(q+8)!=0){
 if(CollLine(p+16,v,2,p,0)){*(VecQuad *)(p+0x10)=*(VecQuad *)g_coll_hit_position;vec_clear_128(q);*(float *)(p+0xC)+=*(float *)(p+0xC);}
 else {*(VecQuad *)(p+0x10)=*(VecQuad *)v;if(*(float *)(q+0xC)!=0)*(float *)(q+8)+=*(float *)(q+0xC);else *(float *)(q+8)+=-0.009072f;}}
 if(*(float *)(q+0x1C)<=0 || FastDecTimer((short *)(p+10)) || *(float *)(p+0xC)<0 || v[0]<0.01f || v[1]<0.01f || v[2]<0.01f){part_kill(p);return;}
 *(float *)(q+0x10)+=-0.012f;if(*(float *)(q+0x10)<0)*(float *)(q+0x10)=0;
 *(float *)(q+0x14)+=-0.036012f;if(*(float *)(q+0x14)<0)*(float *)(q+0x14)=0;
 *(float *)(q+0x18)+=-0.060000002f;if(*(float *)(q+0x18)<0)*(float *)(q+0x18)=0;
 if(*(float *)(q+0x1C)<0)*(float *)(q+0x1C)=0;
 *(int *)(p+4)=gfx_pack_color_floats(*(float *)(q+0x10),*(float *)(q+0x14),*(float *)(q+0x18),*(float *)(q+0x1C));p[8]--;
}
