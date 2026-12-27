#include "common.h"
#include "structs/moby_blocks.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* miniturret_aim_at_target: the motion pointer is a byte pointer (its scale is at +0x10), the child's
 * entity is read once for the copy and the +0xE0 argument, and the copy is
 * qcopy(), so the buffer address is set up before the motion is saved. */
#include "structs/moby.h"
#include "pvars/miniturret.h"

/* Aims the Miniturret at its locked target. Drops the target and goes idle when the target is gone. */
void miniturret_aim_at_target(Moby *object)
{
    float vec[28];
    MiniturretVars *vars = object->pvars;
    TargetInfo *target_info = moby_get_target_info(vars->target);
    Moby *target;

    moby_get_facing_direction(object->position, &vec[4]);
    target = vars->target;
    qcopy(vec, target->position);
    if ((char *)target_info != 0) {
        FastVecScale((char *)&vec[12], target->rot_rows[2], target_info->aim_height);
        FastVecAdd(vec, vec, &vec[12]);
    }
    if ((void *)vars->target == 0
            || vars->target->state == MOBY_FREE
            || vars->target->state == MOBY_DELETED
            || !(vars->target->flags & MOBY_IS_TARGET)) {
        object->state = MINITURRET_AIMS;
        vars->target = 0;
        return;
    }
    moby_transform_joint_to_world(object, 0, &vec[8]);
    FastVecSub(&vec[12], vec, &vec[8]);
    vec_scale_to_length(&vars->velocity, &vec[12], 1.0f);
    invert_rotation_matrix(&vec[16], object->rot_rows);
    matrix_mul_vec3(&vars->velocity, &vars->velocity, &vec[16]);
}
