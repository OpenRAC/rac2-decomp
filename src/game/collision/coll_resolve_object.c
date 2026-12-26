#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"

/* func_002B5E48 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vec4Q;

extern int path_push_point_away(int a0, void *a1, void *a2, float f);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(char *, char *, float);

/* Pushes the object out of another solid object it has moved into and returns 1 if it had to move it. */
int coll_resolve_object(char *self, MoveController *ctl)
{
    Vec4Q hitPoint;
    char *position;
    int id;

    id = ctl->area_path;
    if (id == -1) return 0;
    if (ctl->inner_flags & 1) return 0;
    position = self + 0x10;
    hitPoint.q = *(Quadword *)position;
    if (path_push_point_away(id, &hitPoint, position, *(float *)ctl) != 0) {
        FastVecSub(ctl->wall_point, &hitPoint, position);
        vec_scale_to_length(ctl->wall_point, ctl->wall_point, *(float *)ctl);
        ctl->result |= 0x10;
        return 1;
    }
    return 0;
}
