#include "common.h"
#include "pal_units.h"
#include "pvars/debris_shrinking_spinning.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"


/* Shrinks, spins and fades the object over its life, then removes it (PAL: 50 Hz spin step). */
void debris_update_shrinking_spinning_pal(Moby *object)
{
    DebrisShrinkingSpinningVars *data = object->pvars;
    float step = PAL_SPEED(PER_SEC(DEG(180)));
    float numerator = IntToFloat(data->duration - data->timer);
    float denominator = IntToFloat(data->duration);
    object->scale = numerator * data->full_size / denominator;
    object->rot[0] = FastAddRotations(object->rot[0], step);
    object->rot[1] = FastAddRotations(object->rot[1], step);
    object->rot[2] = FastAddRotations(object->rot[2], step);
    if (FastDecTimer((short *)&data->timer)) DeleteMoby(object);
    else {
        int half = data->duration / 2;
        if (data->timer < half)
            object->alpha = (data->timer * data->full_alpha) / half;
    }
}
