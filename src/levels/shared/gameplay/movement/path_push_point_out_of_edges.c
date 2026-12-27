#include "common.h"
#include "structs/path.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"

/* The EE keeps integer and FP argument order in independent register banks. */
extern void scale_vector_radius(float, void *, const void *) __asm__("func_00282F20");
extern LevelPath *g_paths_l00[];

/* Push the point away from the active edges while retaining its plane height. */
/* Pushes a point away from the edges of a path so it stays a set distance from them. Returns 1 if the point was moved. */
int path_push_point_out_of_edges(int pathIndex, const Vec4 *point, Vec4 *out, float radius) {
    Vec4 relative, displacement, position, segment, unit, cross, planePart;
    int hit = 0;
    const LevelPath *path;
    int i;
    float height, side, length, along;
    const Vec4 *start;
    qcopy(&position, point);
    path = g_paths_l00[pathIndex];
    height = FastVecDot(&position, g_hero.gravity_dir);
    for (i = 0; i < path->count - 1; ++i) {
        if (path->points[i].w == 0.0f && path->points[i + 1].w == 0.0f)
            continue;
        start = &path->points[i];
        FastVecSub(&relative, &position, start);
        FastVecSub(&segment, (Vec4 *)&path->points[i + 1], start);
        along = FastVecDot(&relative, g_hero.gravity_dir);
        vec_scale_to_length(&planePart, g_hero.gravity_dir, along);
        FastVecSub(&relative, &relative, &planePart);
        vec_scale_to_length(&planePart, g_hero.gravity_dir, FastVecDot(&segment, g_hero.gravity_dir));
        FastVecSub(&segment, &segment, &planePart);
        vec_scale_to_length(&unit, &segment, 1.0f);
        FastVecCross(&cross, &relative, &unit);
        side = math_fabs(FastVecDot(&cross, g_hero.gravity_dir));
        if (!(side > radius)) {
            length = FastVecLength(&segment);
            along = FastVecDot(&relative, &unit);
            if (length < along || along < 0.0f) {
                if (FastVecLength(&relative) < radius) {
                    vec_scale_to_length(&displacement, &relative, radius);
                    FastVecAdd(&position, &displacement, start);
                    hit = 1;
                }
            } else {
                hit = 1;
                vec_scale_to_length(&planePart, &unit, along);
                FastVecSub(&displacement, &relative, &planePart);
                scale_vector_radius(radius, &displacement, &displacement);
                FastVecAdd(&displacement, &displacement, &planePart);
                FastVecAdd(&position, &displacement, start);
            }
        }
    }
    if (hit) {
        height -= FastVecDot(&position, g_hero.gravity_dir);
        vec_scale_to_length(&segment, g_hero.gravity_dir, height);
        FastVecAdd(out, &position, &segment);
    }
    return hit;
}
