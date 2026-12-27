#include "common.h"
#include "moby_classes.h"
#include "pvars/goal_controller.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"

/* sheep_board_create_child is a unit of its own: the two sixteen-byte blocks the level
   copies need the opt-in grouped quadword-copy profile (-frac2-qcopy
   -frac2-qcopy-barrier, config/cflags.txt), which gives retail's grouped
   `lq $v0,0($s3) ; sq $v0,0($a0)` and `lq $v0,0($s4) ; sq $v0,0($v1)` with both
   addresses in registers, and holds the copies in front of the call's argument
   moves. */


/* Creates the object the level names, fills its fields and its two sixteen-byte
   blocks, then hands it to the shared setup. */
void *sheep_board_create_child(void *owner, void *position, void *velocity, unsigned int index)
{
    Moby *object = (char *)CreateMoby(MOBY_CLASS_GOAL_CONTROLLER);
    GoalControllerVars *child;

    if (object != 0) {
        child = object->pvars;
        object->parent = owner;
        object->update_dist = 0xFF;
        object->command = index;
        vec_copy(object->position, position);
        vec_copy(child->velocity, velocity);
        moby_set_state(object, 2, -1);
    }
    return object;
}
