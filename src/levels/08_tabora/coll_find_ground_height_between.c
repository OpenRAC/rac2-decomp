#include "common.h"
#include "structs/collision.h"
#include "game/collision.h"

extern CollisionHit g_collision_hit_l08;

/* Checks for ground between two heights above a point and returns a fixed height value if it hits, otherwise 0. */
float coll_find_ground_height_between(void *position, float upper_height, float lower_height)
{
    float line_ends[2][4] __attribute__((aligned(16)));
    qcopy(line_ends[0], position);
    line_ends[0][2] = lower_height;
    qcopy(line_ends[1], position);
    line_ends[1][2] = upper_height;
    if (CollLine(line_ends[1], line_ends[0], 2, 0, 0)) {
        return g_collision_hit_l08.point.f[2];
    }
    return 0.0f;
}
