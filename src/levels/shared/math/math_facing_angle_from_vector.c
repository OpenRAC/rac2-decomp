#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
/* Builds a direction for the object from a vector: with the resident flag clear the vector's
   own length is used; otherwise it is resolved against the object or transformed by the
   optional matrix. The shared rotation helper returns the angle to the caller. */
extern int g_curved_gravity_active;
extern void ref_L02_00329410_01(char *, float *, int);

/* Works out the turning angle that points an object along a vector. It can use the vector as is, resolve it against the object, or transform it with a matrix first. */
float math_facing_angle_from_vector(Moby *object, float *vec, const void *matrix) {
    float local[4] __attribute__((aligned(16)));
    float objectDir[4] __attribute__((aligned(16)));
    float forward;
    float radial;
    float dot;

    if (g_curved_gravity_active == 0) {
        radial = vec_length_xy(vec);
        forward = vec[2];
    } else if (matrix == 0) {
        ref_L02_00329410_01(object->position, objectDir, 1);
        vec_scale_to_length(local, vec, 1.0f);
        dot = FastVecDot(local, objectDir);
        radial = square_root(1.0f - dot);
        forward = dot;
    } else {
        matrix_mul_vec3(local, vec, matrix);
        radial = vec_length_xy(local);
        forward = local[2];
    }
    return fast_arc_tan(forward, radial);
}
