#include "common.h"
#include "structs/collision.h"
#include "game/collision.h"

extern CollisionHit g_collision_hit_l08;

/* coll_get_ground_height_with_limit with a zero floor meaning the probe's own height. */
/* Looks for solid ground below a point and returns its height, or the floor value if nothing is hit. */
float coll_find_ground_height(void *position, float first, float second, float floor, float limit)
{
    float endpoints[2][4] __attribute__((aligned(16)));
    qcopy(endpoints[0], position);
    endpoints[0][2] = second;
    qcopy(endpoints[1], position);
    if (limit != 0.0f)
        endpoints[1][2] = first < limit ? first : limit;
    else
        endpoints[1][2] = first;
    if (CollLine(endpoints[1], endpoints[0], 2, 0, 0)) {
        return g_collision_hit_l08.point.f[2] > floor ? g_collision_hit_l08.point.f[2] : floor;
    }
    if (floor != 0.0f)
        return floor;
    return ((float *)position)[2];
}
