#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int coll_update_controller_pal(char *, char *, void *);

/* Checks the move of the moby to a point (PAL). */
int coll_check_move_to_point_pal(Moby *moby, void *destination)
{
    char *target = moby->position;
    float offset[4];

    FastVecSub(offset, destination, target);
    return coll_update_controller_pal(moby, target, offset);
}
