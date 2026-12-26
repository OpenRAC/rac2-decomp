#include "common.h"
#include "pvars/oscillating_height.h"
#include "structs/moby.h"

extern void anim_start_immediate(char *, int, int);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int PlayMobySound(int, int, char *);
extern char *g_moby_l06_table __attribute__((nosda));
extern float g_oscillation_speed __attribute__((sda));

/* Makes an object bob up and down on a sine wave, with a sound at each end of the swing; it waits while its parent object is busy (PAL: 50 Hz timings). */
void oscillating_height_update_pal(Moby *object)
{
    OscillatingHeightVars *state = object->pvars;
    int advance;
    Moby *parent;
    float wave;
    if (state == 0)
        return;
    if (object->state == 0) {
        anim_start_immediate(object, 0, 0);
        *(int *)&object->anim_speed = 0;
        state->unk_0C = state->unk_04;
        object->state = 1;
        state->unk_08 = object->position[2];
    }
    advance = 1;
    if (state->unk_00 > 0) {
        parent = g_moby_l06_table + (state->unk_00 << 8);
        if (parent != 0 && *(unsigned char *)(parent->pvars + 0x14) != 0)
            advance = 0;
    }
    if (FastDiffRots(state->unk_0C, 0.0f) < g_oscillation_speed * 0.0003490659f ||
        FastDiffRots(state->unk_0C, 3.14159297943115234375f) < g_oscillation_speed * 0.0003490659f)
        PlayMobySound(0, 0, object);
    if (advance)
        state->unk_0C = FastAddRotations(state->unk_0C, g_oscillation_speed * 0.0003490659f);
    wave = FastSin(state->unk_0C);
    object->position[2] = (state->unk_08 - 2.0f) + (wave + wave);
}
