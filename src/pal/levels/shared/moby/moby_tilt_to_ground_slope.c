#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyTiltVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
} MobyTiltVars;

typedef int Vector128 __attribute__((mode(TI)));
typedef struct { Vector128 normal, quaternion, matrix[3]; } GroundRotation;
extern void vec_transform_by_object_or_given(char *,char *,char *,char *);
extern float fast_arc_tan(float,float);
extern float math_fabs(float);
extern float FastSin(float);
extern float FastCos(float);
extern void vec_scale_to_length(void *,void *,float);
extern void quaternion_to_rotation_basis(void *,void *);
extern void multiply_matrix3x3(void *,void *,void *);

/* Tilts the object to follow the slope of the ground under it, within a small angle limit (PAL). */
void moby_tilt_to_ground_slope_pal(Moby *object)
{
    GroundRotation local;
    MobyTiltVars *vars=object->pvars;
    vec_transform_by_object_or_given(object,(char *)&local.normal,&g_hero,0);
    vars->unk_38=-fast_arc_tan(((float *)&local.normal)[0],((float *)&local.normal)[1]);
    if (vars->unk_38>0.25132746f) {
        vars->unk_38=0.25132746f;
    } else if (vars->unk_38<-0.25132746f) vars->unk_38=-0.25132746f;
    if (math_fabs(vars->unk_38) <= 0.00174532947f) return;
    vec_scale_to_length(&local.quaternion,object->rot_rows[2],FastSin(vars->unk_38*0.5f));
    ((float *)&local.quaternion)[3]=FastCos(vars->unk_38*0.5f);
    quaternion_to_rotation_basis(&local.quaternion,local.matrix);
    multiply_matrix3x3(object->rot_rows,local.matrix,object->rot_rows);
}
