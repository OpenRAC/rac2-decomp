#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SwayVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ f32 phase_140;
    /* 0x144 */ f32 phase_144;
    /* 0x148 */ f32 phase_148;
    /* 0x14C */ u8 pad_14C[0x20];
    /* 0x16C */ s32 sound;
} SwayVars;

extern SoundVoices g_sound_state;
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);

/* Makes the object wobble and sway a little each frame, and keeps its looping sound playing
   (PAL: 50 Hz wobble steps). */
void sway_apply_wobble_pal(Moby *moby) {
    SwayVars *vars = moby->pvars;
    VoicePoolRow *sound_record = VOICE_ROW(vars->sound);
    float phase;

    if ((char *)sound_record->voice.moby != moby || sound_record->voice.state == VOICE_FREE)
        vars->sound = PlayMobySound(1, 4, moby);
    *(VecQuad *)moby->position = *(VecQuad *)((char *)vars + 0x120);
    *(VecQuad *)moby->rot = *(VecQuad *)((char *)vars + 0x130);
    phase = FastAddRotations(vars->phase_148, 0.010471977f);
    vars->phase_148 = phase;
    moby->rot[0] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(vars->phase_144, 0.017453294f);
    vars->phase_144 = phase;
    moby->rot[1] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(vars->phase_140, 0.024434613f);
    vars->phase_140 = phase;
    moby->position[2] += FastSin(phase) * 0.25f;
}
