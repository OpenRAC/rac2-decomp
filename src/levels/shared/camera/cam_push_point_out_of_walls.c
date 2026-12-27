#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/camera.h"
extern CameraSystem g_camera_l00 __attribute__((section(".data")));
extern char g_coll_hit_position_l00[],g_coll_hit_point_l00[];
extern void *g_cam_collision_mask_alt_l00[] __attribute__((sda));
extern float g_cam_collision_base_radius __attribute__((sda));
extern float ProjectPointOntoSegment(void *,void *,void *,void *,float);
typedef struct {
    /* 0x000 */ u8 pad_000[0x22C];
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 unk_234;
} CamPushPointOutOfWallsGlobal;

/* Pushes a camera point out of nearby walls. It tries up to three times and returns 1 if the point had to move. */
int cam_push_point_out_of_walls(char *obj,void *point,int index,float blend,float radius)
{
    float accumulated[4], difference[4], original[4], plane[4], hit[4], endpoint[4], closest[4], correction[4];
    char *base=*(char **)((u8 *)obj + 112);
    char *movement=base+352;
    char *state=base+496;
    char *origin;
    CamPushPointOutOfWallsGlobal *global=g_camera_l00.current->state_buf;
    float threshold;
    float distance, limit;
    int result=0;
    threshold=g_cam_collision_base_radius+global->unk_234*global->unk_22C*(global->unk_230-1.0f);
    vec_clear_128(accumulated);
    qcopy(original,point);
    qcopy(plane,g_coll_hit_position_l00);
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
            FastVecAdd(plane,g_coll_hit_position_l00,difference);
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
                    FastVecAdd(plane,g_coll_hit_position_l00,difference);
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
