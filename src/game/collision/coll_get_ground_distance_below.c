#include "common.h"
#include "structs/collision.h"
#include "structs/vector.h"
#include "vector_math.h"

extern int g_spherical_world[] __attribute__((sda));
extern int g_hollow_world[] __attribute__((sda));
extern Vec4 g_spherical_world_center;
extern CollisionHit g_collision_hit;
extern int CollLine(void *, void *, int, void *, int);
extern void gravity_offset_position(void *, float *, float *, float);

/* Finds the ground below a position and returns the height or distance to it, also giving the spot that was hit. */
float coll_get_ground_distance_below(Vec4 *position, void *owner, Vec4 *output)
{
    Vec4 low, high;
    float distance, result;
    if (g_spherical_world[0] == 0) {
        qcopy(&low, position);
        low.f[2] = 0.01f;
        qcopy(&high, position);
        high.f[2] += 0.5f;
        if (CollLine(&high, &low, 2, owner, 0)) {
            if (output != 0)
                qcopy(output, g_collision_hit.point.i);
            return position->f[2] - g_collision_hit.point.f[2];
        }
        if (output != 0)
            qcopy(output, position);
        return position->f[2];
    }
    qcopy(&low, &g_spherical_world_center);
    if (g_hollow_world[0] != 0) {
        qcopy(&low, position);
        gravity_offset_position(&low, low.f, low.f, -10.0f);
    }
    gravity_offset_position(position, high.f, position->f, -0.5f);
    distance = fast_vec_dist(position, &low);
    if (CollLine(&high, &low, 2, owner, 0)) {
        if (output != 0)
            qcopy(output, g_collision_hit.point.i);
        result = fast_vec_dist(position, g_collision_hit.point.i);
        if (distance < fast_vec_dist((Vec4 *)g_collision_hit.point.i, &low))
            result = -result;
        return result;
    }
    if (output != 0)
        qcopy(output, position);
    return distance;
}
