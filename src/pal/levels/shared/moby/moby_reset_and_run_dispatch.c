#include "common.h"
#include "game/render.h"
#include "pvars/and_dispatch.h"
#include "structs/moby.h"

extern void rotating_bouncing_effect_update(void);
extern void part_spawn_fading_spark(void);

/* When the +0x3C counter of the object at +0x68 is clear, runs the reset, then the dispatch. */
void moby_reset_and_run_dispatch_pal(char *moby) {
    Moby *self = moby;

    if (((AndDispatchVars *)self->pvars)->unk_3C == 0)
        rotating_bouncing_effect_update();
    gfx_add_draw_callback_third(part_spawn_fading_spark, self);
}
