#include "common.h"
#include "structs/vector.h"

extern f32 fast_vec_dist(void *, void *);

/* Count followed by aligned, variable-length 16-byte points. */
typedef struct PointListPrefix { int count; } PointListPrefix;

/* Finds which point in a list is closest to a position. Returns its index, or -1 if the list is empty. */
int vec_find_nearest_point_index(VecQuad *position, PointListPrefix *list) {
    VecQuad point;
    int i, nearest = -1;
    f32 distance, minimum = 9999999.0f;
    point = *position;
    position = &point;
    if (!list)
        return -1;
    for (i = 0; i < list->count; i++) {
        distance = fast_vec_dist(position, (VecQuad *)((u8 *)list + 0x10) + i);
        if (distance < minimum) {
            minimum = distance;
            nearest = i;
        }
    }
    return nearest;
}
