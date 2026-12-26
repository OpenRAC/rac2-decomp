#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RouteChooseVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ u32 pool_index;
} RouteChooseVars;

extern void moby_compute_opposite_points(u8 *, void *, void *);
extern s32 route_check_points(u32, u8 *, u8 *);
extern s32 FindRouteNodeIndex(u32, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 coll_probe_ground_height_below(void *, s32, f32);

/* Picks one of two candidate points near the object's route and writes it to output, raised a little off the ground. */
void route_choose_target_point(Moby *object, void *unused, f32 *output)
{
    f32 first[4] __attribute__((aligned(16)));
    f32 second[4] __attribute__((aligned(16)));
    RouteChooseVars *vars = object->pvars;
    s32 region;
    f32 distance;
    moby_compute_opposite_points(object, first, second);
    if (route_check_points(vars->pool_index, (u8 *)first, &g_hero.motion) != 0) {
        qcopy(output, first);
    } else if (route_check_points(vars->pool_index, (u8 *)second, &g_hero.motion) != 0) {
        qcopy(output, second);
    } else {
        region = FindRouteNodeIndex(vars->pool_index, first);
        if (region != -1) {
            qcopy(output, first);
        } else if (FindRouteNodeIndex(vars->pool_index, second) != region) {
            qcopy(output, second);
        } else {
            distance = vec_distance_xy(g_hero.motion.pos, first);
            if (distance < vec_distance_xy(g_hero.motion.pos, second))
                qcopy(output, first);
            else
                qcopy(output, second);
        }
    }
    output[2] += 0.5f;
    output[2] = coll_probe_ground_height_below(output, 0, 0.5f);
}
