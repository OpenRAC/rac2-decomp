#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
extern CameraSystem g_camera_l00 __attribute__((section(".data")));
extern char D_L00_001BF220_1[],g_coll_hit_point_l00[];
extern void *g_cam_collision_mask_alt_l00[] __attribute__((sda));
extern float g_cam_collision_base_radius __attribute__((sda));
extern float ProjectPointOntoSegment(void *,void *,void *,void *,float);
extern void cam_compute_push_out(void *,void *,void *,void *,void *,float,float);
/* Pushes a camera point out of nearby walls. It tries up to three times and returns 1 if the point had to move. */
int cam_push_point_out_of_walls(char *obj,void *point,int index,float blend,float radius)
{
    float accumulated[4], difference[4], original[4], plane[4], hit[4], endpoint[4], closest[4], correction[4];
    char *base=*(char **)((u8 *)obj + 112);
    char *movement=base+352;
    char *state=base+496;
    char *origin;
    char *global=*(char **)((u8 *)(char *)g_camera_l00.current + 112);
    float threshold;
    float distance, limit;
    int result=0;
    threshold=g_cam_collision_base_radius+*(float *)((u8 *)global + 564)**(float *)((u8 *)global + 556)*(*(float *)((u8 *)global + 560)-1.0f);
    vec_clear_128(accumulated);
    qcopy(original,point);
    qcopy(plane,D_L00_001BF220_1);
    qcopy(hit,g_coll_hit_point_l00);
    origin=base+176;
    FastVecAdd(endpoint,origin,movement);
    distance=ProjectPointOntoSegment(closest,plane,origin,endpoint,0.0f);
    limit=fast_vec_dist(origin,closest);
    limit /= *(float *)((u8 *)movement + 44)-*(float *)((u8 *)state + 48);
    limit=(g_cam_collision_base_radius+(threshold-g_cam_collision_base_radius)*limit)*0.75f;
    if(distance<limit) {
        result=1;
        cam_compute_push_out(obj,accumulated,closest,plane,original,limit-distance,blend);
        qcopy(point,hit);
        if(coll_test_point(point,g_cam_collision_mask_alt_l00[0],g_hero.moby,radius)) {
            FastVecSub(difference,original,point);
            FastVecAdd(plane,D_L00_001BF220_1,difference);
            distance=ProjectPointOntoSegment(closest,plane,origin,endpoint,0.0f);
            limit=fast_vec_dist(origin,closest);
            limit /= *(float *)((u8 *)movement + 44)-*(float *)((u8 *)state + 48);
            limit=(g_cam_collision_base_radius+(threshold-g_cam_collision_base_radius)*limit)*0.75f;
            if(distance<limit) {
                cam_compute_push_out(obj,correction,closest,plane,original,limit-distance,blend);
                FastVecAdd(accumulated,accumulated,correction);
                qcopy(point,g_coll_hit_point_l00);
                if(coll_test_point(point,g_cam_collision_mask_alt_l00[0],g_hero.moby,radius)) {
                    FastVecSub(difference,original,point);
                    FastVecAdd(plane,D_L00_001BF220_1,difference);
                    distance=ProjectPointOntoSegment(closest,plane,origin,endpoint,0.0f);
                    limit=fast_vec_dist(origin,closest);
                    limit /= *(float *)((u8 *)movement + 44)-*(float *)((u8 *)state + 48);
                    limit=(g_cam_collision_base_radius+(threshold-g_cam_collision_base_radius)*limit)*0.75f;
                    if(distance<limit) {
                        cam_compute_push_out(obj,correction,closest,plane,original,limit-distance,blend);
                        FastVecAdd(accumulated,accumulated,correction);
                    }
                }
            }
        }
    }
    FastVecAdd(point,original,accumulated);
    return result;
}
