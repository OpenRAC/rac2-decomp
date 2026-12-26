#include "common.h"
#include "pvars/miniturret.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "include_asm.h"

extern void func_002A0F48(char *object);

/* Finds the object with the fixed id, marks it and gives it the caller's position. */
void *moby_place_fixed_id_object(void *object)
{
    Moby *found = CreateMoby(0x3EF /* moby class 1007 */);

    if (found != 0) {
        found->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        found->update_dist = 0xFF;
        *(VecQuad *)found->position = *(VecQuad *)object;
        func_002A0F48(found);
    }
    return (int)found;
}

typedef struct {
    VecQuad a;
    VecQuad b;
    float f20;
    void *owner;
    int pad28, pad2C;
} Slot;

extern Slot g_part_trail_entry_table[];

/* Takes the first free entry of the table for the object and counts it. */
void part_add_trail_entry(Moby *obj, void *other)
{
    MiniturretVars *vars = obj->pvars;
    VecQuad local;
    int i;

    moby_transform_joint_to_world(obj, 1, &local);
    for (i = 0; i < 100; i++) {
        if (g_part_trail_entry_table[i].owner == 0) {
            Slot *e = &g_part_trail_entry_table[i];

            vars->unk_64 += 1;
            e->owner = obj;
            e->f20 = 120.0f;
            qcopy(&e->b, other);
            qcopy(e, &local);
            break;
        }
    }
}
