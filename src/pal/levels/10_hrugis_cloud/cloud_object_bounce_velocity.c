#include "include_asm.h"

#include "common.h"
#include "pvars/cloud_object.h"
#include "structs/moby.h"
#include "structs/vector.h"
typedef union { VecQuad bits;float f[4]; } Vector4;
extern s32 coll_test_point(void *,s32,void *,float);
extern void vec_scale_to_length(void *,void *,float);
extern char *g_tether_l10_hit_result NOT_SDA;
extern char *g_cloud_boss_actor __attribute__((sda));
extern Vector4 g_probe_hit_vector;

/* Tests the cloud object against a point; on a hit it gets a velocity, toward the boss for a class 0xFBF
   hit, otherwise bounced from the hit vector. */
void cloud_object_bounce_velocity_pal(Moby *object)
{
    Vector4 direction;
    char *work=(object->pvars),*hit;
    if(!coll_test_point(object->position,16,object,0.8f))return;
    hit=g_tether_l10_hit_result;
    if(hit && (*(s16 *)((char *)(hit)+0xAA))==0xFBF) {
        if(!g_cloud_boss_actor)return;
        direction.bits=(*(VecQuad *)((char *)(g_cloud_boss_actor)+0xC0));
        vec_scale_to_length(&direction,&direction,0.32000002f);
        (*(VecQuad *)((CloudObjectVars *)work)->direction)=direction.bits;
    }else {
        (*(VecQuad *)((CloudObjectVars *)work)->direction)=g_probe_hit_vector.bits;
        vec_scale_to_length(work,work,0.040000003f);
    }
}
