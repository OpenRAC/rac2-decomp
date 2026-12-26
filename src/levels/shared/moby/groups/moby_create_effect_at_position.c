#include "common.h"
#include "pvars/nanotech_ball.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void vec_clear_128(VecQuad *);
extern void euler_rotation_basis(void *, void *);

/* Creates a new effect moby at a position and sets its type. */
u8 *moby_create_effect_at_position(VecQuad *position, int type) {
    Moby *object = CreateMoby(0x326 /* moby class 806 */);
    NanotechBallVars *data;
    if (object) {
        data = object->pvars;
        object->update_dist = 0x40;
        object->state = 0;
        object->parent = object;
        data->uses_second_colors = type;
        object->collision = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        *(VecQuad *)object->position = *position;
        vec_clear_128((VecQuad *)object->rot);
        euler_rotation_basis(object->rot_rows, object->rot);
    }
    return object;
}
