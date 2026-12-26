#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DebrisUpdateShrinkingSpinningVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 unk_1E;
} DebrisUpdateShrinkingSpinningVars;

extern float IntToFloat(int);
extern float FastAddRotations(float, float);
extern int FastDecTimer(short *);
extern void DeleteMoby(void *);

/* Shrinks, spins and fades the object over its life, then removes it (PAL: 50 Hz spin step). */
void debris_update_shrinking_spinning_pal(Moby *object)
{
    DebrisUpdateShrinkingSpinningVars *data = object->pvars;
    float step = 0.062831864f;
    float numerator = IntToFloat(data->unk_14 - data->timer);
    float denominator = IntToFloat(data->unk_14);
    object->scale = numerator * data->unk_18 / denominator;
    object->rot[0] = FastAddRotations(object->rot[0], step);
    object->rot[1] = FastAddRotations(object->rot[1], step);
    object->rot[2] = FastAddRotations(object->rot[2], step);
    if (FastDecTimer((short *)&data->timer)) DeleteMoby(object);
    else {
        int half = data->unk_14 / 2;
        if (data->timer < half)
            object->alpha = (data->timer * data->unk_1E) / half;
    }
}
