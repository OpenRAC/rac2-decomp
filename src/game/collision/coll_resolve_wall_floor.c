#include "names.h"
/* func_002B5D38: -frac2-zero-ti-por gives retail's por zero vector; the two copies from
 * the resident blocks are qcopy(); the block at 0x1BAF80 is read through one local base,
 * as retail holds it in $a3. */
#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vec4Q;

extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern char g_collision_hit[];
extern char g_coll_hit_point[];

/* Pushes the object out of a wall or floor it has moved into and returns 1 if it had to move it. */
int coll_resolve_wall_floor(char *moby, MoveController *controller)
{
    Vec4Q center;
    Vec4Q center_offset;
    Vec4Q offset;
    int coll_flags;
    int hit;
    Quadword zero = 0;
    char *dst;

    offset.q = zero;
    offset.f[2] = controller->clearance + *(float *)controller;
    center_offset.q = offset.q;
    FastVecAdd(&center, moby + 0x10, &center_offset);
    coll_flags = (controller->flags & 2) ? 6 : 4;
    hit = coll_test_point(&center, coll_flags, moby, *(float *)controller);
    if (hit != 0) {
        char *result = g_collision_hit;

        dst = controller->wall_point;
        *(int *)&controller->wall_moby = *(int *)(result + 0x18);
        qcopy(dst, result + 0x20);
        if (*(int *)(result + 0x18) != 0 && *(int *)(result + 0x1C) < 0) {
            if (*(float *)(result + 0x38) > center.f[2])
                *(float *)(result + 0x38) = center.f[2];
        }
        qcopy(&center, g_coll_hit_point);
        FastVecSub(moby + 0x10, &center, &center_offset);
        return 1;
    }
    return 0;
}
