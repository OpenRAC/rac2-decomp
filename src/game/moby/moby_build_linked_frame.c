#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "pvars/miniturret.h"


/* Builds a local axis frame from the input direction and places the owner's linked part there. */
void moby_build_linked_frame(Moby *owner, VecQuad *input)
{
    Vec4 local[7];
    Manipulator *transform = manipulator_get(((MiniturretVars *)owner->pvars)->slot);
    qcopy(&local[3], input);
    qcopy(local, &local[3]);
    local[4].q = 0;
    local[4].f[2] = 1.0f;
    FastVecCross(&local[1], local, &local[4]);
    vec_scale_to_length(&local[1], &local[1], 1.0f);
    FastVecCross(&local[2], &local[1], local);
    mat_transform_via_copy(transform->quat.i, local);
    moby_transform_joint_to_world(owner, 0, &local[5]);
    matrix_mul_vec3(&local[3], input, owner->rot_rows);
    FastVecAdd(&local[6], &local[3], &local[5]);
}

/* Same as moby_build_linked_frame: builds a local axis frame from the input direction and places the linked part. */
void moby_build_linked_frame_copy(Moby *owner, VecQuad *input)
{
    Vec4 local[7];
    Manipulator *transform = manipulator_get(((MiniturretVars *)owner->pvars)->slot);
    qcopy(&local[3], input);
    qcopy(local, &local[3]);
    local[4].q = 0;
    local[4].f[2] = 1.0f;
    FastVecCross(&local[1], local, &local[4]);
    vec_scale_to_length(&local[1], &local[1], 1.0f);
    FastVecCross(&local[2], &local[1], local);
    mat_transform_via_copy(transform->quat.i, local);
    moby_transform_joint_to_world(owner, 0, &local[5]);
    matrix_mul_vec3(&local[3], input, owner->rot_rows);
    FastVecAdd(&local[6], &local[3], &local[5]);
}
