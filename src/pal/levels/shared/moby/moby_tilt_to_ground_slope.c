#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/spinning_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct { VecQuad normal, quaternion, matrix[3]; } GroundRotation;

/* Tilts the object to follow the slope of the ground under it, within a small angle limit (PAL). */
void moby_tilt_to_ground_slope_pal(Moby *object)
{
    GroundRotation local;
    SpinningObjectVars *state=object->pvars;
    vec_transform_by_object_or_given(object,(char *)&local.normal,&g_hero,0);
    state->ground_pitch=-fast_arc_tan(((float *)&local.normal)[0],((float *)&local.normal)[1]);
    if (state->ground_pitch>PAL_SPEED(PER_SEC(DEG(720)))) {
        state->ground_pitch=PAL_SPEED(PER_SEC(DEG(720)));
    } else if (state->ground_pitch<-PAL_SPEED(PER_SEC(DEG(720)))) state->ground_pitch=-PAL_SPEED(PER_SEC(DEG(720)));
    if (math_fabs(state->ground_pitch) <= DEG_PER_SEC(6)) return;
    vec_scale_to_length(&local.quaternion,object->rot_rows[2],FastSin(state->ground_pitch*0.5f));
    ((float *)&local.quaternion)[3]=FastCos(state->ground_pitch*0.5f);
    quaternion_to_rotation_basis(&local.quaternion,local.matrix);
    multiply_matrix3x3(object->rot_rows,local.matrix,object->rot_rows);
}
