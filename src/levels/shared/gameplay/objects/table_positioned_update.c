#include "common.h"
#include "pvars/table_positioned.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern char *g_positioned_entry_table[];
extern char *g_moby_group_entries MACRO_ADDR;
extern void moby_set_state(void *, int, int);

/* when the object is idle, retargets it at its state's table entry: takes the slot's limit
   and the entry's position, restarts the timer and switches to state 1 */
void table_positioned_update(Moby *object)
{
    TablePositionedVars *vars = object->pvars;
    char *entry;

    if (object->state != 0)
        return;
    object->update_dist = 0x80;
    vars->unk_0C = -1.0f;
    vars->entry_data = *(s32 *)(g_moby_group_entries + (vars->linked_moby << 8) + 0x68);
    entry = g_positioned_entry_table[vars->entry_index];
    vars->unk_18 = entry;
    vars->unk_14 = 0;
    *(VecQuad *)object->position = *(VecQuad *)(entry + 0x10);
    moby_set_state(object, 1, -1);
}
