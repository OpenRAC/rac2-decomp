#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern int coll_process_hit(void *, float, int, void *, void *);
extern char *g_blocker_moby_table[];
/* Returns 0 if a nearby object of type 5 blocks this spot, otherwise 1. */
int moby_is_spot_free_of_blockers(Moby *object)
{
    VecQuad position[1];
    int count;
    int i;
    char *entry;
    *(VecQuad *)position = *(VecQuad *)object->position;
    count=coll_process_hit(position, 5.0f, 0, object, 0);
    if (count != 0) {
    for (i=0;i<count;i++) {
        entry=g_blocker_moby_table[i];
        if (entry != 0 && (entry=*(char **)(entry+0x24)) != 0 && *(short *)(entry+0x46)==5) return 0;
    }
    }
    return 1;
}
