#include "common.h"
#include "structs/moby.h"

typedef int Quadword __attribute__((mode(TI)));
extern void DeleteMoby(void *);
extern int PlayMobySound(int, int, char *);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecAdd(float *, float *, float *);

/* Makes the object bob out and back along its direction in a smooth wave, restarting its sound each cycle (PAL: 50 Hz step sizes). */
void bobbing_l11_platform_update_pal(Moby *object) {
    float movement[4];
    u8 *vars = object->pvars;
    if (vars == 0) {
        DeleteMoby(object);
        return;
    }
    switch (object->state) {
    case 0:
        PlayMobySound(0, 0, (char *)object);
        object->state = 2;
        *(float *)(vars + 0xC) = 3.1415927f;
        *(float *)(vars + 0x10) = 0;
        *(Quadword *)(vars + 0x20) = *(Quadword *)object->position;
        /* Continue the first half of the oscillation immediately. */
    case 2:
        *(float *)(vars + 0x10) += 0.059341207f;
        *(float *)(vars + 0xC) = FastAddRotations(*(float *)(vars + 0xC), 0.059341207f);
        if (*(float *)(vars + 0x10) >= 3.1415927f) {
            object->state = 4;
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(*(float *)(vars + 0xC)) + 1.0f);
            FastVecAdd(object->position, movement, (float *)(vars + 0x20));
        }
        break;
    case 4:
        *(float *)(vars + 0x10) += 0.031415932f;
        *(float *)(vars + 0xC) = FastAddRotations(*(float *)(vars + 0xC), 0.031415932f);
        if (*(float *)(vars + 0x10) >= 6.2831855f) {
            PlayMobySound(0, 0, (char *)object);
            object->state = 2;
            *(float *)(vars + 0xC) = 3.1415927f;
            *(float *)(vars + 0x10) = 0;
            *(Quadword *)object->position = *(Quadword *)(vars + 0x20);
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(*(float *)(vars + 0xC)) + 1.0f);
            FastVecAdd(object->position, movement, (float *)(vars + 0x20));
        }
        break;
    }
}
