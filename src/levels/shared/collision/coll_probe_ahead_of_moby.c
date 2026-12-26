#include "common.h"
#include "structs/moby.h"
extern float FastCos(float);
extern float FastSin(float);
extern int moby_move_toward_target(char *,char *,float *,float *,float);
/* Looks at a point 100 units in front of an object and passes it on. */
void coll_probe_ahead_of_moby(Moby *src_moby, char *other_moby)
{
    float ahead[4];
    float result[4];
    float *src = (float *)src_moby->position;

    qcopy(ahead, src);
    {
        float x = ahead[0] + FastCos(src_moby->rot[2]) * 100.0f;
        float angle = src_moby->rot[2];
        ahead[0] = x;
        ahead[1] += FastSin(angle) * 100.0f;
    }
    moby_move_toward_target(src_moby, other_moby, ahead, result, 1.0f);
}
