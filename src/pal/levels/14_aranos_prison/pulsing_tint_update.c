#include "common.h"
#include "pal_units.h"
#include "pvars/aranos_prison_pulsing_tint.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern Moby *g_moby_pool_start_l14 __attribute__((sda));

/* Steps the owner's state block, then blends the two colours its state asks for. */
void pulsing_tint_update_pal(Moby *moby)
{
    AranosPrisonPulsingTintVars *vars = moby->pvars;
    int bright_color = 0x808C8C8C;
    int dark_color = 0x80282828;
    int link_index;
    float phase;
    int blended;

    switch (moby->state) {
    case 0:
        if (hero_is_current_selected_id(moby) != 0) {
            link_index = vars->moby_index;
            if (link_index != -1) {
                moby_set_flag_bit(&g_moby_pool_start_l14[link_index], 1);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            PlayMobySound(0, 0, moby);
        }
        bright_color = 0x80468CDC;
        dark_color = 0x801E78AA;
        break;
    }
    phase = FastAddRotations(vars->phase, PAL_SPEED(DEG_PER_SEC(370)));
    vars->phase = phase;
    blended = FastTweenColor(bright_color, dark_color, FastSin(phase) * 0.5f + 0.5f);
    moby->glow_color = FastTweenColor(moby->glow_color, blended, 0.18f);
}
