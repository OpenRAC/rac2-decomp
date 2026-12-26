#include "common.h"
#include "vector_math.h"
#include "game/moby.h"

extern void anim_start_blended_pal(void *, int, int, int);

/* Restarts the record's resident effect once it has settled, picking the
   variant by the resident query and the record's own byte 0x43. */
void moby_start_idle_anim_variant_pal(u8 *moby) {
    u8 *record = moby;

    if (*(u8 *)(record + 0x20) != 0)
        return;
    moby_set_state(record, 1, -1);
    if (math_random_int_below(2) != 0) {
        if (*(u8 *)(record + 0x43) != 0)
            anim_start_blended_pal(record, 0, 0, 0x8);
    } else {
        if (*(u8 *)(record + 0x43) != 1)
            anim_start_blended_pal(record, 1, 0, 0x8);
    }
}
