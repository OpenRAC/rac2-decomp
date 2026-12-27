#include "common.h"
#include "game/collision.h"
#include "vector_math.h"
#include "structs/moby.h"

extern void lightning_arcs_update_owned_pal(char *moby);
extern char g_tracked_target_records[];

/* Updates the positions of the 30 tracked targets, then redraws the lightning arcs of this object. */
void tracked_target_offsets_update_pal(char *moby)
{
    char *slot = g_tracked_target_records;
    char *owner = moby;
    Moby *target;
    float offset[4];
    int i;

    for (i = 0x1D; i >= 0; i--) {
        if (*(char **)(slot + 0x18) != 0) {
            target = *(char **)(slot + 0x18);
            gravity_get_up_direction(target->position, offset, 1);
            target = *(char **)(slot + 0x18);
            FastVecScale(offset, offset, target->bsphere[3] * 0.000830025f);
            target = *(char **)(slot + 0x18);
            offset[0] += target->bsphere[0] * 0.0009765f;
            offset[1] += target->bsphere[1] * 0.0009765f;
            offset[2] += target->bsphere[2] * 0.0009765f;
        }
        slot = slot + 0x30;
    }
    lightning_arcs_update_owned_pal(owner);
}
