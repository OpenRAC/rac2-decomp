#include "common.h"
#include "structs/flight_motion.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "pvars/pulsing_light4362.h"

#define NOT_SDA __attribute__((section(".data")))

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Sets the cloud puff up: the builder's record gets state 2, the effect is
   started, the object's own state and flags are written and its timer is set. */

extern void pulsing_light_init_pal(Moby *moby);
extern void pulsing_light_draw_group_glows(u8 *moby);

/* State 0 waits for state_get_stored_pointer_value, then sets the object up (with an optional
   callback pair); state 1 sets flag 0x1000 only in level 10 while
   level_get_pending_value is 2, advances the phase at +0x268 by pi/30 and pulses the
   colour at +0x78 with it.  g_current_map_index is the current level number. */
extern void pulsing_light_init_pal(Moby *moby);
extern void pulsing_light_draw_group_glows(u8 *moby);

/* Sets up the pulsing light: starts it in state 1, always drawn, and scaled from its class. */
void pulsing_light_init_pal(Moby *moby) {
    u8 *vars = moby->pvars;
    FlightMotion *hero_info = moby_get_flight_motion(moby);

    hero_info->max_health = 1;
    space_enemy_spawn_pal(moby, 1);
    hero_info->shows_marker = 0;
    ((PulsingLight4362Vars *)vars)->info.health = 1.0f;
    moby->update_dist = 0xFF;
    moby->state = 1;
    moby->draw_dist = 0x1FF;
    moby->flags |= MOBY_OWN_MATRIX;
    moby->scale = moby->pclass->scale * 4.1f;
}
