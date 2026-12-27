#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

/* moby_get_parent_transformed_point in its own unit: it copies 128 bits, and the retail's copy
   keeps both addresses in registers (`lq $v0,0($sX)` / `sq $v0,0($v1)`).
   That is the compiler's opt-in grouped copy, so config/cflags.txt gives this
   file "-O2 -G0 -ffunction-sections -frac2-qcopy"; the flag changes every
   TImode copy in a unit, so the unit holds this function alone. */


/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

/* The matrix the engine copies into place. */
typedef struct { char pad[64]; } Matrix64;


/* Puts the matrix of the object the second argument names into the third
   argument, and its two 128-bit fields into the fourth; without the object's
   flag the fields stay as they are. */
int moby_get_parent_transformed_point(void *unused, Moby *object, void *input, void *output)
{
    Matrix64 targetMatrix, tempMatrix, sourceMatrix;
    MobyRide *target = moby_get_ride((unsigned char *)object);

    if ((char *)target == 0) {
        vec_copy(output, input);
        return 0;
    }
    euler_to_matrix((char *)&targetMatrix, target);
    if (target->flags & 2) {
        euler_to_matrix((char *)&sourceMatrix, target->last_rot);
        matrix_from_basis_rows((char *)&tempMatrix, &sourceMatrix);
        matrix_mul_vec3(output, input, &tempMatrix);
        matrix_mul_vec3(output, output, object->rot_rows);
    } else {
        matrix_mul_vec3(output, input, &targetMatrix);
    }
    return 1;
}
