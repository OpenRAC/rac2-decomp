#include "common.h"
#include "units.h"
#include "pvars/sway_path.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"

/* sway_apply_wobble is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */


/* Makes the object wobble and sway a little each frame, and keeps its looping sound playing. */
void sway_apply_wobble(Moby *moby) {
    SwayPathVars *vars = moby->pvars;
    VoicePoolRow *soundRecord = VOICE_ROW(vars->sound);
    float phase;

    if ((char *)soundRecord->voice.moby != moby || soundRecord->voice.state == VOICE_FREE)
        vars->sound = PlayMobySound(1, 4, moby);
    vec_copy(moby->position, vars->path_position);
    vec_copy(moby->rot, vars->path_rotation);
    phase = FastAddRotations(vars->phase_148, PER_SEC(DEG(30)));
    vars->phase_148 = phase;
    moby->rot[0] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(vars->phase_144, DEG_PER_SEC(50));
    vars->phase_144 = phase;
    moby->rot[1] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(vars->phase_140, DEG_PER_SEC(70));
    vars->phase_140 = phase;
    moby->position[2] += FastSin(phase) * 0.25f;
}
