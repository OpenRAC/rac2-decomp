#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void matrix_mul_vec3(float *, const float *, const float *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(float *, const float *, const float *);
extern int coll_test_point(void *position, int flags, char *self, float radius);
typedef struct {
    char pad[0x18];
    char *hit;
    int count;
    Vec4 point;
    char gap[0x10];
    Vec4 normal;
} Collision;
extern Collision g_collision_l13_result;

/* Tests whether a creature would hit something and, if so, moves it to the contact point. */
int creature_push_out_of_coll(Moby *object, MoveController *record) {
    int result;
    Vec4 position;
    Vec4 offset;
    Vec4 initial;
    char *origin = object->position;
    initial.q = 0;
    initial.f[2] = record->clearance + *(float *)record;
    offset.q = (VecQuad)initial.q;
    matrix_mul_vec3((float *)&offset, (float *)&offset, (float *)(object->rot_rows));
    FastVecAdd(&position, origin, &offset);
    if (!coll_test_point(&position, record->flags & 2, object, *(float *)record)) {
        result = 0;
    } else {
        record->wall_moby = g_collision_l13_result.hit;
        qcopy(record->wall_point, &g_collision_l13_result.point);
        qcopy(&position, g_collision_l13_result.gap);
        FastVecSub((float *)origin, (float *)&position, (float *)&offset);
        result = 1;
    }
    return result;
}
