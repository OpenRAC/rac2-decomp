#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern float FastCos(float);
extern float FastSin(float);
extern int moby_move_toward_target_pal(char *,char *,float *,float *,float);

/* Looks at a point 100 units in front of an object and passes it on (PAL). */
void coll_probe_ahead_of_moby_pal(Moby *moby, char *other_moby)
{
    float target[4];
    float result[4];
    float *src = moby->position;

    qcopy(target, src);
    {
        float x = target[0] + FastCos(moby->rot[2]) * 100.0f;
        float angle = moby->rot[2];
        target[0] = x;
        target[1] += FastSin(angle) * 100.0f;
    }
    moby_move_toward_target_pal(moby, other_moby, target, result, 1.0f);
}
