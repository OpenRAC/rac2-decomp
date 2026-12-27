#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void refresh_moby_spatial_bounds(void *);

/* Creates a child object of the given kind at the parent's position and rotation, scaled like the parent, and starts it in the given state. */
char *moby_spawn_child_l00(Moby *parent, int kind, int state)
{
    Moby *child = CreateMoby(kind);
    if (child != 0) {
        child->draw_dist = 255;
        child->in_view = 1;
        child->scale *= parent->scale /
            parent->pclass->scale;
        vec_copy(child->position, parent->position);
        vec_copy(child->rot, parent->rot);
        child->light = parent->light;
        child->update_dist = state;
        child->flags = 0;
        refresh_moby_spatial_bounds(child);
        return child;
    } else {
        return 0;
    }
}
