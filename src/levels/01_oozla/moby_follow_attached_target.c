#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
/* Follows the attached target (two target kinds) and eases the object toward the computed position. */
#include "moby_classes.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The object table pointer: $gp-relative in delay slots, lui/lw in ordinary flow. */
extern char *g_moby_pool_start_l01 MACRO_ADDR;
/* Keeps the object near the thing it is attached to, easing it toward a spot beside that target each frame. */
void moby_follow_attached_target(Moby *object)
{
    float position[4], offset[4], matrix[16];
    OozlaSwampBeastVars *state = object->pvars;
    Moby *target;
    int index = state->attached_index;
    if (index != -1) {
        target = g_moby_pool_start_l01 + (index << 8);
        if (target == 0) return;
        if (target->oclass == MOBY_CLASS_WATER_SURFACE) {
            if (vec_distance_xy(object->position, target->position) > 1.0f) {
                FastVecSub(offset, object->position, target->position);
                vec_scale_to_length(offset, offset, 1.0f);
                FastVecAdd(position, target->position, offset);
            } else {
                qcopy(position, object->position);
            }
            if (position[2] < target->position[2] + 0.01f)
                position[2] = target->position[2] + 0.011f;
        } else if (target->oclass == MOBY_CLASS_OOZLA_TILTING_LIFT) {
            matrix_from_basis_rows(matrix, target->rot_rows);
            FastVecSub(offset, object->position, target->position);
            transform_vector(offset, offset, matrix);
            if (offset[0] > 2.0f) offset[0] = 2.0f;
            else if (offset[0] < -2.0f) offset[0] = -2.0f;
            if (offset[1] > 5.0f) offset[1] = 5.0f;
            else if (offset[1] < -5.0f) offset[1] = -5.0f;
            if (offset[2] < 0.01f) offset[2] = 0.01f;
            matrix_mul_vec3(offset, offset, target->rot_rows);
            FastVecAdd(position, target->position, offset);
        } else {
            qcopy(position, object->position);
        }
        FastVecSub(offset, position, object->position);
        clamp_vector_length(offset, offset, PER_SEC(6));
        FastVecAdd(object->position, object->position, offset);
    } else {
        Moby *attached = (void *)state->move.ground_moby;
        if (attached && (attached->oclass == MOBY_CLASS_WATER_SURFACE || attached->oclass == MOBY_CLASS_OOZLA_TILTING_LIFT))
            state->attached_index = ((char *)attached - g_moby_pool_start_l01) >> 8;
    }
}
