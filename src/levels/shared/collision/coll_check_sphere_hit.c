#include "common.h"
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
extern Collision g_collision_l02_result;

/* Tests a sphere around an object against the level. On a hit it records what was hit, the hit point and pushes the object out. Returns 1 for a hit, 0 for none. */
int coll_check_sphere_hit(Moby *object, char *record) {
    int result;
    Vec4 position;
    Vec4 offset;
    Vec4 initial;
    char *origin = object->position;
    initial.q = 0;
    initial.f[2] = *(float *)(record + 4) + *(float *)record;
    offset.q = (VecQuad)initial.q;
    matrix_mul_vec3((float *)&offset, (float *)&offset, (float *)(object->rot_rows));
    FastVecAdd(&position, origin, &offset);
    if (!coll_test_point(&position, *(int *)(record + 0x38) & 2, object, *(float *)record)) {
        result = 0;
    } else {
        *(char **)(record + 0x84) = g_collision_l02_result.hit;
        qcopy(record + 0x60, &g_collision_l02_result.point);
        qcopy(&position, g_collision_l02_result.gap);
        FastVecSub((float *)origin, (float *)&position, (float *)&offset);
        result = 1;
    }
    return result;
}
