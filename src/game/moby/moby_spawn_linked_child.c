#include "common.h"
#include "moby_classes.h"
#include "pvars/nanotech_ball.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* The moby_create_effect_at_position spawn for a live owner: the child is bound to the owner and
   starts at its position. */
u8 *moby_spawn_linked_child(Moby *owner, int type) {
    Moby *object;
    NanotechBallVars *data;
    if ((signed char)owner->state < 0)
        return 0;
    object = CreateMoby(MOBY_CLASS_NANOTECH_BALL);
    if (object) {
        data = object->pvars;
        object->update_dist = 0x40;
        object->state = 0;
        object->parent = owner;
        data->uses_second_colors = type;
        object->collision = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        vec_copy(object->position, owner->position);
    }
    return object;
}
