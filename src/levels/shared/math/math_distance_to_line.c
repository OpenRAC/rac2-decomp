#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "structs/moby.h"


/* Works out how far a point is from a line between two other points. */
float math_distance_to_line(char *object, float *line_start, float *line_end) {
    float base_len = vec_distance_xy(object, line_start);
    float cross;

    if (base_len == 0.0f)
        return vec_distance_xy(object, line_end);
    cross = (line_end[1] - ((Moby *)object)->bsphere[1]) * (line_start[0] - *(float *)object) -
           (line_end[0] - *(float *)object) * (line_start[1] - ((Moby *)object)->bsphere[1]);
    cross *= cross;
    cross /= base_len * base_len;
    return square_root(cross);
}
