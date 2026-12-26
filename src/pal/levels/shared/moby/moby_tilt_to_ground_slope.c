#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int Vector128 __attribute__((mode(TI)));
typedef struct { Vector128 normal, quaternion, matrix[3]; } GroundRotation;
extern void vec_transform_by_object_or_given(char *,char *,char *,char *);
extern char g_hero_state[];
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
    char *vars=object->pvars;
    vec_transform_by_object_or_given(object,(char *)&local.normal,g_hero_state,0);
    *(float *)(vars+0x38)=-fast_arc_tan(((float *)&local.normal)[0],((float *)&local.normal)[1]);
    if (*(float *)(vars+0x38)>0.25132746f) {
        *(float *)(vars+0x38)=0.25132746f;
    } else if (*(float *)(vars+0x38)<-0.25132746f) *(float *)(vars+0x38)=-0.25132746f;
    if (math_fabs(*(float *)(vars+0x38)) <= 0.00174532947f) return;
    vec_scale_to_length(&local.quaternion,object->rot_rows[2],FastSin(*(float *)(vars+0x38)*0.5f));
    ((float *)&local.quaternion)[3]=FastCos(*(float *)(vars+0x38)*0.5f);
    quaternion_to_rotation_basis(&local.quaternion,local.matrix);
    multiply_matrix3x3(object->rot_rows,local.matrix,object->rot_rows);
}
