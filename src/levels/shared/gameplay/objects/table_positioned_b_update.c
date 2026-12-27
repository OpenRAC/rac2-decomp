#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "pvars/table_positioned_b.h"

extern LevelPath *g_paths_l02[];


/* when the object is idle, retargets it at its state's table entry: takes the entry's
   position, restarts the timer and switches to state 1 */
void table_positioned_b_update(Moby *object)
{
    TablePositionedBVars *q = object->pvars;
    LevelPath *entry;

    if (object->state != 0)
        return;
    object->update_dist = 0x80;
    q->phase = -1.0f;
    entry = g_paths_l02[q->index];
    q->target = entry;
    q->elapsed = 0;
    qcopy(object->position, entry->points);
    moby_set_state(object, 1, -1);
}
