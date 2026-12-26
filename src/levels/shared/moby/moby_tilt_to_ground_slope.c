#include "common.h"
#include "pvars/spinning_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct { VecQuad normal, quaternion, matrix[3]; } GroundRotation;
extern void vec_transform_by_object_or_given(char *,char *,char *,char *);
extern float fast_arc_tan(float,float);
extern float math_fabs(float);
extern float FastSin(float);
extern float FastCos(float);
extern void vec_scale_to_length(void *,void *,float);
extern void quaternion_to_rotation_basis(void *,void *);
extern void multiply_matrix3x3(void *,void *,void *);
/* Tilts the object to follow the slope of the ground under it, within a small angle limit. */
void moby_tilt_to_ground_slope(Moby *object)
{
    GroundRotation local;
    SpinningObjectVars *state=object->pvars;
    vec_transform_by_object_or_given(object,(char *)&local.normal,&g_hero,0);
    state->ground_pitch=-fast_arc_tan(((float *)&local.normal)[0],((float *)&local.normal)[1]);
    if (state->ground_pitch>0.2094395459f) {
        state->ground_pitch=0.2094395459f;
    } else if (state->ground_pitch<-0.2094395459f) state->ground_pitch=-0.2094395459f;
    if (math_fabs(state->ground_pitch) <= 0.00174532947f) return;
    vec_scale_to_length(&local.quaternion,object->rot_rows[2],FastSin(state->ground_pitch*0.5f));
    ((float *)&local.quaternion)[3]=FastCos(state->ground_pitch*0.5f);
    quaternion_to_rotation_basis(&local.quaternion,local.matrix);
    multiply_matrix3x3(object->rot_rows,local.matrix,object->rot_rows);
}
