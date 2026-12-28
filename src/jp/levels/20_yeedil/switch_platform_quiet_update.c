#include "common.h"
#include "missions.h"
#include "structs/collision.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/cycling_platform.h"
#include "pvars/elevator.h"
#include "pvars/switch_platform_quiet.h"
#include "pvars/yeedil_boss.h"
#include "pvars/yeedil_debris.h"
#include "pvars/yeedil_falling_debris.h"
#include "pvars/yeedil_switch_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/render.h"

extern unsigned char g_saved_mission_flags[];

/* A platform that slides out when its mission is done, and back when it is switched on, without a sound. */
void switch_platform_quiet_update_jp(Moby *moby) {
    SwitchPlatformQuietVars *state;
    unsigned char sel;

    sel = moby->state;
    state = moby->pvars;
    switch (sel) {
    case 0:
        state->start_x = moby->position[0];
        moby_set_state(moby, QUIET_SWITCH_PLATFORM_WAITS_FOR_MISSION, -1);
        return;
    case QUIET_SWITCH_PLATFORM_WAITS_FOR_MISSION:
        if (MISSION_IS_DONE_ON(*(int *)0x1A79F8, moby->mission) == 0) {
            return;
        }
        moby_set_state(moby, QUIET_SWITCH_PLATFORM_SLIDES_OUT, -1);
        return;
    case QUIET_SWITCH_PLATFORM_SLIDES_OUT:
        if (moby_enters_state(moby) != 0) {
            state->velocity = 0;
        }
        math_step_value_toward_target(moby->position, &state->velocity,
                      state->start_x - state->distance,
                      state->acceleration, state->acceleration,
                      state->slide_acceleration);
        return;
    case QUIET_SWITCH_PLATFORM_WAITS_FOR_SWITCH:
        if (moby_is_switched_on(moby) == 0) {
            return;
        }
        moby_set_state(moby, QUIET_SWITCH_PLATFORM_SLIDES_BACK, -1);
        return;
    case QUIET_SWITCH_PLATFORM_SLIDES_BACK:
        if (moby_enters_state(moby) != 0) {
            state->velocity = 0;
        }
        math_step_value_toward_target(moby->position, &state->velocity, state->start_x,
                      state->acceleration, state->acceleration,
                      state->slide_acceleration);
        return;
    }
}
