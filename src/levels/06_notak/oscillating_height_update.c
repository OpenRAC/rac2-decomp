#include "names.h"
/* Update a rising platform and retire it near either endpoint. */
extern void anim_start_immediate(char *, int, int);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern float math_fast_sin_or_cos_b(float);
extern int PlayMobySound(int, int, char *);
extern char *g_moby_l06_table __attribute__((nosda));
extern float g_oscillation_speed __attribute__((sda));

/* Moves a platform up and down on a sine wave between 4 units below its starting height and that
   height, playing a sound near each end of the swing. The speed is in degrees per second. The
   motion pauses while the linked moby (index in the first pvars word) has the byte at +0x14 of
   its pvars set. */
void oscillating_height_update(char *moby)
{
    char *vars = *(char **)(moby + 0x68);
    int advance;
    char *parent;
    float wave;
    if (vars == 0)
        return;
    if (*(unsigned char *)(moby + 0x20) == 0) {
        anim_start_immediate(moby, 0, 0);
        *(int *)(moby + 0x48) = 0;
        *(float *)(vars + 0xc) = *(float *)(vars + 4);
        *(unsigned char *)(moby + 0x20) = 1;
        *(float *)(vars + 8) = *(float *)(moby + 0x18);
    }
    advance = 1;
    if (*(int *)vars > 0) {
        parent = g_moby_l06_table + (*(int *)vars << 8);
        if (parent != 0 && *(unsigned char *)(*(char **)(parent + 0x68) + 0x14) != 0)
            advance = 0;
    }
    if (FastDiffRots(*(float *)(vars + 0xc), 0.0f) < g_oscillation_speed * 0.00029088824521750211716f ||
        FastDiffRots(*(float *)(vars + 0xc), 3.14159297943115234375f) < g_oscillation_speed * 0.00029088824521750211716f)
        PlayMobySound(0, 0, moby);
    if (advance)
        *(float *)(vars + 0xc) = FastAddRotations(*(float *)(vars + 0xc), g_oscillation_speed * 0.00029088824521750211716f);
    wave = math_fast_sin_or_cos_b(*(float *)(vars + 0xc));
    *(float *)(moby + 0x18) = (*(float *)(vars + 8) - 2.0f) + (wave + wave);
}
