#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

extern void func_002A0F48(char *);

/* Sets up an object as a child of another: copies its position and rotation and links the two. */
void moby_init_child_from_parent(Moby *child, char *parent)
{
    child->update_dist = 0xFF;
    child->draw_dist = 0xFF;
    child->in_view = 1;
    if (parent != 0) {
        child->parent = parent;
        qcopy(child->position, parent + 0x10);
        qcopy(child->rot, parent + 0xF0);
        *(long long *)&child->light = *(long long *)(parent + 0x38);
        func_002A0F48(child);
    }
    child->flags &= ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS);
}
