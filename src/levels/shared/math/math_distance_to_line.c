#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "structs/moby.h"


/* Works out how far a point is from a line between two other points. */
float math_distance_to_line(char *object, float *a1, float *a2) {
    float base_len = vec_distance_xy(object, a1);
    float cross;

    if (base_len == 0.0f)
        return vec_distance_xy(object, a2);
    cross = (a2[1] - ((Moby *)object)->bsphere[1]) * (a1[0] - *(float *)object) -
           (a2[0] - *(float *)object) * (a1[1] - ((Moby *)object)->bsphere[1]);
    cross *= cross;
    cross /= base_len * base_len;
    return square_root(cross);
}
