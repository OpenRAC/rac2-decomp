#include "common.h"
#include "structs/collision.h"

/* coll_probe_ground_height_below: both copies of the object position are qcopy(), so the destinations
 * are held in registers and the 0.01f store sits between them, as in retail. */
#include "structs/vector.h"

extern CollisionHit g_collision_hit;
extern int CollLine(void *, void *, int, void *, int);

/* Checks for ground just below the object and returns the ground height offset, or 0 if none is found. */
float coll_probe_ground_height_below(char *object, int mode, float amount)
{
    Vec4 local;
    Vec4 query;

    qcopy(&local, object);
    local.f[2] = 0.01f;
    qcopy(&query, object);
    query.f[2] += amount;
    if (CollLine(query.f, local.f, mode | 2, 0, 0))
        return g_collision_hit.point.f[2];
    return 0.0f;
}
