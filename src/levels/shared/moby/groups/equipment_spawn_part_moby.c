#include "common.h"
#include "structs/moby.h"

extern void func_002A0F48(char *a0);

/* Arms the rung the factory returns: stamps the five flag bytes, binds the owner and the handle,
 * copies the owner's position and three matrix rows into the rung, folds the rate, then starts it. */
/* Creates a part object of the given class next to its owner. It copies the owner's position and turn, and the mirror flag marks the second, flipped copy. */
char *equipment_spawn_part_moby(char *owner, char *mirror, int kind, f32 size_scale)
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
        part->flags |= 0x100;
        part->state = 0;
        *(char **)part_vars = owner;
        qcopy(part->position, owner + 0x10);
        i = 0;
        src_row = owner + 0xC0;
        dst_row = part->rot_rows;
        for (; i < 3; i++) {
            qcopy(dst_row, src_row);
            src_row += 16;
            dst_row += 16;
        }
        part->scale = *(f32 *)(part->pclass + 0x24) * size_scale;
        *(char **)(part_vars + 4) = mirror;
        func_002A0F48(part);
    }
    return part;
}
