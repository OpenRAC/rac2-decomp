#include "common.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"

extern CameraDef *g_camera_defs_l00;
extern float g_cam_clamp_segment_low __attribute__((sda));
extern float g_cam_clamp_segment_high __attribute__((sda));
extern int g_cam_clamp_segment_steps __attribute__((sda));
extern CollisionHit g_collision_hit_l00;

/* Samples expanding collision spheres along a camera segment. A collision
   projects the contact onto that segment and shortens the requested endpoint. */
void cam_clamp_segment_by_collision(Camera *camera, char *out, char *start, char *end)
{
    float offset[4], sample[4], to_pushed[4], new_offset[4], closest[4], from_hero[4];
    CameraInfo *settings = g_camera_defs_l00[camera->def_index].info;
    float min_radius = g_cam_clamp_segment_low, max_radius = g_cam_clamp_segment_high;
    int sample_count = g_cam_clamp_segment_steps;
    float length;
    int i;
    qcopy(out, end);
    offset[0] = *(f32 *)((u8 *)settings + 0x30);
    offset[3] = 0;
    offset[2] = *(f32 *)((u8 *)settings + 0x34);
    offset[1] = 0;
    length = FastVecLength(offset);
    for (i = 0; i < sample_count; i++) {
        int hit;
        {
            float t, radius;
            t = IntToFloat(i) / IntToFloat(sample_count - 1) * 0.9f + 0.1f;
            lerp_vector(sample, start, end, t);
            radius = (max_radius - min_radius) * t;
            hit = coll_test_point(sample, 16, (void *)*(s32 *)((u8 *)settings + 0x20), min_radius + radius);
        }
        if (hit) {
            float t, radius;
            t = coll_project_point_on_segment(closest, start, end, g_collision_hit_l00.point.i);
            FastVecSub(from_hero, closest, g_collision_hit_l00.point.i);
            radius = min_radius + (max_radius - min_radius) * t;
            if (FastVecLength(from_hero) <= radius) {
                vec_scale_to_length(from_hero, from_hero, radius);
                FastVecAdd(from_hero, g_collision_hit_l00.point.i, from_hero);
                FastVecSub(to_pushed, from_hero, start);
                vec_scale_to_length(new_offset, to_pushed, length);
                FastVecAdd(end, start, new_offset);
                qcopy(out, end);
            }
        }
    }
}
