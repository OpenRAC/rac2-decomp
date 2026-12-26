#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BobbingPlatformVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 unk_20[4];
} BobbingPlatformVars;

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
    BobbingPlatformVars *vars = object->pvars;
    if (vars == 0) {
        DeleteMoby(object);
        return;
    }
    switch (object->state) {
    case 0:
        PlayMobySound(0, 0, (char *)object);
        object->state = 2;
        vars->unk_0C = 3.1415927f;
        vars->unk_10 = 0;
        *(Quadword *)vars->unk_20 = *(Quadword *)object->position;
        /* Continue the first half of the oscillation immediately. */
    case 2:
        vars->unk_10 += 0.059341207f;
        vars->unk_0C = FastAddRotations(vars->unk_0C, 0.059341207f);
        if (vars->unk_10 >= 3.1415927f) {
            object->state = 4;
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(vars->unk_0C) + 1.0f);
            FastVecAdd(object->position, movement, vars->unk_20);
        }
        break;
    case 4:
        vars->unk_10 += 0.031415932f;
        vars->unk_0C = FastAddRotations(vars->unk_0C, 0.031415932f);
        if (vars->unk_10 >= 6.2831855f) {
            PlayMobySound(0, 0, (char *)object);
            object->state = 2;
            vars->unk_0C = 3.1415927f;
            vars->unk_10 = 0;
            *(Quadword *)object->position = *(Quadword *)vars->unk_20;
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(vars->unk_0C) + 1.0f);
            FastVecAdd(object->position, movement, vars->unk_20);
        }
        break;
    }
}
