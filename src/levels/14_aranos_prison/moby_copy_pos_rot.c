#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Copies the position and the rotation out of an object into two separate vectors. */
void moby_copy_pos_rot(Moby *object, char *out_position, char *out_rotation) {
    vec_copy(out_position, object->position);
    vec_copy(out_rotation, object->rot);
}
