#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
extern char g_sound_state[];
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);

/* Makes the object wobble and sway a little each frame, and keeps its looping sound playing
   (PAL: 50 Hz wobble steps). */
void sway_apply_wobble_pal(Moby *moby) {
    char *vars = moby->pvars;
    char *sound_record = g_sound_state + *(s32 *)(vars + 0x16C) * 0x70;
    float phase;

    if (*(char **)(sound_record + 0x88) != moby || *(u8 *)(sound_record + 0x74) == 0)
        *(s32 *)(vars + 0x16C) = PlayMobySound(1, 4, moby);
    *(TI128 *)moby->position = *(TI128 *)(vars + 0x120);
    *(TI128 *)moby->rot = *(TI128 *)(vars + 0x130);
    phase = FastAddRotations(*(float *)(vars + 0x148), 0.010471977f);
    *(float *)(vars + 0x148) = phase;
    moby->rot[0] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(*(float *)(vars + 0x144), 0.017453294f);
    *(float *)(vars + 0x144) = phase;
    moby->rot[1] += FastSin(phase) * 0.05f;
    phase = FastAddRotations(*(float *)(vars + 0x140), 0.024434613f);
    *(float *)(vars + 0x140) = phase;
    moby->position[2] += FastSin(phase) * 0.25f;
}
