#ifndef STRUCTS_BOUNCE_QUERY_H
#define STRUCTS_BOUNCE_QUERY_H

#include "common.h"
#include "structs/vector.h"

/* What a bouncing shot asks the collision code, and the work space around it. */

typedef struct {
    Vec4 previous, position, velocity;
    unsigned char *hit;
    int *excluded;
    int mode;
    float radius, response, friction;
    int flags0, flags1, enabled, surface, active;
    float tolerance;
} BounceQuery;
/* Full transient query workspace. The exclusion list and vector members have
   the storage and natural alignment observed in the retail stack layout. */
typedef struct {
    Vec4 previous;
    int excluded[2];
    BounceQuery query;
    Vec4 point, normal, offset;
} BounceWorkspace;

#endif
