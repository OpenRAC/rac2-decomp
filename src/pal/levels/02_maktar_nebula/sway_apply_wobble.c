#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SwayVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ f32 phase_140;
    /* 0x144 */ f32 phase_144;
    /* 0x148 */ f32 phase_148;
    /* 0x14C */ u8 pad_14C[0x20];
    /* 0x16C */ s32 sound;
} SwayVars;

typedef int TI128 __attribute__((mode(TI)));
extern char g_sound_state[];
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);

/* Makes the object wobble and sway a little each frame, and keeps its looping sound playing
   (PAL: 50 Hz wobble steps). */
void sway_apply_wobble_pal(Moby *moby) {
    SwayVars *vars = moby->pvars;
    char *sound_record = g_sound_state + vars->sound * 0x70;
    float phase;

    if (*(char **)(sound_record + 0x88) != moby || *(u8 *)(sound_record + 0x74) == 0)
        vars->sound = PlayMobySound(1, 4, moby);
    *(TI128 *)moby->position = *(TI128 *)((char *)vars + 0x120);
    *(TI128 *)moby->rot = *(TI128 *)((char *)vars + 0x130);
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
