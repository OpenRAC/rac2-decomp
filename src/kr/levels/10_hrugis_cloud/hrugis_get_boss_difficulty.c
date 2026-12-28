#include "common.h"
#include "pvars/pulsing_light4362.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/hrugis_beam.h"
#include "pvars/hrugis_cloud_boss.h"
#include "pvars/mission_target.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "pvars/hanging_object.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/cloud_puff.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/weapons.h"
#include "structs/space_mission.h"

extern void cam_mode_noop(void);

extern void pulsing_light_init(Moby *moby);
extern void pulsing_light_draw_group_glows(u8 *moby);

/* State 0 waits for state_get_stored_pointer_value, then sets the object up (with an optional
   callback pair); state 1 sets flag 0x1000 only in level 10 while
   level_get_pending_value is 2, advances the phase at +0x268 by pi/30 and pulses the
   colour at +0x78 with it.  g_current_map_index is the current level number. */
extern s32 g_current_map_index[] __attribute__((sda));

/* Update of the pulsing light: sets it up once loading is ready, then pulses its color between
   dim grey and white. Probably hidden on level 10 while level_get_pending_value returns 2. */
void pulsing_light_update_l10_kr(Moby *moby) {
    PulsingLight4362Vars *pvars = moby->pvars;
    f32 phase;
    FlightMotion *moby_data;
    s32 level;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value() != 0) {
            pulsing_light_init(moby);
            if (pvars->unk_264 != 0) {
                space_add_enemy_kind(moby, (s32)cam_mode_noop, (s32)pulsing_light_draw_group_glows, 0);
            }
            pvars->phase = math_random_angle();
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
        phase = FastAddRotations(pvars->phase, PER_SEC(DEG(360)));
        pvars->phase = phase;
        moby->glow_color = FastTweenColor(0x20202020, -1, (FastCos(phase) + 1.0f) * 0.5f);
        break;
    }
}
