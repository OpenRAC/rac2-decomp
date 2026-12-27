#include "common.h"
#include "vector_math.h"
#include "game/collision.h"
/* coll_get_distance_if_in_field (116 bytes, boot and every level): asks the vector unit whether the
   object's position, moved by delta in z, is inside the field, and gives the distance to
   a fixed point when it is (9999.0f when not). The position is copied with qcopy; the
   object pointer is then passed again from its saved copy, as in retail. */


extern char g_coll_hit_position[];

/* Checks whether a point moved up or down is still inside the surface and returns a distance (9999 if not). */
float coll_get_distance_if_in_field(void *obj, float delta)
{
    float local[4];
    float *f = &local[2];

    qcopy(local, obj);
    *f = *f + delta;
    if (CollLine(obj, local, 0x12, 0, 0) != 0)
        return vec_distance_xy(obj, g_coll_hit_position);
    return 9999.0f;
}
