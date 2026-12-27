#include "common.h"
#include "structs/cuboid.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/elevator_platform.h"
#include "structs/vector.h"
extern Cuboid *g_cuboids_l14 __attribute__((sda));

/* Slides a platform toward its target height, moves whatever rides on it and keeps its motion sound playing. (PAL) */
void elevator_platform_move_to_target_pal(Moby *self) {
    struct { Vec4 argument, rotation; } work;
    ElevatorPlatformVars *state = self->pvars;
    float target;
    int index;
    if (state->goes_up)
        target = *(float *)(((char (*)[0x80])g_cuboids_l14)[state->cuboid_index] + 0x38);
    else
        target = state->original_height;
    math_step_value_toward_target(&self->position[2], &state->speed, target,
                 PAL_ACCEL(PER_SEC_SQ(4)), PAL_ACCEL(PER_SEC_SQ(8)), 1.0f);
    work.rotation.q = 0;
    work.rotation.f[2] = state->speed;
    work.argument.q = (VecQuad)work.rotation.q;
    moby_ride_from_poses(&state->ride, &work.argument, self->rot, self->rot);
    if (0.01f < math_fabs(state->speed)) {
        VoicePoolRow *entry = VOICE_ROW(state->sound);
        if ((char *)entry->voice.moby != self || entry->voice.state == VOICE_FREE)
            state->sound = PlayMobySound(0, 4, self);
    } else {
        index = state->sound;
        if (index != -1) {
            VoicePoolRow *entry = VOICE_ROW(index);
            if ((char *)entry->voice.moby == self && entry->voice.state != VOICE_FREE)
                snd_stop_voice(index);
        }
        state->sound = -1;
    }
}
