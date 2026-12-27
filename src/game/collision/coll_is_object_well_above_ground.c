#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/collision.h"

extern int g_spherical_world __attribute__((sda));

/* Tells whether the object is well above the ground it is standing over. */
int coll_is_object_well_above_ground(Moby *self, MoveController *ctl)
{
    HitReaction *ground;
    int result;
    float f;

    if (self->position[2] <= ctl->ground_height) {
        return 0;
    }
    ground = moby_get_hit_reaction(self);
    if ((void *)ground == 0) {
        return 0;
    }
    result = 0;
    if (g_spherical_world != 0) {
        f = gravity_get_center_distance(self->position);
        if (f < ground->min_height - 0.5f) {
            result = 1;
        }
    } else {
        f = self->position[2];
        if (f < ground->min_height - 0.5f) {
            result = 1;
        }
    }
    return result;
}
