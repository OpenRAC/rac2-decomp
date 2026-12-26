#include "common.h"
#include "globals/part_trail_entry_entry.h"

#include "pvars/miniturret.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern PartTrailEntryEntry g_part_trail_entry_table[];

/* Takes the first free entry of the table for the object and counts it. */
void part_add_trail_entry_pal(Moby *obj, void *other)
{
    MiniturretVars *vars = obj->pvars;
    VecQuad joint_pos;
    int i;

    moby_transform_joint_to_world(obj, 1, &joint_pos);
    for (i = 0; i < 100; i++) {
        if (g_part_trail_entry_table[i].owner == 0) {
            PartTrailEntryEntry *e = &g_part_trail_entry_table[i];

            vars->shots += 1;
            e->owner = obj;
            e->life = 100.0f;
            qcopy(&e->unk_010, other);
            qcopy(e, &joint_pos);
            break;
        }
    }
}
