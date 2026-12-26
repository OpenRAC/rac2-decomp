#include "include_asm.h"
#include "common.h"
#include "pvars/arachnoid.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void FastVecSub(void *, void *, void *);
extern float vec_get_heading_angle(void *, void *, int);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);

/* Picks the target point (the state's +0x80 point in mode 1, otherwise the 0x189EA0
   point) and reports the heading towards it and the two distances to it. */
void aim_get_target_heading_distances(Moby *object, float *target, float *distance, float *height, float *heading)
{
    ArachnoidVars *state = object->pvars;
    float offset[4] __attribute__((aligned(16)));
    void *from;

    if (state->has_aim == 1)
        qcopy(target, state->aim.position);
    else
        qcopy(target, g_hero.motion.pos);
    FastVecSub(offset, target, object->position);
    *heading = vec_get_heading_angle(object, offset, 0);
    *distance = fast_vec_dist(object->position, target);
    *height = vec_distance_xy(object->position, target);
}
