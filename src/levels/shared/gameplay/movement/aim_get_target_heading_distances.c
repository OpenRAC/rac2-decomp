#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TargetHeadingVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ u8 pad_90[0x1C8];
    /* 0x258 */ s32 unk_258;
} TargetHeadingVars;

extern void FastVecSub(void *, void *, void *);
extern float vec_get_heading_angle(void *, void *, int);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);

/* Picks the target point (the state's +0x80 point in mode 1, otherwise the 0x189EA0
   point) and reports the heading towards it and the two distances to it. */
void aim_get_target_heading_distances(Moby *object, float *target, float *distance, float *height, float *heading)
{
    TargetHeadingVars *state = object->pvars;
    float offset[4] __attribute__((aligned(16)));
    void *from;

    if (state->unk_258 == 1)
        qcopy(target, state->unk_80);
    else
        qcopy(target, g_hero.motion.pos);
    FastVecSub(offset, target, object->position);
    *heading = vec_get_heading_angle(object, offset, 0);
    *distance = fast_vec_dist(object->position, target);
    *height = vec_distance_xy(object->position, target);
}
