#include "common.h"
#include "structs/moby.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "game/moby.h"


/* Partial object view; only the constructor's measured fields are described. */

typedef struct SpawnedObjectPrefix {
    u8 reserved00[0x10];
    VecQuad position;
    u8 state;
    u8 reserved21[15];
    u8 unk30, unk31;
    u16 unk32;
    u8 reserved34[0x34];
    struct SpawnedObjectPrefix **payload;
    u8 reserved6C[0x10];
    u16 unk7C;
} SpawnedObjectPrefix;

/* Creates a new object of class 2439 at the parent's position and links it back to the parent. */
void *puff_spawn_linked_child(SpawnedObjectPrefix *parent)
{
    Moby *child = CreateMoby(MOBY_CLASS_PUFF);
    if (child != 0) {
        SpawnedObjectPrefix **child_vars = child->pvars;
        child->update_dist = parent->unk30;
        child->draw_dist = parent->unk32;
        child->in_view = 1;
        child->parts_left = 0x7F;
        child->state = 0;
        *child_vars = parent;
        *(VecQuad *)child->position = parent->position;
        refresh_moby_spatial_bounds(child);
    }
    return child;
}
