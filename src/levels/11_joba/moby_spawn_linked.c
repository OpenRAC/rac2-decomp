#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern char *func_3224B0(int);
extern void func_300D78(char *);

/* Creates a linked object that follows a parent and a target. It returns 1 if the object
   was made. */
int moby_spawn_linked(char *parent_arg, char *target_arg, float value_a, float value_b)
{
    char *parent = parent_arg;
    char *target = target_arg;
    Moby *child = func_3224B0(0x12B2);
    char *child_vars;

    if (child != 0) {
        *(int *)&child->parent = (int)parent;
        child->update_dist = 0xFF;
        *(TI128 *)child->position = *(TI128 *)(parent + 0x10);
        *(TI128 *)child->rot = *(TI128 *)(parent + 0xF0);
        func_300D78(child->rot_rows);
        child_vars = child->pvars;
        *(int *)(child_vars + 0x10) = (int)parent;
        *(int *)(child_vars + 0x24) = (int)target;
        *(float *)(child_vars + 0x20) = value_a;
        *(float *)(child_vars + 0x28) = value_b;
        return 1;
    }
    return 0;
}
