#include "common.h"
#include "pvars/debris_shrinking_spinning.h"
#include "structs/moby.h"

extern float IntToFloat(int);
extern float FastAddRotations(float, float);
extern int FastDecTimer(short *);
extern void DeleteMoby(void *);

/* Shrinks, spins and fades the object over its life, then removes it (PAL: 50 Hz spin step). */
void debris_update_shrinking_spinning_pal(Moby *object)
{
    DebrisShrinkingSpinningVars *data = object->pvars;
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
