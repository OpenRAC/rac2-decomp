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
void pulsing_tint_update_pal(Moby *self)
{
    AranosPrisonPulsingTintVars *vars = self->pvars;
    int color_a = 0x808C8C8C;
    int color_b = 0x80282828;
    int link_index;
    float phase;
    int target_color;

    switch (self->state) {
    case 0:
        if (hero_is_current_selected_id(self) != 0) {
            link_index = vars->moby_index;
            if (link_index != -1) {
                moby_set_flag_bit(&g_moby_pool_start_l14[link_index], 1);
            }
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        if (flag_set_first_pending(self) != 0) {
            PlayMobySound(0, 0, self);
        }
        color_a = 0x80468CDC;
        color_b = 0x801E78AA;
        break;
    }
    phase = FastAddRotations(vars->phase, PAL_SPEED(DEG_PER_SEC(370)));
    vars->phase = phase;
    target_color = FastTweenColor(color_a, color_b, FastSin(phase) * 0.5f + 0.5f);
    self->glow_color = FastTweenColor(self->glow_color, target_color, 0.18f);
}
