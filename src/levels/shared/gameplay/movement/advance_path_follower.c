#include "common.h"

extern void FastVecSub(float *out, const float *a, const float *b);
extern void vec_scale_to_length(float *out, const float *in, float s);
extern void FastVecAdd(void *a0, void *a1, void *a2);
extern float vec_distance_xy(void *a, void *b);

typedef struct {
    char pad00[4];
    float speed;
    int segment;
    float limit;
    char *path;
} Path;

/* Moves a moby one frame toward the next point of its path, accelerating unless a fixed speed is
   asked for. After the last point it jumps back to the first. */
void AdvancePathFollower(void *moby, int use_fixed_speed) {
    Path *pvars = *(Path **)((char *)moby + 0x68);
    float step[4];

    if (pvars->segment == *(int *)pvars->path - 1) {
        pvars->segment = 0;
        qcopy((char *)moby + 0x10, pvars->path + 0x10);
    }
    if (use_fixed_speed == 0) {
        if (pvars->limit < 480.0f) {
            pvars->speed += (0.03333f / pvars->speed) * 0.00016666666f;
        } else {
            pvars->speed += (0.03333f / pvars->speed) * 0.00008333333f;
        }
    } else {
        pvars->speed = 0.4166667f;
    }
    FastVecSub(step, (float *)(pvars->path + (pvars->segment * 16 + 0x20)), (float *)((char *)moby + 0x10));
    vec_scale_to_length(step, step, pvars->speed);
    FastVecAdd((char *)moby + 0x10, (char *)moby + 0x10, step);
    if (vec_distance_xy((char *)moby + 0x10, pvars->path + (pvars->segment * 16 + 0x20)) <= pvars->speed * 0.88f)
        pvars->segment += 1;
}
