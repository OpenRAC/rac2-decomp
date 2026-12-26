#include "common.h"
#include "structs/moby.h"
#include "include_asm.h"

typedef int TI128 __attribute__((mode(TI)));

extern void func_002A0F48(char *object);

/* Finds the object with the fixed id, marks it and gives it the caller's position. */
void *moby_place_fixed_id_object(void *object)
{
    Moby *found = CreateMoby(0x3EF /* moby class 1007 */);

    if (found != 0) {
        found->flags |= 0x41;
        found->update_dist = 0xFF;
        *(TI128 *)found->position = *(TI128 *)object;
        func_002A0F48(found);
    }
    return (int)found;
}

typedef struct {
    TI128 a;
    TI128 b;
    float f20;
    void *owner;
    int pad28, pad2C;
} Slot;

extern Slot g_part_trail_entry_table[];

/* Takes the first free entry of the table for the object and counts it. */
void part_add_trail_entry(Moby *obj, void *other)
{
    char *vars = obj->pvars;
    TI128 local;
    int i;

    moby_transform_joint_to_world(obj, 1, &local);
    for (i = 0; i < 100; i++) {
        if (g_part_trail_entry_table[i].owner == 0) {
            Slot *e = &g_part_trail_entry_table[i];

            *(int *)(vars + 0x64) += 1;
            e->owner = obj;
            e->f20 = 120.0f;
            qcopy(&e->b, other);
            qcopy(e, &local);
            break;
        }
    }
}
