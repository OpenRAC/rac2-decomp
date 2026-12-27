#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/three_scroll_offsets.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern void moby_build_effect_packet(char *moby);
extern f32 g_fan_float_table[] SDATA(D_L03_001B0350);

/* case 0 makes the object opaque and moves it to state 1; case 1 scrolls the three
   offsets in its vars by the table's rates per frame (wrapping below -1) and queues
   its draw callback with the object as argument (AddDrawCallback in rac1-decomp) */
void UpdateThreeScrollOffsets_pal(Moby *moby)
{
    s32 state = moby->state;
    ThreeScrollOffsetsVars *vars = moby->pvars;

    switch (state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        vars->unk_00C = 1;
        break;
    case 1: {
        f32 *dst = (f32 *)vars;
        f32 *src = g_fan_float_table;
        s32 i;

        for (i = 2; i >= 0; i--) {
            f32 scrolled = *dst - *src * PAL_SPEED(PER_SEC(1));

            *dst = scrolled;
            if (scrolled < -1.0f)
                *dst = scrolled + 1.0f;
            src++;
            dst++;
        }
        gfx_add_draw_callback_first(moby_build_effect_packet, moby);
        break;
    }
    }
}
