#include "common.h"
#include "pvars/sway_path.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L02_00401BF8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

extern SoundVoices g_sound_state;
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);

/* Makes the object wobble and sway a little each frame, and keeps its looping sound playing. */
void sway_apply_wobble(Moby *moby) {
    SwayPathVars *vars = moby->pvars;
    VoicePoolRow *soundRecord = VOICE_ROW(vars->sound);
    float phase;

    if ((char *)soundRecord->voice.moby != moby || soundRecord->voice.state == VOICE_FREE)
        vars->sound = PlayMobySound(1, 4, moby);
    *(VecQuad *)moby->position = *(VecQuad *)vars->path_position;
    *(VecQuad *)moby->rot = *(VecQuad *)vars->path_rotation;
    phase = FastAddRotations(vars->phase_148, 0.008726648f);
    vars->phase_148 = phase;
    moby->rot[0] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(vars->phase_144, 0.0145444125f);
    vars->phase_144 = phase;
    moby->rot[1] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(vars->phase_140, 0.020362178f);
    vars->phase_140 = phase;
    moby->position[2] += FastSin(phase) * 0.25f;
}
