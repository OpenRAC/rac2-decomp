#include "common.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"

typedef struct { float x; float y; int pad[2]; } T16;
extern void *func_L00_0032C638_1(void *, void *);

/* Computes the x/y difference between one 16-byte record of the second handle and the record after the first handle's base, dispatches through three helpers and walks a short counter field up or down by one when the last helper's float result stays under a stored threshold. */
int path_follow_nodes_pal(Moby *object, char *nodes)
{
    char *follower;
    float heading;

    follower = (char *)func_L00_0032C638_1(object, nodes);
    if (follower == 0)
        return 0;
    if ((int)nodes != *(int *)(follower + 0xC4))
        path_set_follower_nodes(object, nodes, -1, 0);
    heading = fast_arc_tan(((T16 *)(nodes + (*(short *)(follower + 0xC8) << 4)))[1].x - object->position[0],
                ((T16 *)(nodes + (*(short *)(follower + 0xC8) << 4)))[1].y - object->position[1]);
    moby_step_controller(object, &((T16 *)nodes)[*(short *)(follower + 0xCA) + 1], heading);
    if (vec_distance_xy((T16 *)object->position, &((T16 *)nodes)[*(short *)(follower + 0xC8) + 1])
        <= *(float *)(follower + 0x34)) {
        if (*(short *)(follower + 0xCA) == *(short *)(follower + 0xC8))
            return 1;
        if (*(short *)(follower + 0xCA) < *(short *)(follower + 0xC8))
            *(short *)(follower + 0xC8) = (unsigned short)*(short *)(follower + 0xC8) - 1;
        else
            *(short *)(follower + 0xC8) = (unsigned short)*(short *)(follower + 0xC8) + 1;
    }
    return 0;
}
