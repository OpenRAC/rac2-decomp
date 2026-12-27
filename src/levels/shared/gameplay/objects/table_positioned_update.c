#include "common.h"
#include "structs/path.h"
#include "pvars/table_positioned.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"

extern LevelPath *g_paths_alt4[];
extern char *g_moby_pool_start_alt3 MACRO_ADDR;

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
    vars->entry_data = *(s32 *)(g_moby_pool_start_alt3 + (vars->linked_moby << 8) + 0x68);
    entry = (char *)g_paths_alt4[vars->entry_index];
    vars->unk_18 = entry;
    vars->unk_14 = 0;
    vec_copy(object->position, entry + 0x10);
    moby_set_state(object, 1, -1);
}
