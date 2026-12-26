#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
extern void vec_clear_128(TI128 *);
extern void euler_rotation_basis(void *, void *);

/* Creates a new effect moby at a position and sets its type. */
u8 *moby_create_effect_at_position(TI128 *position, int type) {
    Moby *object = CreateMoby(0x326 /* moby class 806 */);
    u8 *data;
    if (object) {
        data = object->pvars;
        object->update_dist = 0x40;
        object->state = 0;
        object->parent = object;
        data[0x57] = type;
        object->collision = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        *(TI128 *)object->position = *position;
        vec_clear_128((TI128 *)object->rot);
        euler_rotation_basis(object->rot_rows, object->rot);
    }
    return object;
}
