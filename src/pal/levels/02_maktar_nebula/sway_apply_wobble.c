#include "common.h"
#include "pvars/sway_path.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern SoundVoices g_sound_state;
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);

/* Makes the object wobble and sway a little each frame, and keeps its looping sound playing
   (PAL: 50 Hz wobble steps). */
void sway_apply_wobble_pal(Moby *moby) {
    SwayPathVars *vars = moby->pvars;
    VoicePoolRow *sound_record = VOICE_ROW(vars->sound);
    float phase;

    if ((char *)sound_record->voice.moby != moby || sound_record->voice.state == VOICE_FREE)
        vars->sound = PlayMobySound(1, 4, moby);
    *(VecQuad *)moby->position = *(VecQuad *)vars->path_position;
    *(VecQuad *)moby->rot = *(VecQuad *)vars->path_rotation;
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
