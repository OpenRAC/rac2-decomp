#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"

extern CollisionHit g_collision_hit_l02;

/* Tests a sphere around an object against the level. On a hit it records what was hit, the hit point and pushes the object out. Returns 1 for a hit, 0 for none. */
int coll_check_sphere_hit_l02(Moby *object, MoveController *record) {
    int result;
    Vec4 position;
    Vec4 offset;
    Vec4 initial;
    char *origin = object->position;
    initial.q = 0;
    initial.f[2] = record->clearance + record->radius;
    offset.q = (VecQuad)initial.q;
    matrix_mul_vec3(&offset, &offset, object->rot_rows);
    FastVecAdd(&position, origin, &offset);
    if (!coll_test_point(&position, record->flags & 2, object, record->radius)) {
        result = 0;
    } else {
        record->wall_moby = g_collision_hit_l02.moby;
        qcopy(record->wall_point, &g_collision_hit_l02.point);
        qcopy(&position, g_collision_hit_l02.pushed.f);
        FastVecSub(origin, &position, &offset);
        result = 1;
    }
    return result;
}
