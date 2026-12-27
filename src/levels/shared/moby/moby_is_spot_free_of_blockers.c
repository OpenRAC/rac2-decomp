#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern int coll_process_hit(void *, float, int, void *, void *);
extern char *g_nearby_mobys_l16[];
typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ u8 *unk_24;
    /* 0x28 */ u8 pad_28[0x1E];
    /* 0x46 */ s16 unk_46;
} MobyIsSpotFreeOfBlockersEntry;

/* Returns 0 if a nearby object of type 5 blocks this spot, otherwise 1. */
int moby_is_spot_free_of_blockers(Moby *object)
{
    VecQuad position[1];
    int count;
    int i;
    MobyIsSpotFreeOfBlockersEntry *entry;
    vec_copy(position, object->position);
    count=coll_process_hit(position, 5.0f, 0, object, 0);
    if (count != 0) {
    for (i=0;i<count;i++) {
        entry=g_nearby_mobys_l16[i];
        if (entry != 0 && (entry=entry->unk_24) != 0 && entry->unk_46==5) return 0;
    }
    }
    return 1;
}
