#include "common.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/vector.h"
#include "structs/particle.h"
void part_kill(void *);
extern char g_coll_hit_position[];

/* Advances a spark, stops it on collision, and decays its RGBA channels. */
void part_update_colliding_spark_pal(Particle *p) {
 float v[4];char *q;
 if(!p)return;
 q=p->data;p->size+=-120.00001f;
 FastVecAdd(v,p->position,q);
 if(*(float *)q!=0 || *(float *)(q+4)!=0 || *(float *)(q+8)!=0){
 if(CollLine(p->position,v,2,p,0)){vec_copy(p->position, g_coll_hit_position);vec_clear_128(q);p->size+=p->size;}
 else {vec_copy(p->position, v);if(*(float *)(q+0xC)!=0)*(float *)(q+8)+=*(float *)(q+0xC);else *(float *)(q+8)+=-0.009072f;}}
 if(*(float *)(q+0x1C)<=0 || FastDecTimer(&p->timer) || p->size<0 || v[0]<0.01f || v[1]<0.01f || v[2]<0.01f){part_kill(p);return;}
 *(float *)(q+0x10)+=-0.012f;if(*(float *)(q+0x10)<0)*(float *)(q+0x10)=0;
 *(float *)(q+0x14)+=-0.036012f;if(*(float *)(q+0x14)<0)*(float *)(q+0x14)=0;
 *(float *)(q+0x18)+=-0.060000002f;if(*(float *)(q+0x18)<0)*(float *)(q+0x18)=0;
 if(*(float *)(q+0x1C)<0)*(float *)(q+0x1C)=0;
 p->color=gfx_pack_color_floats(*(float *)(q+0x10),*(float *)(q+0x14),*(float *)(q+0x18),*(float *)(q+0x1C));p->spin--;
}
