#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/moby.h"

/* Install the full position and owner identity before activating the new object. */
/* Creates a copy of the breakable object at the given position, using the colour and owner of the original. */
Moby *breakable_spawn_copy(Moby *owner, const VecQuad *position)
{
    Moby *object = CreateMoby(MOBY_CLASS_BREAKABLE_DEBRIS);
    if (object != 0) {
        object->update_dist = owner->update_dist;
        object->draw_dist = owner->draw_dist;
        object->in_view = 1;
        object->state = 1;
        *(VecQuad *)object->position = *position;
        object->rot[0] = owner->rot[0];
        object->rot[1] = owner->rot[1];
        object->rot[2] = math_random_float_range(-PI, PI);
        object->light = owner->light;
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
