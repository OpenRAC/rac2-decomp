#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int coll_update_controller_pal(char *, char *, void *);

/* Checks the move of the moby to a point (PAL). */
int coll_check_move_to_point_pal(Moby *object, void *point)
{
    char *target = object->position;
    float diff[4];

    FastVecSub(diff, point, target);
    return coll_update_controller_pal(object, target, diff);
}

