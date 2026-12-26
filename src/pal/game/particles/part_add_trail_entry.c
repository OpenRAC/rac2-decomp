#include "include_asm.h"

#include "common.h"
#include "pvars/miniturret.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct {
    VecQuad a;
    VecQuad b;
    float life;
    void *owner;
    int pad28, pad2C;
} Slot;
extern Slot g_part_trail_entry_table[];

/* Takes the first free entry of the table for the object and counts it. */
void part_add_trail_entry_pal(Moby *obj, void *other)
{
    MiniturretVars *vars = obj->pvars;
    VecQuad joint_pos;
    int i;

    moby_transform_joint_to_world(obj, 1, &joint_pos);
    for (i = 0; i < 100; i++) {
        if (g_part_trail_entry_table[i].owner == 0) {
            Slot *e = &g_part_trail_entry_table[i];

            vars->unk_64 += 1;
            e->owner = obj;
            e->life = 1e+02f;
            qcopy(&e->b, other);
            qcopy(e, &joint_pos);
            break;
        }
    }
}
