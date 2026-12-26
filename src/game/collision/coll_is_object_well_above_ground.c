#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"

extern char *moby_get_private_value_4(void *);
extern float gravity_get_center_distance(void *);
extern int g_ground_check_inhibit __attribute__((sda));

/* Compares the object's float at 0x18 with the partner's float at 0x90 and, when the
   object is still smaller, with the found object's float at 0x40 less half; the
   float that is compared comes from the helper at 0x10 when the resident flag is
   set and from the object itself otherwise. */
/* Tells whether the object is well above the ground it is standing over. */
int coll_is_object_well_above_ground(Moby *self, MoveController *ctl)
{
    void *ground;
    int result;
    float f;

    if (self->position[2] <= ctl->ground_height) {
        return 0;
    }
    ground = moby_get_private_value_4(self);
    if (ground == 0) {
        return 0;
    }
    result = 0;
    if (g_ground_check_inhibit != 0) {
        f = gravity_get_center_distance(self->position);
        if (f < *(float *)((char *)ground + 0x40) - 0.5f) {
            result = 1;
        }
    } else {
        f = self->position[2];
        if (f < *(float *)((char *)ground + 0x40) - 0.5f) {
            result = 1;
        }
    }
    return result;
}
