#include "common.h"
#include "structs/moby.h"

typedef int Copy128 __attribute__((mode(TI)));

extern void func_002A0F48(void *);

/* Creates a child object of the given kind at the parent's position and rotation, scaled like the parent, and starts it in the given state. */
char *moby_l00_spawn_child(Moby *parent, int kind, int state)
{
    Moby *child = CreateMoby(kind);
    if (child != 0) {
        child->draw_dist = 255;
        child->in_view = 1;
        child->scale *= parent->scale /
            *(float *)(parent->pclass + 0x24);
        *(Copy128 *)child->position = *(Copy128 *)parent->position;
        *(Copy128 *)child->rot = *(Copy128 *)parent->rot;
        child->light = parent->light;
        child->update_dist = state;
        child->flags = 0;
        func_002A0F48(child);
        return child;
    } else {
        return 0;
    }
}
