#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

/* The func_L02_003A8770 spawn for a live owner: the child is bound to the owner and
   starts at its position. */
u8 *moby_spawn_linked_child(u8 *owner, int type) {
    Moby *object;
    u8 *data;
    if ((signed char)owner[0x20] < 0)
        return 0;
    object = CreateMoby(0x326 /* moby class 806 */);
    if (object) {
        data = object->pvars;
        object->update_dist = 0x40;
        object->state = 0;
        object->parent = owner;
        data[0x57] = type;
        object->collision = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        *(TI128 *)object->position = *(TI128 *)(owner + 0x10);
    }
    return object;
}
