#include "common.h"
#include "structs/moby.h"

extern float IntToFloat(int value);
extern void func_002A0F48(void *moby);

/* Creates one waterfall piece of the given class at the parent waterfall's position and copies the parent's settings into it. */
void *waterfall_spawn_piece(void *parent, int class_id, short rotation_speed, int is_open, int link_index, unsigned char min_alpha,
                        unsigned char rotates) {
    Moby *parent_bytes = (unsigned char *)parent;
    Moby *child = (unsigned char *)CreateMoby(class_id);
    unsigned char *child_vars;

    if (child) {
        child->update_dist = parent_bytes->update_dist;
        child->draw_dist = (u16)parent_bytes->draw_dist;
        child->in_view = 1;
        qcopy(child->position, parent_bytes->position);
        qcopy(child->rot, parent_bytes->rot);
        child->rot[2] = parent_bytes->rot[2];
        *(int *)child->rot = 0;
        *(int *)&child->rot[1] = 0;
        child_vars = (unsigned char *)(unsigned int)child->pvars;
        *(unsigned short *)(child_vars + 0x4) = rotation_speed;
        child_vars[0x1C] = is_open;
        *(float *)(child_vars + 0x8) = IntToFloat(is_open);
        child_vars[0x1D] = rotates;
        *(int *)child_vars = link_index;
        child_vars[0x1E] = min_alpha;
        *(unsigned short *)(child_vars + 0x6) = 0;
        func_002A0F48(child);
        child->state = 0;
    }
    return child;
}
