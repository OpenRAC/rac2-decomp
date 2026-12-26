#include "common.h"
#include "structs/hero.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l00_state;
extern char g_collision_position[];
extern int g_cam_collision_point_mask __attribute__((sda));

extern void FastVecSub(void *out, void *a, void *b);
extern void FastVecAdd(void *out, void *a, void *b);
extern float FastVecLength(void *v);
extern void divide_vector_xyz(void *out, void *a, float f);
extern int FloatToInt(float f);
extern float IntToFloat(int v);
extern int coll_test_point(void *pos, int a, void *b, float step);

/* Moves the camera in radius-scaled steps and resolves up to six contacts per step.
 * Counterpart: RAC1 resolve_camera_movement_collisions. */
/* Moves the camera toward a target point in small steps and pushes it out of walls. */
void ResolveCameraMovementCollisions(char *pos, float step)
{
    float delta[4];
    float previous[4];
    Camera *cam_obj;
    float *src;
    int steps;
    int i;
    int j;

    cam_obj = g_camera_l00_state.current;
    src = (float *)(cam_obj->prev_pos);
    previous[0] = src[0];
    previous[1] = src[1];
    previous[2] = src[2];
    previous[3] = 0.0f;
    if (cam_obj->snap != 0) {
        qcopy(g_camera_l00_state.pos, pos);
        cam_obj->snap = 0;
        return;
    }
    FastVecSub(delta, pos, previous);
    steps = FloatToInt(FastVecLength(delta) / (step * 0.9f)) + 1;
    divide_vector_xyz(delta, delta, IntToFloat(steps));
    qcopy(pos, previous);
    for (j = 0; j < steps; j++) {
        FastVecAdd(pos, pos, delta);
        i = 0;
        while (i < 6 && coll_test_point(pos, g_cam_collision_point_mask, g_hero.moby, step) != 0) {
            qcopy(pos, g_collision_position);
            {
                Camera *hit = g_camera_l00_state.current;
                if (hit->hit_wall == 0)
                    hit->hit_wall = 1;
            }
            i++;
        }
    }
    qcopy(g_camera_l00_state.pos, pos);
}
