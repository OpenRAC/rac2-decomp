#include "common.h"
#include "units.h"
#include "pvars/cloud_object.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/collision.h"
#include "vector_math.h"

extern char *g_hit_result_l10 NOT_SDA;
extern Moby *g_cloud_boss_actor __attribute__((sda));
extern Vec4 g_coll_hit_normal_l10;
/* Probes ahead of a cloud object and sets its drift: along the ship's heading if the ship is
   in the way, otherwise a default push. */
void cloud_probe_object_obstacle(Moby *object)
{
    Vec4 direction;
    CloudObjectVars *work=object->pvars,*hit;
    if(!coll_test_point(object->position,16,object,0.8f))return;
    hit=g_hit_result_l10;
    if(hit && (*(s16 *)((char *)hit+0xAA))==0xFBF /* moby class 4031 */) {
        if(!g_cloud_boss_actor)return;
        direction.q=(*(VecQuad *)g_cloud_boss_actor->rot_rows[0]);
        vec_scale_to_length(&direction,&direction,PER_SEC(16));
        (*(VecQuad *)work->direction)=direction.q;
    }else {
        (*(VecQuad *)work->direction)=g_coll_hit_normal_l10.q;
        vec_scale_to_length(work,work,PER_SEC(2));
    }
}
