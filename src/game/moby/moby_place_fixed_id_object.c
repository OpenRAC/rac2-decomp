#include "common.h"
#include "moby_classes.h"
#include "pvars/miniturret.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "globals/part_trail_entry_entry.h"

/* Finds the object with the fixed id, marks it and gives it the caller's position. */
void *moby_place_fixed_id_object(void *object)
{
    Moby *found = CreateMoby(MOBY_CLASS_CAMERA_OBJECT);

    if (found != 0) {
        found->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        found->update_dist = 0xFF;
        vec_copy(found->position, object);
        refresh_moby_spatial_bounds(found);
    }
    return (int)found;
}

extern PartTrailEntryEntry g_part_trail_entry_table[];

/* Takes the first free entry of the table for the object and counts it. */
void part_add_trail_entry(Moby *obj, void *other)
{
    MiniturretVars *vars = obj->pvars;
    VecQuad local;
    int i;

    moby_transform_joint_to_world(obj, 1, &local);
    for (i = 0; i < 100; i++) {
        if (g_part_trail_entry_table[i].owner == 0) {
            PartTrailEntryEntry *e = &g_part_trail_entry_table[i];

            vars->shots += 1;
            e->owner = obj;
            e->life = 120.0f;
            qcopy(&e->unk_010, other);
            qcopy(e, &local);
            break;
        }
    }
}
