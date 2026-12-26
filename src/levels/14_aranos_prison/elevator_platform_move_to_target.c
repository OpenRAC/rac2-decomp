#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/elevator_platform.h"
#include "structs/vector.h"


/* The measured table step is 0x80 bytes; count is unspecified. */
extern char *g_platform_projection_table __attribute__((sda));
extern SoundVoices g_sound_state;
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern float math_fabs(float);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);

/* Slides a platform toward its target height, moves whatever rides on it and keeps its motion sound playing. */
void elevator_platform_move_to_target(Moby *self) {
    struct { Vec4 argument, rotation; } scratch;
    ElevatorPlatformVars *vars = self->pvars;
    float target;
    int sound_slot;
    if (vars->unk_7C)
        target = *(float *)(((char (*)[0x80])g_platform_projection_table)[vars->cuboid_index] + 0x38);
    else
        target = vars->original_height;
    math_step_value_toward_target(&self->position[2], &vars->unk_74, target,
                 0.0011111111f, 0.0022222222f, 1.0f);
    scratch.rotation.q = 0;
    scratch.rotation.f[2] = vars->unk_74;
    scratch.argument.q = (VecQuad)scratch.rotation.q;
    mat_combine_and_store((char *)vars + 0x20, &scratch.argument, self->rot, self->rot);
    if (0.01f < math_fabs(vars->unk_74)) {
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
