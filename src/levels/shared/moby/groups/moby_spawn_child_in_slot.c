#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

extern float fast_arc_tan(float x, float y);
extern float vec_length_xy(char *a);
extern int g_child_slot_used[];
extern int g_child_slot_light_ids[];

/* The func_L09_003A06B0 spawn for the level-06 slots: marks slot `index` busy, records it
   in the child's state and clears its handle. */
/* Spawns a child moby (class 4069) in a numbered slot, aimed along a direction. */
char *moby_spawn_child_in_slot(char *object, char *direction, char *position, int index, float speed)
{
    Moby *child = CreateMoby(0xFE5 /* moby class 4069 */);
    char *child_vars;
    float flat_length;

    if (child != 0) {
        child->update_dist = 0xFF;
        child->draw_dist = 0xFF;
        child->in_view = 1;
        child->state = 0;
        child->light = *(u64 *)(object + 0x38);
        qcopy(child->position, position);
        g_child_slot_used[index] = 1;
        child_vars = child->pvars;
        qcopy(child_vars, direction);
        *(u32 *)(child_vars + 0x38) = 0xF0;
        *(char **)(child_vars + 0x3C) = object;
        *(float *)(child_vars + 0x40) = speed;
        *(int *)(child_vars + 0x48) = index;
        *(int *)(child_vars + 0x4C) = -1;
        child->rot[2] = fast_arc_tan(*(float *)direction, *(float *)(direction + 4));
        flat_length = vec_length_xy(direction);
        child->rot[1] = -fast_arc_tan(flat_length, *(float *)(direction + 8));
        g_child_slot_light_ids[index] = -1;
    }
    return child;
}
