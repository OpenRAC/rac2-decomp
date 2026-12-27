#include "common.h"
#include "pvars/waterfall.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"


/* Creates one waterfall piece of the given class at the parent waterfall's position and copies the parent's settings into it. */
void *waterfall_spawn_piece(void *parent, int class_id, short rotation_speed, int is_open, int link_index, unsigned char min_alpha,
                        unsigned char rotates) {
    Moby *parent_bytes = (unsigned char *)parent;
    Moby *child = (unsigned char *)CreateMoby(class_id);
    WaterfallVars *child_vars;

    if (child) {
        child->update_dist = parent_bytes->update_dist;
        child->draw_dist = (u16)parent_bytes->draw_dist;
        child->in_view = 1;
        qcopy(child->position, parent_bytes->position);
        qcopy(child->rot, parent_bytes->rot);
        child->rot[2] = parent_bytes->rot[2];
        *(int *)child->rot = 0;
        child->rot[1] = 0;
        child_vars = (unsigned char *)(unsigned int)child->pvars;
        child_vars->open_frames = rotation_speed;
        child_vars->is_open = is_open;
        child_vars->open_amount = IntToFloat(is_open);
        child_vars->rotates = rotates;
        *(int *)child_vars = link_index;
        child_vars->lowest_alpha = min_alpha;
        child_vars->frames = 0;
        refresh_moby_spatial_bounds(child);
        child->state = 0;
    }
    return child;
}
