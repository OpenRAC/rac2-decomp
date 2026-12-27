#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/elevator_platform.h"
#include "structs/vector.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"


/* The measured table step is 0x80 bytes; count is unspecified. */
extern Cuboid *g_cuboids_l14 __attribute__((sda));

/* Slides a platform toward its target height, moves whatever rides on it and keeps its motion sound playing. */
void elevator_platform_move_to_target(Moby *self) {
    struct { Vec4 argument, rotation; } scratch;
    ElevatorPlatformVars *vars = self->pvars;
    float target;
    int sound_slot;
    if (vars->goes_up)
        target = *(float *)(((char (*)[0x80])g_cuboids_l14)[vars->cuboid_index] + 0x38);
    else
        target = vars->original_height;
    math_step_value_toward_target(&self->position[2], &vars->speed, target,
                 PER_SEC_SQ(4), PER_SEC_SQ(8), 1.0f);
    scratch.rotation.q = 0;
    scratch.rotation.f[2] = vars->speed;
    scratch.argument.q = (VecQuad)scratch.rotation.q;
    moby_ride_from_poses(&vars->ride, &scratch.argument, self->rot, self->rot);
    if (0.01f < math_fabs(vars->speed)) {
        VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
        if ((char *)sound_entry->voice.moby != self || sound_entry->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0, 4, self);
    } else {
        sound_slot = vars->sound;
        if (sound_slot != -1) {
            VoicePoolRow *sound_entry = VOICE_ROW(sound_slot);
            if ((char *)sound_entry->voice.moby == self && sound_entry->voice.state != VOICE_FREE)
                snd_stop_voice(sound_slot);
        }
        vars->sound = -1;
    }
}
