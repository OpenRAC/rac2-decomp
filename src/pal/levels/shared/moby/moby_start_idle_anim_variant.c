#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(void *, int, int, int);

/* Restarts the record's resident effect once it has settled, picking the
   variant by the resident query and the record's own byte 0x43. */
void moby_start_idle_anim_variant_pal(u8 *object) {
    Moby *self = object;

    if (self->state != 0)
        return;
    moby_set_state(self, 1, -1);
    if (math_random_int_below(2) != 0) {
        if (self->next_seq != 0)
            anim_start_blended_pal(self, 0, 0, 0x8);
    } else {
        if (self->next_seq != 1)
            anim_start_blended_pal(self, 1, 0, 0x8);
    }
}
