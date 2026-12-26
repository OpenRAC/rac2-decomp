#include "common.h"
#include "pvars/goal_controller.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L00_00384CA8 is a unit of its own: the two sixteen-byte blocks the level
   copies need the opt-in grouped quadword-copy profile (-frac2-qcopy
   -frac2-qcopy-barrier, config/cflags.txt), which gives retail's grouped
   `lq $v0,0($s3) ; sq $v0,0($a0)` and `lq $v0,0($s4) ; sq $v0,0($v1)` with both
   addresses in registers, and holds the copies in front of the call's argument
   moves. */


extern void moby_set_state(void *object, unsigned char mode, int value);

/* Creates the object the level names, fills its fields and its two sixteen-byte
   blocks, then hands it to the shared setup. */
void *sheep_board_create_child(void *owner, void *position, void *velocity, unsigned int index)
{
    Moby *object = (char *)CreateMoby(0x1335 /* moby class 4917 */);
    GoalControllerVars *child;

    if (object != 0) {
        child = object->pvars;
        object->parent = owner;
        object->update_dist = 0xFF;
        object->command = index;
        *(VecQuad *)object->position = *(VecQuad *)position;
        *(VecQuad *)child->velocity = *(VecQuad *)velocity;
        moby_set_state(object, 2, -1);
    }
    return object;
}
