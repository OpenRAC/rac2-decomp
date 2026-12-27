#include "common.h"
#include "structs/moby.h"
#include "game/collision.h"

/* Passes the object and two data blocks inside it (at +0x10 and +0xC0) to the collision controller update. */
int moby_update_collision_controller_pal(Moby *moby)
{
    return coll_update_controller(moby, moby->position, moby->rot_rows);
}
