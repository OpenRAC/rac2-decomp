#include "common.h"
#include "structs/moby.h"
#include "pvars/spark_burst2.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

/* func_002AD0E0 in its own unit: its early-out copies 128 bits through lq/sq
   with both addresses in registers, which is the compiler's opt-in grouped
   copy (config/cflags.txt gives this file -frac2-qcopy), so the unit holds
   this function alone. */


typedef struct { char pad[64]; } Matrix64;


/* Places the position a2 into a4 relative to the object a1 and its matrix
   target, and a3 into a5; without the object's target both are plain copies. */
int moby_transform_point_and_rotation_by_parent(void *unused, Moby *object, SparkBurst2Vars *position, void *rotation, SparkBurst2Vars *outPosition, void *outRotation)
{
    Matrix64 targetMatrix, tempMatrix, sourceMatrix;
    char *target = (char *)moby_get_ride((unsigned char *)object);

    if (target == 0) {
        *(VecQuad *)outPosition->last_position = *(VecQuad *)position->last_position;
        *(VecQuad *)outRotation = *(VecQuad *)rotation;
        return 0;
    }
    euler_to_matrix((char *)&targetMatrix, target);
    FastVecAdd((char *)outPosition, (char *)position, target + 0x10);
    FastVecSub((char *)outPosition, (char *)outPosition, object->position);
    if (*(int *)(target + 0x3C) & 2) {
        euler_to_matrix((char *)&sourceMatrix, target + 0x20);
        matrix_from_basis_rows((char *)&tempMatrix, (char *)&sourceMatrix);
        matrix_mul_vec3((char *)outPosition, (char *)outPosition, (char *)&tempMatrix);
        matrix_mul_vec3((char *)outPosition, (char *)outPosition, object->rot_rows);
    } else {
        matrix_mul_vec3((char *)outPosition, (char *)outPosition, (char *)&targetMatrix);
    }
    FastVecAdd((char *)outPosition, (char *)outPosition, object->position);
    euler_to_matrix((char *)&tempMatrix, (char *)rotation);
    multiply_matrix((char *)&tempMatrix, (char *)&targetMatrix, (char *)&tempMatrix);
    mat_get_euler_angles((char *)&tempMatrix, (char *)outRotation);
    return 1;
}
