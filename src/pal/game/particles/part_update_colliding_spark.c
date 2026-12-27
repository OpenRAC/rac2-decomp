#include "common.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/vector.h"
#include "structs/particle.h"
void part_kill(void *);
extern char g_coll_hit_position[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} PartUpdateCollidingSparkQ;

/* Advances a spark, stops it on collision, and decays its RGBA channels. */
void part_update_colliding_spark_pal(Particle *p) {
 float v[4];PartUpdateCollidingSparkQ *q;
 if(!p)return;
 q=p->data;p->size+=-120.00001f;
 FastVecAdd(v,p->position,q);
 if(*(float *)q!=0 || q->unk_04!=0 || q->unk_08!=0){
 if(CollLine(p->position,v,2,p,0)){vec_copy(p->position, g_coll_hit_position);vec_clear_128(q);p->size+=p->size;}
 else {vec_copy(p->position, v);if(q->unk_0C!=0)q->unk_08+=q->unk_0C;else q->unk_08+=-0.009072f;}}
 if(q->unk_1C<=0 || FastDecTimer(&p->timer) || p->size<0 || v[0]<0.01f || v[1]<0.01f || v[2]<0.01f){part_kill(p);return;}
 q->unk_10+=-0.012f;if(q->unk_10<0)q->unk_10=0;
 q->unk_14+=-0.036012f;if(q->unk_14<0)q->unk_14=0;
 q->unk_18+=-0.060000002f;if(q->unk_18<0)q->unk_18=0;
 if(q->unk_1C<0)q->unk_1C=0;
 p->color=gfx_pack_color_floats(q->unk_10,q->unk_14,q->unk_18,q->unk_1C);p->spin--;
}
