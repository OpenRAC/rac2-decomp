#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"

/* func_002B5E48 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */


extern int path_push_point_away(int a0, void *a1, void *a2, float f);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(char *, char *, float);

/* Pushes the object out of another solid object it has moved into and returns 1 if it had to move it. */
int coll_resolve_object(Moby *self, MoveController *ctl)
{
    Vec4 hitPoint;
    char *position;
    int id;

    id = ctl->area_path;
    if (id == -1) return 0;
    if (ctl->inner_flags & 1) return 0;
    position = self->position;
    hitPoint.q = *(VecQuad *)position;
    if (path_push_point_away(id, &hitPoint, position, *(float *)ctl) != 0) {
        FastVecSub(ctl->wall_point, &hitPoint, position);
        vec_scale_to_length(ctl->wall_point, ctl->wall_point, *(float *)ctl);
        ctl->result |= 0x10;
        return 1;
    }
    return 0;
}
