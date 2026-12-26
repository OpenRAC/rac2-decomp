#include "names.h"
/* func_002A89A8: both copies of the object position are qcopy(), so the destinations
 * are held in registers and the 0.01f store sits between them, as in retail. */
#include "common.h"
#include "structs/vector.h"


extern float g_coll_ground_height;
extern int CollLine(void *, void *, int, void *, int);

/* Checks for ground just below the object and returns the ground height offset, or 0 if none is found. */
float coll_probe_ground_height_below(char *object, int mode, float amount)
{
    Vec4 local;
    Vec4 query;

    qcopy(&local, object);
    local.f[2] = 0.01f;
    qcopy(&query, object);
    query.f[2] += amount;
    if (CollLine(query.f, local.f, mode | 2, 0, 0))
        return g_coll_ground_height;
    return 0.0f;
}
