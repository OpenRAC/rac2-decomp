#include "common.h"
#include "moby_classes.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/cloud_object.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern char *g_hit_result_l10 NOT_SDA;
extern Moby *g_cloud_boss_actor __attribute__((sda));
extern Vec4 g_coll_hit_normal_l10;

/* Tests the cloud object against a point; on a hit it gets a velocity, toward the boss for a class 0xFBF
   hit, otherwise bounced from the hit vector. */
void cloud_object_bounce_velocity_pal(Moby *object)
{
    Vec4 direction;
    CloudObjectVars *work=object->pvars,*hit;
    if(!coll_test_point(object->position,16,object,0.8f))return;
    hit=g_hit_result_l10;
    if(hit && (((Moby *)hit)->oclass)==MOBY_CLASS_EQUIPMENT_HOLDER) {
        if(!g_cloud_boss_actor)return;
        direction.q=(*(VecQuad *)g_cloud_boss_actor->rot_rows[0]);
        vec_scale_to_length(&direction,&direction,0.32000002f);
        (*(VecQuad *)work->direction)=direction.q;
    }else {
        (*(VecQuad *)work->direction)=g_coll_hit_normal_l10.q;
        vec_scale_to_length(work,work,0.040000003f);
    }
}
