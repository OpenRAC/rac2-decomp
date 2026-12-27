#include "common.h"
#include "pvars/yeedil_boss.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"

#include "pvars/yeedil_switch_platform.h"
#include "structs/moby.h"

extern unsigned char g_moby_group_flags[];
extern unsigned char g_moby_group_flags[];

/* The five behaviours the object's state byte selects; the table in the level's data
   holds the address of each. */
/* Updates a platform that rises when a switch is pressed and plays a sound as it starts moving. (PAL) */
void switch_platform_update_pal(Moby *moby) {
    YeedilSwitchPlatformVars *state;
    unsigned char sel;

    sel = moby->state;
    state = moby->pvars;
    switch (sel) {
    case 0:
        state->start_x = moby->position[0];
        moby_set_state(moby, YEEDIL_BOSS_STANDS, -1);
        return;
    case 1:
        if ((g_moby_group_flags[((unsigned char *)moby)[0xB0] + *(int *)0x1A7A78 * 16] & 0x80) == 0) break;
        moby_set_state(moby, YEEDIL_BOSS_HOLDS_ORB, -1);
        return;
    case 2:
        if (flag_set_first_pending(moby) != 0) {
            state->velocity = 0;
            PlayMobySound(0, 0, moby);
        }
        math_step_value_toward_target(moby->position, &state->velocity,
                      state->start_x - state->distance,
                      state->acceleration, state->acceleration,
                      state->slide_acceleration);
        return;
    case 3:
        if (flag_is_third_pending_set(moby) == 0) break;
        moby_set_state(moby, YEEDIL_BOSS_CHASES, -1);
        return;
    case 4:
        if (flag_set_first_pending(moby) != 0) {
            PlayMobySound(0, 0, moby);
            state->velocity = 0;
        }
        math_step_value_toward_target(moby->position, &state->velocity, state->start_x,
                      state->acceleration, state->acceleration,
                      state->slide_acceleration);
        return;
    }
    return;
}
