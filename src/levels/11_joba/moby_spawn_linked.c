#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void euler_rotation_basis(char *);

/* Creates a linked object that follows a parent and a target. It returns 1 if the object
   was made. */
int moby_spawn_linked(char *parent_arg, char *target_arg, float value_a, float value_b)
{
    Moby *parent = parent_arg;
    char *target = target_arg;
    Moby *child = CreateMoby(MOBY_CLASS_PART_GROW_FADE_GLOW);
    char *child_vars;

    if (child != 0) {
        child->parent = parent;
        child->update_dist = 0xFF;
        vec_copy(child->position, parent->position);
        vec_copy(child->rot, parent->rot);
        euler_rotation_basis(child->rot_rows);
        child_vars = child->pvars;
        *(int *)(child_vars + 0x10) = (int)parent;
        *(int *)(child_vars + 0x24) = (int)target;
        *(float *)(child_vars + 0x20) = value_a;
        *(float *)(child_vars + 0x28) = value_b;
        return 1;
    }
    return 0;
}
