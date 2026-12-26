#include "common.h"
#include "structs/moby.h"

/* func_L02_00401BF8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

typedef int TI128 __attribute__((mode(TI)));

extern char g_sound_state[];
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);

/* Makes the object wobble and sway a little each frame, and keeps its looping sound playing. */
void sway_apply_wobble(Moby *moby) {
    char *vars = moby->pvars;
    char *soundRecord = g_sound_state + *(s32 *)(vars + 0x16C) * 0x70;
    float phase;

    if (*(char **)(soundRecord + 0x88) != moby || *(u8 *)(soundRecord + 0x74) == 0)
        *(s32 *)(vars + 0x16C) = PlayMobySound(1, 4, moby);
    *(TI128 *)moby->position = *(TI128 *)(vars + 0x120);
    *(TI128 *)moby->rot = *(TI128 *)(vars + 0x130);
    phase = FastAddRotations(*(float *)(vars + 0x148), 0.008726648f);
    *(float *)(vars + 0x148) = phase;
    moby->rot[0] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(*(float *)(vars + 0x144), 0.0145444125f);
    *(float *)(vars + 0x144) = phase;
    moby->rot[1] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(*(float *)(vars + 0x140), 0.020362178f);
    *(float *)(vars + 0x140) = phase;
    moby->position[2] += FastSin(phase) * 0.25f;
}
