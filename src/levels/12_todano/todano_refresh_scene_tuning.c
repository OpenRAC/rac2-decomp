#include "common.h"
#include "globals/scene_playback_state.h"
/* Refresh the two tuning factors, or zero them on the two states that ask for it.
   The factors are two adjacent floats: the second is written as element 1 of the first's
   small-data array, which keeps its store out of the return's delay slot. */
extern ScenePlaybackState g_scene_playback_state_l12;
extern float g_scene_tuning_floats[] __attribute__((sda));

/* Sets the two scene tuning factors from the trail slice state: 0.1 and 0.02 when its word at
   0x58 is nonzero, both zero when the word at 0x30 is 3 or 4, and otherwise leaves them alone. */
void todano_refresh_scene_tuning(void)
{
    ScenePlaybackState *trail_state = &g_scene_playback_state_l12;

    if (trail_state->done != 0) {
        g_scene_tuning_floats[0] = 0.1f;
        g_scene_tuning_floats[1] = 0.02f;
        return;
    }
    if ((unsigned int)(trail_state->selected - 3) < 2) {
        g_scene_tuning_floats[0] = 0.0f;
        g_scene_tuning_floats[1] = 0.0f;
    }
}
