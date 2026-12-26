#include "common.h"
#include "structs/moby.h"

extern char *g_route_polygons[];
extern void moby_set_state(u8 *, s32, s32);

struct TableState {
    s32 index;
    u8 unknown04[4];
    s32 elapsed;
    f32 phase;
    char *target;
};

/* when the object is idle, retargets it at its state's table entry: takes the entry's
   position, restarts the timer and switches to state 1 */
void table_positioned_b_update(Moby *object)
{
    struct TableState *q = object->pvars;
    char *entry;

    if (object->state != 0)
        return;
    object->update_dist = 0x80;
    q->phase = -1.0f;
    entry = g_route_polygons[q->index];
    q->target = entry;
    q->elapsed = 0;
    qcopy(object->position, entry + 0x10);
    moby_set_state((u8 *)object, 1, -1);
}
