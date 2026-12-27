#include "common.h"
#include "pal_units.h"

#include "structs/vector.h"
#include "structs/particle.h"
extern void FastVecAdd(char *a, char *b, char *c);
extern int FloatToInt(float f);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 fall_speed;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 growth;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
} PartUpdateGrowingFallingState;

/* Particle that grows and falls faster each frame while its alpha follows the remaining life.
   (PAL: 50 Hz timings) */
void part_update_growing_falling_pal(Particle *particle)
{
    VecQuad velocity;
    PartUpdateGrowingFallingState *state = particle->data;
    float size;
    float growth;
    float fall_speed;

    growth = state->growth + 0.001f;
    fall_speed = state->fall_speed - PAL_ACCEL(0.003f);
    state->growth = growth;
    state->fall_speed = fall_speed;
    size = state->unk_14 * growth * 210000.0f;
    velocity = *(VecQuad *)state;
    particle->size = size;
    FastVecAdd(particle->position, particle->position, (char *)&velocity);
    particle->color = (FloatToInt((float)particle->timer) << 24) | 0x00FFD2D2;
    particle->spin = particle->spin + state->unk_18;
    if (FastDecTimer((u8 *)particle + 10) != 0)
        part_kill(particle);
}
