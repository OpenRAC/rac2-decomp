#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"


/* Arms the rung the factory returns: stamps the five flag bytes, binds the owner and the handle,
 * copies the owner's position and three matrix rows into the rung, folds the rate, then starts it. */
/* Creates a part object of the given class next to its owner. It copies the owner's position and turn, and the mirror flag marks the second, flipped copy. */
char *equipment_spawn_part_moby(Moby *owner, char *mirror, int kind, f32 size_scale)
{
    Moby *part = CreateMoby(kind);
    char *part_vars;
    char *src_row;
    char *dst_row;
    int i;

    if (part != 0) {
        part_vars = part->pvars;
        part->update_dist = 0xFF;
        part->draw_dist = 0xFF;
        part->in_view = 1;
        part->flags |= MOBY_OWN_MATRIX;
        part->state = 0;
        *(char **)part_vars = owner;
        qcopy(part->position, owner->position);
        i = 0;
        src_row = owner->rot_rows;
        dst_row = part->rot_rows;
        for (; i < 3; i++) {
            qcopy(dst_row, src_row);
            src_row += 16;
            dst_row += 16;
        }
        part->scale = part->pclass->scale * size_scale;
        *(char **)(part_vars + 4) = mirror;
        refresh_moby_spatial_bounds(part);
    }
    return part;
}
