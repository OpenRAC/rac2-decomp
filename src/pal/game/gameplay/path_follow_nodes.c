#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"

typedef struct { float x; float y; int pad[2]; } PathFollowNodesRecord;
extern void *func_L00_0032C638_1(void *, void *);

/* Computes the x/y difference between one 16-byte record of the second handle and the record after the first handle's base, dispatches through three helpers and walks a short counter field up or down by one when the last helper's float result stays under a stored threshold. */
int path_follow_nodes_pal(Moby *moby, LevelPath *path)
{
    char *follower;
    float heading;

    follower = (char *)func_L00_0032C638_1(moby, path);
    if (follower == 0)
        return 0;
    if ((int)path != *(int *)(follower + 0xC4))
        path_set_follower_nodes(moby, path, -1, 0);
    heading = fast_arc_tan(path->points[*(short *)(follower + 0xC8)].x - moby->position[0],
                path->points[*(short *)(follower + 0xC8)].y - moby->position[1]);
    moby_step_controller(moby, (PathFollowNodesRecord *)&path->points[*(short *)(follower + 0xCA)], heading);
    if (vec_distance_xy(moby->position, (PathFollowNodesRecord *)&path->points[*(short *)(follower + 0xC8)])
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
