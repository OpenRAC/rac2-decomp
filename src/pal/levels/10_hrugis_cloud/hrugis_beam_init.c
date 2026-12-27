#include "common.h"
#include "structs/flight_motion.h"
#include "units.h"
#include "enums/level.h"
#include "pvars/hrugis_beam.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/mission_state.h"

#define NOT_SDA __attribute__((section(".data")))

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Sets up the beam moby: starts it in state 1, always drawn, and scaled up from its class. */
void hrugis_beam_init_pal(Moby *moby) {
    HrugisBeamVars *vars = moby->pvars;
    FlightMotion *hero_info = moby_get_motion_data(moby);

    hero_info->max_health = 2;
    moby_init_spawned_sub_object_pal(moby, 1);
    vars->info.health = 2.0f;
    moby->state = 1;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    moby->flags = moby->flags | 0x100;
    moby->scale = moby->pclass->scale * 4.1f;
    hero_info->shows_marker = 0;
    moby->flags = moby->flags & 0xEFFF;
}
