#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"


/* transforms a point given in three floats through the sub-object's matrix, rescales it and
   writes it back through the descriptor */
/* Turns a point given as three numbers into world space using the object's matrix and size, and adds it to the output. */
void vec_local_to_world(Moby *object, char *output, float x, float y, float z)
{
    float point[3];

    point[0] = x;
    point[1] = y;
    point[2] = z;
    matrix_mul_vec3(point, point, object->rot_rows);
    FastVecScale(point, point, object->scale);
    FastVecAdd(output, output, point);
}
