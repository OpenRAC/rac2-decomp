#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"


typedef struct {
    char pad00[4];
    float speed;
    int segment;
    float limit;
    char *path;
} AdvancePathFollowerPath;

/* Moves a moby one frame toward the next point of its path, accelerating unless a fixed speed is
   asked for. After the last point it jumps back to the first. */
void AdvancePathFollower(Moby *moby, int use_fixed_speed) {
    AdvancePathFollowerPath *pvars = moby->pvars;
    float step[4];

    if (pvars->segment == *(int *)pvars->path - 1) {
        pvars->segment = 0;
        qcopy(moby->position, pvars->path + 0x10);
    }
    if (use_fixed_speed == 0) {
        if (pvars->limit < 480.0f) {
            pvars->speed += (0.03333f / pvars->speed) * 0.00016666666f;
        } else {
            pvars->speed += (0.03333f / pvars->speed) * 0.00008333333f;
        }
    } else {
        pvars->speed = PER_SEC(25);
    }
    FastVecSub(step, (float *)(pvars->path + (pvars->segment * 16 + 0x20)), moby->position);
    vec_scale_to_length(step, step, pvars->speed);
    FastVecAdd(moby->position, moby->position, step);
    if (vec_distance_xy(moby->position, pvars->path + (pvars->segment * 16 + 0x20)) <= pvars->speed * 0.88f)
        pvars->segment += 1;
}
