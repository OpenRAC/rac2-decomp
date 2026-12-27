#include "common.h"
#include "vector_math.h"

#include "structs/moby.h"
extern int moby_move_toward_target_pal(char *,char *,float *,float *,float);

/* Looks at a point 100 units in front of an object and passes it on (PAL). */
void coll_probe_ahead_of_moby_pal(Moby *src_moby, char *other_moby)
{
    float ahead[4];
    float result[4];
    float *src = src_moby->position;

    qcopy(ahead, src);
    {
        float x = ahead[0] + FastCos(src_moby->rot[2]) * 100.0f;
        float angle = src_moby->rot[2];
        ahead[0] = x;
        ahead[1] += FastSin(angle) * 100.0f;
    }
    moby_move_toward_target_pal(src_moby, other_moby, ahead, result, 1.0f);
}
