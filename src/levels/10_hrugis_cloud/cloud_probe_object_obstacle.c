#include "common.h"
#include "units.h"
#include "pvars/cloud_object.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/collision.h"
#include "vector_math.h"

extern char *g_tether_l10_hit_result NOT_SDA;
extern char *g_cloud_boss_actor __attribute__((sda));
extern Vec4 g_probe_hit_vector;
/* Probes ahead of a cloud object and sets its drift: along the ship's heading if the ship is
   in the way, otherwise a default push. */
void cloud_probe_object_obstacle(Moby *object)
{
    Vec4 direction;
    CloudObjectVars *work=object->pvars,*hit;
    if(!coll_test_point(object->position,16,object,0.8f))return;
    hit=g_tether_l10_hit_result;
    if(hit && (*(s16 *)((char *)hit+0xAA))==0xFBF /* moby class 4031 */) {
        if(!g_cloud_boss_actor)return;
        direction.q=(*(VecQuad *)((char *)g_cloud_boss_actor+0xC0));
        vec_scale_to_length(&direction,&direction,PER_SEC(16));
        (*(VecQuad *)work->direction)=direction.q;
    }else {
        (*(VecQuad *)work->direction)=g_probe_hit_vector.q;
        vec_scale_to_length(work,work,PER_SEC(2));
    }
}
