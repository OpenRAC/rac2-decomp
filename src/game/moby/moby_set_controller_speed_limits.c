#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"


extern MoveController *moby_get_controller(u8 *);

/* Sets the speed and turning limits in an object's movement controller. */
void moby_set_controller_speed_limits(u8 *object, float x, float y, float z, float w)
{
    MoveController *ctl = moby_get_controller(object);
    if (ctl != 0) {
        ctl->accel = x;
        ctl->braking = x;
        ctl->max_speed = y;
        ctl->turn_accel = z;
        ctl->turn_braking = z;
        ctl->max_turn_speed = w;
    }
}
