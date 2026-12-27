#include "common.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"

#include "pvars/yeedil_switch_platform.h"
#include "structs/moby.h"

extern unsigned char g_saved_mission_flags[];
extern unsigned char g_saved_mission_flags[];

/* A platform that slides out when its mission is done, and back when it is switched on, with a sound (USA v2.00). */
void switch_platform_update_us2(Moby *moby) {
    YeedilSwitchPlatformVars *vars;
    unsigned char sel;

    sel = moby->state;
    vars = moby->pvars;
    switch (sel) {
    case 0:
        vars->start_x = moby->position[0];
        moby_set_state(moby, YEEDIL_SWITCH_PLATFORM_WAITS_FOR_MISSION, -1);
        return;
    case YEEDIL_SWITCH_PLATFORM_WAITS_FOR_MISSION:
        if ((g_saved_mission_flags[((unsigned char *)moby)[0xB0] + *(int *)0x1A79F8 * 16] & 0x80) == 0) break;
        moby_set_state(moby, YEEDIL_SWITCH_PLATFORM_SLIDES_OUT, -1);
        return;
    case YEEDIL_SWITCH_PLATFORM_SLIDES_OUT:
        if (moby_enters_state(moby) != 0) {
            vars->velocity = 0;
            PlayMobySound(0, 0, moby);
        }
        math_step_value_toward_target(moby->position, &vars->velocity,
                      vars->start_x - vars->distance,
                      vars->acceleration, vars->acceleration,
                      vars->slide_acceleration);
        return;
    case YEEDIL_SWITCH_PLATFORM_WAITS_FOR_SWITCH:
        if (moby_is_switched_on(moby) == 0) break;
        moby_set_state(moby, YEEDIL_SWITCH_PLATFORM_SLIDES_BACK, -1);
        return;
    case YEEDIL_SWITCH_PLATFORM_SLIDES_BACK:
        if (moby_enters_state(moby) != 0) {
            PlayMobySound(0, 0, moby);
            vars->velocity = 0;
        }
        math_step_value_toward_target(moby->position, &vars->velocity, vars->start_x,
                      vars->acceleration, vars->acceleration,
                      vars->slide_acceleration);
        return;
    }
    return;
}
