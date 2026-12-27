#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
/* Initialize the camera tracking parameters and resolve its initial target. */
#include "structs/moby.h"
#include "game/moby.h"
#include "game/ui.h"
#include "structs/camera/cam_moby_init_tracking.h"


/* Sets up a new camera object's tracking values and finds its first target position. */
void cam_moby_init_tracking(Moby *obj, int mode, int index, void *target, void *aim, unsigned char tag, float angle) {
    CamMobyVars *vars;
    float target_pos[4];
    obj->collision = 0;
    obj->flags|=MOBY_OWN_MATRIX;
    vars = obj->pvars;
    qcopy(vars, target);
    qcopy(vars->aim_point, aim);
    vars->unk_38 = 0.45f;
    vars->unk_3C = PER_SEC(2);
    vars->unk_40 = 0.5f;
    vars->unk_44 = PER_SEC(DEG(45));
    vars->unk_48 = angle*PER_SEC_SQ(1);
    vars->unk_4C = DEG_PER_SEC(6);
    vars->frames = 180;
    ((char *)vars)[0x5e] = tag;
    ((char *)vars)[0x5d] = mode;
    ((char *)vars)[0x58] = 0;
    ((char *)vars)[0x5c] = 0;
    vars->unk_30 = 0;
    switch (mode) {
        case 2:
        vars->joint = index;
        obj->parts_left = (1<<index)|0x8000;
        ((char *)vars)[0x58] = moby_get_joint_matrix(obj, vars->target_offset, vars->unk_30, index);
        FastVecSub(vars->target_offset, vars->target_offset, obj->position);
        vec_transform_by_object_or_given(obj, vars->target_offset, vars->target_offset, 0);
        break;
        case 0: case 3:
        FastVecScale(vars->target_offset, obj, 0.0009765625f);
        vars->target_offset[3] = obj->bsphere[3]*0.0009765625f;
        FastVecSub(vars->target_offset, vars->target_offset, obj->position);
        vec_transform_by_object_or_given(obj, vars->target_offset, vars->target_offset, 0);
        break;
        case 1:
        vars->joint = index;
        obj->parts_left = (mode<<index)|0x8000;
        moby_get_joint_midpoint(obj, index, target_pos);
        FastVecSub(vars->target_offset, target_pos, obj->position);
        vec_transform_by_object_or_given(obj, vars->target_offset, vars->target_offset, 0);
        break;
    }
}
