#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"

/* Set the control motion, preserve the starting position for the step helper,
   and return its recorded result (8 when no control is attached). */
/* Sets the way a controlled object should move this frame and returns the result of the step. */
int hero_set_control_motion_and_step(Moby *object, void *motion)
{
    float position[4];
    float output[4];
    MoveController *control = (char *)moby_get_move_controller((unsigned int)object);
    int result;
    if (control) {
        vec_copy(control->velocity, motion);
        vec_copy(position, object->position);
        control->speed = vec_length_xy(control->velocity);
        coll_apply_velocity_and_resolve(object, control, position, output);
        result = control->result;
    } else {
        result = 8;
    }
    return result;
}
