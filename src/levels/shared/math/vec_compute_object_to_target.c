#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/moby_blocks.h"


/* The 128-bit unit the group copy needs. */


/* Fetches the record the caller names, then either builds a vector from the
   object's own fields or copies the object's second vector, and hands the
   result to the transform and the closing helper. */
/* Works out the vector from a point on the object to a target, scaled by a factor. */
void vec_compute_object_to_target(Moby *object, char *target, char *result, f32 scale)
{
    char buf[32];
    TargetInfo *record;

    record = moby_get_target_info(object);
    if (record != 0) {
        FastVecScale(buf + 0x10, object->rot_rows[2], record->aim_height);
        FastVecAdd(buf, object->position, buf + 0x10);
    } else {
        *(VecQuad *)buf = *(VecQuad *)object->position;
    }
    FastVecSub(result, buf, target);
    vec_scale_to_length(result, result, scale);
}
