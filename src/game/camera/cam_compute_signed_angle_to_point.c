#include "include_asm.h"
#include "structs/camera.h"
#include "common.h"
#include "structs/vector.h"


extern int g_camera_follow_state[];

extern VecQuad hero_copy_vector_to_out(int, VecQuad *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern float FastArcSin(float);

/* Works out how far, as a signed angle, a point in front of the camera is turned away from the object. */
float cam_compute_signed_angle_to_point(Camera *moby, float distance) {
    float base[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float to_point[4] __attribute__((aligned(16)));
    float projected[4] __attribute__((aligned(16)));
    int *camera = g_camera_follow_state;
    float along_dot;
    float side_dot;
    float length;
    float angle;

    hero_copy_vector_to_out((int)moby, (VecQuad *)base);
    FastVecScale(offset, camera + 8, distance);
    FastVecAdd(offset, offset, base);
    FastVecSub(to_point, offset, moby->pos);
    along_dot = FastVecDot(to_point, moby->basis[1]);
    FastVecScale(projected, moby->basis[1], along_dot);
    FastVecSub(to_point, to_point, projected);
    side_dot = FastVecDot(to_point, moby);
    length = FastVecLength(to_point);
    if (length == 0.0f) {
        return 0.0f;
    }
    angle = 1.5707964f - FastArcSin(side_dot / length);
    if (FastVecDot(to_point, moby->basis[2]) < 0.0f) {
        angle = -angle;
    }
    return angle;
}
