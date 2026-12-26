#include "names.h"
/* Initialize the camera tracking parameters and resolve its initial target. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CamMobyVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} CamMobyVars;

extern int moby_get_joint_matrix(void *, void *, int, int);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_transform_by_object_or_given(void *, void *, void *, int);
extern void moby_get_joint_midpoint(void *, int, void *);
/* Sets up a new camera object's tracking values and finds its first target position. */
void cam_moby_init_tracking(Moby *obj, int mode, int index, void *target, void *aim, unsigned char tag, float angle) {
    CamMobyVars *vars;
    float target_pos[4];
    obj->collision = 0;
    obj->flags|=MOBY_OWN_MATRIX;
    vars = obj->pvars;
    qcopy(vars, target);
    qcopy(vars->unk_10, aim);
    vars->unk_38 = 0.45f;
    vars->unk_3C = 0.033333335f;
    vars->unk_40 = 0.5f;
    vars->unk_44 = 0.013089971616864204f;
    vars->unk_48 = angle*0.00027777778f;
    vars->unk_4C = 0.0017453294713050127f;
    vars->unk_34 = 180;
    ((char *)vars)[0x5e] = tag;
    ((char *)vars)[0x5d] = mode;
    ((char *)vars)[0x58] = 0;
    ((char *)vars)[0x5c] = 0;
    vars->unk_30 = 0;
    switch (mode) {
        case 2:
        vars->unk_36 = index;
        obj->parts_left = (1<<index)|0x8000;
        ((char *)vars)[0x58] = moby_get_joint_matrix(obj, vars->unk_20, vars->unk_30, index);
        FastVecSub(vars->unk_20, vars->unk_20, obj->position);
        vec_transform_by_object_or_given(obj, vars->unk_20, vars->unk_20, 0);
        break;
        case 0: case 3:
        FastVecScale(vars->unk_20, obj, 0.0009765625f);
        vars->unk_20[3] = obj->bsphere[3]*0.0009765625f;
        FastVecSub(vars->unk_20, vars->unk_20, obj->position);
        vec_transform_by_object_or_given(obj, vars->unk_20, vars->unk_20, 0);
        break;
        case 1:
        vars->unk_36 = index;
        obj->parts_left = (mode<<index)|0x8000;
        moby_get_joint_midpoint(obj, index, target_pos);
        FastVecSub(vars->unk_20, target_pos, obj->position);
        vec_transform_by_object_or_given(obj, vars->unk_20, vars->unk_20, 0);
        break;
    }
}
