#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int TI128 __attribute__((mode(TI)));


extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void euler_to_matrix(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);

/* Updates the hero model for one special state. It tilts the model and copies a height value onto it, then moves the model by a small offset. */
void hero_update_model_tilt(void)
{
    Hero *hero = &g_hero;
    float offset[4];
    float matrix[16];

    if (hero->state.current == HERO_STATE_FREEZE_IN_WATER)
        math_update_wrapped_angle_offset(hero->moby, &hero->bob_phase, &hero->bob_offset, 0.3f, 0.1163553f, -1.0f);
    if (*(short *)((char *)(u8 *)hero + 0x6BC) == 0)
        return;
    if (hero->rail_switching != 0)
        return;
    hero->moby->rot[1] = hero->unk_6B0;
    *(TI128 *)offset = 0;
    offset[2] = 2.0f;
    euler_to_matrix(matrix, hero->moby->rot);
    transform_vector(offset, offset, matrix);
    FastVecAdd(hero->moby->position, (&hero->motion), offset);
}
