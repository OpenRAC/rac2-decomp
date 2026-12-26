#include "common.h"
#include "structs/moby.h"

extern float IntToFloat(int);
extern float FastAddRotations(float, float);
extern int FastDecTimer(short *);
extern void DeleteMoby(void *);

/* Shrinks, spins and fades the object over its life, then removes it (PAL: 50 Hz spin step). */
void debris_update_shrinking_spinning_pal(Moby *object)
{
    char *data = object->pvars;
    float step = 0.062831864f;
    float numerator = IntToFloat(*(int *)(data + 0x14) - *(short *)(data + 0x1C));
    float denominator = IntToFloat(*(int *)(data + 0x14));
    object->scale = numerator * *(float *)(data + 0x18) / denominator;
    object->rot[0] = FastAddRotations(object->rot[0], step);
    object->rot[1] = FastAddRotations(object->rot[1], step);
    object->rot[2] = FastAddRotations(object->rot[2], step);
    if (FastDecTimer((short *)(data + 0x1C))) DeleteMoby(object);
    else {
        int half = *(int *)(data + 0x14) / 2;
        if (*(short *)(data + 0x1C) < half)
            object->alpha = (*(short *)(data + 0x1C) * *(short *)(data + 0x1E)) / half;
    }
}
