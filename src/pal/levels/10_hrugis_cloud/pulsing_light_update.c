#include "names.h"
/* pulsing_light_update_l10_pal, the PAL copy of pulsing_light_update_l10: the same C with the per-frame phase
   step 2*pi/60 becomes 2*pi/50 (0.12566373f); the callee is PAL's pulsing_light_init_pal, and the
   8-byte callback is catalogued in PAL as moby_update_empty_alt. */
#include "common.h"
#include "structs/flight_motion.h"
#include "pal_units.h"
#include "enums/level.h"
#include "pvars/pulsing_light4362.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"


extern void moby_update_empty_alt(void);
extern void pulsing_light_draw_group_glows(u8 *moby);
extern s32 g_current_map_index[] __attribute__((sda));

extern void pulsing_light_init_pal(u8 *moby);

/* Pulsing light: sets itself up in state 0, then steps its glow phase each frame and tints itself with it (PAL copy of pulsing_light_update_l10, 50 Hz phase step). */
void pulsing_light_update_l10_pal(Moby *moby) {
    PulsingLight4362Vars *vars = moby->pvars;
    f32 phase;
    FlightMotion *moby_data;
    s32 level;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value() != 0) {
            pulsing_light_init_pal(moby);
            if (vars->unk_264 != 0) {
                space_add_enemy_kind(moby, (s32)moby_update_empty_alt, (s32)pulsing_light_draw_group_glows, 0);
            }
            vars->phase = math_random_angle();
        }
        break;
    case 1:
        moby_data = moby_get_flight_motion(moby);
        level = g_current_map_index[0];
        moby_data->shows_marker = 0;
        if (level == LEVEL_HRUGIS_CLOUD && level_get_pending_value() == 2) {
            moby->flags |= MOBY_IS_TARGET;
        } else {
            moby->flags &= ~MOBY_IS_TARGET;
        }
        moby_process_collision_hit(moby, 0, 0, 0);
        phase = FastAddRotations(vars->phase, PAL_SPEED(PER_SEC(DEG(360))));
        vars->phase = phase;
        moby->glow_color = FastTweenColor(0x20202020, -1, (FastCos(phase) + 1.0f) * 0.5f);
        break;
    }
}
