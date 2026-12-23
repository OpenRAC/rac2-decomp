#include "common.h"

/* Partial layouts shared with the point-index append operation. */
typedef struct {
    char pad000[0x10];
    float plane[4];
    char pad020[0x10];
    float (*points)[4];
    char pad034[0x25];
    unsigned char indices[3];
    unsigned char count;
} OozlaAppendDescriptor164;

typedef struct {
    char pad000[0x68];
    OozlaAppendDescriptor164 *descriptor;
    char pad06C[0x54];
    float transform[3][4];
} OozlaAppendObject164;

extern void matrix_mul_vec3(float *, const float *, const float *);
extern void func_00282F20_16(void *, void *, float);
extern float func_00282DB0_3(void *, void *);
extern void FastVecSub(float *, const float *, const float *);
extern void FastVecCross(void *, void *, void *);

/* Compares the held touch point in slot `slot` with the other held points, with `direction`
   projected out, and drops the ones lying on the same side. With three points left it also drops
   one if their cross products disagree, so the rest can act as a pivot. */
void coll_prune_index_set_by_projection(OozlaAppendObject164 *moby, int slot, const float *direction)
{
    float touch_point[4], vectors[3][4], along_direction[4];
    float cross_02[4], cross_12[4], cross_01[4], cross_10[4];
    int i = 0;
    OozlaAppendDescriptor164 *hit_set = moby->descriptor;

    matrix_mul_vec3(touch_point, hit_set->points[hit_set->indices[slot]], moby->transform[0]);
    func_00282F20_16(along_direction, (void *)direction,
                     func_00282DB0_3((void *)direction, touch_point));
    FastVecSub(touch_point, touch_point, along_direction);
    for (; i < hit_set->count; i++) {
        /* Compares the stored point number with the slot number. */
        if (hit_set->indices[i] == slot) {
            qcopy(vectors[i], touch_point);
        } else {
            FastVecSub(vectors[i], hit_set->points[hit_set->indices[i]],
                         hit_set->points[hit_set->indices[slot]]);
            matrix_mul_vec3(vectors[i], vectors[i], moby->transform[0]);
            func_00282F20_16(along_direction, (void *)direction,
                             func_00282DB0_3((void *)direction, vectors[i]));
            FastVecSub(vectors[i], vectors[i], along_direction);
            if (func_00282DB0_3(vectors[i], touch_point) > 0.0f) {
                hit_set->indices[i] = hit_set->indices[hit_set->count - 1];
                --hit_set->count;
            }
        }
    }
    if (hit_set->count == 3) {
        FastVecCross(cross_02, vectors[0], vectors[2]);
        FastVecCross(cross_12, vectors[1], vectors[2]);
        FastVecCross(cross_01, vectors[0], vectors[1]);
        FastVecCross(cross_10, vectors[1], vectors[0]);
        if (func_00282DB0_3(cross_02, cross_01) < 0.0f) {
            hit_set->indices[1] = hit_set->indices[2];
            --hit_set->count;
        } else if (func_00282DB0_3(cross_12, cross_10) < 0.0f) {
            hit_set->indices[0] = hit_set->indices[2];
            --hit_set->count;
        }
    }
}
