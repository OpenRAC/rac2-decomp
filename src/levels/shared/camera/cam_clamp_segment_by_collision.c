#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"

extern char *g_camera_def_table;
extern float g_cam_clamp_segment_low __attribute__((sda));
extern float g_cam_clamp_segment_high __attribute__((sda));
extern int g_cam_clamp_segment_steps __attribute__((sda));
extern char g_hero_l00_position[];
extern float FastVecLength(void *), IntToFloat(int);
extern float coll_project_point_on_segment(void *, void *, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void lerp_vector(void *, void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

/* Samples expanding collision spheres along a camera segment. A collision
   projects the contact onto that segment and shortens the requested endpoint. */
void cam_clamp_segment_by_collision(Camera *camera, char *out, char *start, char *end)
{
    float offset[4], sample[4], to_pushed[4], new_offset[4], closest[4], from_hero[4];
    PathCameraInfo *settings = *(char **)(g_camera_def_table + camera->def_index * 32 + 0x1c);
    float min_radius = g_cam_clamp_segment_low, max_radius = g_cam_clamp_segment_high;
    int sample_count = g_cam_clamp_segment_steps;
    float length;
    int i;
    qcopy(out, end);
    offset[0] = settings->look_offset[1];
    offset[3] = 0;
    offset[2] = settings->look_offset[2];
    offset[1] = 0;
    length = FastVecLength(offset);
    for (i = 0; i < sample_count; i++) {
        int hit;
        {
            float t, radius;
            t = IntToFloat(i) / IntToFloat(sample_count - 1) * 0.9f + 0.1f;
            lerp_vector(sample, start, end, t);
            radius = (max_radius - min_radius) * t;
            hit = coll_test_point(sample, 16, (void *)settings->path, min_radius + radius);
        }
        if (hit) {
            float t, radius;
            t = coll_project_point_on_segment(closest, start, end, g_hero_l00_position);
            FastVecSub(from_hero, closest, g_hero_l00_position);
            radius = min_radius + (max_radius - min_radius) * t;
            if (FastVecLength(from_hero) <= radius) {
                vec_scale_to_length(from_hero, from_hero, radius);
                FastVecAdd(from_hero, g_hero_l00_position, from_hero);
                FastVecSub(to_pushed, from_hero, start);
                vec_scale_to_length(new_offset, to_pushed, length);
                FastVecAdd(end, start, new_offset);
                qcopy(out, end);
            }
        }
    }
}
