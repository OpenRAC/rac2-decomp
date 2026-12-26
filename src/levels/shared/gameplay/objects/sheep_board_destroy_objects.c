#include "common.h"
#include "pvars/goal_controller.h"
#include "structs/moby.h"

extern void *g_sheep_board_tiles[24];

extern void DeleteMoby(void *arg);

/* Removes the two Synthenoids and the 24 sheep that the board created. */
void sheep_board_destroy_objects(Moby *owner)
{
    void **slot = (void **)&((GoalControllerVars *)owner->pvars)->first_part;
    int remaining = 1;
    do {
        int object = (int)*slot;
        slot++;
        remaining--;
        if (object) {
            DeleteMoby((void *)object);
        }
    } while (remaining >= 0);
    slot = g_sheep_board_tiles;
    remaining = 23;
    do {
        int object = (int)*slot;
        slot++;
        remaining--;
        if (object) {
            DeleteMoby((void *)object);
        }
    } while (remaining >= 0);
}
