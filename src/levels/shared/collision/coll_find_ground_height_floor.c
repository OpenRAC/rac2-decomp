#include "common.h"
#include "structs/collision.h"
#include "game/collision.h"

extern CollisionHit g_collision_hit_l08;

/* coll_find_ground_height_between with a floor (-ffast-math for the max.s): the clear result is the floor, a hit is raised to it. */
float coll_find_ground_height_floor(void *position, float first, float second, float floor)
{
    float endpoints[2][4] __attribute__((aligned(16)));
    qcopy(endpoints[0], position);
    endpoints[0][2] = second;
    qcopy(endpoints[1], position);
    endpoints[1][2] = first;
    if (CollLine(endpoints[1], endpoints[0], 2, 0, 0)) {
        return g_collision_hit_l08.point.f[2] > floor ? g_collision_hit_l08.point.f[2] : floor;
    }
    return floor;
}
