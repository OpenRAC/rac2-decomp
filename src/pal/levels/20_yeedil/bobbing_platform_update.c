#include "common.h"
#include "pal_frames.h"
#include "pvars/yeedil_bobbing_platform.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"

/* bobbing_platform_update_l20_pal, the PAL copy of bobbing_platform_update_l20: the same C, where state 0 also scales
   the timer reload at state + 0x78 to 50 Hz when it records the start position. */

/* Built with -g as well as the grouped-copy profile: the line notes of -g give the nop pair
   retail has in front of the div.s. */

/* A vector of four floats, copied as one quadword. */

/* Moves a platform up and down in a repeating wave and passes its movement on to what rides on it (PAL: 50 Hz timer). */
void bobbing_platform_update_l20_pal(Moby *object) {
    Vec4 oldPosition, oldRotation, delta;
    YeedilBobbingPlatformVars *state = object->pvars;
    float phase, low, high, z;

    oldPosition.q = *(VecQuad *)object->position;
    oldRotation.q = *(VecQuad *)object->rot;
    switch (object->state) {
    case 0:
        if (moby_enters_state(object)) {
            vec_copy(state->home, object->position);
            state->cycle_frames = PAL_FRAMES(state->cycle_frames);
        }
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_enters_state(object)) state->timer = state->cycle_frames;
        if (fast_dec_word_timer((int *)&state->timer)) moby_set_state(object, 1, -1);
        vec_copy(object->position, state->home);
        phase = (float)state->timer / (float)state->cycle_frames + state->phase_offset;
        high = state->highest_z;
        low = state->lowest_z;
        z = object->position[1];
        while (1.0f < phase) phase -= 1.0f;
        object->position[1] = z + (low + (high - low) * phase);
        break;
    }
    FastVecSub(&delta, object->position, &oldPosition);
    moby_ride_from_poses(&state->ride, &delta, &oldRotation, object->rot);
}
