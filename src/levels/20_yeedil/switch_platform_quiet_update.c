#include "common.h"
#include "missions.h"
#include "pvars/switch_platform_quiet.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern unsigned char g_saved_mission_flags[];

/* A platform that slides out when its mission is done, and back when it is switched on, without a sound. */
void switch_platform_quiet_update(Moby *moby) {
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
        if (MISSION_IS_DONE_ON(*(int *)0x001A79F0, moby->mission) == 0) {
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
