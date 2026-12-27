#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

/* moby_transform_point_and_rotation_by_parent in its own unit: its early-out copies 128 bits through lq/sq
   with both addresses in registers, which is the compiler's opt-in grouped
   copy (config/cflags.txt gives this file -frac2-qcopy), so the unit holds
   this function alone. */


typedef struct { char pad[64]; } Matrix64;


/* Places the position a2 into a4 relative to the object a1 and its matrix
   target, and a3 into a5; without the object's target both are plain copies. */
int moby_transform_point_and_rotation_by_parent(void *unused, Moby *object, void *position, void *rotation, void *outPosition, void *outRotation)
{
    Matrix64 targetMatrix, tempMatrix, sourceMatrix;
    MobyRide *target = moby_get_ride((unsigned char *)object);

    if ((char *)target == 0) {
        vec_copy(outPosition, position);
        vec_copy(outRotation, rotation);
        return 0;
    }
    euler_to_matrix((char *)&targetMatrix, target);
    FastVecAdd(outPosition, position, target->step);
    FastVecSub(outPosition, outPosition, object->position);
    if (target->flags & 2) {
        euler_to_matrix((char *)&sourceMatrix, target->last_rot);
        matrix_from_basis_rows((char *)&tempMatrix, &sourceMatrix);
        matrix_mul_vec3(outPosition, outPosition, &tempMatrix);
        matrix_mul_vec3(outPosition, outPosition, object->rot_rows);
    } else {
        matrix_mul_vec3(outPosition, outPosition, &targetMatrix);
    }
    FastVecAdd(outPosition, outPosition, object->position);
    euler_to_matrix((char *)&tempMatrix, rotation);
    multiply_matrix((char *)&tempMatrix, &targetMatrix, &tempMatrix);
    mat_get_euler_angles((char *)&tempMatrix, outRotation);
    return 1;
}
