#include "common.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/ui.h"

/* coll_find_nearby_shape_points in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections -g). */

extern Cuboid *g_spheres_l00;
extern CollisionHit g_collision_hit_l00;
/* Checks whether a point is close to a level collision shape and, if so, records two points on the line from its center. */
int coll_find_nearby_shape_points(VecQuad *src, float margin)
{
    struct { VecQuad local; float delta[4]; } temp;
    char *hit;
    char *record;
    char *center;
    char *outer;
    char *inner;
    float radius;
    float reciprocal;
    temp.local = *src;
    hit = FindIntersectingGridPrimitive(&temp.local, margin);
    if (hit) {
        record = g_spheres_l00;
        record += *(int *)(hit + 0x14) * 0x80;
        center = record + 0x30;
        FastVecSub(temp.delta, src, center);
        radius = FastVecLength(record);
        reciprocal = 1.0f / FastVecLength(temp.delta);
        outer = (char *)g_collision_hit_l00.pushed.i;
        inner = outer - 0x10;
        FastVecScale(outer, temp.delta, (radius + margin) * reciprocal);
        FastVecScale(inner, temp.delta, radius * reciprocal);
        FastVecAdd(outer, outer, center);
        FastVecAdd(inner, inner, center);
        return 1;
    }
    return 0;
}
